#!/usr/bin/env python3
"""Apply one continue-unit names window (`.omp/skills/continue-unit/names.md` "Apply") from batch files.

    python3 tools/names_window.py --unit U --message MSG [--fields F.txt]... [--globals SEG:F.tsv]... [--funcs SEG:F.tsv]...
                                  [--dry-run] [--no-carry]

--fields: `rename.py fields` batches (`<path> <Struct> <field> <new>` lines); --globals/--funcs: `<old> <new>` lines
(tab or space separated) for `rename.py global|func <SEG>`. Steps: dry-run everything (refusals printed and skipped;
`--dry-run` stops here), snapshot every src file a rename touches, apply, `tools/dk make split`, touch src, `tools/dk
make -j4` (must exit 0 printing both tools/project.py GATE_OK_LINES), `make expected`, `unit_check.py vanished`, one
`merge_gate.sh --commit` staging every changed include/, symbol (config/symbols/), data_inc and handwritten_asm.json file, then
one `quality.py carry --rev <gate>^` over every touched src file with functions (data-only files skipped; carry works
in chunks and appends each finished chunk to the ledger; its last output line is printed). A failing carry prints its
command, exit code and stderr tail, names the files not yet carried (those of no finished chunk) and the retry
command, and ends `NAMES_WINDOW_FAIL: carry (not yet carried: <files>)`. Prints
`NAMES_WINDOW_OK gate=<sha> renamed=<n> refused=<n>` or `NAMES_WINDOW_FAIL: <step>`; the ledger commit is left to
the caller (`drafts/quality`)."""
import argparse
import glob
import os
import re
import shlex
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project  # noqa: E402
from shadow import dk_argv, script_argv  # noqa: E402

STDERR_TAIL = 20  # lines of a failed carry's stderr printed
CHUNK = re.compile(r"^carry: chunk \d+/\d+: \d+ events(?: \(dry run\))?: (.*)$")  # a finished carry chunk's files

LOC = re.compile(r"^((?:src|include|config/symbols)/[^:\s]+|data_inc\.us\.txt|handwritten_asm\.json):\d+:\d+ ")


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def fail(step, out=""):
    sys.stderr.write(out[-3000:])
    print(f"NAMES_WINDOW_FAIL: {step}")
    sys.exit(1)


def pairs(spec):
    seg, path = spec.split(":", 1)
    out = []
    for line in open(os.path.join(ROOT, path)):
        f = line.split()
        if len(f) >= 2 and not line.lstrip().startswith("#"):
            out.append((seg, f[0], f[1]))
    return out


def carry_files(files, gate, unit, runner=None):
    """One `quality.py carry --rev GATE^` over FILES (it appends each finished chunk of files to the ledger and
    lists the chunk's files on stderr), printing its last output line. None when every file carried (or there
    were none); else (command, result, files not yet carried: those of no finished chunk, in FILES' order)."""
    if not files:
        return None  # carry without files would take every src file changed since GATE^
    runner = runner or run
    cmd = ["uv", "run", "tools/quality.py", "carry", "--rev", f"{gate}^", "--unit", unit, *files]
    r = runner(cmd)
    out = r.stdout.strip()
    print(f"carry: {out.splitlines()[-1] if out else 'nothing'}", flush=True)
    if r.returncode:
        done = {f for line in (r.stderr or "").splitlines() if (m := CHUNK.match(line)) for f in m.group(1).split()}
        return cmd, r, [f for f in files if f not in done]
    return None


def carry_failed(cmd, r, left, gate, unit, header_carve=False):
    """Report a failed carry command (the command, its exit code, the tail of its stderr, what is not yet
    carried and the command that finishes it) and exit through `fail`. HEADER_CARVE: the `--header-carve`
    carry has not run either (the file carry failed first)."""
    tail = "\n".join((r.stderr or "").rstrip().splitlines()[-STDERR_TAIL:])
    sys.stderr.write(f"carry failed: {shlex.join(cmd)}\nexit code: {r.returncode}\nstderr tail:\n{tail}\n")
    if left:
        retry = ["uv", "run", "tools/quality.py", "carry", "--rev", f"{gate}^", "--unit", unit, *left]
        sys.stderr.write(f"not yet carried ({len(left)}): {' '.join(left)}\nretry: {shlex.join(retry)}\n")
    if header_carve:
        sys.stderr.write("not yet run: carry --header-carve\n")
    fail("carry" + (f" (not yet carried: {' '.join(left)})" if left else " --header-carve" if "--header-carve" in cmd
                    else ""))


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--unit", required=True)
    p.add_argument("--message", required=True)
    p.add_argument("--fields", action="append", default=[])
    p.add_argument("--macro-arg", action="append", default=[], metavar="FILE:LINE:COL",
                   help="inspected macro-argument position, passed to `rename.py fields --macro-arg`")
    p.add_argument("--globals", action="append", default=[])
    p.add_argument("--funcs", action="append", default=[])
    p.add_argument("--in-macros", action="append", default=[], metavar="OLD",
                   help="symbol whose #define-body uses were inspected: renamed there too (`rename.py --in-macros`)")
    p.add_argument("--dry-run", action="store_true")
    p.add_argument("--no-carry", action="store_true")
    a = p.parse_args(argv)

    # everything the gate stages must be this window's own change: refuse any pre-existing edit
    if run(["git", "status", "--porcelain", "--", "src", "include", "config/symbols", "config/profiles",
            "config/game", "data_inc.us.txt", "handwritten_asm.json"]).stdout.strip():
        fail("src/, include/, config/{symbols,profiles,game}/, data_inc.us.txt or handwritten_asm.json have uncommitted changes")
    batch = os.path.join(ROOT, ".scratch", "names_window_fields.txt")
    rows = [l for f in a.fields for l in open(os.path.join(ROOT, f)) if l.strip() and not l.lstrip().startswith("#")]
    os.makedirs(os.path.dirname(batch), exist_ok=True)
    open(batch, "w", newline="\n").write("".join(rows))
    syms = [("global", *x) for s in a.globals for x in pairs(s)] + [("func", *x) for s in a.funcs for x in pairs(s)]

    touched, refused, ok_syms = set(), [], []
    if rows:
        margs = [x for m in a.macro_arg for x in ("--macro-arg", m)]
        r = run(["uv", "run", "tools/rename.py", "fields", batch, "--dry-run", *margs])
        touched |= {m.group(1) for l in r.stdout.splitlines() if (m := LOC.match(l))}
        refused += [l for l in r.stdout.splitlines() if l.startswith("REFUSE")]
        if r.returncode not in (0, 2):
            fail("fields dry-run", r.stdout + r.stderr)
    seen = set()
    for kind, seg, old, new in syms:
        if (seg, old) in seen:
            refused.append(f"REFUSE {kind} {seg} {old} {new}: proposed twice")
            continue
        seen.add((seg, old))
        im = ["--in-macros"] if old in a.in_macros else []
        r = run(["uv", "run", "tools/rename.py", kind, "--dry-run", seg, old, new, *im])
        if r.returncode:
            refused.append(f"REFUSE {kind} {seg} {old} {new}: {(r.stdout + r.stderr).strip().splitlines()[-1]}")
            continue
        touched |= {m.group(1) for l in r.stdout.splitlines() if (m := LOC.match(l))}
        ok_syms.append((kind, seg, old, new))
    for l in refused:
        print(l)
    n_fields = len(rows) - sum(1 for l in refused if not l.startswith(("REFUSE global", "REFUSE func")))
    print(f"names_window: {n_fields} fields + {len(ok_syms)} symbols to apply, {len(refused)} refused")
    if a.dry_run:
        return 0
    srcs = sorted(t for t in touched if t.startswith("src/") and t.endswith(".c"))
    r = run([sys.executable, "tools/merge_drafts.py", "snapshot", *srcs])
    if r.returncode:
        fail("snapshot", r.stdout + r.stderr)
    if rows:
        r = run(["uv", "run", "tools/rename.py", "fields", batch, *margs])
        if r.returncode not in (0, 2):
            fail("fields", r.stdout + r.stderr)
    for kind, seg, old, new in ok_syms:
        r = run(["uv", "run", "tools/rename.py", kind, seg, old, new, "--no-gen",
                 *(["--in-macros"] if old in a.in_macros else [])])
        if r.returncode:
            fail(f"{kind} {seg} {old} {new}", r.stdout + r.stderr)

    if ok_syms:  # one prototype-header regeneration for the whole batch (rename.py --no-gen)
        r = run(["uv", "run", "tools/protos.py", "gen"])
        if r.returncode:
            fail("protos.py gen", r.stdout + r.stderr)
    for step, cmd in (("make split", dk_argv("make", "split")),):
        r = run(cmd)
        if r.returncode:
            fail(step, r.stdout + r.stderr)
    for dp, _, fs in os.walk(os.path.join(ROOT, "src")):
        for f in fs:
            if f.endswith(".c"):
                os.utime(os.path.join(dp, f))
    r = run(dk_argv("make", "-j4"))
    if r.returncode or not all(line in r.stdout.splitlines() for line in project.GATE_OK_LINES):
        fail("make (not matching)", r.stdout + r.stderr)
    r = run(dk_argv("make", "expected"))
    if r.returncode:
        fail("make expected", r.stdout + r.stderr)
    r = run([sys.executable, "tools/unit_check.py", "vanished"])
    if "vanished OK" not in r.stdout:
        fail("vanished", r.stdout + r.stderr)

    changed = run(["git", "status", "--porcelain"]).stdout.splitlines()
    paths = [l[3:] for l in changed]
    src = [x for x in paths if x.startswith("src/")]
    stage = [x for x in paths if x.startswith(("include/", "config/symbols/", "data_inc.us.txt", "handwritten_asm.json"))]
    cmd = script_argv("tools/merge_gate.sh", "--commit", a.message)
    for s in stage:
        cmd += ["--stage", s]
    r = run(cmd + ["-", "-", *src])
    m = re.search(r"COMMITTED (\w+)", r.stdout)
    if "GATE_OK" not in r.stdout or not m:
        fail("merge_gate", r.stdout + r.stderr)
    gate = m.group(1)
    if not a.no_carry:
        funcs = [s for s in src if re.search(r"^[A-Za-z_][^;=]*\)\s*\{?\s*$", open(os.path.join(ROOT, s)).read(), re.M)]
        # carry compiles REV's text, whose #includes still name the old assets/inc files: alias each renamed
        # data_inc row's generated file under its old name for the duration of the carry
        diff = run(["git", "diff", f"{gate}^", gate, "--", "data_inc.us.txt"]).stdout.splitlines()
        old = [l[1:].split() for l in diff if l.startswith("-") and not l.startswith("---")]
        new = [l[1:].split() for l in diff if l.startswith("+") and not l.startswith("+++")]
        aliases = []
        for o, n in zip(old, new):
            src_inc = os.path.join(ROOT, "assets", "inc", n[0], f"{n[1]}.inc.c")
            dst_inc = os.path.join(ROOT, "assets", "inc", o[0], f"{o[1]}.inc.c")
            if o[2] == n[2] and os.path.exists(src_inc) and not os.path.exists(dst_inc):
                open(dst_inc, "w", newline="\n").write(open(src_inc).read())
                aliases.append(dst_inc)
        # likewise the GLOBAL_ASM #includes of REV's text name the old asm/nonmatchings file of a renamed function
        for kind, _, o, n in ok_syms:
            if kind != "func":
                continue
            for src_s in glob.glob(os.path.join(ROOT, "asm", "**", "nonmatchings", "**", f"{n}.s"), recursive=True):
                dst_s = os.path.join(os.path.dirname(src_s), f"{o}.s")
                if not os.path.exists(dst_s):
                    open(dst_s, "w", newline="\n").write(open(src_s).read())
                    aliases.append(dst_s)
        try:
            failed = carry_files(funcs, gate, a.unit)
        finally:
            for p_ in aliases:
                os.unlink(p_)
        if failed:
            carry_failed(*failed, gate, a.unit, header_carve=any(s.startswith("include/") for s in stage))
        if any(s.startswith("include/") for s in stage):
            # functions whose body did not change but which reach a renamed header field: their automatic
            # rungs carry only with --header-carve (field renames keep every layout)
            cmd = ["uv", "run", "tools/quality.py", "carry", "--rev", f"{gate}^", "--unit", a.unit, "--header-carve"]
            r = run(cmd)
            if r.returncode:
                carry_failed(cmd, r, [], gate, a.unit)
            print(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else "carry --header-carve: nothing")
    print(f"NAMES_WINDOW_OK gate={gate} renamed={n_fields + len(ok_syms)} refused={len(refused)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

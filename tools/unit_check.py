#!/usr/bin/env python3
"""Host-side checks for one decomp unit (orchestrator bookkeeping; no build, no container).

A `<file>` argument is either a C source (its `#pragma GLOBAL_ASM` `.s` files are checked) or
an assembly file path (a splat `asm/...` or reference split file).

  count <seg> [<file>...]          functions and instructions per still-asm file, or per
                                   GLOBAL_ASM function of a C file (default: every C source of
                                   the segment that still has GLOBAL_ASM functions)
  handasm <seg> <file>...          64-bit ops / $k0 $k1 per file (non-zero: hand-written, not IDO C)
  empty-funcs <seg> <file>...      hidden empty functions: a `jr $ra` two instructions after the
                                   previous one and not a .L branch target (prints owner and address;
                                   owner == address is an already-symbolised empty function)
  boundaries <seg> <file>...       functions that do not end in jr/j/b (fall into the next
                                   glabel: a spimdisasm split at a continuation label, fix with
                                   `size:` in the symbol file, or hand-written fall-through) and
                                   functions followed by 2+ nops before the next glabel (16-byte TU
                                   padding: a hidden TU boundary at the next function)
  coverage <src.c> <agent>=<f1>,<f2>... [...]
                                   every GLOBAL_ASM function of <src.c> in exactly one list; prints
                                   duplicates, unassigned functions and listed names that are not
                                   GLOBAL_ASM there; exit 1 on any
  left <src.c>...                  GLOBAL_ASM functions left, with the stage of their stored draft
                                   (`-` = no draft) and `parked` for #ifdef NON_MATCHING ones
  vanished [<rev>]                 src/ files changed since <rev> (default HEAD) whose count of
                                   function definitions + GLOBAL_ASM lines changed (a namer or
                                   merge that deleted a function); registered hand-asm moves are
                                   retained when their generated glabel exists; exit 1 on other changes
  pragma-tail <src.c>...           files ending in a #pragma GLOBAL_ASM directly after a function's
                                   closing `}`, or without a trailing newline (that file once built
                                   without its last function: undefined reference at link); exit 1
  drafts [--prune] <src.c>...      draft paths (drafts/<seg>/<FUNC>.c, existing or deleted) of the
                                   functions that are GLOBAL_ASM in these files at HEAD or now;
                                   --prune first deletes the drafts of those no longer GLOBAL_ASM
                                   (matched). Scope for merge_gate.sh --commit: other drafts stay
                                   untouched
  protos [--seg SEG] <src.c>...    file-scope function declarations whose return/param register class
                                   (u8/s8/u16/s16/32-bit/f32/f64/void) or arity differs from the C
                                   definition in src/ (same segment, else main; SEG defaults to the
                                   path's segment: pass it for a private copy): callee-prototype
                                   levers for a caller's near-miss (informational, exit 0)
  skeleton --seg S --src PATH --start 0xVRAM --end 0xVRAM
                                   list the reference-split functions in [start, end) and, when PATH
                                   does not exist yet, write it as the unit's GLOBAL_ASM skeleton
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project  # noqa: E402
from shadow import posix  # noqa: E402

INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)(.*)$")
PRAGMA = project.PRAGMA
HANDASM = re.compile(r"\s(dmult|dmultu|ddiv|ddivu|ld|sd|daddu?|dsubu?|dsll|dsra|dsrl)\s|\$k[01]")


def pragma_paths(text):
    """GLOBAL_ASM paths of a C source text, in file order."""
    return [m.group(1) for m in PRAGMA.finditer(text)]


def resolve_files(seg, name):
    """The `.s` files one <file> argument stands for (a C source: its GLOBAL_ASM files)."""
    path = posix(os.path.relpath(os.path.abspath(name), ROOT)) if os.path.exists(name) else name
    if path.endswith(".c"):
        return [p for p in pragma_paths(open(os.path.join(ROOT, path)).read())
                if os.path.exists(os.path.join(ROOT, p))]
    if not path.endswith(".s"):
        path += ".s"
    if os.path.exists(os.path.join(ROOT, path)):
        return [path]
    ref = posix(os.path.join(project.SEGMENTS[seg].ref_asm_root, path))
    if os.path.exists(os.path.join(ROOT, ref)):
        return [ref]
    sys.exit(f"{name}: no such assembly or C file")


def insns(paths):
    """(glabel, address, mnemonic, operands, is_branch_target) per instruction of PATHS."""
    g, target, out = None, False, []
    for path in paths:
        for line in open(os.path.join(ROOT, path)):
            if line.startswith("glabel "):
                g = line.split()[1]
                continue
            if re.match(r"^\s*\.L\w+:", line):
                target = True
                continue
            m = INSN.match(line)
            if m:
                out.append((g, m.group(1), m.group(2), m.group(3), target))
                target = False
    return out


def cmd_count(a):
    files = a.files or [s for s in project.c_sources(a.seg)
                        if PRAGMA.search(open(os.path.join(ROOT, s)).read())]
    for name in files:
        if name.endswith(".c"):
            total = 0
            for path in resolve_files(a.seg, name):
                n = len(insns([path]))
                total += n
                print(f"{n:6d} {os.path.basename(path)[:-2]}")
            print(f"{total:6d} total {name}")
        else:
            ins = insns(resolve_files(a.seg, name))
            print(f"{name} {len({i[0] for i in ins})} functions {len(ins)} insns")


def cmd_handasm(a):
    for name in a.files:
        n = 0
        for path in resolve_files(a.seg, name):
            n += sum(1 for line in open(os.path.join(ROOT, path)) if INSN.match(line) and HANDASM.search(line))
        print(f"{n:6d} {name}")


def cmd_empty(a):
    for name in a.files:
        ins, last = insns(resolve_files(a.seg, name)), None
        for i, (g, addr, mn, _, tgt) in enumerate(ins):
            if mn == "jr" and "$ra" in ins[i][3]:
                if last is not None and i - last == 2 and not tgt:
                    print(g, f"func_{addr}")
                last = i


def cmd_boundaries(a):
    for name in a.files:
        funcs = {}
        for g, _, mn, ops, _ in insns(resolve_files(a.seg, name)):
            funcs.setdefault(g, []).append((mn, ops))
        names = list(funcs)
        for i, g in enumerate(names[:-1]):
            body = funcs[g]
            ends = [k for k, (mn, _) in enumerate(body) if mn in ("jr", "j", "b")]
            last = ends[-1] if ends else -1
            pad = body[last + 2:]
            if last < 0 or any(mn != "nop" for mn, _ in pad):
                print(f"{name} {g}: falls into {names[i + 1]}")
            elif len(pad) >= 2 and body[last][0] == "jr":
                print(f"{name} {g}: {len(pad)} trailing nops (TU padding: hidden TU at {names[i + 1]})")


def code_pragmas(text):
    """(path, func) of GLOBAL_ASM pragmas holding code; data-only `.s` files (no glabel) are skipped."""
    out = []
    for path, func in PRAGMA.findall(text):
        full = os.path.join(ROOT, path)
        if os.path.exists(full) and "glabel" not in open(full).read():
            continue
        out.append((path, func))
    return out


def unmatched(src):
    return [func for _, func in code_pragmas(open(src).read())]


def cmd_coverage(a):
    left = unmatched(a.src)
    seen, bad = {}, False
    for spec in a.lists:
        agent, _, funcs = spec.partition("=")
        for fn in filter(None, funcs.split(",")):
            seen.setdefault(fn, []).append(agent)
    for fn, agents in seen.items():
        if len(agents) > 1:
            print(f"duplicate {fn}: {' '.join(agents)}"); bad = True
        if fn not in left:
            print(f"not GLOBAL_ASM in {a.src}: {fn} ({agents[0]})"); bad = True
    for fn in left:
        if fn not in seen:
            print(f"unassigned {fn}"); bad = True
    print("coverage OK" if not bad else "coverage FAILED")
    sys.exit(1 if bad else 0)


def cmd_left(a):
    for src in a.srcs:
        text = open(src).read()
        seg = project.seg_of(posix(os.path.relpath(os.path.abspath(src), ROOT)))
        parked = set(re.findall(r"#ifdef NON_MATCHING.*?GLOBAL_ASM\(\"[^\"]*/(\w+)\.s\"\).*?#endif", text, re.S))
        for _, func in code_pragmas(text):
            d = os.path.join(ROOT, "drafts", seg, func + ".c")
            stage = "-"
            if os.path.exists(d):
                m = re.search(r"stage\s*([0-9](?:\s*[-–]\s*[0-9])?)", open(d).readline(), re.I)
                stage = f"stage {m.group(1)}" if m else "draft (no stage)"
            print(f"{src} {func} {stage}{' parked' if func in parked else ''}")


def count_funcs(text):
    return len(re.findall(r"^[A-Za-z].*\) \{$|^#pragma GLOBAL_ASM", text, re.M))


def handwritten_names():
    """Function names registered as hand-written asm: whole splat files (their glabels) and
    single GLOBAL_ASM pragma paths (the file's stem)."""
    path = os.path.join(ROOT, "handwritten_asm.json")
    names = set()
    if not os.path.exists(path):
        return names
    for key in json.load(open(path)):
        full = os.path.join(ROOT, key)
        if "/nonmatchings/" in key:
            names.add(os.path.basename(key)[:-2])
        elif os.path.isfile(full):
            names.update(re.findall(r"^glabel (\w+)$", open(full).read(), re.M))
    return names


def cmd_vanished(a):
    handwritten = handwritten_names()
    files = subprocess.run(["git", "diff", "--name-only", a.rev, "--", "src"], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
    bad = False
    for f in files:
        if not f.endswith(".c") or not os.path.exists(os.path.join(ROOT, f)):
            continue
        old = subprocess.run(["git", "show", f"{a.rev}:{f}"], cwd=ROOT, capture_output=True, text=True)
        if old.returncode:
            continue
        current = open(os.path.join(ROOT, f)).read()
        o, n = count_funcs(old.stdout), count_funcs(current)
        moved = ({name for _, name in PRAGMA.findall(old.stdout)}
                 - {name for _, name in PRAGMA.findall(current)}) & handwritten
        n += len(moved)
        if o != n:
            print(f"{f} {o} -> {n}"); bad = True
    print("vanished OK" if not bad else "vanished FAILED")
    sys.exit(1 if bad else 0)


def cmd_tail(a):
    bad = False
    for src in a.srcs:
        text = open(src).read()
        if not text.endswith("\n"):
            print(f"{src}: no trailing newline"); bad = True
        lines = [line for line in text.split("\n") if line.strip()]
        if len(lines) > 1 and lines[-1].startswith("#pragma GLOBAL_ASM") and text.rstrip("\n").split("\n")[-2].strip() == "}":
            print(f"{src}: last line is a GLOBAL_ASM directly after `}}`: add a blank line before it"); bad = True
    sys.exit(1 if bad else 0)


def cmd_drafts(a):
    tracked = set(subprocess.run(["git", "ls-files", "drafts"], cwd=ROOT, capture_output=True, text=True).stdout.split())
    paths = set()
    for src in a.srcs:
        rel = posix(os.path.relpath(os.path.abspath(src), ROOT))
        seg = project.seg_of(rel)
        old = subprocess.run(["git", "show", f"HEAD:{rel}"], cwd=ROOT, capture_output=True, text=True).stdout
        now = {f for _, f in PRAGMA.findall(open(src).read())}
        for func in now | {f for _, f in PRAGMA.findall(old)}:
            path = f"drafts/{seg}/{func}.c"
            if a.prune and func not in now and os.path.exists(os.path.join(ROOT, path)):
                os.remove(os.path.join(ROOT, path))
                print(f"pruned {path}", file=sys.stderr)
            if path in tracked or os.path.exists(os.path.join(ROOT, path)):
                paths.add(path)
    print("\n".join(sorted(paths)))


def reference_functions(seg):
    """[(vram, name)] of every top-level `glabel` of the segment's all-asm reference split."""
    root = os.path.join(ROOT, project.SEGMENTS[seg].ref_asm_root)
    out = []
    for base, _, files in os.walk(root):
        for f in sorted(files):
            if not f.endswith(".s"):
                continue
            name = None
            for line in open(os.path.join(base, f), errors="replace"):
                if line.startswith("glabel "):
                    name = line.split()[1]
                    continue
                m = INSN.match(line)
                if m and name:
                    out.append((int(m.group(1), 16), name))
                    name = None
    return sorted(out)


def cmd_skeleton(a):
    try:
        seg = project.seg_of(posix(a.src))
    except ValueError:
        sys.exit(f"{a.src}: --src must be a path under src/ (its segment decides the pragma paths)")
    if seg != a.seg:
        sys.exit(f"{a.src} belongs to segment {seg}, not {a.seg}")
    start, end = int(a.start, 0), int(a.end, 0)
    funcs = [(v, n) for v, n in reference_functions(a.seg) if start <= v < end]
    if not funcs:
        sys.exit(f"no reference functions in [{start:#010x}, {end:#010x}) of segment {a.seg}")
    for v, n in funcs:
        print(f"0x{v:08X} {n}")
    dest = os.path.join(ROOT, a.src)
    if os.path.exists(dest):
        print(f"{a.src} exists: left untouched")
        return
    headers = ['#include "types.h"']
    if a.seg == "game":
        headers.append('#include "game_functions.h"')
    body = "\n".join(headers) + "\n"
    for _, n in funcs:
        body += f'\n#pragma GLOBAL_ASM("{project.asm_path(a.src, n)}")\n'
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    with open(dest, "w", newline="\n") as f:
        f.write(body)
    print(f"wrote {a.src}: {len(funcs)} functions")


SCALAR = {"void": "void", "u8": "u8", "s8": "s8", "char": "s8", "unsigned char": "u8", "u16": "u16", "s16": "s16",
          "short": "s16", "unsigned short": "u16", "u32": "w", "s32": "w", "int": "w", "long": "w", "unsigned": "w",
          "unsigned int": "w", "f32": "f32", "float": "f32", "f64": "f64", "double": "f64", "u64": "d", "s64": "d"}
PROTO_HEAD = re.compile(r"^(extern\s+)?([A-Za-z_][\w\t ]*?[\t \*]+)(\w+)\s*\((.*)\)\s*([;{].*)?$")
NOT_FUNC = {"if", "while", "for", "switch", "return", "sizeof"}


def proto_lines(text):
    """(line_no, kind, ret, name, args, knr) for column-0 one-line function headers; kind 'decl' or 'def'."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        if not line[:1].isalpha() or line.startswith(("static ", "typedef ")):
            continue
        m = PROTO_HEAD.match(line)
        if not m or m.group(3) in NOT_FUNC:
            continue
        ext, ret, name, args, tail = m.groups()
        tail = (tail or "").strip()
        if tail.startswith(";"):
            yield i + 1, "decl", ret, name, args, False
        elif tail.startswith("{") and not ext:
            yield i + 1, "def", ret, name, args, False
        elif not tail and not ext:
            j, knr = i + 1, False
            while j < len(lines) and lines[j].strip().endswith(";") and "(" not in lines[j]:
                j, knr = j + 1, True
            if j < len(lines) and lines[j].strip().startswith("{"):
                yield i + 1, "def", ret, name, args, knr


def tclass(t):
    """register class of a C type: void / u8 / s8 / u16 / s16 / w (32-bit int or pointer) / f32 / f64 / d; None if unknown."""
    if "*" in t or "[" in t or "(" in t:
        return "w"
    words = [w for w in t.split() if w not in ("const", "volatile", "extern", "static", "register", "signed")]
    for n in (2, 1):
        for i in range(len(words) - n + 1):
            k = " ".join(words[i:i + n])
            if k in SCALAR:
                return SCALAR[k]
    return None


def proto_params(args):
    """None = unprototyped `()`, [] = `(void)`, else [(class, is_bare_identifier)]."""
    args = args.strip()
    if not args:
        return None
    if args == "void":
        return []
    parts, depth, cur = [], 0, ""
    for ch in args:
        depth += ch == "("
        depth -= ch == ")"
        if ch == "," and depth == 0:
            parts.append(cur); cur = ""
        else:
            cur += ch
    parts.append(cur)
    return [(tclass(p), re.fullmatch(r"\s*\w+\s*", p) is not None and tclass(p) is None) for p in parts]


def proto_defs():
    """name -> [(src, line, return class, params, K&R)] of every definition in the built C sources."""
    defs = {}
    for rel in project.c_sources():
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            continue
        for line, kind, ret, name, args, knr in proto_lines(open(path).read()):
            if kind == "def":
                defs.setdefault(name, []).append((rel, line, tclass(ret), proto_params(args), knr))
    return defs


def cmd_protos(a):
    defs, bad = proto_defs(), False
    for src in a.srcs:
        rel = posix(os.path.relpath(os.path.abspath(src), ROOT))
        try:
            seg = a.seg or project.seg_of(rel)
        except ValueError:
            seg = a.seg or "game"
        text = open(src).read()
        for line, kind, ret, name, args, _ in proto_lines(text):
            if kind != "decl":
                continue
            cands = defs.get(name, [])
            same = [d for d in cands if project.seg_of(d[0]) == seg]
            shared = [d for d in cands if project.seg_of(d[0]) == "main"]
            pick = same or shared
            if len(pick) != 1:
                continue
            path, dline, dret, dparams, knr = pick[0]
            params, why = proto_params(args), []
            r = tclass(ret)
            if r and dret and r != dret:
                why.append(f"return {r} vs {dret}")
            if params is not None and dparams is not None:
                if len(params) != len(dparams):
                    why.append(f"{len(params)} params vs {len(dparams)}")
                elif not knr:
                    for i, ((pc, _), (dc, _)) in enumerate(zip(params, dparams)):
                        if pc and dc and pc != dc:
                            why.append(f"param {i + 1} {pc} vs {dc}")
            if why:
                bad = True
                print(f"{src}:{line} {name}: {'; '.join(why)} (definition {path}:{dline}{', K&R' if knr else ''})")
    print("protos OK" if not bad else "protos: declarations above differ from their definitions (lever list for callers' "
          "near-misses: narrow/void/phantom params change caller codegen; matched callers may rely on the old one)")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest="cmd", required=True)
    c = s.add_parser("count"); c.add_argument("seg", choices=list(project.SEGMENTS)); c.add_argument("files", nargs="*"); c.set_defaults(fn=cmd_count)
    c = s.add_parser("handasm"); c.add_argument("seg", choices=list(project.SEGMENTS)); c.add_argument("files", nargs="+"); c.set_defaults(fn=cmd_handasm)
    c = s.add_parser("empty-funcs"); c.add_argument("seg", choices=list(project.SEGMENTS)); c.add_argument("files", nargs="+"); c.set_defaults(fn=cmd_empty)
    c = s.add_parser("boundaries"); c.add_argument("seg", choices=list(project.SEGMENTS)); c.add_argument("files", nargs="+"); c.set_defaults(fn=cmd_boundaries)
    c = s.add_parser("coverage"); c.add_argument("src"); c.add_argument("lists", nargs="+"); c.set_defaults(fn=cmd_coverage)
    c = s.add_parser("left"); c.add_argument("srcs", nargs="+"); c.set_defaults(fn=cmd_left)
    c = s.add_parser("vanished"); c.add_argument("rev", nargs="?", default="HEAD"); c.set_defaults(fn=cmd_vanished)
    c = s.add_parser("pragma-tail"); c.add_argument("srcs", nargs="+"); c.set_defaults(fn=cmd_tail)
    c = s.add_parser("drafts"); c.add_argument("--prune", action="store_true"); c.add_argument("srcs", nargs="+"); c.set_defaults(fn=cmd_drafts)
    c = s.add_parser("protos"); c.add_argument("--seg", choices=list(project.SEGMENTS)); c.add_argument("srcs", nargs="+"); c.set_defaults(fn=cmd_protos)
    c = s.add_parser("skeleton")
    c.add_argument("--seg", choices=list(project.SEGMENTS), required=True)
    c.add_argument("--src", required=True)
    c.add_argument("--start", required=True)
    c.add_argument("--end", required=True)
    c.set_defaults(fn=cmd_skeleton)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()

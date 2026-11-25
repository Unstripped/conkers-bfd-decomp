#!/usr/bin/env python3
"""m2c helper: produce starter C for a function using m2c.

Usage:
  tools/dk python3 tools/m2c.py [-s SEGMENT] FUNC [extra m2c args]

Without -s the segment comes from the function's address (tools/project.py seg_of_func).
The assembly is the function's GLOBAL_ASM `.s` when a src/ file still includes it, else the
`glabel FUNC` block of the segment's all-asm reference split.
"""

import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project  # noqa: E402

VALID_SEGMENTS = list(project.SEGMENTS)
M2C_DEFAULT_PATH = "/opt/m2c/m2c.py"
CONTEXT_HEADERS = {
    "main": ["types.h"],
    "debugger": ["types.h"],
    "game": ["types.h", "game_functions.h"],
}


def strip_unsupported_c(text: str) -> str:
    """Strip attributes and pragmas that m2c's parser may reject."""
    result = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("__attribute__", i):
            j = i + len("__attribute__")
            while j < n and text[j].isspace():
                j += 1
            if j < n and text[j] == "(":
                paren_depth = 0
                while j < n:
                    if text[j] == "(":
                        paren_depth += 1
                    elif text[j] == ")":
                        paren_depth -= 1
                        if paren_depth == 0:
                            j += 1
                            break
                    j += 1
                i = j
                continue
        elif text.startswith("__asm__", i) or text.startswith("__asm", i):
            prefix = "__asm__" if text.startswith("__asm__", i) else "__asm"
            j = i + len(prefix)
            while j < n and text[j].isspace():
                j += 1
            if j < n and text[j] == "(":
                paren_depth = 0
                while j < n:
                    if text[j] == "(":
                        paren_depth += 1
                    elif text[j] == ")":
                        paren_depth -= 1
                        if paren_depth == 0:
                            j += 1
                            break
                    j += 1
                i = j
                continue
        result.append(text[i])
        i += 1

    cleaned = "".join(result)
    cleaned = re.sub(r"\b__extension__\b", "", cleaned)
    lines = []
    for line in cleaned.splitlines():
        stripped = line.strip()
        if stripped.startswith("#"):
            continue
        lines.append(line)
    return "\n".join(lines) + "\n"


def generate_context(segment: str) -> Path:
    """Preprocess the segment's umbrella headers into build/m2c_ctx.c."""
    stub = Path("build") / "m2c_stub.c"
    stub.parent.mkdir(parents=True, exist_ok=True)
    headers = CONTEXT_HEADERS[segment]
    for header in headers:
        if not (Path("include") / header).exists():
            sys.exit(f"error: header 'include/{header}' not found")
    stub.write_text("".join(f'#include "{h}"\n' for h in headers), encoding="utf-8")

    ctx_path = Path("build") / "m2c_ctx.c"
    cpp_bin = shutil.which("mips-linux-gnu-cpp") or shutil.which("cpp") or "cpp"
    cmd = [
        cpp_bin,
        "-E",
        "-P",
        *project.CPP_DEFINES,
        "-DM2CTX",
        "-I",
        "include",
        "-I",
        "lib/ultralib/include",
        str(stub),
    ]

    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        sys.exit(f"error running C preprocessor ({cpp_bin}):\n{res.stderr}")

    ctx_path.write_text(strip_unsupported_c(res.stdout), encoding="utf-8")
    return ctx_path


def extract_function_asm(file_text: str, func_name: str) -> str:
    """Extract assembly lines for func_name from an asm file."""
    lines = file_text.splitlines()
    in_func = False
    func_lines = []

    glabel_re = re.compile(rf"^\s*glabel\s+{re.escape(func_name)}\b")
    endlabel_re = re.compile(rf"^\s*endlabel\s+{re.escape(func_name)}\b")
    other_glabel_re = re.compile(r"^glabel\s+")

    for line in lines:
        if not in_func:
            if glabel_re.match(line):
                in_func = True
                func_lines.append(line)
        else:
            if endlabel_re.match(line):
                func_lines.append(line)
                break
            if other_glabel_re.match(line):
                break
            func_lines.append(line)

    return "\n".join(func_lines)


def pragma_asm(func: str):
    """The GLOBAL_ASM `.s` of FUNC, from the src/ file including it, or None."""
    for path in sorted(glob.glob("src/**/*.c", recursive=True)):
        text = Path(path).read_text(encoding="utf-8", errors="replace")
        for asm, name in project.PRAGMA.findall(text):
            if name == func and os.path.exists(asm):
                return Path(asm)
    return None


def reference_asm(segment: str, func: str):
    """The reference split file holding `glabel FUNC`, or None."""
    root = Path(project.SEGMENTS[segment].ref_asm_root)
    pattern = re.compile(rf"^\s*glabel\s+{re.escape(func)}\b", re.MULTILINE)
    for path in sorted(root.rglob("*.s")):
        if pattern.search(path.read_text(encoding="utf-8", errors="replace")):
            return path
    return None


def find_referenced_rodata(segment: str, func_asm: str) -> list:
    """`.rodata.s` files of the segment's reference split that the function references."""
    root = Path(project.SEGMENTS[segment].ref_asm_root)
    if not root.is_dir():
        return []
    func_tokens = set(re.findall(r"\b\w+\b", func_asm))
    matching = []
    for rodata_file in sorted(root.rglob("*.rodata.s")):
        text = rodata_file.read_text(encoding="utf-8", errors="replace")
        labels = set(re.findall(r"\b[dg]label\s+(\w+)\b", text))
        if labels & func_tokens:
            matching.append(rodata_file)
    return matching


def main() -> None:
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
        usage="tools/dk python3 tools/m2c.py [-s SEGMENT] FUNC [extra m2c args]",
    )
    parser.add_argument(
        "-s",
        "--segment",
        help=f"Segment name ({', '.join(VALID_SEGMENTS)}); default: the function's address",
    )
    parser.add_argument("func", metavar="FUNC", help="Function name to decompile")

    args, extra_m2c_args = parser.parse_known_args()
    segment = (args.segment or project.seg_of_func(args.func) or "").lower()
    if segment not in VALID_SEGMENTS:
        sys.exit(
            f"error: unknown segment '{args.segment or segment}' for {args.func}. "
            f"Valid segments: {', '.join(VALID_SEGMENTS)}"
        )

    m2c_path = os.environ.get("M2C_PATH", M2C_DEFAULT_PATH)
    m2c_bin = shutil.which(m2c_path) or (Path(m2c_path) if Path(m2c_path).exists() else None)
    if not m2c_bin:
        m2c_bin = shutil.which("m2c.py") or shutil.which("m2c")
    if not m2c_bin:
        sys.exit(f"error: m2c not found at {m2c_path}. Run via tools/dk or set M2C_PATH.")

    target_asm = pragma_asm(args.func)
    is_nonmatching = target_asm is not None
    if target_asm is None:
        target_asm = reference_asm(segment, args.func)
    if target_asm is None:
        sys.exit(f"error: function '{args.func}' not found in segment '{segment}'")

    text = target_asm.read_text(encoding="utf-8", errors="replace")
    func_asm = text if is_nonmatching else extract_function_asm(text, args.func)
    rodata_files = find_referenced_rodata(segment, func_asm)
    ctx_path = generate_context(segment)

    cmd = [
        sys.executable,
        str(m2c_bin),
        "--target",
        "mips-ido-c",
        "--context",
        str(ctx_path),
    ]
    has_function_arg = any(a in ("-f", "--function") or a.startswith("--function=") for a in extra_m2c_args)
    if not is_nonmatching and not has_function_arg:
        cmd.extend(["--function", args.func])
    cmd.append(str(target_asm))
    cmd.extend(str(p) for p in rodata_files)
    cmd.extend(extra_m2c_args)

    proc = subprocess.run(cmd)
    sys.exit(proc.returncode)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Conker project adapter: every repository fact the DK64-derived tools/ scripts need.

Segments, source -> object/expected paths, the exact IDO compile command, symbol
files, maps, the GLOBAL_ASM pragma and the gate lines live here and nowhere else in
tools/. Stdlib only; importable on the host and in the toolchain container
(`compile_argv`/`build_steps` need the container).

CLI (one value per line):
  python3 tools/project.py obj SRC | expected SRC | seg SRC | unit SRC
  python3 tools/project.py asm-path SRC FUNC
  python3 tools/project.py sources [--seg S]
  python3 tools/project.py compile-cmd SRC OBJ [--source F] [--define X]... [--extra F]...
                                       [--include-first D]... [--cc P]
  python3 tools/project.py steps SRC OBJ [same options]
  python3 tools/project.py gate-lines
"""

from __future__ import annotations

import argparse
import os
import re
import shlex
import subprocess
import sys
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
_SCRIPTS = str(ROOT / "scripts")
if _SCRIPTS not in sys.path:
    sys.path.insert(0, _SCRIPTS)

import source_map  # noqa: E402  (scripts/, stdlib only)

MOUNT = "/conker"
IMAGE = "conker-decomp"
IDO = "/opt/ido5.3"
IDO_TRACE = "/opt/ido5.3-trace"
ASM_PROCESSOR = "/opt/asm-processor"
ASM_DIFFER = "/opt/asm-differ"
M2C = "/opt/m2c"
PERMUTER = "/opt/decomp-permuter"
ROM = "roms/baserom.us.z64"

GATE_OK_LINES = (
    "build/game-integrated/us/conker.game.us.integrated.bin: OK",
    "build/us/original-assets/conker.us.z64: OK",
)

CPP_DEFINES = ["-D_LANGUAGE_C", "-D_FINALROM", "-D_MIPS_SZLONG=32", "-DPROFILE_US=1"]
INCLUDE_DIRS = ["include", "lib/ultralib/include", "assets/inc"]
CLANG_ARGS = [
    "-std=gnu89", "-target", "mips-linux-gnu", "-fsigned-char", "-nostdinc",
    *[f"-I{d}" for d in INCLUDE_DIRS], "-Ibuild/us", *CPP_DEFINES,
    "-D__builtin_classof(t)=0", "-D__builtin_alignof(t)=__alignof__(t)", "-D__pragma(...)=",
    "-Wno-everything",
]
UMBRELLA_HEADER = "types.h"
LIBULTRA_HEADER_DIRS = ("lib/ultralib/include",)
SCALAR_TYPES = ("s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64")
PRAGMA = re.compile(r'#pragma\s+GLOBAL_ASM\("((?:asm/us/nonmatchings|asm/nonmatchings)/[^"]*/(\w+)\.s)"\)')


@dataclass(frozen=True)
class Segment:
    name: str
    elf: str
    map: str
    image: str
    base_image: str
    base_offset: int
    vram_lo: int
    vram_hi: int
    splat_yaml: str
    symbol_files: tuple[str, ...]
    ref_asm_root: str
    build_root: str
    lib_prefixes: tuple[str, ...]
    asm_root: str


_ROM_ELF = "build/us/original-assets/conker.us.elf"
_ROM_MAP = "build/us/original-assets/conker.us.map"
_ROM_IMAGE = "build/us/original-assets/conker.us.z64"
_GAME = "build/game-integrated/us/conker.game.us.integrated"

SEGMENTS: dict[str, Segment] = {
    "main": Segment("main", _ROM_ELF, _ROM_MAP, _ROM_IMAGE, ROM, 0x1050,
                    0x80001050, 0x800292F0, "config/profiles/us.yaml", ("config/symbols/us.txt",),
                    "reference/us/asm", "build/us", ("build/us/lib/",), "asm/us"),
    "debugger": Segment("debugger", _ROM_ELF, _ROM_MAP, _ROM_IMAGE, ROM, 0x19EA88,
                        0x16000000, 0x160036F0, "config/profiles/us.yaml", ("config/symbols/us.txt",),
                        "reference/us/asm", "build/us", ("build/us/lib/",), "asm/us"),
    "game": Segment("game", _GAME + ".elf", _GAME + ".map", _GAME + ".bin",
                    "build/game-integrated/us/game.code.bin", 0x0,
                    0x15000000, 0x151FA130, "config/game/us.yaml", ("config/symbols/game-us.txt",),
                    "reference/game/us/asm", "build/game-integrated/us", ("build/game-libs/us/",),
                    "asm/game_integrated/us"),
}

_SYMBOL_LINE = re.compile(r"^(\w+)\s*=\s*0x([0-9A-Fa-f]+);")
_GLABEL = re.compile(r"^glabel\s+(\w+)\s*$")
_VRAM_COMMENT = re.compile(r"^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s")


def in_container() -> bool:
    return Path("/.dockerenv").exists() or Path(IDO).exists()


def _rel(src: str | Path) -> str:
    path = Path(src)
    if path.is_absolute():
        try:
            path = path.resolve().relative_to(ROOT)
        except ValueError:
            pass
    return path.as_posix().removeprefix("./")


@lru_cache(maxsize=None)
def _sources() -> dict[str, tuple[str, ...]]:
    game = tuple(f"src/{name}.c" for _, kind, name in source_map.mapped_subsegments("us", "game")
                 if kind == "c" and name)
    ranges = source_map.validate_code_ranges(source_map.load_json(source_map.OVERLAYS_FILE))
    lo, hi = ranges["debugger"]["us"]
    main, debugger = [], []
    for offset, kind, name in source_map.mapped_subsegments("us", "main"):
        if kind == "c" and name:
            (debugger if lo <= offset <= hi else main).append(f"src/{name}.c")
    return {"main": tuple(main), "debugger": tuple(debugger), "game": game}


def c_sources(seg: str | None = None) -> list[str]:
    """Linked C units of one segment (config order), or of all segments."""
    table = _sources()
    if seg is not None:
        return list(table[seg])
    return [src for name in SEGMENTS for src in table[name]]


def seg_of(src: str | Path) -> str:
    rel = _rel(src)
    for name, sources in _sources().items():
        if rel in sources:
            return name
    if not rel.startswith("src/"):
        raise ValueError(f"{rel}: not a source path under src/")
    parts = rel.split("/")
    first = parts[2] if parts[1] == "done" and len(parts) > 2 else parts[1]
    if first in ("game", "debugger"):
        return first
    return "main"


def _symbol_file(rel: str) -> dict[str, int]:
    """{name: address} of one symbol file (later lines of a name win); {} when it is missing."""
    table: dict[str, int] = {}
    path = ROOT / rel
    if path.is_file():
        for line in path.read_text(encoding="utf-8").splitlines():
            match = _SYMBOL_LINE.match(line)
            if match:
                table[match.group(1)] = int(match.group(2), 16)
    return table


@lru_cache(maxsize=None)
def symbols(seg: str) -> dict[str, int]:
    table: dict[str, int] = {}
    for rel in SEGMENTS[seg].symbol_files:
        table.update(_symbol_file(rel))
    return table


# The symbol files each link reads: the ROM link of main and debugger takes the Makefile's
# PROFILE_SYMBOL_FILES, the game link GAME_SYMBOL_FILES, and scripts/create_bootstrap_symbols.py
# PROVIDEs every referenced named entry of all of them. So an object resolves a name the other
# segment's file defines (game C referencing main's `frameSteps`); its own segment's files come first.
LINK_SYMBOL_FILES: dict[str, tuple[str, ...]] = {
    "main": ("config/symbols/us.txt", "config/symbols/game-us.txt"),
    "debugger": ("config/symbols/us.txt", "config/symbols/game-us.txt"),
    "game": ("config/symbols/game-us.txt", "config/symbols/us.txt"),
}


@lru_cache(maxsize=None)
def link_symbols(seg: str) -> dict[str, int]:
    """{name: address} of every symbol file SEG's link reads (LINK_SYMBOL_FILES); a name an earlier
    file defines keeps that address (a name bound to two addresses fails the build anyway)."""
    table: dict[str, int] = {}
    for rel in LINK_SYMBOL_FILES[seg]:
        for name, address in _symbol_file(rel).items():
            table.setdefault(name, address)
    return table


def _segment_of_vram(vram: int) -> str | None:
    for name, segment in SEGMENTS.items():
        if segment.vram_lo <= vram < segment.vram_hi:
            return name
    return None


def seg_of_func(name: str) -> str | None:
    match = re.fullmatch(r"(?:func|D)_([0-9A-Fa-f]{8})", name)
    if match:
        return _segment_of_vram(int(match.group(1), 16))
    for seg in SEGMENTS:
        address = symbols(seg).get(name)
        if address is not None:
            return _segment_of_vram(address) or seg
    return None


def unit_path(src: str | Path) -> str:
    """Path below src/<seg>/ or src/done/<seg>/ without `.c` (src/main/x.c -> x)."""
    rel = _rel(src)
    parts = rel.removesuffix(".c").split("/")
    if parts[0] != "src":
        raise ValueError(f"{rel}: not a source path under src/")
    parts = parts[1:]
    if parts and parts[0] == "done":
        parts = parts[1:]
    if len(parts) > 1 and parts[0] in SEGMENTS:
        parts = parts[1:]
    return "/".join(parts)


def obj_of(src: str | Path) -> str:
    rel = _rel(src)
    return f"{SEGMENTS[seg_of(rel)].build_root}/{rel.removesuffix('.c')}.o"


def expected_of(src: str | Path) -> str:
    return "expected/" + obj_of(src)


def asm_path(src: str | Path, func: str) -> str:
    return source_map.nonmatching_asm_path(_rel(src), func).as_posix()


def vram_of(name: str, seg: str | None = None) -> int | None:
    match = re.fullmatch(r"(?:func|D)_([0-9A-Fa-f]{8})", name)
    if match:
        return int(match.group(1), 16)
    for candidate in ([seg] if seg else list(SEGMENTS)):
        address = symbols(candidate).get(name)
        if address is not None:
            return address
    for candidate in ([seg] if seg else list(SEGMENTS)):
        root = ROOT / SEGMENTS[candidate].ref_asm_root
        if not root.is_dir():
            continue
        for path in sorted(root.rglob("*.s")):
            lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
            for index, line in enumerate(lines):
                if _GLABEL.match(line) and line.split()[1] == name:
                    for following in lines[index + 1:index + 8]:
                        vram = _VRAM_COMMENT.match(following)
                        if vram:
                            return int(vram.group(1), 16)
    return None


def compile_argv(src: str | Path, obj: str | Path, *, source: str | Path | None = None,
                 defines=(), extra=(), include_first=(), cc: str | None = None,
                 generated_dir: str | None = None) -> list[str]:
    """The build's exact compile command for `src`, compiling `source` (default `src`) to `obj`."""
    import compile_c

    path = Path(source or src)
    text = (path if path.is_absolute() else ROOT / path).read_text(encoding="utf-8")
    options = {"generated_dir": Path(generated_dir)} if generated_dir else {}
    argv = compile_c.compile_command("us", path, Path(obj), source_text=text, **options)
    if cc is not None:
        argv = [cc if token == str(compile_c.IDO_CC) else token for token in argv]
    flags_start = 0
    separators = [index for index, token in enumerate(argv) if token == "--"]
    if len(separators) >= 2:
        flags_start = separators[1] + 1
    if include_first:
        anchor = next(index for index in range(flags_start, len(argv) - 1)
                      if argv[index] == "-I" and argv[index + 1] == "include")
        inserted = [part for directory in include_first for part in ("-I", str(directory))]
        argv[anchor:anchor] = inserted
    if defines or extra:
        output = argv.index("-o", flags_start)
        argv[output:output] = [f"-D{define}" for define in defines] + list(extra)
    return argv


def build_steps(src: str | Path, obj: str | Path, **options) -> list[list[str]]:
    """Every recipe line the Makefile runs for `obj_of(src)`, retargeted at `obj`."""
    rel = _rel(src)
    target = obj_of(rel)
    obj = str(obj)
    env = {key: value for key, value in os.environ.items() if key not in ("MAKEFLAGS", "MFLAGS", "MAKELEVEL")}
    result = subprocess.run(["make", "--no-print-directory", "-n", "-W", rel, target], cwd=ROOT, env=env,
                            capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError(f"make -n {target} failed:\n{result.stdout}{result.stderr}")
    steps: list[list[str]] = []
    for line in result.stdout.splitlines():
        line = line.strip()
        if not line or line.startswith("mkdir "):
            continue
        argv = shlex.split(line)
        script = argv[1] if len(argv) > 1 and argv[0] == "python3" else ""
        if script == "scripts/compile_c.py":
            output = argv[argv.index("--output") + 1].replace(target, obj)
            generated = argv[argv.index("--generated-dir") + 1] if "--generated-dir" in argv else None
            steps.append(compile_argv(rel, output, generated_dir=generated, **options))
        elif script in ("scripts/split_game_rodata.py", "scripts/prepare_main_library_object.py"):
            steps.append([token.replace(target, obj) for token in argv])
        elif script == "scripts/debugger_assets.py":
            steps.append(argv)  # shared generated include; regenerating it is idempotent
        else:
            raise RuntimeError(f"unknown build step: {line}")
    return steps


def _compile_options(args: argparse.Namespace) -> dict:
    return {"source": args.source, "defines": args.define, "extra": args.extra,
            "include_first": args.include_first, "cc": args.cc}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    for name in ("obj", "expected", "seg", "unit"):
        sub.add_parser(name).add_argument("src")
    asm = sub.add_parser("asm-path")
    asm.add_argument("src")
    asm.add_argument("func")
    sources = sub.add_parser("sources")
    sources.add_argument("--seg", choices=list(SEGMENTS))
    for name in ("compile-cmd", "steps"):
        command = sub.add_parser(name)
        command.add_argument("src")
        command.add_argument("obj")
        command.add_argument("--source")
        command.add_argument("--define", action="append", default=[])
        command.add_argument("--extra", action="append", default=[])
        command.add_argument("--include-first", action="append", default=[])
        command.add_argument("--cc")
    sub.add_parser("gate-lines")
    args = parser.parse_args(argv)

    if args.command == "obj":
        print(obj_of(args.src))
    elif args.command == "expected":
        print(expected_of(args.src))
    elif args.command == "seg":
        print(seg_of(args.src))
    elif args.command == "unit":
        print(unit_path(args.src))
    elif args.command == "asm-path":
        print(asm_path(args.src, args.func))
    elif args.command == "sources":
        print("\n".join(c_sources(args.seg)))
    elif args.command == "compile-cmd":
        print(shlex.join(compile_argv(args.src, args.obj, **_compile_options(args))))
    elif args.command == "steps":
        for step in build_steps(args.src, args.obj, **_compile_options(args)):
            print(shlex.join(step))
    else:
        print("\n".join(GATE_OK_LINES))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

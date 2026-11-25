#!/usr/bin/env python3
"""Report matching decompilation progress for Conker's Bad Fur Day (USA).

Reports matched vs total code bytes and function counts per segment
(main, debugger, game) and overall total, derived from the linked ELFs and maps.
Matched includes compiled C and the handwritten asm registered in
handwritten_asm.json (whole splat files, or single GLOBAL_ASM functions keyed by
their pragma path); both categories are reported separately. SDK library archive
members (build/us/lib/, build/game-libs/us/) are a separate `lib` category,
excluded from code totals.

Functions are sized FUNC symbols (compiled C) plus the top-level `glabel`s of the
segment's all-asm reference split (reference/us/asm, reference/game/us/asm).
GLOBAL_ASM and splat asm symbols carry no size, so theirs run to the next function
symbol or the end of their object's .text (trailing alignment padding included);
indented (interior entry) glabels belong to their enclosing function.

Data (.data + .rodata input sections from the map, raw assets, the ROM header and
library members excluded) is counted separately: C, ROM-extracted includes
(data_inc.us.txt), handwritten-asm data (registry objects) and asm (other splat asm
plus data still included via GLOBAL_ASM in a C file).

Usage:
  tools/dk python3 tools/progress.py [--json] [segment]
  tools/dk python3 tools/progress.py --functions [segment]   # seg name vram size status
  tools/dk python3 tools/progress.py --readme   # rewrite README.md progress section
"""

import argparse
import bisect
import json
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import project  # noqa: E402

# Segments in project order: (name, ELF, map); main and debugger share one ELF.
SEGMENTS = [(name, seg.elf, seg.map) for name, seg in project.SEGMENTS.items()]

# Code stream of each segment: (file, VRAM of that file's byte 0).
SEGMENT_STREAMS = {
    "main": ("roms/baserom.us.z64", 0x80000000),
    "debugger": ("roms/baserom.us.z64", 0x16000000 - 0x19EA88),
    "game": ("build/game-integrated/us/game.code.bin", 0x15000000),
}

# Initialised-data address windows of segments sharing one ELF (main and debugger).
DATA_WINDOWS = {
    "main": (0x80000000, 0x80800000),
    "debugger": (0x16000000, 0x17000000),
    "game": (0x00000000, 0x100000000),
}


def segment_paths(build_dir: Path, seg: str) -> tuple[Path, Path]:
    """(ELF, map) of a segment name from SEGMENTS; `build_dir` is the repository root."""
    for name, elf, map_name in SEGMENTS:
        if name == seg:
            return build_dir / elf, build_dir / map_name
    raise KeyError(seg)


def get_unmatched_in_c(c_path: Path) -> set[str]:
    """Return function names still included via GLOBAL_ASM in a C file."""
    unmatched = set()
    if not c_path.is_file():
        return unmatched
    content = c_path.read_text(encoding="utf-8", errors="replace")
    for m in re.finditer(r"#pragma\s+GLOBAL_ASM\s*\(\s*[\"']([^\"']+)[\"']\s*\)", content):
        unmatched.add(Path(m.group(1)).stem)
    return unmatched


def parse_map_text_sections(map_path: Path):
    """Parse object file .text section address ranges from a GNU ld map file."""
    if not map_path.is_file():
        raise FileNotFoundError(f"Map file not found: {map_path}")
    content = map_path.read_text(encoding="utf-8", errors="replace")
    marker = content.find("Linker script and memory map")
    if marker >= 0:
        content = content[marker:]
    pattern = re.compile(
        r"^\s*(\.text)\s*\n?\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s+(build/[^\n]+\.o)",
        re.MULTILINE,
    )
    sections = []
    for m in pattern.finditer(content):
        addr = int(m.group(2), 16)
        size = int(m.group(3), 16)
        obj = m.group(4).strip()
        if size > 0:
            sections.append((addr, size, obj))
    return sections


def parse_map_data_sections(map_path: Path):
    """Return (section, addr, size, obj) for every non-empty .data/.rodata input section.

    Rows before the "Linker script and memory map" line (the Discarded input sections
    block) are ignored.
    """
    if not map_path.is_file():
        raise FileNotFoundError(f"Map file not found: {map_path}")

    content = map_path.read_text(encoding="utf-8", errors="replace")
    marker = content.find("Linker script and memory map")
    if marker >= 0:
        content = content[marker:]
    pattern = re.compile(
        r"^\s*(\.data|\.rodata)\s*\n?\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s+(build/[^\n]+\.o)",
        re.MULTILINE,
    )
    sections = []
    for m in pattern.finditer(content):
        size = int(m.group(3), 16)
        if size > 0:
            sections.append((m.group(1), int(m.group(2), 16), size, m.group(4).strip()))
    return sections


_DIRECTIVE_SIZES = {".word": 4, ".float": 4, ".short": 2, ".half": 2, ".byte": 1, ".double": 8}
_STRING_ESCAPE = re.compile(r"\\([0-7]{1,3}|.)")


def _split_operands(text: str) -> list[str]:
    """Comma-separated directive operands, ignoring commas inside string literals."""
    operands, cur, in_str, i = [], "", False, 0
    while i < len(text):
        ch = text[i]
        if in_str and ch == "\\" and i + 1 < len(text):
            cur += text[i:i + 2]
            i += 2
            continue
        if ch == '"':
            in_str = not in_str
        if ch == "," and not in_str:
            operands.append(cur.strip())
            cur = ""
        else:
            cur += ch
        i += 1
    if cur.strip():
        operands.append(cur.strip())
    return operands


def _string_length(literal: str) -> int:
    """Byte length of a quoted gas string literal; every escape counts as one byte."""
    body = literal.strip()
    if body.startswith('"') and body.endswith('"'):
        body = body[1:-1]
    return len(_STRING_ESCAPE.sub("x", body))


def asm_data_size(s_path: Path) -> int:
    """Bytes a splat data `.s` emits: sized directives, strings, `.space` and `.align`."""
    size = 0
    for raw in s_path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = re.sub(r"/\*.*?\*/", "", raw).strip()
        m = re.match(r"(\.[a-z0-9_]+)\s*(.*)$", line)
        if not m:
            continue
        directive, rest = m.group(1), m.group(2)
        if directive in _DIRECTIVE_SIZES:
            size += _DIRECTIVE_SIZES[directive] * len(_split_operands(rest))
        elif directive in (".asciz", ".ascii"):
            extra = 1 if directive == ".asciz" else 0
            size += sum(_string_length(op) + extra for op in _split_operands(rest))
        elif directive == ".space":
            size += int(_split_operands(rest)[0], 0)
        elif directive == ".align":
            align = 1 << int(rest, 0)
            size = (size + align - 1) // align * align
    return size


def read_data_inc(manifest: Path) -> list[dict]:
    """Rows of data_inc.us.txt: `seg name vram size width file`, `#` comments."""
    rows = []
    if not manifest.is_file():
        return rows
    for lineno, line in enumerate(manifest.read_text(encoding="utf-8").splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) != 6:
            raise ValueError(f"{manifest}:{lineno}: expected 6 columns, got {len(parts)}")
        seg, name, vram, size, width, file = parts
        rows.append({
            "line": lineno, "seg": seg, "name": name, "vram": int(vram, 0),
            "size": int(size, 0), "width": int(width, 0), "file": file,
        })
    return rows


def handwritten_registry(repo_root: Path) -> dict[str, str]:
    """handwritten_asm.json: {asm path: reason}; whole splat files or GLOBAL_ASM pragma paths."""
    path = repo_root / "handwritten_asm.json"
    if not path.is_file():
        return {}
    return json.loads(path.read_text(encoding="utf-8"))


def object_asm_path(obj: str) -> str | None:
    """Splat asm source of an asm object (build/us/asm/us/X.o -> asm/us/X.s), else None."""
    for seg in project.SEGMENTS.values():
        prefix = seg.build_root + "/asm/"
        if obj.startswith(prefix):
            return "asm/" + obj[len(prefix):].removesuffix(".o") + ".s"
    return None


def object_source(obj: str) -> str | None:
    """C source of a compiled object (build/us/src/X.o -> src/X.c), else None."""
    for seg in project.SEGMENTS.values():
        prefix = seg.build_root + "/src/"
        if obj.startswith(prefix):
            return "src/" + obj[len(prefix):].removesuffix(".o") + ".c"
    return None


def is_lib_object(obj: str) -> bool:
    return any(obj.startswith(prefix) for seg in project.SEGMENTS.values() for prefix in seg.lib_prefixes)


def is_excluded_object(obj: str) -> bool:
    """Raw assets and the ROM header are never code or data progress."""
    return "/assets/" in obj or obj == "build/us/asm/us/header.o"


def handwritten_registry_objects(repo_root: Path) -> set[str]:
    """Asm objects whose whole splat file is registered in handwritten_asm.json."""
    keys = set(handwritten_registry(repo_root))
    objects = set()
    for seg in project.SEGMENTS.values():
        asm_prefix = seg.asm_root + "/"
        for key in keys:
            if key.startswith(asm_prefix) and "/nonmatchings/" not in key:
                objects.add(f"{seg.build_root}/{key.removesuffix('.s')}.o")
    return objects


def global_asm_paths(c_path: Path) -> list[str]:
    """Every `#pragma GLOBAL_ASM` path in a C file."""
    content = c_path.read_text(encoding="utf-8", errors="replace")
    return re.findall(r"#pragma\s+GLOBAL_ASM\s*\(\s*[\"']([^\"']+)[\"']\s*\)", content)


def compute_segment_data(name: str, elf_path: Path, map_path: Path, repo_root: Path):
    """Initialised data bytes (.data + .rodata) of a segment by origin.

    c: compiled from C; extracted: C arrays initialised from ROM-extracted includes
    (data_inc.us.txt); handwritten: asm objects registered in handwritten_asm.json;
    asm: other splat asm, plus data still included via GLOBAL_ASM in a C file.
    Raw objects (assets, the ROM header) and library members are not counted.
    """
    handwritten_objects = handwritten_registry_objects(repo_root)
    func_names = {s["name"] for s in read_elf_symbols(elf_path) if s["type"] == 2}
    inc_rows = read_data_inc(repo_root / "data_inc.us.txt")
    lo, hi = DATA_WINDOWS[name]
    totals = {"c": 0, "extracted": 0, "handwritten": 0, "asm": 0}
    seen_c = set()
    for _section, addr, size, obj in parse_map_data_sections(map_path):
        if not lo <= addr < hi or is_excluded_object(obj) or is_lib_object(obj):
            continue
        if obj in handwritten_objects:
            totals["handwritten"] += size
        elif object_asm_path(obj) is not None:
            totals["asm"] += size
        elif (c_name := object_source(obj)) is not None:
            totals["c"] += size
            c_rel = Path(c_name)
            if c_rel in seen_c:
                continue
            seen_c.add(c_rel)
            c_file = repo_root / c_rel
            if not c_file.is_file():
                continue
            for asm_path in global_asm_paths(c_file):
                if Path(asm_path).stem in func_names or not (repo_root / asm_path).is_file():
                    continue
                moved = asm_data_size(repo_root / asm_path)
                totals["c"] -= moved
                totals["asm"] += moved
            for row in inc_rows:
                if row["file"] == c_rel.as_posix():
                    totals["c"] -= row["size"]
                    totals["extracted"] += row["size"]
    return data_keys(totals)


def data_keys(totals: dict) -> dict:
    """Result keys for data byte totals {c, extracted, handwritten, asm}."""
    total = sum(totals.values())
    done = totals["c"] + totals["extracted"] + totals["handwritten"]
    return {
        "data_c_bytes": totals["c"],
        "data_extracted_bytes": totals["extracted"],
        "data_handwritten_bytes": totals["handwritten"],
        "data_asm_bytes": totals["asm"],
        "data_total_bytes": total,
        "data_percent": (done / total * 100.0) if total > 0 else 0.0,
    }


def data_done(r: dict) -> int:
    return r["data_c_bytes"] + r["data_extracted_bytes"] + r["data_handwritten_bytes"]


def read_elf_sections(data: bytes) -> tuple[str, list[dict]]:
    """Return (struct endian prefix, section header dicts) of a 32-bit ELF image."""
    if len(data) < 52 or data[:4] != b"\x7fELF":
        raise ValueError("not a valid ELF file")

    ei_class = data[4]
    ei_data = data[5]
    endian = ">" if ei_data == 2 else "<"

    if ei_class != 1:
        raise ValueError("only 32-bit ELF supported")

    e_shoff, = struct.unpack_from(endian + "I", data, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(endian + "HHH", data, 46)

    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        (
            sh_name,
            sh_type,
            sh_flags,
            sh_addr,
            sh_offset,
            sh_size,
            sh_link,
            sh_info,
            sh_addralign,
            sh_entsize,
        ) = struct.unpack_from(endian + "IIIIIIIIII", data, off)
        sections.append({
            "name_off": sh_name,
            "type": sh_type,
            "flags": sh_flags,
            "addr": sh_addr,
            "offset": sh_offset,
            "size": sh_size,
            "link": sh_link,
            "info": sh_info,
            "entsize": sh_entsize,
        })
    return endian, sections


def read_elf_symbols(elf_path: Path):
    """Read symbols from a 32-bit big-endian ELF file with readelf fallback."""
    if not elf_path.is_file():
        raise FileNotFoundError(f"ELF file not found: {elf_path}")

    try:
        with open(elf_path, "rb") as f:
            data = f.read()

        endian, sections = read_elf_sections(data)

        symbols = []
        for s in sections:
            if s["type"] == 2:  # SHT_SYMTAB
                strtab_sec = sections[s["link"]]
                strtab = data[strtab_sec["offset"] : strtab_sec["offset"] + strtab_sec["size"]]
                entsize = s["entsize"] or 16
                count = s["size"] // entsize
                for i in range(count):
                    sym_off = s["offset"] + i * entsize
                    st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
                        endian + "IIIBBH", data, sym_off
                    )
                    st_type = st_info & 0xF
                    st_bind = st_info >> 4
                    name_end = strtab.find(b"\x00", st_name)
                    name = strtab[st_name:name_end].decode("ascii", "replace")
                    symbols.append({
                        "name": name,
                        "value": st_value,
                        "size": st_size,
                        "type": st_type,
                        "bind": st_bind,
                        "shndx": st_shndx,
                    })
        return symbols

    except Exception:
        # Fallback to readelf tool if direct parsing fails
        readelf_bin = shutil.which("mips-linux-gnu-readelf") or shutil.which("readelf")
        if not readelf_bin:
            raise
        out = subprocess.check_output([readelf_bin, "-W", "-s", str(elf_path)]).decode()
        symbols = []
        for line in out.splitlines():
            parts = line.split()
            if len(parts) >= 8 and parts[0].endswith(":"):
                try:
                    val = int(parts[1], 16)
                    size = int(parts[2], 16) if parts[2].startswith("0x") else int(parts[2])
                    st_type = 2 if parts[3] == "FUNC" else (1 if parts[3] == "OBJECT" else 0)
                    bind = 1 if parts[4] == "GLOBAL" else (2 if parts[4] == "WEAK" else 0)
                    shndx = 0xFFF1 if parts[6] == "ABS" else (0 if parts[6] == "UND" else int(parts[6]))
                    name = parts[7]
                    symbols.append({
                        "name": name,
                        "value": val,
                        "size": size,
                        "type": st_type,
                        "bind": bind,
                        "shndx": shndx,
                    })
                except ValueError:
                    pass
        return symbols


_TOP_LEVEL_GLABEL = re.compile(r"^glabel\s+(\w+)\s*$", re.MULTILINE)


def reference_functions(repo_root: Path, segment: str) -> set[str]:
    """Top-level `glabel` names of the segment's all-asm reference split.

    Indented glabels are interior entry labels of the enclosing function, not functions.
    """
    names: set[str] = set()
    for path in sorted((repo_root / project.SEGMENTS[segment].ref_asm_root).rglob("*.s")):
        names.update(_TOP_LEVEL_GLABEL.findall(path.read_text(encoding="utf-8", errors="replace")))
    return names


def _is_function_symbol(s: dict, reference: set[str]) -> bool:
    """Sized FUNC symbols (compiled C), plus sizeless symbols that are reference functions."""
    if s["shndx"] == 0 or s["shndx"] >= 0xFF00 or not s["name"]:
        return False
    if s["type"] == 2 and s["size"] > 0:
        return True
    return s["type"] in (0, 2) and s["name"] in reference


def iter_segment_functions(name: str, elf_path: Path, map_path: Path, repo_root: Path):
    """Yield functions of one segment with obj, c_file, status (c|handwritten|unmatched|lib)."""
    segment = project.SEGMENTS[name]
    obj_secs = sorted(parse_map_text_sections(map_path))
    starts = [a for a, _, _ in obj_secs]
    registry = handwritten_registry(repo_root)
    handwritten_objects = handwritten_registry_objects(repo_root)
    c_unmatched_cache: dict[Path, set[str]] = {}
    pragma_paths: dict[Path, dict[str, str]] = {}

    reference = reference_functions(repo_root, name)
    by_address: dict[int, dict] = {}
    for s in read_elf_symbols(elf_path):
        if not segment.vram_lo <= s["value"] < segment.vram_hi or not _is_function_symbol(s, reference):
            continue
        previous = by_address.get(s["value"])
        if previous is None or (previous["size"] == 0 and s["size"] > 0) or \
                ((previous["size"] > 0) == (s["size"] > 0) and s["name"] < previous["name"]):
            by_address[s["value"]] = s

    ordered = sorted(by_address.values(), key=lambda s: s["value"])
    for index, s in enumerate(ordered):
        val = s["value"]
        i = bisect.bisect_right(starts, val) - 1
        if i < 0:
            continue
        sec_addr, sec_size, obj = obj_secs[i]
        sec_end = sec_addr + sec_size
        if val >= sec_end:
            continue
        size = s["size"]
        if size == 0:
            following = ordered[index + 1]["value"] if index + 1 < len(ordered) else sec_end
            size = min(following, sec_end) - val
        if size <= 0 or is_excluded_object(obj):
            continue

        c_file = None
        if is_lib_object(obj):
            status = "lib"
        elif obj in handwritten_objects:
            status = "handwritten"
        elif (source := object_source(obj)) is not None:
            c_file = repo_root / source
            if c_file not in c_unmatched_cache:
                c_unmatched_cache[c_file] = get_unmatched_in_c(c_file)
                pragma_paths[c_file] = {
                    Path(path).stem: path for path in (global_asm_paths(c_file) if c_file.is_file() else [])
                }
            if s["name"] not in c_unmatched_cache[c_file]:
                status = "c"
            elif pragma_paths[c_file].get(s["name"]) in registry:
                status = "handwritten"
            else:
                status = "unmatched"
        else:
            status = "unmatched"

        yield {
            **s, "size": size, "obj": obj, "c_file": c_file, "status": status,
            "c_matched": status == "c", "handwritten": status == "handwritten",
            "matched": status in ("c", "handwritten"),
        }


def compute_segment_progress(name: str, elf_path: Path, map_path: Path, repo_root: Path):
    """Compute C, handwritten assembly, matched, total and library function bytes/counts."""
    c_matched_bytes = 0
    c_matched_funcs = 0
    handwritten_bytes = 0
    handwritten_funcs = 0
    total_bytes = 0
    total_funcs = 0
    lib_bytes = 0
    lib_funcs = 0

    for f in iter_segment_functions(name, elf_path, map_path, repo_root):
        if f["status"] == "lib":
            lib_funcs += 1
            lib_bytes += f["size"]
            continue
        total_funcs += 1
        total_bytes += f["size"]
        if f["c_matched"]:
            c_matched_funcs += 1
            c_matched_bytes += f["size"]
        elif f["handwritten"]:
            handwritten_funcs += 1
            handwritten_bytes += f["size"]

    matched_bytes = c_matched_bytes + handwritten_bytes
    matched_funcs = c_matched_funcs + handwritten_funcs
    pct = (matched_bytes / total_bytes * 100.0) if total_bytes > 0 else 0.0
    return {
        "name": name,
        "c_matched_bytes": c_matched_bytes,
        "c_matched_funcs": c_matched_funcs,
        "handwritten_bytes": handwritten_bytes,
        "handwritten_funcs": handwritten_funcs,
        "matched_bytes": matched_bytes,
        "total_bytes": total_bytes,
        "percent": pct,
        "matched_funcs": matched_funcs,
        "total_funcs": total_funcs,
        "code": matched_bytes,
        "code/total": total_bytes,
        "lib_bytes": lib_bytes,
        "lib_funcs": lib_funcs,
        **compute_segment_data(name, elf_path, map_path, repo_root),
    }


README_START = "<!-- progress:start -->"
README_END = "<!-- progress:end -->"

# Short description per segment for the README table.
SEGMENT_NOTES = {
    "main": "main executable",
    "debugger": "US debugger image",
    "game": "RZIP game code (0x15000000)",
}


def progress_bar(percent: float, width: int = 20) -> str:
    """Unicode bar in a code span: GitHub markdown strips <progress>."""
    filled = int(round(percent / 100.0 * width))
    return "`" + "█" * filled + "░" * (width - filled) + "`"


def render_markdown(results, total_row) -> str:
    """Progress section for README.md: overall bar plus one row per segment."""
    lines = [
        README_START,
        f"**Overall: {total_row['percent']:.2f}%** of code bytes matched "
        f"({total_row['matched_bytes']:,} / {total_row['total_bytes']:,} bytes, "
        f"{total_row['matched_funcs']:,} / {total_row['total_funcs']:,} functions; "
        f"{total_row['lib_funcs']:,} SDK library functions excluded)",
        "",
        progress_bar(total_row["percent"], 40),
        "",
        f"**Data: {total_row['data_percent']:.2f}%** of initialised data bytes (.data + .rodata) "
        "are C, ROM-extracted (`tools/data_inc.py`) or handwritten-asm data "
        f"({data_done(total_row):,} / {total_row['data_total_bytes']:,} bytes)",
        "",
        "| Segment | Contents | Progress | C bytes | Handwritten bytes | Matched / total bytes | Functions | Data |",
        "|---|---|---|--:|--:|--:|--:|--:|",
    ]
    for r in results + [total_row]:
        name = "**Total**" if r is total_row else f"`{r['name']}`"
        notes = "" if r is total_row else SEGMENT_NOTES.get(r["name"], "")
        lines.append(
            f"| {name} | {notes} | {progress_bar(r['percent'])} {r['percent']:.1f}% "
            f"| {r['c_matched_bytes']:,} | {r['handwritten_bytes']:,} "
            f"| {r['matched_bytes']:,} / {r['total_bytes']:,} "
            f"| {r['matched_funcs']:,} / {r['total_funcs']:,} "
            f"| {r['data_percent']:.1f}% ({data_done(r):,} / {r['data_total_bytes']:,}) |"
        )
    lines.append(README_END)
    return "\n".join(lines)


def update_readme(readme: Path, section: str) -> None:
    """Replace the text between the progress markers in README.md."""
    text = readme.read_text(encoding="utf-8")
    start = text.find(README_START)
    end = text.find(README_END)
    if start < 0 or end < start:
        sys.exit(f"Error: {readme} lacks the {README_START} / {README_END} markers.")
    readme.write_text(text[:start] + section + text[end + len(README_END):], encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(
        description="Report matching decompilation progress for Conker's Bad Fur Day (USA)."
    )
    parser.add_argument(
        "--json",
        action="store_true",
        help="Emit machine-readable JSON output.",
    )
    parser.add_argument(
        "--readme",
        action="store_true",
        help="Rewrite the progress section of README.md (all segments).",
    )
    parser.add_argument(
        "--functions",
        action="store_true",
        help="List every function: seg name vram size status (c|handwritten|unmatched|lib).",
    )
    parser.add_argument(
        "segment",
        nargs="?",
        choices=[s[0] for s in SEGMENTS],
        help="Optional segment name to filter reporting.",
    )

    args = parser.parse_args()
    if args.readme and args.segment:
        parser.error("--readme reports every segment; drop the segment argument.")

    repo_root = Path(__file__).resolve().parent.parent
    target_segments = [s for s in SEGMENTS if args.segment is None or s[0] == args.segment]

    for name, elf_name, map_name in target_segments:
        if not (repo_root / elf_name).is_file() or not (repo_root / map_name).is_file():
            sys.exit(
                f"Error: missing build files for '{name}' ({elf_name}, {map_name}). "
                f"Run 'tools/dk make' first."
            )

    if args.functions:
        for name, elf_name, map_name in target_segments:
            for f in iter_segment_functions(name, repo_root / elf_name, repo_root / map_name, repo_root):
                print(f"{name} {f['name']} 0x{f['value']:08X} 0x{f['size']:X} {f['status']}")
        return

    results = [
        compute_segment_progress(name, repo_root / elf_name, repo_root / map_name, repo_root)
        for name, elf_name, map_name in target_segments
    ]

    # Compute overall total
    total_matched_bytes = sum(r["matched_bytes"] for r in results)
    total_total_bytes = sum(r["total_bytes"] for r in results)
    total_matched_funcs = sum(r["matched_funcs"] for r in results)
    total_total_funcs = sum(r["total_funcs"] for r in results)
    total_pct = (
        (total_matched_bytes / total_total_bytes * 100.0)
        if total_total_bytes > 0
        else 0.0
    )
    total_row = {
        "name": "total",
        "c_matched_bytes": sum(r["c_matched_bytes"] for r in results),
        "c_matched_funcs": sum(r["c_matched_funcs"] for r in results),
        "handwritten_bytes": sum(r["handwritten_bytes"] for r in results),
        "handwritten_funcs": sum(r["handwritten_funcs"] for r in results),
        "matched_bytes": total_matched_bytes,
        "total_bytes": total_total_bytes,
        "percent": total_pct,
        "matched_funcs": total_matched_funcs,
        "total_funcs": total_total_funcs,
        "code": total_matched_bytes,
        "code/total": total_total_bytes,
        "lib_bytes": sum(r["lib_bytes"] for r in results),
        "lib_funcs": sum(r["lib_funcs"] for r in results),
        **data_keys({
            key: sum(r[f"data_{key}_bytes"] for r in results)
            for key in ("c", "extracted", "handwritten", "asm")
        }),
    }

    if args.readme:
        update_readme(repo_root / "README.md", render_markdown(results, total_row))
        return

    if args.json:
        json_data = {
            r["name"]: {key: value for key, value in r.items() if key != "name"}
            for r in results + [total_row]
        }
        print(json.dumps(json_data, indent=2))
        return

    # Text table output, with handwritten bytes separate from compiled C.
    print(
        f"{'Segment':<15s} {'C Bytes':>9s} {'Hand ASM':>9s} "
        f"{'Matched / Total Bytes':>23s}   {'Percent':>7s}   {'Matched / Total Funcs':>21s}   "
        f"{'Lib':>5s}   {'Data':>7s}"
    )
    for r in results + [total_row]:
        if r is total_row:
            print("-" * 124)
        name = "Total" if r is total_row else r["name"]
        bytes_str = f"{r['matched_bytes']:>7d} / {r['total_bytes']:>7d}"
        funcs_str = f"{r['matched_funcs']:>5d} / {r['total_funcs']:>5d}"
        print(
            f"{name:<15s} {r['c_matched_bytes']:>9d} {r['handwritten_bytes']:>9d} "
            f"{bytes_str:>23s}   {r['percent']:>6.2f}%   {funcs_str:>21s}   {r['lib_funcs']:>5d}   "
            f"{r['data_percent']:>6.2f}%"
        )


if __name__ == "__main__":
    main()

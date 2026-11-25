#!/usr/bin/env python3
"""Suggest translation-unit boundaries for a segment from its all-asm reference split.

Run before converting an asm range of a segment to C:

    python3 tools/rodata_owners.py <segment>      # main, debugger or game

It reads the segment's all-asm reference split (reference/us/asm for main and debugger,
reference/game/us/asm for game), which the build regenerates whole, so it describes the
original regardless of how much of the segment is C already. Files are assigned to a
segment by the VRAM of their first row, so main and debugger stay apart inside the
shared reference tree.

For every data/rodata label in the split's data/ files it finds the text files that
reference it. Labels referenced only from other data (string/script tables) inherit the
owner of the data object that points at them. Output: one line per run of consecutive
labels with the same owner, plus a kind string per run (s = string, J = jump table,
f = float, d = double, w = word/blob). A TU's .rodata (strings, const arrays) precedes
its .late_rodata (floats, doubles, jump tables), so s/w after d/J inside one splat file
flags a hidden TU boundary; each rodata run should start 16-byte aligned. IDO pads each
object's .rodata to 16 bytes, so unreferenced trailing zero bytes ending on a 16-byte
boundary (not explained by 8-byte double alignment) flag a hidden TU end pad whose text
boundary sits at the next 16-aligned function. An owner of `-` is an unreferenced
label: a late_rodata float there needs `type:f32 force_migration:True
function_owner:<func>` in the segment's symbol file or splat emits it as .rodata.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import project  # noqa: E402
from progress import DATA_WINDOWS  # noqa: E402

REPO = project.ROOT
LABEL = re.compile(r"\s*(?:dlabel|jlabel|glabel)\s+(\w+)")
KIND = re.compile(r"\.(word|float|double|asciz|ascii|short|byte)\b")
OFFSET = re.compile(r"/\* ([0-9A-F]+) [0-9A-F]{8}")
HEX_WORD = re.compile(r"/\*\s*([0-9A-Fa-f]+)\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]+)\s*\*/")
ROW = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s")


def in_segment(path: Path, seg: str) -> bool:
    """True when the file's first disassembled row lies in the segment's data window."""
    m = ROW.search(path.read_text(encoding="utf-8", errors="replace"))
    if not m:
        return False
    lo, hi = DATA_WINDOWS[seg]
    return lo <= int(m.group(1), 16) < hi


def split_files(seg: str) -> tuple[list[Path], dict[str, str]]:
    """(data files, {text file key: contents}) of the segment's reference split."""
    root = REPO / project.SEGMENTS[seg].ref_asm_root
    data_files, text = [], {}
    for path in sorted(root.rglob("*.s")):
        relative = path.relative_to(root)
        if not in_segment(path, seg):
            continue
        if "data" in relative.parts[:-1]:
            data_files.append(path)
        else:
            text[relative.as_posix().removesuffix(".s")] = path.read_text(
                encoding="utf-8", errors="replace")
    return data_files, text


def main() -> None:
    if len(sys.argv) != 2 or sys.argv[1] not in project.SEGMENTS:
        sys.exit(__doc__)
    seg = sys.argv[1]
    data_files, text = split_files(seg)
    root = project.SEGMENTS[seg].ref_asm_root
    if not data_files or not text:
        sys.exit(f"no {root}/**/*.s for {seg}: run tools/dk make split")

    labels = []  # (name, rom offset, kind, pad_flag)
    pointed_by = {}  # label -> data label containing a .word pointing at it
    for path in data_files:
        file_labels = []
        cur = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = LABEL.match(line)
            if m:
                cur = m.group(1)
                file_labels.append([cur, None, None, []])
                continue
            if cur is None:
                continue
            entry = file_labels[-1]
            if entry[1] is None:
                o = OFFSET.search(line)
                if o:
                    entry[1] = int(o.group(1), 16)
            if entry[2] is None:
                k = KIND.search(line)
                if k:
                    entry[2] = k.group(1)
            h = HEX_WORD.search(line)
            if h:
                entry[3].append((int(h.group(1), 16), h.group(2)))
            for target in re.findall(r"\.word ((?:D|jtbl)_\w+)", line):
                pointed_by.setdefault(target, cur)

        for i, (name, off, kind, items) in enumerate(file_labels):
            pad_flag = None
            if items:
                all_zero = all(int(h, 16) == 0 for _, h in items)
                if not all_zero:
                    trailing_zeros = 0
                    for _, h in reversed(items):
                        if int(h, 16) == 0:
                            trailing_zeros += len(h) // 2
                        else:
                            break
                    last_off, last_h = items[-1]
                    end_off = last_off + len(last_h) // 2
                    if end_off % 16 == 0:
                        next_entry = file_labels[i + 1] if i + 1 < len(file_labels) else None
                        next_is_double = (next_entry is not None and next_entry[2] == "double")
                        if trailing_zeros >= 8 or (trailing_zeros == 4 and not next_is_double):
                            pad_flag = (name, end_off)
            labels.append([name, off, kind, pad_flag])
    refs_by_name = {}  # identifier -> text files mentioning it, built once (game has ~750 files)
    for f, t in text.items():
        for ident in set(re.findall(r"\b[A-Za-z_]\w*", t)):
            refs_by_name.setdefault(ident, []).append(f)

    def owners(name: str, depth: int = 0) -> str:
        refs = refs_by_name.get(name)
        if refs:
            return ",".join(refs)
        parent = pointed_by.get(name)
        if parent and depth < 4:
            return owners(parent, depth + 1)
        return "-"

    runs = []
    for name, off, kind, pad_flag in labels:
        if off is None:
            continue
        code = "J" if name.startswith("jtbl") else {"float": "f", "double": "d", "asciz": "s", "ascii": "s"}.get(kind, "w")
        own = owners(name)
        if runs and runs[-1][1] == own:
            runs[-1][2] += code
            if pad_flag:
                runs[-1][3].append(pad_flag)
        else:
            runs.append([off, own, code, [pad_flag] if pad_flag else []])

    for off, own, kinds, pad_flags in runs:
        flag = "" if off % 16 == 0 else "  (not 16-aligned)"
        late = re.search(r"[dJ][fdJ]*[sw]", kinds)
        if late:
            flag += "  (string/word after late_rodata: hidden TU?)"
        for name, end_off in pad_flags:
            flag += f"  (TU end pad after {name} at 0x{end_off:X}: text boundary at the next 16-aligned function after its owner)"
        print(f"0x{off:X}  {own:<12} {kinds}{flag}")


if __name__ == "__main__":
    main()

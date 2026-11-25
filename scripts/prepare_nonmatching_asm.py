#!/usr/bin/env python3
"""Materialize the GLOBAL_ASM bodies named by every linked C source unit.

Each `#pragma GLOBAL_ASM("<path>")` in a source mapped into the game overlay or
the main/debugger profile segments gets `<path>` written from the independently
generated all-asm reference split (path stem = function symbol).
"""

from __future__ import annotations

import argparse
import re
import subprocess
from pathlib import Path

import list_integrated_sources
import source_map


ROOT = Path(__file__).resolve().parent.parent
FUNCTION_LABEL = re.compile(r"^glabel\s+([A-Za-z_][A-Za-z0-9_]*)\s*$")
PRAGMA = re.compile(r'^[ \t]*#pragma[ \t]+GLOBAL_ASM\("([^"]+)"\)', re.MULTILINE)


def reference_function_blocks(profile: str, overlay: str) -> dict[str, str]:
    root = source_map.assembly_root(profile, overlay)
    if not root.is_dir():
        preparation = "make prepare-reference" if overlay != "game" else "make game-asm"
        raise source_map.SourceMapError(
            f"missing {root.relative_to(ROOT)}; run tools/dk {preparation} (or tools/dk make split) first"
        )
    blocks: dict[str, str] = {}
    for path in sorted(root.rglob("*.s")):
        lines = path.read_text(encoding="utf-8").splitlines()
        starts = [
            (index, match.group(1))
            for index, line in enumerate(lines)
            if (match := FUNCTION_LABEL.match(line))
        ]
        for position, (start, symbol) in enumerate(starts):
            end = starts[position + 1][0] if position + 1 < len(starts) else len(lines)
            body = "\n".join(lines[start:end]).rstrip() + "\n"
            blocks[symbol] = '.section .text, "ax"\n\n' + body
    return blocks


def write_if_changed(path: Path, content: str) -> bool:
    """Write generated assembly only when its bytes changed."""

    if path.is_file() and path.read_text(encoding="utf-8") == content:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")
    return True


def linked_sources(profile: str) -> list[tuple[str, str]]:
    """(source, overlay) for every C unit linked into the game, main or debugger image."""

    sources = [(source, "game")
               for source in list_integrated_sources.mapped_sources(profile, overlay="game")]
    for segment in ("main", "debugger"):
        sources += [(source, segment)
                    for source in list_integrated_sources.mapped_sources(profile, profile_segment=segment)]
    return sources


def source_text(source: str, revision: str | None) -> str | None:
    if revision is None:
        path = ROOT / source
        return path.read_text(encoding="utf-8") if path.is_file() else None
    result = subprocess.run(["git", "show", f"{revision}:{source}"], cwd=ROOT,
                            capture_output=True, text=True)
    return result.stdout if result.returncode == 0 else None


def materialize(
    profile: str,
    source_filter: str | None = None,
    *,
    prune_stale: bool = False,
    revision: str | None = None,
    missing_only: bool = False,
) -> list[Path]:
    blocks_by_overlay: dict[str, dict[str, str]] = {}
    written: list[Path] = []
    for source, overlay in linked_sources(profile):
        if source_filter is not None and source != source_filter:
            continue
        text = source_text(source, revision)
        if text is None:
            continue
        expected: set[Path] = set()
        for relative in PRAGMA.findall(text):
            output = ROOT / relative
            expected.add(output)
            if missing_only and output.is_file():
                continue
            symbol = Path(relative).stem
            if overlay not in blocks_by_overlay:
                blocks_by_overlay[overlay] = reference_function_blocks(profile, overlay)
            body = blocks_by_overlay[overlay].get(symbol)
            if body is None:
                raise source_map.SourceMapError(
                    f"missing {symbol} in generated {profile} {overlay} reference"
                )
            if write_if_changed(output, body):
                written.append(output)
        output_directory = ROOT / source_map.nonmatching_asm_directory(source)
        if prune_stale and not missing_only and output_directory.is_dir():
            for stale in output_directory.glob("*.s"):
                if stale not in expected:
                    stale.unlink()
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--profile", choices=source_map.TARGET_REGIONS, required=True)
    parser.add_argument("--source", help="only this linked source unit")
    parser.add_argument(
        "--prune-stale",
        action="store_true",
        help="remove generated functions no pragma of their source names any more",
    )
    parser.add_argument("--from-rev", metavar="REV",
                        help="read each source's pragmas from git revision REV instead of the tree")
    parser.add_argument("--missing-only", action="store_true",
                        help="write only absent bodies; never rewrite or prune")
    arguments = parser.parse_args()
    written = materialize(
        arguments.profile,
        arguments.source,
        prune_stale=arguments.prune_stale,
        revision=arguments.from_rev,
        missing_only=arguments.missing_only,
    )
    print(f"Prepared {len(written)} nonmatching assembly function(s) for {arguments.profile}.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except source_map.SourceMapError as error:
        print(f"error: {error}")
        raise SystemExit(1)

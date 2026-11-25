#!/usr/bin/env python3
"""Checked-in source-unit map: splat subsegments, code ranges and GLOBAL_ASM paths.

Stdlib only; build scripts and tools/project.py read the same facts from here.
"""

from __future__ import annotations

import json
import re
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
OVERLAYS_FILE = ROOT / "config" / "overlays.json"
TARGET_REGIONS = ("us",)
FUTURE_REGIONS = ("eu",)
KNOWN_REGIONS = TARGET_REGIONS + FUTURE_REGIONS
OVERLAYS = {"main": "Main ROM", "game": "Game overlay", "debugger": "Debugger overlay"}
GLABEL_PATTERN = re.compile(r"^glabel\s+([A-Za-z_][A-Za-z0-9_]*)\s*$")
SUBSEGMENT_PATTERN = re.compile(
    r"^\s*-\s*\[(0x[0-9A-Fa-f]+),\s*(asm|hasm|c|lib|data)(?:,\s*([^\]]+))?\]\s*$"
)
DICT_SUBSEGMENT_PATTERN = re.compile(
    r"^\s*-\s*\{[^}]*\bstart:\s*(0x[0-9A-Fa-f]+),\s*"
    r"type:\s*(asm|hasm|c|lib|data)(?:,\s*name:\s*([^,}]+))?[^}]*\}\s*$"
)


class SourceMapError(RuntimeError):
    """Raised for configuration errors that contributors can correct."""


def load_json(path: Path) -> dict[str, Any]:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as error:
        raise SourceMapError(f"missing required file: {path.relative_to(ROOT)}") from error
    except json.JSONDecodeError as error:
        raise SourceMapError(f"invalid JSON in {path.relative_to(ROOT)}: {error}") from error


def format_range(start: int, end: int) -> str:
    return f"0x{start:X}:0x{end:X}"


def validate_code_ranges(config: dict[str, Any]) -> dict[str, dict[str, tuple[int, int]]]:
    """Validate and normalize the byte ranges used by progress reporting."""

    configured = config.get("overlays")
    if config.get("schema_version") != 1 or not isinstance(configured, dict):
        raise SourceMapError("config/overlays.json must use schema_version 1 and an overlays object")
    if not {"main", "game"}.issubset(configured):
        raise SourceMapError("config/overlays.json must define progress ranges for main and game")

    ranges: dict[str, dict[str, tuple[int, int]]] = {}
    for overlay in OVERLAYS:
        if overlay not in configured:
            continue
        raw_ranges = configured[overlay].get("code_ranges")
        required = set(TARGET_REGIONS if overlay == "debugger" else KNOWN_REGIONS)
        if (not isinstance(raw_ranges, dict) or not required.issubset(raw_ranges)
                or set(raw_ranges) - set(KNOWN_REGIONS)):
            raise SourceMapError(f"{overlay} must define its reviewed regional code ranges")
        ranges[overlay] = {}
        for region in raw_ranges:
            raw_range = raw_ranges[region]
            if not isinstance(raw_range, dict):
                raise SourceMapError(f"{overlay}/{region} code range must be an object")
            try:
                start = int(raw_range["start"], 0)
                end = int(raw_range["end"], 0)
            except (KeyError, TypeError, ValueError) as error:
                raise SourceMapError(
                    f"{overlay}/{region} code range needs hexadecimal start and end"
                ) from error
            if start < 0 or end <= start:
                raise SourceMapError(f"{overlay}/{region} code range must be non-empty")
            ranges[overlay][region] = (start, end)
    return ranges


def profile_map_path(region: str, overlay: str) -> Path:
    if overlay not in OVERLAYS:
        raise SourceMapError(f"unknown overlay: {overlay}")
    directory = "game" if overlay == "game" else "profiles"
    return ROOT / "config" / directory / f"{region}.yaml"


def mapped_subsegments(region: str, overlay: str) -> list[tuple[int, str, str | None]]:
    """Read the checked-in map entries that determine object boundaries."""

    path = profile_map_path(region, overlay)
    entries: list[tuple[int, str, str | None]] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        match = SUBSEGMENT_PATTERN.match(line) or DICT_SUBSEGMENT_PATTERN.match(line)
        if match:
            name = match.group(3).strip() if match.group(3) else None
            entries.append((int(match.group(1), 0), match.group(2), name))
    if overlay == "debugger":
        ranges = validate_code_ranges(load_json(OVERLAYS_FILE)).get(overlay, {})
        if region not in ranges:
            return []
        start, end = ranges[region]
        entries = [entry for entry in entries if start <= entry[0] <= end]
    return entries


def assembly_root(region: str, overlay: str) -> Path:
    """Return the independently generated raw-assembly root for one overlay."""

    if overlay in {"main", "debugger"}:
        return ROOT / "reference" / region / "asm"
    if overlay == "game":
        return ROOT / "reference" / "game" / region / "asm"
    raise SourceMapError(f"unknown overlay: {overlay}")


def nonmatching_asm_directory(source: str) -> Path:
    # Completed units retain the raw-reference location of their original source.
    if source.startswith("src/done/"):
        source = "src/" + source.removeprefix("src/done/")
    if source.startswith("src/debugger/"):
        # The existing full-ROM Splat build owns these US scaffold paths.
        return Path("asm/us/nonmatchings") / Path(source).relative_to("src").with_suffix("")
    source_path = Path(source)
    try:
        relative = source_path.relative_to("src/game").with_suffix("")
    except ValueError:
        relative = source_path.relative_to("src").with_suffix("")
    return Path("asm/nonmatchings") / relative


def nonmatching_asm_path(source: str, symbol: str) -> Path:
    return nonmatching_asm_directory(source) / f"{symbol}.s"

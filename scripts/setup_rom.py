#!/usr/bin/env python3
"""Validate a user-supplied US ROM and install it as roms/baserom.us.z64 (z64 byte order)."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

import rzip_archive

ROOT = Path(__file__).resolve().parent.parent
TARGET = Path("roms/baserom.us.z64")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baserom", type=Path)
    arguments = parser.parse_args()
    profile = json.loads((ROOT / "config/roms.json").read_text(encoding="utf-8"))["profiles"]["us"]
    try:
        rom, _ = rzip_archive.normalize_rom(arguments.baserom.read_bytes())
    except (OSError, ValueError) as error:
        parser.exit(1, f"error: {arguments.baserom}: {error}\n")
    digest = hashlib.sha1(rom).hexdigest()
    if len(rom) != profile["size_bytes"] or digest != profile["sha1"]:
        parser.exit(1, f"error: {arguments.baserom}: SHA-1 {digest} is not the US ROM {profile['sha1']}\n")
    target = ROOT / TARGET
    target.parent.mkdir(parents=True, exist_ok=True)
    # A real copy, never a symlink: Windows hosts cannot follow one through the bind mount.
    if not target.is_file() or target.is_symlink() or target.read_bytes() != rom:
        target.unlink(missing_ok=True)
        target.write_bytes(rom)
    print(f"{TARGET.as_posix()}: OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

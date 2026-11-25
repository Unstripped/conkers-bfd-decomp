"""Tests for the data metric helpers of tools/progress.py."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from progress import asm_data_size, parse_map_data_sections  # noqa: E402


def test_asm_data_size_counts_every_directive(tmp_path):
    s = tmp_path / "D_15000000.s"
    s.write_text(
        ".section .rodata\n"
        "\n"
        "dlabel D_15000000\n"
        "    /* 0 15000000 00010203 */ .word 0x00010203, 0x04050607\n"
        "    /* 8 15000008 */ .asciz \"a\\\"b\\\\c\\n\\101\\0\"\n"
        "    /* 5741524E */\n"
        ".align 2\n"
        "    /* 14 15000014 */ .byte 0x01, 0x02, 0x03\n"
        "    /* 17 15000017 */ .space 0x5\n"
        "    /* 1C 1500001C */ .short 0x1234\n"
        "enddlabel D_15000000\n",
        encoding="utf-8",
    )
    # 8 words + "a\"b\\c\n\101\0" (8 bytes) + NUL = 17, aligned to 20,
    # then 3 bytes, 5 bytes of space and one short.
    assert asm_data_size(s) == 20 + 3 + 5 + 2


def test_asm_data_size_comma_in_string(tmp_path):
    s = tmp_path / "str.s"
    s.write_text('    .ascii "a,b", "cd"\n', encoding="utf-8")
    assert asm_data_size(s) == 5


def test_parse_map_data_sections_skips_discarded(tmp_path):
    m = tmp_path / "x.map"
    m.write_text(
        "Discarded input sections\n"
        "\n"
        " .data          0x00000000       0x40 build/game-integrated/us/src/game/game_83300.o\n"
        " .rodata        0x00000000       0x10 build/game-integrated/us/src/game/game_83300.o\n"
        "\n"
        "Memory Configuration\n"
        "\n"
        "Linker script and memory map\n"
        "\n"
        " .text          0x15083300      0x100 build/game-integrated/us/src/game/game_83300.o\n"
        " .data          0x150a9c40       0x60 "
        "build/game-integrated/us/asm/game_integrated/us/data/game/data/D_150A9C40.data.o\n"
        " .data          0x800959e0        0x0 build/game-integrated/us/src/game/game_83300.o\n"
        " .rodata        0x800a352c       0x10 build/game-integrated/us/src/game/camera/camera_camera.o\n",
        encoding="utf-8",
    )
    assert parse_map_data_sections(m) == [
        (".data", 0x150A9C40, 0x60,
         "build/game-integrated/us/asm/game_integrated/us/data/game/data/D_150A9C40.data.o"),
        (".rodata", 0x800A352C, 0x10,
         "build/game-integrated/us/src/game/camera/camera_camera.o"),
    ]

# US game_1B9210 func_1518BD60 constant

[Data and section layout](README.md)

`func_1518BD60` (game_1B9210) loads one word through a HI16/LO16 pair at `0x800A7440`; no other reference function
reads it. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3F276C8B` (`0.654f`) there, followed by
twelve zero bytes up to `0x800A7450`. Written as a C literal the function is text-identical (continue unit
2026-12-02, D8N/D8U).

The generated `game_1B9210.o` has a 0x10-byte `.rodata`: the literal, equal to its ROM word, and 12 zero alignment
bytes, equal to the ROM's zero bytes at `0x800A7444..0x800A744F` (no reference function reads them).
`config/game/us-rodata.ld` maps it as `.game_rodata_1b9210 0x800A7440 (INFO)` with a 0x10 extent assertion and a
4-byte payload; `config/data/us.json` records the owner.

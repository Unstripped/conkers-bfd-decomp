# US game_1A5C00 func_151787AC constant

[Data and section layout](README.md)

`func_151787AC` (game_1A5C00) loads one word through a HI16/LO16 pair at `0x800A71E4`; no other reference function
reads it. The checksum-validated US ROM (game-data base `0x80082B20`) holds `451C4000` (`2500.0f`), followed by eight
zero bytes up to `0x800A71F0`, where game_1A6360's table starts; the word before it (`0x800A71E0`) is read by
`func_15177F90`, another unit's function. The value stays in a callee-saved FP register across the function's calls,
the sign of a C literal (Q1648/Q1656); written as a literal the function is text-identical (continue unit 2026-12-02,
D8T/D8AA).

The generated object `.rodata` is 0x10 bytes: the literal and 12 zero alignment bytes, which would overlap
game_1A6360's table. `scripts/split_game_rodata.py` therefore splits it into `.rodata.1a5c00_0` (0x4 bytes at object
offset 0), mapped at `0x800A71E4` with an exact extent assertion (`config/game/us-rodata.ld`); `config/data/us.json`
records its owner.

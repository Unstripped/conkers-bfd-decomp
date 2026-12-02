# US game_FC9E0 func_150CF800 constants

[Data and section layout](README.md)

`func_150CF800` (game_FC9E0) loads four words through HI16/LO16 pairs at `0x800A0864..0x800A0873`; no other
reference function reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3FD99999 3FE51EB8
3ECED917 3EAA7EFA` (`1.6999999f`, `1.79f`, `0.404f`, `0.333f`). They are loaded before the function's loop and kept in
callee-saved FP registers, the sign of C literals (Q1648/Q1656); written as literals the function is text-identical
(continue unit 2026-12-02, D8T/D8W).

The generated `game_FC9E0.o` has a 0x10-byte `.rodata` holding exactly these four words (no alignment bytes), each
equal to its ROM word; `game_FC5F0`'s pool ends at `0x800A0860` and `game_FD1D0`'s starts at `0x800A0880`.
`config/game/us-rodata.ld` maps it as `.game_rodata_fc9e0 0x800A0864 (INFO)` with an exact 0x10 extent assertion and
payload; `config/data/us.json` records the owner.

# US game_3DF10 func_15010A60 constants

[Data and section layout](README.md)

`func_15010A60` (game_3DF10) loads five words through HI16/LO16 pairs at `0x800964A0..0x800964B3`; no other
reference function reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3D4CCCCD 3DE147AF
40733334 40490FDB 37800080` (`0.05f`, `0.11000001f`, `3.8000002f`, `3.1415927f`, `1.5259022e-05f`), followed by twelve
zero bytes; `game_3E890`'s constants start at `0x800964C0`. Several are loaded before the function's loop and kept in
callee-saved FP registers across its calls, the sign of C literals (Q1648/Q1656); written as literals (spelled from
the ROM words where they are one ulp off a round value) the function is text-identical (continue unit 2026-12-02,
D8X).

The generated `game_3DF10.o` has a 0x20-byte `.rodata`: the five words, each equal to its ROM word, and 12 zero
alignment bytes, equal to the ROM's zero bytes at `0x800964B4..0x800964BF`. `config/game/us-rodata.ld` maps it as
`.game_rodata_3df10 0x800964A0 (INFO)` with a 0x20 extent assertion and a 0x14 payload; `config/data/us.json`
records the owner.

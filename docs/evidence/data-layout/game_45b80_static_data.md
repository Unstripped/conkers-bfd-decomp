# US game_45B80 function-local static

[Data and section layout](README.md)

`func_150198FC` (game_45B80) reads a byte flag at `0x80082F90` once and stores it in two arms; no other
reference function names that address. As an extern global its address is a uopt candidate kept in `t1`
across the arm, which renames every following ring register; as a function-local `static s8 D_80082F90 = 0;`
each access gets its own `lui at` and the function is text-identical to the target (continue unit 2026-12-02,
D8N; Q0564, Q1691).

With the `= 0` initializer IDO 5.3 emits the byte in the object's `.data` (0x10 bytes: the byte and 15 zero
alignment bytes). The checksum-validated US ROM (game-data base `0x80082B20`) holds `00000000` at
`0x80082F90..0x80082F93`, so the 4-byte payload matches.

`config/game/us-rodata.ld` maps `game_45B80.o(.data)` as the INFO section `.game_rodata_45b80_data` at
`0x80082F90` with a 0x10 extent assertion and a 4-byte payload; `config/data/us.json` records the owner.

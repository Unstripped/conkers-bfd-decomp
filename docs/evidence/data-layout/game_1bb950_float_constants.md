# US game_1BB950 func_1518E73C constants

[Data and section layout](README.md)

`func_1518E73C` (game_1BB950) loads two words through HI16/LO16 pairs at `0x800A7B60` and `0x800A7B64`; no other
reference function reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3FC90FDB` (`1.5707964f`,
pi/2) and `4222F983` (`40.743664f`, 128/pi). The `(u8)(sway * K)` conversion is computed once and reused across a
call, which IDO does only when K is a literal, and with both words written as literals the function is
text-identical (continue unit 2026-12-02, D8R).

The generated object `.rodata` is 0x10 bytes: the two words and 8 zero alignment bytes. The next words,
`0x800A7B68..0x800A7B7B`, are `game_1BC650`'s constants (`3EB7CED9 3E3E76C9 ...`, read by `func_1518F1A0` as extern
symbols), so a whole-object mapping would overlap them. `scripts/split_game_rodata.py` therefore splits the object
into `.rodata.1bb950_0` (0x8 bytes at object offset 0), mapped at `0x800A7B60` with an exact extent assertion
(`config/game/us-rodata.ld`); `config/data/us.json` records its owner.

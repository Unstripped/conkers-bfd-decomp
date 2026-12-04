# US game_F5D80 func_150CA150 constants

[Data and section layout](README.md)

`func_150CA150` (game_F5D80) reads three words through HI16/LO16 pairs, in address order: `0x800A05A0` (`41AE6667`,
`21.800001f`, used twice and loaded once at the start of its block, the sign of a C literal, Q1648/Q2036),
`0x800A05A4` (`422CCCCD`, `43.2f`) and `0x800A05A8` (`38A7C5AC`, `8e-05f`); no other reference function or `src/` file
reads them, so they are the function's literal pool (continue unit 2026-12-03, D9AB). The checksum-validated US ROM
(game-data base `0x80082B20`) holds exactly those words. The words before them (to `0x800A059C`) are read by
`func_150C9DC4` and the words from `0x800A05AC` (`43C88000`, `3DCCCCCD`, ...) by `func_150CAA04`, both through
`extern f32` declarations.

The generated object `.rodata` is 0x10 bytes: the three literals and a zero alignment word that would overlap
`0x800A05AC`. `scripts/split_game_rodata.py` therefore splits it into `.rodata.f5d80_0` (0xC bytes at object offset 0),
mapped at `0x800A05A0` with an exact extent assertion (`config/game/us-rodata.ld`); `config/data/us.json` records its
owner.

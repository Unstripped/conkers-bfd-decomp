# US game_105FC0 func_150D942C and func_150DA67C constants

[Data and section layout](README.md)

`func_150D942C` (game_105FC0) reads the 14 words `0x800A0B68..0x800A0B9C` and `func_150DA67C` the 16 words
`0x800A0BA0..0x800A0BDC` through HI16/LO16 pairs, each in address order; no other reference function or `src/` file
reads them. `func_150D942C`'s words: `44956000` (1195.0), `C61C3C00` twice (-9999.0), `3A89F874` (0.0010526315),
`3EE8F5C3` (0.455), `3E4DD2F2` (0.201), `3F3851EC` (0.72), `BD8F5C29` (-0.07), `4622F983` (10430.378), `C3C58000`
(-395.0), `467FFC00` (16383.0), `41E83D70` (29.029999), `467FFC00` (16383.0), `3F4D4FE0` (0.80200005). It matches only
with all of them written as C literals: an extern read in its call-containing loop gets its address hoisted into an
s-register, and the repeated values are separate literal uses (D9AC). `func_150DA67C`'s words: `3E4BC6A9 3E1DB22E
3F7E5E57 3F84E4E2 3DBA5E36 3DCED917 3D75C290 405EB852 402A3D70 3FAA5E36 3F947AE2 3C75C28F 3BE56041 3E4CCCCD 3E4CCCCD
3DD4FDF4` (0.19900002 ... 0.104); as literals its float loads schedule like the target's (a literal used twice in one
expression takes one word and loads with the block's other constants; D9AH). Continue unit 2026-12-03. The
checksum-validated US ROM (game-data base `0x80082B20`) holds exactly those words; `0x800A0BE0` (`38D1B717`) is read
by game_108320 through an extern, and game_108320's own mapping starts at `0x800A0BE4`.

The generated object `.rodata` is 0x80 bytes: the 30 literals and an 8-byte zero alignment pad that would overlap
`0x800A0BE0`. `scripts/split_game_rodata.py` therefore splits it into `.rodata.105fc0_0` (0x78 bytes at object offset
0), mapped at `0x800A0B68` with an exact extent assertion (`config/game/us-rodata.ld`); `config/data/us.json` records
its owner. `func_150D942C`'s `lui at,0x8000` / `addiu -0x4000` pair (the float-to-u32 fix-up constant) is named
`D_7FFFC000` by splat in the reference object; the C emits the same bytes without a relocation.

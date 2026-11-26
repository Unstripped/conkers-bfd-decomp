# US literal for game_11C2B0 (func_150EEF80)

`func_150EEF80` multiplies two `func_150ADA68` results by `6.2831855f` (2π). The raw code loads the constant once
from `0x800A1814` (`lwc1` HI16/LO16 against the game-data label) into a callee-saved FP register and keeps it across
the second call; an `extern f32` reloads it after the call and colours its address into an s-register, so the C
uses a literal. The ROM word at `0x800A1814` in the US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`), read with `rom_game_data` from
`scripts/verify_game_rodata.py`, is `0x40C90FDB` (6.2831855). The neighbouring `0x800A1818` (`0x3F733333`, 0.95f)
stays the extern `D_800A1818` the function also reads.

The object's `.rodata` is this one word plus 12 zero alignment bytes (0x10). `config/game/us-rodata.ld` maps
`game_11C2B0.o(.rodata)` to `0x800A1814` as an informational section with `SUBALIGN(4)`, an exact 0x10-byte size
assertion and a 0x4-byte payload-size symbol, so only the literal is compared with the ROM; the next placed unit,
`game_11D030.o`, starts at `0x800A1824`. `config/data/us.json` records the owner. No reference assembly, compiler
flag or verifier change is involved.

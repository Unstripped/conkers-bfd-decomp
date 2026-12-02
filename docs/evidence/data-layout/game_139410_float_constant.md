# US game_139410 phase step constant

[Data and section layout](README.md)

`func_1510C8A8` (game_139410) advances each enabled vertex-wobble record's 16-bit phase and converts it to radians.
It loads one constant through a raw HI16/LO16 pair addressing `D_800A2CC0`
(`asm/nonmatchings/game_139410/func_1510C8A8.s`) once, ahead of the record loop, and keeps it in a callee-saved FP
register across the loop's calls; no other reference function names that label. The checksum-validated US ROM
(game-data base `0x80082B20`) holds `38C90FDB` there, the single-precision value of `2*pi/65536`, written in C as
`9.58738019107841e-05f`. Only a C literal is hoisted out of the loop that way: an `extern f32` is reloaded per
iteration because the loop calls functions (CURRENT 1080; continue unit 2026-12-01, D7H; Q1648, Q1656).

The generated `game_139410.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_139410 0x800A2CC0 (INFO)` with an exact size
assertion and `__game_rodata_139410_payload_size = 0x4`: only the payload word is compared; the alignment bytes fall
over `0x800A2CC4` onward and do not describe ROM contents. `config/data/us.json` records the owner.

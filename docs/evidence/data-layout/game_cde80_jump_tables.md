# US game_CDE80 func_150A11C4 zone switch tables and angle literal

[Data and section layout](README.md)

`func_150A11C4` (game_CDE80, text base `0x150A09D0`, `[0xA09D0, c, game/game_CDE80]`; object `.text` 0x7F4..0x13CF)
updates an actor's scene-point zones: it intersects the candidate zone mask with the bounds the actor's position
lies in, then, for each zone the actor is inside, dispatches on the zone kind through `switch (zone->flags >> 2)`
and, for kind 1, on `switch (zone->mode)`. Raw `srl t6,t9,2` and `sltiu at,t6,0x1A` (`150A171C`/`150A1720`) bound
the kind table to 26 words; its HI16/LO16 sit at object `.text` 0xD5C / 0xD64 (`150A172C`/`150A1734`), addressing
`jtbl_8009F5B0_game` at `0x8009F5B0..0x8009F617`. Raw `sltiu at,t4,0xA` (`150A1778`) bounds the mode table to 10
words; its HI16/LO16 sit at 0xDB4 / 0xDBC (`150A1784`/`150A178C`), addressing `jtbl_8009F618_game` at
`0x8009F618..0x8009F63F`. No other reference function reads either table. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`, read with `rom_game_data()` from
`scripts/verify_game_rodata.py`) holds:

| Zone kind (`flags >> 2`) | Target |
| --- | --- |
| 0 | `0x150A1740` |
| 1 | `0x150A1774` (mode switch) |
| 2 | `0x150A1A48` |
| 3 | `0x150A1C48` |
| 4 | `0x150A1B44` |
| 7 | `0x150A1A58` |
| 8 | `0x150A1B58` |
| 11 | `0x150A1BFC` |
| 12 | `0x150A1C20` |
| 13 | `0x150A1C6C` |
| 14 | `0x150A1AC0` |
| 25 | `0x150A1B28` |
| 5, 6, 9, 10, 15..24 | `0x150A1CF8` (end of the switch) |

| Zone mode (kind 1) | Target |
| --- | --- |
| 0..5 | `0x150A1798`, `0x150A17AC`, `0x150A17C0`, `0x150A17D4`, `0x150A17E4`, `0x150A17F4` |
| 6..9 | `0x150A19CC`, `0x150A19DC`, `0x150A19F0`, `0x150A1A34` |

All targets lie inside `func_150A11C4` (`0x150A11C4..0x150A1D9F`). Mode 5 loads `0x8009F640` (`43360B61`,
182.04445, 65536/360: degrees to 16-bit angle units) at `150A1850`/`150A1870` (object `.text` 0xE80 / 0xEA0), the
word directly after the mode table; no other reference function reads it, so it is written as the C literal
`182.04445f` (the instructions are the same as with `extern f32 D_8009F640`). With the function in C (continue unit
2026-12-05, D11L) the unit's linked `.text` equals the ROM code.

The generated `game_CDE80.o` now has 0xD0 bytes of rodata, in function order:

| Object offset | Size | Runtime address | Contents | HI16 / LO16 (`.text`) |
| --- | --- | --- | --- | --- |
| 0x0 | 0x4 | `0x8009F5A8` | `3E4CCCCD` (0.2, func_150A0D8C; [record](game_cde80_float_constant.md)) | 0x418 / 0x41C |
| 0x4 | 0x68 | `0x8009F5B0` | zone kind table, 26 `R_MIPS_32` words (`150A1740` ... `150A1B28` with the text base) | 0xD5C / 0xD64 |
| 0x6C | 0x28 | `0x8009F618` | zone mode table, 10 `R_MIPS_32` words (`150A1798` ... `150A1A34` with the text base) | 0xDB4 / 0xDBC |
| 0x94 | 0x4 | `0x8009F640` | `43360B61` (182.04445, func_150A11C4) | 0xE80 / 0xEA0 |
| 0x98 | 0x2C | `0x8009F648` | func_150A25D4's mode table, 11 `R_MIPS_32` words (`150A2778` ... `150A276C`) | 0x1C30 / 0x1C38 |
| 0xC4 | 0xC | - | zero alignment bytes | - |

Every relocated table word plus the text base and both literals equal their ROM words. `0x8009F644` (`3C23D70A`,
0.01) between the literal and func_150A25D4's table is `D_8009F644` of the still-`GLOBAL_ASM` `func_150A1DA0`, and
`0x8009F5AC` (`C61C4000`, -10000.0) between the `0.2f` word and the kind table is `D_8009F5AC`, an `extern f32` read
of `func_150A104C`; neither is this object's bytes. Before this match func_150A25D4's table sat at object offset 0x4
as `.rodata.cde80_4`. `scripts/split_game_rodata.py` now splits the object into `.rodata.cde80_0` (unchanged),
`.rodata.cde80_4` (the kind table, 0x68 at `0x8009F5B0`), `.rodata.cde80_6c` (the mode table, 0x28 at
`0x8009F618`), `.rodata.cde80_94` (the literal, 0x4 at `0x8009F640`) and `.rodata.cde80_98` (func_150A25D4's table,
0x2C at `0x8009F648`, base `ADDR - 0x98`), each mapped in `config/game/us-rodata.ld` with an exact size assertion and
owned in `config/data/us.json` (see [game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); the zero tail
is checked by the splitter and not mapped.

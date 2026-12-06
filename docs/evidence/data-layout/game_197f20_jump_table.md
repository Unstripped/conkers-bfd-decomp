# US game_197F20 func_1516AA70 state switch table and 1/3 literal

[Data and section layout](README.md)

`func_1516AA70` (game_197F20, text base `0x1516AA70`, `[0x16AA70, c, game/game_197F20]`; object `.text` 0x0) advances
a dialogue text box through `switch (box->state)`. States 0x40 and 0x80 are compared directly (`1516AB08`,
`1516AAE8`); states 1..32 go through `jtbl_800A6CD8_game`: raw `addiu t9,v0,-1` and `sltiu at,t9,0x20`
(`1516AB00`/`1516AB18`), HI16/LO16 at object `.text` 0xB4 / 0xBC (`1516AB24`/`1516AB2C`), so the table is 32 words at
`0x800A6CD8..0x800A6D57`. No other reference function reads it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`, read with `rom_game_data()` from
`scripts/verify_game_rodata.py`) holds:

| State | Target |
| --- | --- |
| 1 | `0x1516AB38` |
| 2 | `0x1516ABE4` |
| 4 | `0x1516ADA0` |
| 8 | `0x1516AEE0` |
| 16 | `0x1516B1B8` |
| 32 | `0x1516B314` |
| every other state 1..32 | `0x1516B6A0` (end of the switch) |

All targets lie inside `func_1516AA70` (`0x1516AA70..0x1516B6BB`). State 1 loads `0x800A6D58` (`3EAAAAAB`, 1/3) at
`1516AB54`/`1516AB58` (object `.text` 0xE4 / 0xE8), the word directly after the table; no other reference function
reads it, so it is written as the C literal `0.33333334f`. With the function in C (continue unit 2026-12-05, D10X)
it is text-identical to the target.

The generated `game_197F20.o` now has 0xB0 bytes of rodata, in function order:

| Object offset | Size | Runtime address | Contents | HI16 / LO16 (`.text`) |
| --- | --- | --- | --- | --- |
| 0x0 | 0x80 | `0x800A6CD8` | state table, 32 `R_MIPS_32` words (`1516AB38` ... `1516B314` with the text base) | 0xB4 / 0xBC |
| 0x80 | 0x4 | `0x800A6D58` | `3EAAAAAB` (0.33333334, func_1516AA70) | 0xE4 / 0xE8 |
| 0x84 | 0x28 | `0x800A6DBC` | func_1516CC58's pool: `3C23D70A 3C8EFA35 00000000 C0568000 00000000 3C8EFA35 40490FDB 3F933333 40490FDB 3F851EB8` | 8 pairs, LO16 0x84 ... 0xA8 |
| 0xAC | 0x4 | - | zero alignment bytes | - |

Every relocated table word plus the text base, the literal and every pool word equals its ROM word. The 24 words
`0x800A6D5C..0x800A6DBB` between the literal and the pool stay `extern f32` reads of the still-`GLOBAL_ASM`
`func_1516B6BC` (`D_800A6D5C`..`D_800A6DB8`) and are not this object's bytes, as are `0x800A6CD0..0x800A6CD7` before
the table (`D_800A6CD0`, `D_800A6CD4`, read by game_197C20) and `0x800A6DE4`.. after the pool (`func_1516D0CC`'s
`D_800A6DE4`, `D_800A6DE8`). Before this match func_1516CC58's double sat at object offset 0x8
directly after its two floats, so its pool was split around the ROM's zero padding word at `0x800A6DC4`
(`.rodata.197f20_0`, 0x8 at `0x800A6DBC`; `.rodata.197f20_8`, 0x1C at `0x800A6DC8`). With the table and literal
first (0x84 bytes), the two floats sit at 0x84/0x88 and IDO pads the double to 0x90, so the object padding word
falls on that ROM word and the pool is one contiguous range. `scripts/split_game_rodata.py` therefore splits the
object into `.rodata.197f20_0` (0x80 at `0x800A6CD8`, the table's one reviewed dispatch site),
`.rodata.197f20_80` (0x4 at `0x800A6D58`) and `.rodata.197f20_84` (0x28 at `0x800A6DBC`, base `ADDR - 0x84`), each
mapped in `config/game/us-rodata.ld` with an exact size assertion and owned in `config/data/us.json` (see
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); the zero tail is checked by the splitter and
not mapped.

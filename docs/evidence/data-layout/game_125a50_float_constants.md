# US game_125A50 func_150F892C emitter float constants

[Data and section layout](README.md)

`func_150F892C` (game_125A50, text base `0x150F85A0`, `[0xF85A0, c, game/game_125A50]`; object `.text` 0x38C) counts
the active type-0x98 / id-0x1EB scene actors and, scaled by that count and `frameDelta`, advances four emission
accumulators, spawning positions, sparks (`effectSpawnWithParams`), debris (`func_15130280`) and smoke
(`func_151DB5D0`) while each exceeds 1. The 19 single-precision constants that do not fit a `lui` immediate are
loaded through raw HI16/LO16 pairs addressing `D_800A1C70` ... `D_800A1CB8`
(`asm/nonmatchings/game_125A50/func_150F892C.s`), each word at one site; no other reference function or `src/` file
names those labels. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`, read with `rom_game_data()` from `scripts/verify_game_rodata.py`) holds them as the C literals below.
With the function in C (continue unit 2026-12-05, D11C) it is text-identical to the target; before linking, the
object differs only in each `%lo` addend.

| Object offset | Runtime address | ROM word | C literal | LO16 site (`.text`) |
| --- | --- | --- | --- | --- |
| 0x0 | `0x800A1C70` | `3CA3D70B` | `0.020000001f` | 0x680 |
| 0x4 | `0x800A1C74` | `3CCCCCCD` | `0.025f` | 0x694 |
| 0x8 | `0x800A1C78` | `3D75C290` | `0.060000002f` | 0x7D4 |
| 0xC | `0x800A1C7C` | `3BA3D70A` | `0.005f` | 0x858 |
| 0x10 | `0x800A1C80` | `3C449BA6` | `0.012f` | 0x860 |
| 0x14 | `0x800A1C84` | `C181A3D7` | `-16.205f` | 0x868 |
| 0x18 | `0x800A1C88` | `4201A3D7` | `32.41f` | 0x870 |
| 0x1C | `0x800A1C8C` | `3EAC8B44` | `0.337f` | 0xA74 |
| 0x20 | `0x800A1C90` | `BF96A7F0` | `-1.177f` | 0xA7C |
| 0x24 | `0x800A1C94` | `3D6147AF` | `0.055000003f` | 0xAFC |
| 0x28 | `0x800A1C98` | `3D4CCCCD` | `0.05f` | 0xB04 |
| 0x2C | `0x800A1C9C` | `BEC624DE` | `-0.38700002f` | 0xC1C |
| 0x30 | `0x800A1CA0` | `3E89374C` | `0.268f` | 0xC24 |
| 0x34 | `0x800A1CA4` | `3EAC0832` | `0.33600003f` | 0xED0 |
| 0x38 | `0x800A1CA8` | `3E010625` | `0.126f` | 0xED8 |
| 0x3C | `0x800A1CAC` | `3F834196` | `1.025439f` | 0xF50 |
| 0x40 | `0x800A1CB0` | `3F70563F` | `0.938816f` | 0x106C |
| 0x44 | `0x800A1CB4` | `3E53F7D0` | `0.20700002f` | 0x1074 |
| 0x48 | `0x800A1CB8` | `BE2D0E57` | `-0.16900001f` | 0x107C |
| 0x4C | `0x800A1CBC` | `00000000` | zero alignment word | - |

The generated `game_125A50.o` has 0x50 bytes of `.rodata`: the 19 words (0x4C) and one zero alignment word, with no
data relocations; `func_150F892C` carries 19 `R_MIPS_HI16` / `R_MIPS_LO16` pairs against `.rodata` with LO16 addends
0x0 ... 0x48. Every word equals its ROM word, and the ROM word after the pool, `0x800A1CBC`, is zero as well; no
reference function, source file or other placement names it. The four words before the pool,
`0x800A1C60..0x800A1C6F` (`40447AE1 40C66666 BF781063 3F37CEDA`), stay `extern f32` reads of `func_150F85A0`
(`D_800A1C60` ... `D_800A1C6C`) in the same file and are not this object's bytes; `0x800A1CC0` onward is read by
game_127060 (`D_800A1CC0`). `config/game/us-rodata.ld` maps the object as `.game_rodata_125a50 0x800A1C70 (INFO)`
with an exact 0x50 size assertion and `__game_rodata_125a50_payload_size = 0x4C`: the payload is compared with the
ROM and the alignment word is checked zero-filled. `config/data/us.json` records the owner.

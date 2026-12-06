# US game_1E73B0 func_151BA518 constants

[Data and section layout](README.md)

`func_151BA518` (game_1E73B0, text base `0x151B9F00`, `[0x1B9F00, c, game/game_1E73B0]`; object `.text` 0x618, size
0xB2C) configures a burst effect around its owner and, when the owner has a matrix, spawns five groups of particles
from it. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_1E73B0/func_151BA518.s` address the nine consecutive words
`0x800AA7BC..0x800AA7DF`, one pair per word, and no other reference function reads any of them. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`, read with
`rom_game_data()` from `scripts/verify_game_rodata.py`) holds:

| Address | Word | C literal | HI16 / LO16 | Object `.text` |
| --- | --- | --- | --- | --- |
| `0x800AA7BC` | `44184000` | `609.0f` (burst config `field2C`) | `151BA5F4` / `151BA5F8` | 0x6F4 / 0x6F8 |
| `0x800AA7C0` | `43878000` | `271.0f` (burst config `field30`) | `151BA5FC` / `151BA604` | 0x6FC / 0x704 |
| `0x800AA7C4` | `3F44DD30` | `0.76900005f` (burst config `field40`) | `151BA658` / `151BA65C` | 0x758 / 0x75C |
| `0x800AA7C8` | `BE2D0E57` | `-0.16900001f` (burst config `field44`) | `151BA660` / `151BA664` | 0x760 / 0x764 |
| `0x800AA7CC` | `3F333333` | `0.7f` (particle record `second`) | `151BA770` / `151BA774` | 0x870 / 0x874 |
| `0x800AA7D0` | `3A83126F` | `0.001f` (speed and random-field scale) | `151BA800` / `151BA804` | 0x900 / 0x904 |
| `0x800AA7D4` | `46E18000` | `28864.0f` (`field40`/`field48` random range) | `151BA928` / `151BA92C` | 0xA28 / 0xA2C |
| `0x800AA7D8` | `C6618000` | `-14432.0f` (`field40`/`field48` random base) | `151BA930` / `151BA934` | 0xA30 / 0xA34 |
| `0x800AA7DC` | `3F0D0E56` | `0.551f` (fourth group particle size) | `151BAC94` / `151BAC98` | 0xD94 / 0xD98 |

`0.001f`, `28864.0f` and `-14432.0f` are each loaded once into a callee-saved register and reused by every particle
group, so each value has one word. D11K's match (continue unit 2026-12-05) wrote those three as literals and kept
`D_800AA7BC`..`D_800AA7CC` and `D_800AA7DC` as `extern f32`; with all nine as C literals the function's instructions
equal the target's and every LO16 addend resolves to the address above. The offset and size tables it also reads
(`D_800AA590`..`D_800AA708`: `Vec3f` offsets passed by address and arrays indexed in loops) stay extern reads.

The generated `game_1E73B0.o` now has 0x70 bytes of rodata, in function order, with no data relocations and no
alignment bytes:

| Object offset | Size | Runtime address | Contents | LO16 (`.text`, addend) |
| --- | --- | --- | --- | --- |
| 0x0 | 0x48 | `0x800AA718` | `func_151BB61C`'s `const s32 indices[9]` and `const f32 factors[9]` | 0x1A34 (+0x0), 0x1A68 (+0x24) |
| 0x48 | 0x24 | `0x800AA7BC` | the nine words above (`func_151BA518`) | 0x6F8 (+0x48) ... 0xD98 (+0x68) |
| 0x6C | 0x4 | `0x800AA7F4` | `3CA3D70B` (0.020000001, `func_151BB61C`) | 0x1A18 (+0x6C) |

Every byte equals its ROM word. The words between the ranges are not this object's bytes: `0x800AA760..0x800AA7BB`
holds `D_800AA760` and `D_800AA76C` (externs of `func_151BC074`), game_1E9A30's `D_800AA778`..`D_800AA79C`,
game_1EB6C0's `D_800AA7A8` and `D_800AA7B8` (read by the still-`GLOBAL_ASM` `func_151BA084`);
`0x800AA7E0..0x800AA7F3` holds `func_151BB61C`'s extern `D_800AA7E0`..`D_800AA7F0`. `scripts/split_game_rodata.py`
therefore splits the object into `.rodata.1e73b0_0` (0x48 at `0x800AA718`), `.rodata.1e73b0_48` (0x24 at
`0x800AA7BC`, base `ADDR - 0x48`) and `.rodata.1e73b0_6c` (0x4 at `0x800AA7F4`, base `ADDR - 0x6C`), each mapped in
`config/game/us-rodata.ld` with an exact size assertion and owned in `config/data/us.json` (see
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md)). Before this match `.rodata.1e73b0_48` held
`func_151BB61C`'s `0.020000001f` (0x4 at `0x800AA7F4`); its section name, base symbol and owner record pass to the
new pool. No reference assembly, compiler flag or verifier change is involved.

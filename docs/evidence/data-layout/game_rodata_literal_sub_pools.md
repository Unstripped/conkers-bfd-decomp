# US game rodata literal sub-pools

Twelve functions reached full-span US `CURRENT (0)` once their `extern f32`
rodata symbols became C float literals: `func_1505F188` (game_83300),
`func_1513A48C` and `func_1513A5E0` (effects/blood), `func_15194408`
(game_1C1150), `func_1503B708` (game_64120), `func_15064B94` (game_90840) and six
game_173D40 emitters. Each literal pool lies in ROM apart from the unit's existing
reviewed rodata, so mapping the unit's single `.rodata` at one address would
misplace it. `scripts/split_game_rodata.py` now also accepts literal-pool
ranges and splits these three objects. Their compiled `.rodata` holds the
existing tables or pool first, then the new pool, in function order.

## Splitter extension

A `LAYOUTS` range is either a jump table `(offset, size, HI16 site, LO16
site)` or a literal pool `(offset, size)`. Ranges must tile the object's
`.rodata` from offset 0. Bytes after the last range must be zero. Table
ranges keep every earlier check: one reviewed dispatch per table, exact
addends and full `R_MIPS_32` text-pointer coverage.

A pool needs no data relocations. A `.rel.rodata` entry inside one stops the
build, and a literal-only unit may have no `.rel.rodata` at all. The splitter
reads each pool's instruction sites from `.rel.text` instead of a stored list.
An LO16 site belongs to the pool that contains its word-aligned addend. Each
preceding HI16 site, whose addend must be 0, joins the next LO16, following the
REL pairing rule. An LO16 that reuses an earlier `lui` must stay in that `lui`'s
pool. Any other reference, an addend outside every pool, or an unpaired HI16
stops the build.

Each site is rebound to the range's linker-defined
`__game_rodata_<unit>_<offset>_base` (runtime address minus object offset).
Instruction words, addends, `.text` and file offsets of untouched sections do
not change.

`verify_game_rodata.py` is unchanged. Each sub-pool section has the exact
payload size and an exact linker `ASSERT`, so it needs no `_payload_size`
symbol. The verifier compares the full linked section with the
checksum-validated US ROM.

## Placements

ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
0x80082B20. The words below were read with `rom_game_data()` from
`scripts/verify_game_rodata.py`.

| Unit | Object offset | Size | Runtime address | Kind | ROM words / SHA-256 |
| --- | --- | --- | --- | --- | --- |
| game_83300 | 0x0 | 0x8 | 0x80099438 | pool (func_15055E50) | `4E6E6B28 3DCCCCCD` (1e9, 0.1; continue unit 2026-11-26) |
| game_83300 | 0x8 | 0x4 | 0x800994A4 | pool (func_15058F24) | `3F19999A` (0.6; continue unit 2026-11-26) |
| game_83300 | 0xC | 0xC | 0x800994DC | pool (func_1505A770) | `3DCCCCCD 3D4CCCCD 3D4CCCCD` |
| game_83300 | 0x18 | 0x8 | 0x8009962C | pool (func_1505F188) | `C61C4000 40533333` (-10000.0, 3.3) |
| game_83300 | 0x20 | 0x4 | 0x80099694 | pool (func_150623F4) | `469C4000` (20000.0) |
| blood | 0x0 | 0x204 | 0x800A4350 | table, sites 0x1C / 0x24 | `d321edfc…19b509` |
| blood | 0x204 | 0x5C | 0x800A4554 | table, sites 0x3C / 0x44 | `5147d2f6…6188c3` |
| blood | 0x260 | 0x54 | 0x800A45B8 | pool (func_151356D4, func_15135DD0) | 8 + 13 words (round-23, below) |
| blood | 0x2B4 | 0x10 | 0x800A460C | pool (func_15136404) | `40490FDB 43988000 358637BD 459C4000` (3.1415927, 305.0, 1e-6, 5000.0; continue unit 2026-11-30, below) |
| blood | 0x2C4 | 0x1C | 0x800A4634 | pool (func_15136F50) | `3DBE425B 3D83AFB8 3F844D98 3F75A4AD 3FA66667 3FF33333 44F9E000` (0.0929, 0.0643, 1.033618, 0.959544, 1.3000001, 1.9, 1999.0; continue unit 2026-11-30, below) |
| blood | 0x2E0 | 0x1CC | 0x800A4650 | table, sites 0x3604 / 0x360C | func_15137610 switch (nov14) |
| blood | 0x4AC | 0x50 | 0x800A4874 | table, sites 0x4CB0 / 0x4CB8 | 20 targets ([func_15138C80](game_blood_jump_tables.md)) |
| blood | 0x4FC | 0x34 | 0x800A48C4 | pool (func_15138E98) | 13 words (round-23, below) |
| blood | 0x530 | 0x38 | 0x800A4900 | pool (func_15139768, func_15139D74) | `3DEF9DB3 BE49BA5F 3F2624DE C175F7D0 41F5F7D0 40C3D70A 3E54FDF4 BF353F7D`, `3F2624DE BF353F7D 3E54FDF4 40C3D70A C175F7D0 41F5F7D0` (round-23) |
| blood | 0x568 | 0x68 | 0x800A4950 | pool (func_1513A48C, func_1513A5E0, func_1513A6E0, func_1513ABB8, func_1513B0F8) | `3D8F5C29 BF808313 3E820C4A 41BB9169 3CA4A8C1 BEDC28F6 3E8B4396 41A17EFA`, then `3F2624DE BF353F7D 3E54FDF4 40C3D70A C175F7D0 41F5F7D0` ×3 (round-23) |
| game_1C1150 | 0x28 | 0x14 | 0x800A8280 | table, sites 0x78C / 0x794 | `15194440` ×5 |
| game_1C1150 | 0x3C | 0x28 | 0x800A8294 | pool (func_15194408, func_151945CC) | `3E570A3D 3ECFDF3B 3E99999A` (0.21, 0.406, 0.3), then `4070E000 00000000` (f64 270.0) `40D66666 40151EB8 3F2E147B 408CCCCD 40A9999A` (round-28, [record](game_1c1150_jump_tables.md)) |
| game_1C1150 | 0x64 | 0x14 | 0x800A82BC | table, sites 0xB40 / 0xB48 | `151947F4` ×5 |
| game_1C1150 | 0x78 | 0x14 | 0x800A82D0 | table, sites 0xBAC / 0xBB4 | func_15194810 switch (nov14) |
| game_1C1150 | 0x8C | 0x174 | 0x800A82F0 | table, sites 0xF84 / 0xF8C | func_15194BF0 cases 0x58..0xB4 (nov14) |
| game_1C1150 | 0x200 | 0x5C | 0x800A8464 | table, sites 0xFC0 / 0xFC8 | func_15194BF0 cases 0..0x16 (nov14) |
| game_1C1150 | 0x25C | 0x1E8 | 0x800A84C0 | table, sites 0x139C / 0x13A4 | 0x7A targets ([func_15194FF4](game_1c1150_jump_tables.md)) |
| game_1C1150 | 0x444 | 0x5C | 0x800A86A8 | table, sites 0x13BC / 0x13C4 | 0x17 targets |
| game_64120 | 0x0 | 0x100 | 0x80098254 | table, sites 0xE0 / 0xE8 | 64 targets (func_15036CE8 dispatch, [record](game_64120_float_constant.md); continue unit 2026-11-29) |
| game_64120 | 0x100 | 0xC | 0x80098354 | pool (func_15036CE8) | `C7C34F80` x3 (-99999.0) |
| game_64120 | 0x10C | 0x2C4 | 0x80098364 | table, sites 0x370 / 0x378 | 177 targets (func_15036F34 `pad0[4] - 5` dispatch, [record](game_64120_float_constant.md); continue unit 2026-11-26) |
| game_64120 | 0x3D0 | 0xC | 0x8009863C | pool (func_150380C0) | `C7C34F80 4EBEBC20 C7C34F80` (-99999.0, 1600000000.0, -99999.0, [record](game_64120_float_constant.md); continue unit 2026-11-29) |
| game_64120 | 0x3DC | 0x4 | 0x80098648 | pool (func_15038468) | `42652EE0` (57.295776) |
| game_64120 | 0x3E0 | 0x4 | 0x800986EC | pool (func_1503B708) | `C7C34F80` (-99999.0) |
| game_114B80 | 0x0 | 0x4 | 0x800A1350 | pool (func_150E7C9C) | `3EDCEE77` (0.43150684) |
| game_114B80 | 0x4 | 0x4 | 0x800A1374 | pool (func_150E8470) | `3A83126F` (0.001, [record](game_114b80_float_constant.md)) |
| game_200930 | 0x0 | 0x18 | 0x800AB170 | table, sites 0x34 / 0x3C (func_151D3480, continue unit 2026-11-30, [record](game_200930_float_constants.md)) | 6 entries |
| game_200930 | 0x18 | 0x44 | 0x800AB188 | pool (func_151D3480) | 17 words `40BB851E 3F266666`, 3 x `48468400 C7C68400 38D1B717`, `43E08000 3A83126F 461C4000 38D1B717 46A41000 38D1B717` |
| game_200930 | 0x5C | 0x44 | 0x800AB1D4 | pool (func_151D4408, func_151D4794) | 10 words, then `3E4CCCCD 3E560419 3F6A6A66 3F834539 3E989375 3E3851EC 3E051EB9` (func_151D4794, continue unit 2026-11-30, [record](game_200930_float_constants.md)) |
| game_200930 | 0xA0 | 0x2C | 0x800AB21C | pool (func_151D5514, func_151D57F8, func_151D5A18) | 9 words, then `3F4F9DB3 38D1B717` (0.81100005, 0.0001; round-28, [record](game_200930_float_constants.md)) |
| game_DC6B0 | 0x0 | 0x18 | 0x8009F7B8 | pool (func_150AF328) | `44D44000 38D1B717 3F7870B9 3F82B114 3DC8B43A 3E3020C5` |
| game_DC6B0 | 0x18 | 0x4 | 0x8009F7D8 | pool (func_150B0094) | `3F333333` (0.7) |
| game_EC420 | 0x0 | 0x14 | 0x800A0110 | pool (func_150BF21C) | `3D4CCCCD 44BB8000 3E4CCCCD 3ECCCCCD 3F8CCCCD` ([record](game_ec420_float_constants.md)) |
| game_EC420 | 0x14 | 0x24 | 0x800A014C | pool (func_150C01DC) | nine words, 0.26200002 once ([record](game_ec420_float_constants.md); round-24) |
| game_115F30 | 0x0 | 0x2C | 0x800A1384 | pool (func_150E8B1C, func_150E8D5C) | 3 + 8 words ([record](game_115f30_float_constants.md); grown in round-25) |
| game_115F30 | 0x2C | 0x10 | 0x800A13B8 | pool (func_150E9178) | `47C34FF3 3EA0C5EB 3E45E0B5 49EF4200` (99999.9, 0.31401, 0.19324, 1960000.0; round-25) |
| game_115F30 | 0x3C | 0x20 | 0x800A13C8 | pool (func_150E93DC) | eight words, 27374.0 ... 6.2831855 ([record](game_115f30_float_constants.md); continue unit 2026-12-02) |
| game_17CAF0 | 0x0 | 0x8 | 0x800A5FF0 | pool (func_1514FF44, func_15150178) | `3FB33333` ×2 (1.4; round-25, [record](game_17caf0_float_constants.md)) |
| game_17CAF0 | 0x8 | 0x8 | 0x800A5FFC | pool (func_15153CCC, func_15153F18) | `3FD9999A` ×2 (1.7) |
| game_121A20 | 0x0 | 0x20 | 0x800A1A64 | pool (func_150F4570) | eight words, 6.2831855 twice ([record](game_121a20_float_constants.md); round-25) |
| game_121A20 | 0x20 | 0x14 | 0x800A1A98 | pool (func_150F4DEC) | `3D50E561 3E1CAC09 3F360B61 43BE8000 3D99999A` |
| game_100810 | 0x0 | 0x1C | 0x800A09E8 | pool (func_150D3360) | seven words ([record](game_100810_float_constants.md); round-27) |
| game_100810 | 0x1C | 0x14 | 0x800A0A18 | pool (func_150D4D58) | `43360B61 3F4E147C 3E645A1D 3F256042 BF4B4396` (round-28) |
| game_127060 | 0x0 | 0x38 | 0x800A1D60 | pool (func_150F9BB0, func_150FA1B8) | 13 words + `3FA72B03` (1.3060001, func_150FA1B8) ([record](game_127060_float_constants.md); round-28, grown in continue unit 2026-12-05) |
| game_127060 | 0x38 | 0x4 | 0x800A1DC0 | pool (func_150FB188) | `3E99999A` (0.3, unchanged; object offset 0x34 before func_150FA1B8's literal) |
| game_1EF500 | 0x0 | 0x4 | 0x800AAA38 | pool (func_151C2734) | `3F666666` (0.9, [record](game_1ef500_float_constants.md); round-28) |
| game_1EF500 | 0x4 | 0x4 | 0x800AAA7C | pool (func_151C436C) | `3E6A2596` (0.228659, unchanged) |
| game_1A20A0 | 0x0 | 0x4 | 0x800A7174 | pool (func_15174BF0) | `3C23D70A` (0.01) |
| game_1A20A0 | 0x4 | 0x40 | 0x800A717C | pool (func_15175958, func_1517725C) | 12 words `C5596000` ... `3C8EFA35` (func_15175958; continue unit 2026-12-05), `3C8EFA35` ×4 ([record](game_1a20a0_float_constants.md); was 0x10 at 0x800A71AC) |
| game_6B320 | 0x0 | 0x8 | 0x80098918 | pool (func_1503E5F8) | `38D1B717 42652EE0` (0.0001, 57.295776, [record](game_6b320_float_constants.md)) |
| game_6B320 | 0x8 | 0x8 | 0x80098928 | pool (func_1503ECA0) | `3ECCCCCD 3F4CCCCD` (0.4, 0.8) |
| game_F3270 | 0x0 | 0x4 | 0x800A041C | pool (func_150C60D8) | `3E4CCCCD` (0.2, [record](game_burst_velocity_literals.md)) |
| game_F3270 | 0x4 | 0x8 | 0x800A043C | pool (func_150C6460) | `46CCCCCD 3E6C8B44` (26214.4, 0.231) |
| game_F3BA0 | 0x0 | 0x4 | 0x800A045C | pool (func_150C6A08) | `3E4CCCCD` (0.2) |
| game_F3BA0 | 0x4 | 0x8 | 0x800A047C | pool (func_150C6D90) | `46CCCCCD 3E6C8B44` (26214.4, 0.231) |
| game_1D6E80 | 0x0 | 0xC | 0x800A8FE0 | pool (func_151AADF8) | `C6147000 46CCCCCD 3E6C8B44` (-9500, 26214.4, 0.231) |
| game_1D6E80 | 0xC | 0x4 | 0x800A8FF4 | pool (func_151AB3A4) | `3E4CCCCD` (0.2, [record](game_burst_velocity_literals.md)) |
| game_2062D0 | 0x0 | 0x10 | 0x800AB470 | pool (func_151DA08C) | `3E4CCCCD 3DCCCCCD 3E4CCCCD 3DCCCCCD` (0.2, 0.1 ×2; round-23) |
| game_2062D0 | 0x10 | 0x18 | 0x800AB480 | pool (func_151DA368) | `3E19999A 3DCCCCCD 43EB8000 461DE800 38D1B717 3A83126F` |
| game_2062D0 | 0x28 | 0x4 | 0x800AB49C | pool | `3F8CCCCD` (1.1, [record](game_2062d0_float_constant.md)) |
| game_2062D0 | 0x2C | 0xC | 0x800AB4B4 | pool (func_151DB5D0) | `3D4CCCCD 3CF5C28F 3D4CCCCD` (0.05, 0.03, 0.05; continue unit 2026-11-30) |
| holtenrope | 0x0 | 0xC | 0x800AA394 | pool (func_151B3A7C) | `3DE38E39 3DE38E39 3DE38E39` (1/9 ×3; round-24) |
| holtenrope | 0xC | 0xC | 0x800AA3A0 | pool (func_151B3CF0) | `38D1B717 40490FDB 3EB2B8C3` |
| holtenrope | 0x18 | 0x14 | 0x800AA3B0 | pool (func_151B3FDC, func_151B42A4) | `38D1B717 3EB2B8C3` (0.0001, pi/9; continue unit 2026-12-02) then `38D1B717 3EB2B8C3 3EB2B8C3` (0.0001, pi/9 ×2; round-23) |
| holtenrope | 0x2C | 0x8 | 0x800AA3C4 | pool | `3DCCCCCD 435E38E4` ([record](holtenrope_float_constants.md)) |
| characterflamethrower | 0x0 | 0x2C | 0x800A8AB0 | pool (func_15198110) | 11 literals 25137.0 .. 0.8 ([record](characterflamethrower_float_constants.md); continue unit 2026-11-29) |
| characterflamethrower | 0x2C | 0x1C | 0x800A8ADC | pool (func_151987CC, func_15199C34, func_1519A9A4, func_1519B4B8) | `451C4000 3D03126F C61C4000 467FFC00 41C1C87A 405C3079 469C4000` (2500.0, 0.032, -10000.0, 16383.0, 24.222889, 3.4404585, 20000.0, [record](characterflamethrower_float_constants.md)) |
| characterflamethrower | 0x48 | 0x8 | 0x800A8AFC | pool (func_1519C9C4) | `3DCCCCCD 3D4CCCCD` ([record](characterflamethrower_float_constants.md)) |
| game_179F30 | 0x0 | 0x2EC | 0x800A59AC | table, sites 0x14 / 0x1C | 187 targets (func_1514CA80, [record](game_179f30_jump_tables.md); round-23) |
| game_179F30 | 0x2EC | 0xD8 | 0x800A5C98 | table, sites 0x200 / 0x208 | 54 targets (func_1514CA80; round-23) |
| game_179F30 | 0x3C4 | 0x4C | 0x800A5D70 | table, sites 0x518 / 0x520 | 19 targets (func_1514CA80; round-23) |
| game_179F30 | 0x410 | 0x28 | 0x800A5DBC | table, sites 0x598 / 0x5A0 | 10 targets (func_1514CA80; round-23) |
| game_179F30 | 0x438 | 0x10 | 0x800A5DF4 | pool (func_1514D64C) | `358637BD 3F4CCCCD 3F19999A 358637BD` ([record](game_179f30_float_constants.md)) |
| game_179F30 | 0x448 | 0x28 | 0x800A5E20 | table, sites 0x1FB4 / 0x1FBC | unchanged (func_1514EA1C, [record](manual_batch_jump_tables.md)) |
| game_179F30 | 0x470 | 0x10 | 0x800A5E48 | pool (func_1514EECC) | `3E19999A 3F333333 3ECCCCCD 358637BD` ([record](game_179f30_float_constants.md); round-24) |
| game_981E0 | 0x0 | 0x44 | 0x80099C4C | table, sites 0x1A9C / 0x1AA4 | 17 words `1506C7E0` ... `1506C7FC` (func_1506C460; [record](game_981e0_constructor_literal_pool.md); continue unit 2026-12-02) |
| game_981E0 | 0x44 | 0x8 | 0x80099C90 | pool (func_1506C460) | `43360B61 4622F983` (182.04445, 10430.378; continue unit 2026-12-02) |
| game_981E0 | 0x4C | 0x40 | 0x80099C98 | table, sites 0x205C / 0x2064 | 16 words `1506CE24` ... `1506CDD8` (func_1506C460; continue unit 2026-12-02) |
| game_981E0 | 0x8C | 0x10 | 0x80099CD8 | pool (func_1506CE6C) | `43A18000 42652EE0 BE6EE632 3E083127` (323.0, 57.295776, -0.2333, 0.133; [record](game_981e0_constructor_literal_pool.md); continue unit 2026-12-02) |
| game_981E0 | 0x9C | 0x48 | 0x80099CE8 | table, sites 0x23CC / 0x23D4 | 18 words `1506D148` ... `1506D110` (func_1506CE6C; continue unit 2026-12-02) |
| game_981E0 | 0xE4 | 0x14 | 0x80099D30 | pool (func_1506CE6C) | `400CCCCD 40533333 4019999A 44144000 43360B61` (2.2, 3.3, 2.4, 593.0, 182.04445; continue unit 2026-12-02) |
| game_981E0 | 0xF8 | 0x38 | 0x80099D54 | table, sites 0x3170 / 0x3178 | 14 targets ([record](game_981e0_constructor_literal_pool.md)) |
| game_981E0 | 0x130 | 0x10C | 0x80099D8C | pool (func_1506DE84 .. func_1506F54C) | unchanged ([record](game_981e0_constructor_literal_pool.md)) |
| game_981E0 | 0x23C | 0x80 | 0x80099EAC | pool (func_15070898) | 32 words ([record](game_981e0_constructor_literal_pool.md)) |
| game_981E0 | 0x2BC | 0x18 | 0x80099F50 | table, sites 0x7E58 / 0x7E60 | 6 targets (func_15072B44; continue unit 2026-11-26) |
| game_981E0 | 0x2D4 | 0x12C | 0x80099F68 | table, sites 0x7EC0 / 0x7EC8 | 75 targets (func_15072B44; continue unit 2026-11-26) |
| game_49D30 | 0x0 | 0x4 | 0x800969C0 | pool (func_1501D044) | `4479C000` (999.0) |
| game_49D30 | 0x4 | 0x4 | 0x800969D0 | pool (func_1501F72C) | `3C23D70A` (0.01) |
| game_49D30 | 0x8 | 0xC | 0x800969E0 | pool (func_15020388) | `3C23D70A 3C23D70A 3C23D70A` (0.01 three times; [record](game_49d30_float_constants.md); continue unit 2026-12-02) |
| game_49D30 | 0x14 | 0x4 | 0x800969EC | pool (func_15020878) | `3C23D70A` (0.01; continue unit 2026-12-02) |
| game_49D30 | 0x18 | 0x10 | 0x800969F0 | pool (func_15020EC4) | `C61C3C00 3C23D70A 3C23D70A 3C23D70A` (-9999.0, then 0.01 three times; [record](game_49d30_float_constants.md); continue unit 2026-12-05) |
| game_49D30 | 0x28 | 0xC | 0x80096A00 | pool (func_1502178C) | `C61C3C00 C61C4000 3C23D70A` (-9999.0, -10000.0, 0.01: the hoisted fill/sentinel constants of the D5G match; `D_80096A0C` 182.04445 stays extern; continue unit 2026-11-30) |
| game_49D30 | 0x34 | 0x4 | 0x80096A14 | pool (func_15022024) | `C61C3C00` (-9999.0; round-24) |
| game_1865D0 | 0x0 | 0x20 | 0x800A63C4 | pool (func_15159C08) | 8 words ([record](game_1865d0_float_constants.md); round-23) |
| game_1865D0 | 0x20 | 0xC | 0x800A6414 | pool (func_1515AB88) | `3DA3D70A 3DCCCCCD 3E19999A` (unchanged) |
| game_197F20 | 0x0 | 0x80 | 0x800A6CD8 | table, sites 0xB4 / 0xBC | 32 words `jtbl_800A6CD8_game` `1516AB38` ... `1516B314` (func_1516AA70; [record](game_197f20_jump_table.md); continue unit 2026-12-05) |
| game_197F20 | 0x80 | 0x4 | 0x800A6D58 | pool (func_1516AA70) | `3EAAAAAB` (0.33333334; continue unit 2026-12-05) |
| game_197F20 | 0x84 | 0x28 | 0x800A6DBC | pool (func_1516CC58) | `3C23D70A 3C8EFA35 00000000` (0.01, 0.017453292, zero padding), `C0568000 00000000` (f64 -90.0), `3C8EFA35 40490FDB 3F933333 40490FDB 3F851EB8` (round-23; one range since continue unit 2026-12-05) |
| game_1F2730 | 0x0 | 0x8 | 0x800AAAB4 | pool (func_151C5280) | `3A83126F 3B5A740E` (0.001, 0.0033333334; round-25) |
| game_1F2730 | 0x8 | 0xC | 0x800AAACC | pool (func_151C577C) | `3DCCCCCD 3E25E354 3E45A1CB` (0.1, 0.162, 0.193) |
| game_1F2730 | 0x14 | 0x14 | 0x800AAADC | pool (func_151C577C) | `3DCCCCCD 3F2E978E BED2F1AB 3F736BE3 3A83126F` (0.1, 0.682, -0.412, 0.950865, 0.001) |
| game_90840 | 0x0 | 0xB8 | 0x800996D8 | table, sites 0x450 / 0x458 | 46 action targets |
| game_90840 | 0xB8 | 0x30 | 0x800997A0 | table, sites 0xF9C / 0xFA4 | 12 words `15064340` ... `15064668` (func_150642AC; [record](game_90840_jump_table.md); continue unit 2026-12-03) |
| game_90840 | 0xE8 | 0x98 | 0x800997E8 | pool (func_15064B94) | 38 words, 0x800997E8..0x8009987F (object offset 0xB8 before func_150642AC's table) |
| game_173D40 | 0x0 | 0x14 | 0x800A56D0 | pool (func_15146970 `const s32 ids[5]`) | `0000401D`..`00004021` ([record](game_173d40_switch_table.md); round-23) |
| game_173D40 | 0x14 | 0x24 | 0x800A56E4 | table, sites 0xFC / 0x104 | 9 targets (func_15146970; round-23) |
| game_173D40 | 0x38 | 0x18 | 0x800A5708 | pool (func_15146A98) | `3CCCCCCC 3CA30553 40FF3B65 BECE5605 3E916873 3F741BDA` |
| game_173D40 | 0x50 | 0x8 | 0x800A5728 | pool (func_15146D60) | `3C40C0C1 3F360B61` (0.011764706, 0.7111111) |
| game_173D40 | 0x58 | 0x18 | 0x800A573C | pool (func_15147318, func_15147478, func_151475D8) | `3BFC0FC1 3F360B61` ×3 |
| game_131F30 | 0x0 | 0xC | 0x800A23B4 | pool (func_151050B0) | `3D23D70B 3D8F5C29 3EA66667` (0.040000003, 0.07, 0.32500002) |
| game_131F30 | 0xC | 0x18 | 0x800A23EC | pool (func_151058B4) | `3AAA64C3 3AF9096B 40ECCCCC 4122147B 3FBE3540 C043126F` |
| game_111670 | 0x0 | 0x4 | 0x800A1060 | pool (func_150E42F8) | `C61C4000` (-10000.0) |
| game_111670 | 0x4 | 0x34 | 0x800A112C | pool (func_150E4E04, func_150E5558) | unchanged, 13 words ([record](game_111670_float_constants.md)) |
| game_16EE20 | 0x2BC | 0x4 | 0x800A56A0 | pool (func_1514470C); offset 0x2A4 until the [func_1514306C table](game_16ee20_source_select_table.md) | `40C90FDB` (6.2831855) |
| game_B4080 | 0x0 | 0x8 | 0x8009DA18 | pool (func_150896EC) | `3F91DE69 AD42C3CA` (f64 0.01745) |
| game_B4080 | 0x8 | 0x20 | 0x8009DA24 | table, sites 0x3028 / 0x3030 | unchanged |
| game_B4080 | 0x28 | 0x18 | 0x8009DA44 | pool (func_15089F9C) | `443B8000 455AC000 44BB8000 C9742400 BFC90FDB 40C90FDB` (round-24) |
| game_B4080 | 0x40 | 0x8 | 0x8009DA60 | pool (func_1508B9BC) | `3F4CCCCD 3B808081` (0.8, 0.003921569; nov14) |
| game_B4080 | 0x48 | 0xFC | 0x8009DA94 | table, sites 0x7B10 / 0x7B18 | unchanged |
| game_B4080 | 0x144 | 0xE4 | 0x8009DB90 | table, sites 0x7BD4 / 0x7BDC | unchanged |
| game_CDE80 | 0x0 | 0x4 | 0x8009F5A8 | pool (func_150A0D8C) | `3E4CCCCD` (0.2, [record](game_cde80_float_constant.md)) |
| game_CDE80 | 0x4 | 0x68 | 0x8009F5B0 | table, sites 0xD5C / 0xD64 | 26 words `jtbl_8009F5B0_game` `150A1740` ... `150A1B28` (func_150A11C4 zone kind; [record](game_cde80_jump_tables.md); continue unit 2026-12-05) |
| game_CDE80 | 0x6C | 0x28 | 0x8009F618 | table, sites 0xDB4 / 0xDBC | 10 words `jtbl_8009F618_game` `150A1798` ... `150A1A34` (func_150A11C4 zone mode; continue unit 2026-12-05) |
| game_CDE80 | 0x94 | 0x4 | 0x8009F640 | pool (func_150A11C4) | `43360B61` (182.04445; continue unit 2026-12-05) |
| game_CDE80 | 0x98 | 0x2C | 0x8009F648 | table, sites 0x1C30 / 0x1C38 (func_150A25D4, continue unit 2026-11-30) | 11 entries (object offset 0x4 before func_150A11C4's tables) |
| game_BC510 | 0x0 | 0x18 | 0x8009DD04 | pool (func_1508F0D4) | `3F59999A BDCCCCCD 3C23D70A 3DCCCCCD 3CF5C28F 3CF5C28F` (0.85, -0.1, 0.01, 0.1, 0.03 x2) |
| game_BC510 | 0x18 | 0x8 | 0x8009DD20 | pool (func_15090630) | `BE4CCCCD 3E4CCCCD` (-0.2, 0.2; [record](game_bc510_float_constants.md)) |
| game_BC510 | 0x20 | 0xC | 0x8009DD40 | pool (func_150911F4) | `4081999A 4426C000 C4D08000` (4.05, 667.0, -1668.0) |
| game_11D830 | 0x0 | 0x4 | 0x800A1854 | pool (func_150F0A24) | `416E147B` (14.88) |
| game_11D830 | 0x4 | 0x20 | 0x800A1878 | pool (func_150F1170) | `3DDF3B65 3E916873 3F7C82E0 3F83D19A 3EAA7EFA 3F039581 3F27EF9E 44008000` |
| game_1E73B0 | 0x0 | 0x48 | 0x800AA718 | pool (func_151BB61C `const` arrays) | `4 4 7 8 18 19 1D 1E 20`, `3F800000 3F800000 3E19999A 3E19999A 3F800000 3F800000 3DC6A7F0 3F800000 3E4CCCCD` |
| game_1E73B0 | 0x48 | 0x24 | 0x800AA7BC | pool (func_151BA518) | `44184000 43878000 3F44DD30 BE2D0E57 3F333333 3A83126F 46E18000 C6618000 3F0D0E56` ([record](game_1e73b0_float_constants.md); continue unit 2026-12-05) |
| game_1E73B0 | 0x6C | 0x4 | 0x800AA7F4 | pool (func_151BB61C) | `3CA3D70B` (0.020000001; `.rodata.1e73b0_48` before func_151BA518's pool) |
| game_13D350 | 0x0 | 0x108 | 0x800A2E00 | table (func_151108C4, HI16/LO16 at .text 0xA48/0xA50) | 66 words ([record](game_13d350_jump_table.md)) |
| game_13D350 | 0x108 | 0x18 | 0x800A2F08 | pool (func_151108C4) | `C4898000 C4CE4000 455A7000 458F1000 44984000 44ED8000` |
| game_13D350 | 0x120 | 0xC | 0x800A2F24 | pool (func_15111858) | `3C23D70A 393702D3 3C8EFA35` ([record](game_13d350_float_constants.md)) |
| game_209B50 | 0x0 | 0x18 | 0x800AB500 | pool (func_151DC97C `const` tables) | `EFE0CD9E 9CA09E9C A0000000 3030309A 69D2D583 91000000` |
| game_209B50 | 0x18 | 0xC | 0x800AB538 | pool (func_151DC97C) | `43C98000 3E439582 3E1A9FBF` (403.0, 0.19100001, 0.15100001) |
| game_177B50 | 0x0 | 0x1C | 0x800A57B0 | pool (func_1514AB5C) | `3D3851EC 3F333333 41B4CCCD 415C9375 4267E042 422ADB23 42ED86A8` |
| game_177B50 | 0x1C | 0x80 | 0x800A5808 | pool (func_1514B034, func_1514B364, func_1514B8E4) | 11 + 11 + 10 words ([record](game_177b50_float_constants.md); merged round-23) |
| effects_sight | 0x0 | 0x24 | 0x800AAC58 | pool (func_151C899C, func_151C8FCC) | `43F58000 3D77CED9 3D563886 3F32B021 BEE3D70B 3EE1CAC1` (491.0, 0.0605, 0.0523, 0.698, -0.44500002, 0.441; round-23) then `41F0CCCD 3E99999A 358637BD` (30.1, 0.3, 0.000001; round-29) |
| effects_sight | 0x24 | 0xCC | 0x800AADBC | table, sites 0x2A84 / 0x2A8C | func_151C9BA0 cases 9..0x3B ([record](effects_sight_float_constant.md); round-23) |
| effects_sight | 0xF0 | 0xC | 0x800AAE9C | pool (func_151CB110) | `3F2B580B 3DAAAAAB 3DAAAAAB` (0.66931218, 0.083333336, 0.083333336; [record](effects_sight_float_constant.md); continue unit 2026-12-02) |
| effects_sight | 0xFC | 0x4 | 0x800AAEBC | pool (func_151CBC60) | `3CEA0EA1` (0.028571429) |
| game_1E37D0 | 0x0 | 0x4 | 0x800AA470 | pool (func_151B6420) | `3EFCED92` (0.49400002; [record](game_1e37d0_float_constant.md)) |
| game_1E37D0 | 0x4 | 0x4 | 0x800AA484 | pool (func_151B7998) | `4495C000` (1198.0; round-29) |
| game_1AC2F0 | 0x0 | 0xC | 0x800A7280 | pool (func_1517F814) | `461C4000 C61C4000 C61C4000` (10000.0, -10000.0, -10000.0; [record](game_1ac2f0_float_constants.md)) |
| game_1AC2F0 | 0xC | 0x18 | 0x800A7294 | pool (func_151814FC) | `3F666666 3C23D70A 3C1374BC 3B83126F 3D4CCCCD BC1374BC` (0.9, 0.01, 0.009, 0.004, 0.05, -0.009) |
| game_1BB950 | 0x0 | 0x8 | 0x800A7B60 | pool (func_1518E73C) | `3FC90FDB 4222F983` (1.5707964, 40.743664; [record](game_1bb950_float_constants.md); continue unit 2026-12-02) |
| game_19F150 | 0x0 | 0x144 | 0x800A7000 | table, sites 0x6F8 / 0x700 | 81 words `jtbl_800A7000_game` (func_151720C4; [record](game_19f150_jump_table.md); continue unit 2026-12-02) |
| game_1A5C00 | 0x0 | 0x4 | 0x800A71E4 | pool (func_151787AC) | `451C4000` (2500.0; [record](game_1a5c00_float_constant.md); continue unit 2026-12-02) |
| game_1BDC20 | 0x0 | 0x4 | 0x800A8014 | pool (func_15190898) | `3E4CCCCD` (0.2; [record](game_1bdc20_float_constant.md); continue unit 2026-12-03) |
| pipeexplode | 0x0 | 0x4 | 0x8009FB5C | pool (func_150B2740) | `3C1D89D9` (0.009615385 = 1/104; [record](pipeexplode_float_constant.md); continue unit 2026-12-03) |
| game_CCD00 | 0x0 | 0x5C | 0x8009F4A4 | table, sites 0x24 / 0x2C | 23 words `1509F908` ... `1509FDD0` (func_1509F850; [record](game_ccd00_jump_table.md); continue unit 2026-12-02) |
| game_CCD00 | 0x5C | 0x50 | 0x8009F500 | table, sites 0x5DC / 0x5E4 | unchanged (func_1509FE0C) |
| game_CA630 | 0x0 | 0x4 | 0x8009F0D0 | pool (func_1509D180) | `00000000` (`const u8 slots[] = {0}` template and three zero bytes; [record](game_ca630_jump_table.md); continue unit 2026-12-02) |
| game_CA630 | 0x4 | 0xD0 | 0x8009F0D4 | table, sites 0x20 / 0x28 | 52 words `1509D508` ... `1509D1B4` (func_1509D180; continue unit 2026-12-02) |
| game_CA630 | 0xD4 | 0xA0 | 0x8009F1AC | table, sites 0x61C / 0x624 | unchanged (func_1509D780) |
| game_CA630 | 0x174 | 0xA8 | 0x8009F24C | table, sites 0x79C / 0x7A4 | unchanged (func_1509D8FC) |
| game_36680 | 0x0 | 0x4 | 0x80095B70 | pool (func_1500A2AC) | `02030405` (`const u8 indices[] = { 2, 3, 4, 5 }` template; [record](game_36680_jump_table.md); continue unit 2026-12-03) |
| game_36680 | 0x4 | 0x4 | 0x80095B74 | pool (lightSpawnFlash) | `00010000` (`const u8 indices[] = { 0, 1 }` template and two zero bytes) |
| game_36680 | 0x8 | 0x40 | 0x80095B78 | table, sites 0x1AC / 0x1B4 | unchanged (func_15009334; object offset 0 before the templates) |
| game_1FC830 | 0x0 | 0x3C | 0x800AB06C | pool (func_151D09A8) | 15 words `443B8000` ... `3D4CCCCC` (750.0 ... 0.049999997; [record](game_1fc830_float_constants.md); continue unit 2026-12-02) |
| game_F5D80 | 0x0 | 0xC | 0x800A05A0 | pool (func_150CA150) | `41AE6667 422CCCCD 38A7C5AC` (21.8, 43.2, 8e-05; [record](game_f5d80_float_constants.md); continue unit 2026-12-03) |
| game_105FC0 | 0x0 | 0x78 | 0x800A0B68 | pool (func_150D942C, func_150DA67C) | 30 words `44956000` ... `3DD4FDF4` ([record](game_105fc0_float_constants.md); continue unit 2026-12-03) |
| game_157840 | 0x0 | 0x24 | 0x800A3650 | pool (func_1512A390) | `C61C4000` x5 `461C4000 C61C4000 C61C4000 3F59999A` ([record](game_157840_float_constant.md); continue unit 2026-12-03) |
| game_157840 | 0x24 | 0x4 | 0x800A3678 | pool (func_1512B1B8) | `3D4CCCCD` (0.05; [record](game_157840_float_constant.md)) |
| game_F9430 | 0x0 | 0x8 | 0x800A06C4 | pool (func_150CBF80) | `415E6667 428D3333` (13.900001, 70.6; [record](game_f9430_float_constants.md); continue unit 2026-12-03) |
| game_F9430 | 0x8 | 0xC | 0x800A06D0 | pool (func_150CC6B8) | `3DCCCCCD 3F851EB8 3F66A7F0` (0.1, 1.04, 0.901; unchanged) |
| game_58F80 | 0x0 | 0x100 | 0x80096DF8 | table, sites 0x2068 / 0x2070 | unchanged (func_1502DB20) |
| game_58F80 | 0x100 | 0x18 | 0x80096F04 | table, sites 0x3040 / 0x3048 | `1502EB24 1502EB24 1502EB8C 1502EB5C 1502EBB0 1502EBFC` (func_1502EAFC) |
| game_58F80 | 0x118 | 0x1C | 0x80096F1C | table, sites 0x3180 / 0x3188 | `1502EC64 1502ED04 1502ED04 1502ED3C 1502ED3C 1502EE24 1502EE24` (func_1502EC34; round-29) |
| game_58F80 | 0x134 | 0x8 | 0x80096F38 | literals | `40233333 3CC90FDB` = 2.55f, 0.024543693f (func_1502EC34; round-29) |
| game_1483E0 | 0x0 | 0x20 | 0x800A3198 | table, sites 0x278 / 0x280 | unchanged (func_1511B07C, [record](game_1483e0_mover_jump_table.md)) |
| game_1483E0 | 0x20 | 0x4 | 0x800A31CC | pool (func_1511B7D4) | `3C8EFA35` (0.017453292; [record](game_1483e0_float_constants.md); continue unit 2026-12-05) |
| game_1483E0 | 0x24 | 0x8 | 0x800A3200 | pool (func_1511CB44) | `3F4F5C29 463B8000` (0.81, 12000.0; continue unit 2026-12-05) |
| game_1483E0 | 0x2C | 0xD8 | 0x800A3218 | table, sites 0x2EAC / 0x2EB4 | unchanged (func_1511DD98 sound events; object offset 0x20 before the literals) |
| game_144C70 | 0x0 | 0x104 | 0x800A3004 | table, sites 0x7C8 / 0x7D0 | 65 words `jtbl_800A3004_game` `15117F9C` ... `151180F0` (func_15117F3C; [record](game_144c70_float_constant.md); continue unit 2026-12-05) |
| game_144C70 | 0x104 | 0x4 | 0x800A315C | pool (func_151196D4) | `4222F983` (40.743664; unchanged, object offset 0 before the table) |
| game_1ED0F0 | 0x0 | 0x4 | 0x800AA9A4 | pool (func_151C0698) | `3D408313` (0.047000002; [record](game_1ed0f0_float_constant.md); continue unit 2026-12-05) |
| game_1ED0F0 | 0x4 | 0x4 | 0x800AA9C4 | pool (func_151C1D5C) | `3DCCCCCD` (0.1; unchanged, object offset 0 before func_151C0698's literal) |
| game_1B1600 | 0x0 | 0x28 | 0x800A7350 | pool (func_15184368) | 10 words `459C4000` ... `3CA3D70A` (5000.0 ... 0.02; [record](game_1b1600_float_constants.md); continue unit 2026-12-05) |
| game_156160 | 0x0 | 0x8 | 0x800A35D0 | pool (func_15128CB0) | `4479C000 3C8EFA35` (999.0, 0.017453292; [record](game_156160_float_constants.md); continue unit 2026-12-05) |
| game_156160 | 0x8 | 0x28 | 0x800A35D8 | table, sites 0x15C / 0x164 | 10 words `jtbl_800A35D8_game` `151297C8` ... `15129414` (func_15128CB0) |
| game_156160 | 0x30 | 0x4 | 0x800A3600 | pool (func_15128CB0) | `C61C4000` (-10000.0) |
| game_156160 | 0x34 | 0x10 | 0x800A3610 | pool (func_151298C0, func_15129934) | `3C360B61 3F99999A C61C4000 C61C4000` (1/90, 1.2, -10000.0 x2; replaces the whole-object section at 0x800A3614) |

The blood table hashes are SHA-256
`d321edfcf0ef657c343364be6b03428e24a84df3a377f3acee9bfa8fee19b509` and
`5147d2f64bc55d8d1c9690a7373e01ce362d5350f5b0823d7a904542926188c3`.
The [blood switch record](game_blood_jump_tables.md) describes those tables.
The 0x204/0x5C split follows its 0x81 and 0x17 entry counts. Both tables
keep their runtime addresses.

- **game_83300:** The [existing constant record](game_83300_float_constants.md)
  covers the first pool. The second pool comes from `initial = -10000.0f` and
  the 3.3f store in `func_1505F188`, loaded at text offsets 0x9368/0x936C and
  0x9380/0x9394. The words between the pools (0x800994E8..0x8009962B) belong
  to other functions and keep their extern symbols. The object `.rodata` is
  0x20 bytes: 0x14 of payload and 12 zero alignment bytes, which the splitter
  checks. The former 0xC payload-size symbol is gone; the first pool section
  is now exactly 0xC.
  `func_150623F4` adds a third pool: it compares squared distances with
  `20000.0f` inside a loop, and the reference loads the word once into
  callee-saved `$fs1` (`lui`/`lwc1` at `1506262C`/`15062644`). With
  `extern f32 D_80099694` IDO keeps the address in an s-register and reloads
  the value every iteration; as a literal the function is `CURRENT (0)`. The
  ROM word at 0x80099694 is `469C4000`. The literal follows the two earlier
  pools at object offset 0x14, so the object `.rodata` stays 0x20 bytes: 0x18
  of payload and 8 zero alignment bytes. The words between
  (0x80099634..0x80099693) keep their extern symbols.
- **blood:** `func_1513A48C` loads 0.07, -1.004, 0.254 and 23.446 from text
  offsets 0x6420..0x64A0. `func_1513A5E0` loads 0.0201, -0.43, 0.272 and
  20.187 from 0x657C..0x65EC, after its `scale` (4.0f, a `lui` immediate) and
  `repeated` (0.0201f) locals were replaced with literals. The two pools are
  adjacent in ROM and in the object, so they form one 0x20 range. The object
  `.rodata` is exactly 0x280 bytes.
  Round-23: the blood-burst emitters `func_15139D74` and `func_1513A6E0` each
  load `0.64900005f`, `-0.708f`, `0.208f`, `6.12f`, `-15.373001f` and
  `30.746002f` (first-use order, one word each); the checksum-validated ROM
  holds `3F2624DE BF353F7D 3E54FDF4 40C3D70A C175F7D0 41F5F7D0` at both
  0x800A4920..0x800A4937 and 0x800A4970..0x800A4987, and no other reference
  function reads them. The words 0x800A4938..0x800A494F stay extern reads of
  the matched `func_1513A24C`, so the pools are three ranges in text order:
  `.rodata.blood_47c` (0x18 at 0x800A4920), the existing spray pool renamed
  `.rodata.blood_494` (0x20, runtime address 0x800A4950 unchanged) and
  `.rodata.blood_4b4` (0x18 at 0x800A4970). The object `.rodata` is 0x4D0
  bytes: 0x4CC of payload and 4 zero alignment bytes. `Blood1380B4State`
  gains named `field_3B`, `field_14C` and `field_150` members in its padding
  (size and other offsets unchanged), and `func_1513A5E0` takes its second
  argument as `u8` (definition and prototype), which both emitters pass and
  which keeps that function at `CURRENT (0)`.
  Later in round-23 the remaining blood emitters joined, and contiguous ROM
  pools were merged into single ranges (the ranges above are the final
  layout; the object `.rodata` is exactly 0x5B0 bytes with no alignment tail):
  `func_15139768` (proto `arg4` now `u8`) loads `0.117000006f`,
  `-0.19700001f`, `0.64900005f`, `-15.373001f`, `30.746002f`, `6.12f`,
  `0.208f` and `-0.708f` from 0x800A4900..0x800A491F, directly before the
  `func_15139D74` words, so both form `.rodata.blood_504`. `func_1513ABB8`
  (proto `arg4` now `u8`) and `func_1513B0F8` load the same six burst words
  as `func_1513A6E0` from 0x800A4988..0x800A499F and 0x800A49A0..0x800A49B7,
  extending the spray pool to `.rodata.blood_53c` (0x68 at 0x800A4950).
  `func_1513B0F8` reuses `BloodParticlePacket` (its probe-local burst struct
  had the same 0x7C layout). `func_15138E98` (proto `u8` `arg2`/`arg4`) loads
  `3F2624DE C175F7D0 41F5F7D0 40C3D70A 3E54FDF4 BF353F7D 3F2624DE 40E4CCCC
  412E3D70 4240A1CB C1C0A1CB 3EA56042 BFB5E355` from 0x800A48C4..0x800A48F7;
  0x800A48F8..0x800A48FF stay extern reads of the raw `func_15139578`, so it is
  its own range. `func_151356D4` loads `0.001f` ×4, `0.0001f` ×2, `1300.0f`
  and `0.001f` (`3A83126F` ×4, `38D1B717` ×2, `44A28000`, `3A83126F`) from
  0x800A45B8..0x800A45D7, and `func_15135DD0` (`u8` colour arguments in the
  `func_151DB5D0`, `func_151DA6F8` and `func_151D9014` prototypes) loads
  `C61C4000 461C4000 3A83126F 3F8147AE 3D27EF9E 3A83126F 441A8000 3F81A9FC
  40866667 3FF33333 3A83126F 3E16872B BE9A9FBF` from the adjacent
  0x800A45D8..0x800A460B; 0x800A45B0..0x800A45B7 stay extern reads. The two
  table ranges follow: the 0x800A4650 and 0x800A4874 tables
  moved to object offsets 0x2B4 and 0x480 with their runtime addresses and
  HI16/LO16 sites unchanged.
  Continue unit 2026-11-30: `func_15136404` (blood decal scatter) loads
  `40490FDB 43988000 358637BD 459C4000` (`3.1415927f`, `305.0f`, `1e-6f`,
  `5000.0f`) from 0x800A460C..0x800A461B, directly after the `func_15135DD0`
  words, in load order; `5000.0f` is hoisted into `$f28` out of the loop, which
  an extern load cannot reproduce, and the other three join it so the function's
  pool stays one range. It becomes `.rodata.blood_2b4` (0x10 at 0x800A460C); the
  later ranges move to object offsets 0x2C4, 0x490, 0x4E0, 0x514 and 0x54C with
  their runtime addresses and HI16/LO16 sites unchanged, and the object
  `.rodata` is 0x5C0 bytes (payload 0x5B4).
  Same unit: `func_15136F50` loads seven literals in first-use order from
  0x800A4634..0x800A464F (`0.0929f`, `0.0643f`, `1.033618f`, `0.959544f`,
  `1.3000001f`, `1.9f`, `1999.0f`; reloaded each iteration, so literals), now
  `.rodata.blood_2c4` (0x1C at 0x800A4634); the later ranges move to object
  offsets 0x2E0, 0x4AC, 0x4FC, 0x530 and 0x568 with runtime addresses and sites
  unchanged; the object `.rodata` is 0x5D0 bytes.
- **game_1C1150:** `func_15194408` adds a five-case switch. The raw dispatch
  loads `jtbl_800A8280_game` at 0x1519442C/0x15194434 (text offsets
  0x78C/0x794). All five entries are 0x15194440, the shared spawn block. Its
  literals are loaded at 0x7F4/0x800, 0x804/0x808 and 0x830/0x838. The
  `func_15194794` table keeps 0x800A82BC, but its object offset moves from
  0x28 to 0x48. Its LO16 addend, base symbol and section names now use 0x48.
  The object `.rodata` is 0x60 bytes: 0x5C of payload and 4 zero alignment
  bytes.

- **game_16EE20:** `func_1514470C` case 1 multiplies two random values by
  `6.2831855f`. The reference loads the word once (HI16/LO16 at unit text
  offsets 0x3068/0x306C) and uses it for both products. With
  `extern f32 D_800A56A0` the function scores CURRENT 80 (the constant and
  `radiusX` swap `$f2`/`$f16`); as a literal it is `CURRENT (0)`. The literal
  follows the five reviewed tables in the object, at offset 0x2A4, and the
  object `.rodata` stays 0x2B0 bytes: 0x2A8 of payload and 8 zero alignment
  bytes. The neighbouring words 0x800A5694..0x800A569F and 0x800A56A4 are read
  by other members through externs and are not part of this range.
- **game_64120:** `func_1503B708` fills six vectors with `-99999.0f`
  (one load, text offset of the pair inside the function at +0xC/+0x10). The
  [existing constant record](game_64120_float_constant.md) covers the first
  word. The words 0x8009864C..0x800986EB belong to unmatched functions and
  keep their extern symbols. The object `.rodata` is 0x10 bytes: 8 of
  payload and 8 zero alignment bytes.
- **game_197F20 (round-23):** `func_1516CC58` loads `0.01f`, `0.017453292f`, the double
  `-90.0`, then `0.017453292f`, `3.1415927f`, `1.15f`, `3.1415927f` and `1.04f` in first-use
  order. The checksum-validated ROM holds them at 0x800A6DBC..0x800A6DE3, with the double at the
  8-aligned 0x800A6DC8 after a zero padding word at 0x800A6DC4; no other reference function reads
  these words. In the object the double falls at 8-aligned offset 0x8 directly after the two
  floats, so the pool is split around the ROM padding word: 0x8 bytes at 0x800A6DBC and 0x1C bytes
  at 0x800A6DC8. 0x800A6DB8 and 0x800A6DE4.. stay extern reads of the raw `func_1516B6BC` and
  `func_1516D0CC`. The unit had no rodata mapping; `game_197F20.o` joined
  `GAME_SPLIT_RODATA_OBJS`. The object `.rodata` is 0x30 bytes: 0x24 of payload and 12 zero
  alignment bytes.
  Matching `func_1516AA70` (continue unit 2026-12-05) puts its 32-word state table and its
  `0.33333334f` literal first ([record](game_197f20_jump_table.md)): the object `.rodata` is
  0xB0 bytes, the two floats move to 0x84/0x88 and IDO pads the double to 0x90, so the object's
  padding word now lies on the ROM's 0x800A6DC4 and the pool is one range, `.rodata.197f20_84`
  (0x28 at 0x800A6DBC, base `ADDR - 0x84`), replacing `.rodata.197f20_0` and `.rodata.197f20_8`.
- **game_39750 (round-25):** the round-23 split (`.rodata.39750_0` and
  `.rodata.39750_1c`) is retired. Once `func_1500C2F0`, `func_1500C8D0` and
  `func_1500DE88` use literals, the unit's object `.rodata` is the whole ROM
  range 0x800960F0..0x800961C3 in order, so it is mapped as one INFO section
  ([record](game_39750_float_constants.md)).
- **game_1FA770 (continue unit 2026-12-03):** the split (`.rodata.1fa770_0`
  and `.rodata.1fa770_8`) is retired. Once `func_151CD7BC` uses literals, the
  unit's object `.rodata` is the whole ROM range 0x800AAFC0..0x800AAFEF in
  order, so it is mapped as one INFO section
  ([record](game_1fa770_float_constants.md)).
- **game_49D30:** `func_1501F72C` scales its key time by `0.01f` once before
  its binary search loop. As an `extern` IDO reloads it inside the loop; as a
  literal it is hoisted and the function matches. The checksum-validated ROM
  holds `3C23D70A` at 0x800969D0 (HI16/LO16 at raw 0x1501F988/0x1501F990).
  The [existing constant record](game_49d30_float_constants.md) covers the
  first word. The words 0x800969C4..0x800969CF belong to the unmatched
  `func_1501EA18` and `func_1501EC38` and keep their extern symbols. The
  object `.rodata` is 0x10 bytes: 8 of payload and 8 zero alignment bytes.
  Round-24: `func_15022024` compares two selection values with the `-9999.0f`
  "unset" sentinel. The raw function loads it once from 0x80096A14 (ROM
  `C61C3C00`, HI16/LO16 at raw 0x150220E0/0x150220E4) and reuses it for
  both comparisons; as a literal the function matches (CURRENT 2593 with the
  extern). The word lands at object offset 0x8, so the unit gains a third
  sub-pool `.rodata.49d30_8` at 0x80096A14. The words 0x800969D4..0x80096A10
  and 0x80096A18.. stay extern reads of other members. The object `.rodata`
  is still 0x10 bytes, now 0xC of payload and 4 zero alignment bytes.
- **game_1F2730:** `func_151C577C` hoists eight literals out of loops that
  contain calls; as `extern` symbols IDO reloads them and the function does
  not match. The checksum-validated ROM holds the nine words `3DCCCCCD
  3E25E354 3E45A1CB 3DCCCCCD 3DCCCCCD 3F2E978E BED2F1AB 3F736BE3 3A83126F` at
  0x800AAACC..0x800AAAEF. The raw code loads every word except 0x800AAAD8
  (HI16/LO16 pairs in `asm/nonmatchings/game_1F2730/func_151C577C.s`); no
  function in any unit references 0x800AAAD8. Its value (0.1f) and position
  inside the function's first-use order suggest a literal of the original
  source whose use IDO removed, but no C form tried reproduces it, so the
  object pool has eight words and is split around it: 0xC bytes at 0x800AAACC
  and 0x14 bytes at 0x800AAADC. The unowned ROM word is supplied by the
  original data archive. The object `.rodata` is exactly 0x20 bytes. The
  matched `func_151C5E74` keeps CURRENT (0) after `func_151D9014`'s local
  prototype took a `u8` 15th parameter (it already passes a `u8` there).
  Round-25: `func_151C5280` scales a direction by `0.001f` and passes the
  reciprocal `0.0033333334f` to `func_151C229C`. The raw function loads them
  from 0x800AAAB4 and 0x800AAAB8 (ROM `3A83126F 3B5A740E`); with extern
  symbols the candidate scored CURRENT 441, with literals CURRENT (0). It is
  the first function in the unit, so its words take object offsets 0 and 4
  and the unit gains a new first sub-pool `.rodata.1f2730_0` at 0x800AAAB4;
  the `func_151C577C` ranges move to object offsets 0x8 and 0x14
  (`.rodata.1f2730_8`, `.rodata.1f2730_14`) with unchanged runtime addresses.
  The words 0x800AAABC..0x800AAAC8 stay extern reads of the matched
  `func_151C5588`, and 0x800AAAB0 is not read by this unit. The object
  `.rodata` is now 0x30 bytes: 0x28 of payload and 8 zero alignment bytes.
- **game_90840:** `func_15064B94` loads 38 literals (0.4, 0.6, 2.6, 0.3,
  0.2 and 0.65, each use its own word, as IDO emits them) from
  0x800997E8..0x8009987F in first-use order; the full 0x98-byte range was
  compared with the checksum-validated ROM by `verify_game_rodata.py`. The
  [action table](game_90840_jump_table.md) keeps 0x800996D8 and object offset
  0; its HI16/LO16 sites are text offsets 0x450/0x458 in `func_150636F0`.
  Matching `func_150642AC` (continue unit 2026-12-03) adds its 0x30-byte
  switch table at 0x800997A0 as object offset 0xB8, so the pool moves to
  object offset 0xE8 (`.rodata.90840_e8`) at the same address. The words
  0x80099790..0x8009979F and 0x800997D0..0x800997E7 stay extern reads. The
  object `.rodata` is exactly 0x180 bytes.

- **game_131F30:** `func_151058B4` loads 0.0013, 0.0018999999, 7.3999996,
  10.13, 1.4860001 and -3.048 (written `+ -3.048f`) from 0x800A23EC..0x800A2403
  in first-use order; the checksum-validated ROM holds exactly those words and
  no other reference function reads them. The words 0x800A23C0..0x800A23EB stay
  extern symbols of the matched `func_1510558C`, so the unit's earlier
  `func_151050B0` pool at 0x800A23B4 and the new pool are two ranges. The
  object `.rodata` is 0x30 bytes: 0x24 of payload and 0xC zero alignment bytes.

- **game_173D40:** Six effect emitters matched once their `void *volatile`
  parameter hack became an early `return` on `arg0->0x1D4 == 0` (the raw
  reloads `arg0` from its home for the call argument because the test and
  the call sit in different blocks) and their extern floats became literals.
  `func_15146A98` loads 0.024999999, 0.0199, 7.9760003, -0.40300003, 0.284
  and 0.95355; `func_15146D60` loads 0.011764706 and 0.7111111; the three
  `func_15141F78` emitters each load 0.0076923077 and 0.7111111.
  `func_15147040` uses only `lui` immediates. The words 0x800A5720..0x800A5727
  and 0x800A5730..0x800A573B stay extern symbols of the matched
  `func_15146BF8` and `func_151470FC`, so the pools are three ranges. The
  object `.rodata` is 0x40 bytes: 0x38 of payload and 8 zero alignment bytes.

- **game_B4080:** `func_150896EC` converts a rail angle from degrees with the
  double literal `0.01745` inside a loop. As an `extern` IDO reloads it every
  iteration (CURRENT 1405); as a literal it is hoisted and the function
  matches. The checksum-validated ROM holds `3F91DE69 AD42C3CA` (exactly the
  double 0.01745, not pi/180) at 0x8009DA18, the 8-aligned word pair after
  this function's 999.0f (0x8009DA0C), 0.017f (0x8009DA10) and a padding word
  (0x8009DA14). The two floats stay extern symbols; the match is identical
  either way, and as literals the padding word would misplace the double in
  the object. The literal load (HI16/LO16 at text offsets 0x2D4C/0x2D54 of the
  integrated object) precedes the first table dispatch (0x3028), so the pool is
  object offset 0 and the three tables move from 0/0x20/0x11C to
  0x8/0x28/0x124. Their runtime addresses and dispatch sites are unchanged;
  base symbols, section names and `config/data/us.json` sections follow the
  new offsets. The object `.rodata` is 0x210 bytes: 0x208 of payload and 8
  zero alignment bytes.

- **game_B4080 (nov14):** `func_1508B9BC` scores route weights with `0.8f` and `1/255`
  (`0.003921569f`). Its HI16/LO16 pairs address 0x8009DA60/0x8009DA64, which hold
  `3F4CCCCD 3B808081`; the deferred body scored CURRENT 3260 with externs and is
  `CURRENT (0)` with literals. They follow the 0x8009DA24 table in object order, so the
  layout gains a `(0x28, 0x8)` pool and the two later tables move to object offsets 0x30
  and 0x12C (`.rodata.b4080_30`, `.rodata.b4080_12c`); their runtime addresses and HI16/LO16
  sites are unchanged. 0x8009DA44..0x8009DA5F and 0x8009DA68.. stay extern reads.
- **game_B4080 (round-24):** `func_15089F9C` scores candidates by distance. It loads
  `750.0f`, `3500.0f` and `1500.0f` (distance bounds), `-1000000.0f` (initial best
  score), `-1.5707964f` (-pi/2) and `6.2831855f` (2pi) from 0x8009DA44..0x8009DA5B,
  which hold `443B8000 455AC000 44BB8000 C9742400 BFC90FDB 40C90FDB`; the deferred
  body scored CURRENT 1261 with externs and is `CURRENT (0)` with literals. The
  function precedes `func_1508B9BC`, so the words open a new `(0x28, 0x18)` pool
  right after the 0x8009DA24 table, contiguous with it in ROM. The later ranges move
  to object offsets 0x40, 0x48 and 0x144 (`.rodata.b4080_40`, `.rodata.b4080_48`,
  `.rodata.b4080_144`) with unchanged runtime addresses and HI16/LO16 sites. The
  object `.rodata` is now 0x230 bytes: 0x228 of payload and 8 zero alignment bytes.
  0x8009DA5C (`4CBEBC20`, read by another member) stays an extern read.
- **game_11D830:** `func_150F1170` loads 0.109000005, 0.284, 0.986372,
  1.029834, 0.333, 0.514, 0.656 and 514.0 (each checked bit-for-bit against
  the ROM; `0.109f` would round to `3DDF3B64`) from 0x800A1878..0x800A1897 in
  first-use order. The [existing constant record](game_11d830_float_constant.md)
  covers the first pool. The words 0x800A1858..0x800A1877 belong to other
  functions and keep their extern symbols, so the unit's single `.rodata`
  placement became two ranges and `game_11D830.o` joined
  `GAME_SPLIT_RODATA_OBJS`; the former payload-size symbol is gone. The object
  `.rodata` is 0x30 bytes: 0x24 of payload and 12 zero alignment bytes.

- **game_1E73B0:** `func_151BB61C` passes two nine-element tables to
  `func_15151D6C`: `const s32 indices[9]` (4, 4, 7, 8, 24, 25, 29, 30, 32) and
  `const f32 factors[9]` (1.0, 1.0, 0.15, 0.15, 1.0, 1.0, 0.097, 1.0, 0.2).
  IDO emits them as `.rodata` in declaration order, matching the
  checksum-validated ROM words at 0x800AA718..0x800AA75F. It also loads
  `0.020000001f` once and uses it twice (as an extern IDO reloads it). That
  word sits at 0x800AA7F4 between this function's other float constants,
  which stay extern symbols because each is used once and compiles the same
  either way. The unit had no rodata mapping; it is now a split object with
  two ranges. The object `.rodata` is 0x50 bytes: 0x4C of payload and 4 zero
  alignment bytes; the HI16/LO16 sites are standalone text offsets
  0x394/0x398, 0x3B0/0x3B4 and 0x3E4/0x3E8.
  Matching `func_151BA518` (continue unit 2026-12-05) puts its nine-word pool
  0x800AA7BC..0x800AA7DF ([record](game_1e73b0_float_constants.md)) at object
  offset 0x48, between the `const` arrays and the `0.020000001f`:
  `.rodata.1e73b0_48` becomes that pool (0x24 at 0x800AA7BC) and the
  `0.020000001f` moves to `.rodata.1e73b0_6c` (0x4 at 0x800AA7F4, base
  `ADDR - 0x6C`). The object `.rodata` is 0x70 bytes with no alignment bytes;
  in the full object `func_151BB61C`'s sites are `.text` 0x1A14/0x1A18,
  0x1A30/0x1A34 and 0x1A64/0x1A68.

- **game_209B50:** `func_151DC97C` picks spark colours from two block-scope
  `const u8 [3][3]` tables (EF E0 CD / 9E 9C A0 / 9E 9C A0 and 30 30 30 /
  9A 69 D2 / D5 83 91). IDO pads each 9-byte table to a word, giving exactly
  the ROM words at 0x800AB500..0x800AB517 including their zero tails. Its
  loop-hoisted `403.0f`, `0.19100001f` and `0.15100001f` must be literals and
  sit at 0x800AB538..0x800AB543. The words between (0x800AB518..0x800AB537)
  belong to the unmatched `func_151DC6A0` and to this function's once-used
  floats, which stay extern symbols. The unit had no rodata mapping; it is now
  a split object with two ranges. The object `.rodata` is 0x30 bytes: 0x24 of
  payload and 12 zero alignment bytes.

`config/data/us.json` records one owner per address and input-section pair.
These units are now split objects, so `finish` compares their own rodata
symbolically, as it already does for the other split units. The integrated
build's ROM comparison and `verify_game_rodata.py` still cover every linked
byte.

- **game_1AC2F0:** `func_151814FC` updates per-player fade levels. It keeps
  `0.9f` and `0.01f` in saved float registers across its loop (`$f26`/`$f24`,
  beside `1.0f` and `0.0f`). An `extern f32` would be reloaded after each call
  in the loop, so the C spells them as literals. It loads
  `0.009f`, `0.004f`, `0.05f` and `-0.009f` once each. The raw HI16/LO16 pairs
  address `0x800A7294..0x800A72A8`, and the six ROM words are those values in
  the same order. The two words before them (`0x800A728C`, `0x800A7290`:
  0.01, -399.0) are read only by the unmatched `func_15180580`, which keeps
  extern symbols, so the unit's three `func_1517F814` constants and these six
  cannot share one placement. The object `.rodata` is 0x30 bytes (0x24 of
  payload and 12 zero alignment bytes); it is split into `.rodata.1ac2f0_0`
  (0xC at `0x800A7280`) and `.rodata.1ac2f0_c` (0x18 at `0x800A7294`).
- **game_36680 (continue unit 2026-12-03):** `func_1500A2AC` and
  `lightSpawnFlash` read their selector bytes from block-local `const u8`
  tables (Q1823) instead of the extern words `D_80095B70` and
  `lightFlashSelectors`. IDO emits both templates ahead of the jump table of
  the earlier `func_15009334`, which moves from object offset 0 to 0x8 at its
  unchanged address `0x80095B78` ([record](game_36680_jump_table.md)). The
  former whole-object placement and its payload-size symbol are gone. The
  object `.rodata` is 0x50 bytes: 0x48 of payload and 8 zero alignment bytes,
  which would overlap the extern-read floats at `0x80095BB8`.

## Full-unit proof

`linked_aliases.prepare_game` proves a split GAME unit as the build links it.
The unsplit object's rodata relocations and text references are checked first,
as for a single placement. `split_game_rodata.split` then splits the object,
and each `.rodata.<unit>_<offset>` sub-pool is linked at its reviewed address.
Each `__game_rodata_<unit>_<offset>_base` symbol is defined as that address minus
the offset. `game_rodata_split_placements` accepts a unit only when:

- its object rodata extent equals the `LAYOUTS` extent;
- the script has no whole-unit `.rodata` input;
- every range has one placement, one exact `SIZEOF` assertion and one base
  definition with the matching offset;
- every address is word aligned.

The complete linked `.text` must equal the unit's ROM bytes, which proves every
rebased HI16/LO16 pair. Each linked sub-pool must also equal ROM game data at
its address.

This lets `finish` prove terminal padding in split units. `func_15195738` is
the last member of `game_1C1150`. Its 120-byte span ends in 8 zero alignment
bytes that only the complete object contains, so it reached `CURRENT (0)` once
the unit could be linked.

- **game_58F80:** `func_1502EAFC` matched as a six-case `switch`, so the
  object now emits its jump table after the reviewed `func_1502DB20` table.
  The raw dispatch (`sltiu at,t7,6`, then `lui`/`lw` of `jtbl_80096F04_game` at
  text offsets 0x3040/0x3048) addresses `0x80096F04`, whose six ROM words are the
  case targets listed above. The 12 bytes between the tables
  (`0x80096EF8`..`0x80096F03`: 0.1, 0.1, 20000.0) are `func_1502DF38` literals
  still read through externs, so the unit is split at 0x100. The object
  `.rodata` is 0x120 bytes: 0x118 of payload and 8 zero alignment bytes.
  In round-29 `func_1502EC34` matched as a seven-case `switch` (cases 1..7);
  its raw dispatch (`lui`/`lw` of `jtbl_80096F1C_game` at text offsets
  0x3180/0x3188, addresses 0x1502EC50/0x1502EC58) addresses `0x80096F1C`,
  directly after the `func_1502EAFC` table, and its seven ROM words are the
  case targets in the table above. The compiled table follows at object
  offset 0x118 and becomes `.rodata.58f80_118`; the object `.rodata` is now
  0x140 bytes. The two words after the table, `0x80096F38` = `40233333`
  (2.55f) and `0x80096F3C` = `3CC90FDB` (0.024543693f), are read only by
  `func_1502EC34` in the reference asm; the C writes them as literals, which
  compile to object offsets 0x134/0x138 and become the literal sub-pool
  `.rodata.58f80_134` (0x13C of payload and 4 zero alignment bytes).

## Validation

On the real compiled objects, the splitter reproduces `.text` byte for byte and
rebinds exactly the sites listed above. The four `finish` runs each reported
`CURRENT (0)` and `AGENT_ACTION: STOP_MATCHED`, with source-unit layout,
progress and whitespace gates passed. See the pull request that adds this
record for the tested commit and the clean `verify-batch` result.

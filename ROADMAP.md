# Conker's Bad Fur Day (USA) decompilation roadmap

Working state for `skill://decomp-unit`, `skill://cleanup-unit` and `skill://continue-unit`.
Numbers come from `tools/dk make progress`; function lists from
`tools/dk python3 tools/progress.py --functions` (status `unmatched`).

## ROM map

Code segments (`tools/project.py` `SEGMENTS`):

|Segment|ROM / image|VRAM|Splat config|Symbols|Built image|
|---|---|---|---|---|---|
|`main`|ROM `0x1050–0x292F0`|`0x80001050–0x800292F0`|`config/profiles/us.yaml` segment `main`|`config/symbols/us.txt`|`build/us/original-assets/conker.us.z64`|
|`debugger`|ROM `0x19EA88–0x1A2178`|`0x16000000–0x160036F0`|`config/profiles/us.yaml` segment `debugger`|`config/symbols/us.txt`|`build/us/original-assets/conker.us.z64`|
|`game`|RZIP code image `0x0–0x1FA130` (ROM `game_code_rzip` `0x42C50`)|`0x15000000–0x151FA130`|`config/game/us.yaml`|`config/symbols/game-us.txt`|`build/game-integrated/us/conker.game.us.integrated.bin`|

Top-level ROM segments of `config/profiles/us.yaml` (start offsets):

|Segment|Type|ROM start|VRAM|
|---|---|---|---|
|`header`|header|`0x0`||
|`boot`|bin|`0x40`||
|`entry`|code (hand-written `hasm`)|`0x1000`|`0x80001000`|
|`main`|code|`0x1050`|`0x80001050`|
|`unassigned_after_main`|bin|`0x2D4B0`||
|`font_rle`|group|`0x40F10`||
|`game_archive_index`|bin|`0x42450`||
|`game_code_rzip`|bin (RZIP game code)|`0x42C50`||
|`game_code_gap`|bin|`0x186B50`||
|`game_data_rzip`|bin (RZIP game data)|`0x188328`||
|`game_data_gap`|bin|`0x19C7D7`||
|`debugger`|code|`0x19EA88`|`0x16000000`|
|`unassigned_after_debugger`|bin|`0x1A33E8`||
|`assets_flat_rzip`|group|`0x1A37E0`||
|`assets_flat_gap`|bin|`0xAB1941`||
|`asset_bank_index`, `asset_bank_00`–`asset_bank_1c`, `asset_raw_1d`|bin/group asset banks|`0xAB1950`–`0x3F8B770`||
|`unassigned_rom_tail`|bin|`0x3F8B800`–`0x4000000`||

SDK library code (libultra 2.0G/2.0G_d from `lib/ultralib`, Rare's `lib/libultrare`, `librsp`)
links from `build/us/lib/*.a` and `build/game-libs/us/*.a`; progress counts it as `lib`, outside
the code totals.

## Remaining functions

Starting point of the pipeline (2026-11-25): 698 unmatched functions — game 686 (656 raw, 30
blocked), main 12. At the 2026-12-01 close: 352 (game 347, main 5); at the 2026-12-02 close: 241 (game 239, main 2);
at the 2026-12-03 close: 193 (game 191, main 2); at the 2026-12-05 close: 169 (game 167, main 2).
The table below is `python3 tools/unit_check.py left` over every linked source, hand-written functions excluded
(`handwritten_asm.json`; `left` itself still lists the game's 75): `(stage N)`
is the stored draft's stage, `parked` a `NON_MATCHING` park; blocked reasons are in `drafts/attempts.jsonl`
(outcome `blocked`).

Main mixed units: `src/main/init_3C40.c`, `init_A420.c`, `init_B1B0.c` and `init_EB00.c` were
`[0xOFF, asm]` ranges whose C was not linked; all four now link as mixed C (both gates pass).
`init_5AB0`, `init_6240`, `init_71D0`, `init_8120` and `src/debugger/tlb.c` stay asm: their
functions are hand-written (`handwritten_asm.json`).

`src/game/game_1CFE10.c` is the second TU split from `game_1CE2F0` at `0x1A2960` (2026-11-29b;
its first cited evidence, callers passing `func_151A26EC`'s narrow parameters unnarrowed, no longer
holds: callers never narrow stack arguments (Q2011, Q1837 corrected 2026-11-30); re-check the split's
other evidence before citing it). The former `main` asm-only
ranges `0x38C0`, `0x39B0` and `0x50A0` are C units since 2026-11-29 (`main/init_38C0`, `init_39B0`,
`init_50A0`; a varargs stub and two empty functions, incl. the hidden `func_80005298`, written as C).
Game TUs with their own `.bss` placement (`config/game/us-rodata.ld`, NOLOAD + ASSERT):
`game_20AE20` (merged with 20B050/20B0D0/20BDA0/20F9A0), `game_33990`, `game_E4070` (`0x800D9890`)
and `game_CDE80` (`0x800D3090`, a function-local static); main `init_50A0`. Rodata split units added
2026-11-30: `game_BC510`, `game_CDE80`, `game_AEB40` (`jtbl_8009CBE4` ahead of the two older tables);
`game_200930` has four ranges (`jtbl_800AB170` + pool), `game_2062D0` one more range, `game_144C70` an
INFO literal at `0x800A315C`. Placements added 2026-12-02 (31 in 30 commits): split ranges in `game_48FD0` (two switch
tables at `0x80096964`/`0x80096980`), `game_115F30` (third range at `0x800A13C8`), `game_1BB950` (`0x800A7B60`),
`game_CCD00` (`0x8009F4A4`), `game_1A5C00` (`0x800A71E4`), `game_19F150` (81-entry table at `0x800A7000`),
`game_1FC830` (15 literals at `0x800AB06C`), `game_CA630` (four ranges: a byte template and a 52-entry table),
`game_49D30` (`0x800969E0`/`0x800969EC`), `effects_sight` (`.rodata.effects_sight_f0`), `holtenrope` (joins
`.rodata.holtenrope_18` at `0x800AA3B0`) and `game_981E0` (six new ranges; the older ones shifted `0x6C`, then
`0x8C`); literal pools, moved mappings or appended tables in `game_11A680` (`0x800A1590`), `game_EF410`
(`0x800A02C0`), `game_135780` (`0x800A2450`), `game_C98F0` (`0x8009E440`), `game_30E90`, `game_3DF10`,
`game_1B9210`, `game_FC9E0`, `game_157840`, `game_EE710`, `game_1D0840`, `game_1188E0`, `game_1F3780`,
`game_1DD500` (`0x800AA2F0`), `game_A28B0` (mapping `0x8009A144` grows to `0x60`) and `game_6D800` (appended jump
table); `.data` in `game_131F30` (three `u8[9]` initialisers at `0x800A2380`) and `game_45B80` (function-local
static `D_80082F90`). Placements added 2026-12-03 (19 commits): jump tables in `game_2D540` (`0x80091A30`),
`game_2DF70` (`0x80091A50`) and `game_90840` (`0x800997A0`); split ranges in `game_F9430` (`0x800A06C4`/`0x800A06D0`),
`game_157840` (`0x800A3650`/`0x800A3678`) and `game_36680` (const selector templates at `0x80095B70`); `game_1FA770`
back to one object at `0x800AAFC0`; literal pools or moved mappings in `game_10C170` (`0x800A0F04`), `game_1CC440`
(joins the `0x800A8CF0` pool), `game_E8C10` (whole unit pool at `0x8009FE90`), `game_E6A10` (`0x8009FE00`),
`game_191C30` (a table and literals extend the `0x800A6B20` pool), `pipeexplode` (`0x8009FB5C`), `game_F5D80`
(`0x800A05A0`), `game_105FC0` (`0x800A0B68`), `game_1BDC20` (`0x800A8014`), `game_15D730` (`0x800A37FC`) and
`game_1028F0` (a template and literals from `0x800A0A30`, extent `0x80`); `.data` tables in `game_1EF500`
(`0x800AA9D0`).
Placements added 2026-12-05 (with their matches): split ranges in `game_1483E0` (literals at `0x800A31CC`/`0x800A3200`,
sound table renamed `_2c`), `game_127060` (`0x800A1D94` joins range 0), `game_144C70` and `game_1ED0F0` (now split units),
`game_1B1600` (pool at `0x800A7350`), `game_49D30` (literal range `0x800969F0`), `game_197F20` (`jtbl_800A6CD8` plus
the 1/3 literal; `func_1516CC58`'s pool joins one range), `game_156160` (now split: literals and `jtbl_800A35D8` from
`0x800A35D0`, a hidden TU boundary before `func_151298C0`'s pool at `0x800A3610`), `game_1A20A0` (range `_4` moves to
`0x800A717C`, 0x40), `game_1E73B0` (pool at `0x800AA7BC`) and `game_CDE80` (`jtbl_8009F5B0`, `jtbl_8009F618`, literal
`0x8009F640`); whole-object pools in `game_125A50` (`0x800A1C70`) and `game_20AE20` (rodata to 0x98 bytes); `.data` static
`D_8008FF3C` in `game_20AE20`; `game_49D30` defines its whole cutscene `.bss` block `0x800C3510`-`0x800C3D50`.

Pending declaration/data work to apply in the same merge as a function's C: `func_1507C3E0` owns one switch split
into three tables at `0x8009B4A0`/`0x8009B5B8`/`0x8009B674` plus `257.0f` at `0x8009B688` (one whole-section
placement; draft stage 3, full 100); `func_15110CFC` (`0x800A2F20`) and `func_15111AF4` (`jtbl_800A2F30`) each add
a range to the `game_13D350` rodata split (`func_15111AF4`'s draft is stage 6, full 4; stop rule reached);
`func_150379DC` needs `game_64120` to define its function-local `static u32 D_80084400 = 0` (a `.data` window at
`0x80084400`; draft stage 5, full 22, 1 FAKE) and `func_1503A830` needs that file to define `f32 D_800C3FE8[3]`
(`.bss` at `0x800C3FE8`: the target shares one `lui` for its elements); `func_151DF574` needs its statics
`D_8008FF24..D_8008FF30` placed in `game_20AE20`'s `.data`. Declaration levers: `func_1505C7D8` is declared
`s32 func_1505C7D8(s32 *, s32)`; `func_151B03B8` calls `particleSplatSpawn(u8, f32, u8, s32, f32 *, s16, u8, u8, u8,
u8, s32)`; `func_1509093C` needs `void func_1509093C(void);` above `hudUpdate`; `func_1513FAB4` needs the file
prototype `void *func_1513FAB4(void *, s32, f32 *, s16)`. Near misses, levers and cleanup follow-ups:
`drafts/cleanup/pending.md` "Follow-ups (2026-11-30 continue unit, decomp lead)", "Follow-ups (2026-12-01 close, ...)",
"Follow-ups (2026-12-02 continue unit close, decomp-lead-3)", "Follow-ups (2026-12-03 continue unit close, decomp-lead-4
re-reviews and leftovers)" (levers for `func_150169A0` and `ropeUpdate`) and "Follow-ups (2026-12-05 continue unit
close, decomp-lead-5 re-reviews and leftovers)" (levers for `func_1503B9BC`, `hudRadarDraw`, `func_150538CC`,
`func_150039E0`, `func_15180580` and `func_150417AC`).
Draft notes (`python3 tools/drafts.py show game <FUNC>`) hold each near-miss's closest diff; parks
count as unmatched.

|Segment|File|Unmatched|Functions|
|---|---|--:|---|
|game|`src/game/camera/camera_camera.c`|1|func_15126378|
|game|`src/game/effects/characterflamethrower.c`|2|func_15196748 (stage 6, parked), func_15196B4C (stage 3)|
|game|`src/game/effects/colourframebuffer.c`|1|func_1515FDA0 (stage 3)|
|game|`src/game/game_109220.c`|1|func_150DC558 (stage 6)|
|game|`src/game/game_10EF60.c`|1|func_150E1D14 (stage 4)|
|game|`src/game/game_1104D0.c`|1|func_150E3738 (stage 3)|
|game|`src/game/game_111670.c`|1|func_150E4928 (stage 3)|
|game|`src/game/game_1136E0.c`|1|func_150E63A0 (stage 2)|
|game|`src/game/game_11A680.c`|1|func_150ED748|
|game|`src/game/game_11D830.c`|1|func_150F16DC (stage 3)|
|game|`src/game/game_124920.c`|2|func_150F78B4 (stage 3), func_150F81BC (stage 6)|
|game|`src/game/game_127060.c`|2|func_150FA520 (stage 5, parked), func_150FAAEC (stage 3)|
|game|`src/game/game_128D70.c`|1|func_150FB8C0 (stage 6)|
|game|`src/game/game_12DAB0.c`|1|func_15100600|
|game|`src/game/game_12E540.c`|2|func_15101378 (stage 3), func_151019C4 (stage 3)|
|game|`src/game/game_1368C0.c`|2|func_151094FC (stage 4), func_15109FB8 (stage 3)|
|game|`src/game/game_139FC0.c`|2|func_1510D404 (stage 3), textureResourceLoad (stage 6, parked)|
|game|`src/game/game_13BB20.c`|1|func_1510E950 (stage 3)|
|game|`src/game/game_13D350.c`|2|func_15110CFC (stage 4), func_15111AF4 (stage 6)|
|game|`src/game/game_13F9D0.c`|1|func_15114A1C (stage 3)|
|game|`src/game/game_142A70.c`|2|func_1511575C (stage 1), func_15116058 (stage 6)|
|game|`src/game/game_1478C0.c`|1|func_1511A410 (stage 6)|
|game|`src/game/game_1483E0.c`|1|func_1511BEBC (stage 2)|
|game|`src/game/game_14D110.c`|1|func_15120158 (stage 3)|
|game|`src/game/game_14F8F0.c`|1|func_15122440 (stage 5, parked)|
|game|`src/game/game_1570E0.c`|1|func_15129C30 (stage 6)|
|game|`src/game/game_157840.c`|1|func_1512AD54 (stage 6)|
|game|`src/game/game_159940.c`|1|func_1512C490 (stage 4)|
|game|`src/game/game_15BD90.c`|1|func_1512E8E0|
|game|`src/game/game_15F680.c`|1|func_15132B80 (stage 6)|
|game|`src/game/game_168A90.c`|1|func_1513B5E0 (stage 6)|
|game|`src/game/game_169510.c`|2|func_1513E2AC (stage 4), func_1513FAB4 (stage 5)|
|game|`src/game/game_16DC80.c`|1|func_151408A4 (stage 3)|
|game|`src/game/game_16EE20.c`|1|actorGetFacingBasis (stage 4)|
|game|`src/game/game_177B50.c`|1|func_1514A6A0 (stage 3)|
|game|`src/game/game_183640.c`|1|streakDraw (stage 6)|
|game|`src/game/game_1944C0.c`|1|func_15168118 (stage 4, parked)|
|game|`src/game/game_197F20.c`|2|func_1516B6BC, func_1516C934 (stage 6)|
|game|`src/game/game_19A8B0.c`|3|func_1516D738 (stage 6), func_1516DB90 (stage 3), func_151700D8 (stage 3)|
|game|`src/game/game_19F150.c`|2|func_15171D4C (stage 3), func_151725FC (stage 3)|
|game|`src/game/game_1A0E60.c`|1|func_151739B0 (stage 5)|
|game|`src/game/game_1A11B0.c`|1|func_151742EC|
|game|`src/game/game_1A1B40.c`|1|func_15174690 (stage 3)|
|game|`src/game/game_1A20A0.c`|1|func_15176DF0 (stage 3)|
|game|`src/game/game_1A89B0.c`|1|recordBillboardsBuild (stage 3)|
|game|`src/game/game_1AC2F0.c`|3|func_1517FB9C (stage 3), func_15180580 (stage 3), func_15181EE0 (stage 3)|
|game|`src/game/game_1B1600.c`|2|func_15185F24 (stage 2), func_15186794 (stage 4)|
|game|`src/game/game_1B5CC0.c`|1|func_15189118 (stage 3)|
|game|`src/game/game_1BA1D0.c`|1|func_1518CD20 (stage 6)|
|game|`src/game/game_1C1150.c`|1|func_151951E0|
|game|`src/game/game_1CC440.c`|1|func_1519FE6C (stage 5)|
|game|`src/game/game_1CE2F0.c`|1|func_151A1010 (stage 4)|
|game|`src/game/game_1D3800.c`|1|func_151A6350 (stage 6)|
|game|`src/game/game_1D4E00.c`|1|func_151A7A90 (stage 1)|
|game|`src/game/game_1D9F10.c`|2|ropeCreate (stage 3), ropeUpdate (stage 3)|
|game|`src/game/game_1DC150.c`|1|func_151AECA0 (stage 2)|
|game|`src/game/game_1DD500.c`|1|func_151B03B8 (stage 3)|
|game|`src/game/game_1E37D0.c`|1|func_151B7328 (stage 6, parked)|
|game|`src/game/game_1E6B40.c`|1|func_151B9690 (stage 1)|
|game|`src/game/game_1E73B0.c`|1|func_151BA084 (stage 5)|
|game|`src/game/game_1E9A30.c`|1|func_151BDD8C (stage 6)|
|game|`src/game/game_1FC830.c`|2|func_151CFA4C (stage 5), func_151D014C (stage 1)|
|game|`src/game/game_20AE20.c`|7|func_151DDC20, func_151DE8F0 (stage 5), func_151DF574 (stage 4), func_151E1744 (stage 3), func_151E2834 (stage 3), func_151E565C (stage 4), func_151E6C1C|
|game|`src/game/game_215960.c`|5|func_151E89A0, func_151E966C (stage 5), func_151EA15C (stage 6), func_151EC648 (stage 4), func_151EE184|
|game|`src/game/game_30E90.c`|1|func_150039E0 (stage 5)|
|game|`src/game/game_33990.c`|1|saveGameLoad (stage 2)|
|game|`src/game/game_40490.c`|1|func_150130B4 (stage 6)|
|game|`src/game/game_43D00.c`|1|func_150169A0 (stage 3)|
|game|`src/game/game_45B80.c`|1|func_15019F20 (stage 5, parked)|
|game|`src/game/game_48FD0.c`|1|func_1501BBB8 (stage 3)|
|game|`src/game/game_49D30.c`|2|func_1501EC38, func_15022BA4 (stage 3)|
|game|`src/game/game_50D80.c`|5|func_150238D8 (stage 6), func_150242F8 (stage 2), func_1502460C, func_150265CC, func_15029BB8 (stage 5)|
|game|`src/game/game_58F80.c`|2|func_1502D824 (stage 6), func_1502DB84 (stage 1)|
|game|`src/game/game_5D2C0.c`|1|func_15031FC8|
|game|`src/game/game_61D10.c`|1|func_15034860 (stage 6)|
|game|`src/game/game_64120.c`|3|func_150379DC (stage 5), func_15038620, func_1503A830 (stage 3)|
|game|`src/game/game_68C70.c`|2|func_1503B9BC (stage 3), func_1503CB98 (stage 4)|
|game|`src/game/game_6EA90.c`|2|func_150417AC (stage 3), func_150428D4 (stage 3)|
|game|`src/game/game_70200.c`|1|func_15043384 (stage 3)|
|game|`src/game/game_71820.c`|1|func_15044660 (stage 3)|
|game|`src/game/game_77BE0.c`|1|func_1504B0FC|
|game|`src/game/game_79F10.c`|3|func_1504CB98, func_150511E8 (stage 3), func_15051558 (stage 3)|
|game|`src/game/game_80B80.c`|2|func_150538CC (stage 3), func_15054F74 (stage 6)|
|game|`src/game/game_83300.c`|9|func_150562FC (stage 6, parked), func_15056B08, func_15058898 (stage 3), func_1505A9AC (stage 5), func_1505B9C4 (stage 3), func_1505C1E4 (stage 4), func_1505C7D8 (stage 6), func_1505E874 (stage 3), func_1505F298|
|game|`src/game/game_90840.c`|1|func_15065A5C|
|game|`src/game/game_981E0.c`|1|func_15073FA0 (stage 5)|
|game|`src/game/game_A28B0.c`|3|func_15077508 (stage 3), func_15079B30 (stage 5), func_1507AA48 (stage 6)|
|game|`src/game/game_A9820.c`|1|func_1507C3E0 (stage 3)|
|game|`src/game/game_AE1D0.c`|1|func_15080D20 (stage 4)|
|game|`src/game/game_B21B0.c`|2|actorPlaceAtEntry (stage 4, parked), func_15084D70 (stage 1)|
|game|`src/game/game_B3020.c`|1|func_15086098 (stage 6)|
|game|`src/game/game_B4080.c`|11|func_15086D94 (stage 5), func_150888A8 (stage 6), func_1508907C (stage 5, parked), func_150891E8 (stage 3), func_1508A1BC (stage 3), func_1508A6FC, func_1508B3F8 (stage 6), func_1508BF14 (stage 4), func_1508C5B8 (stage 3), func_1508DC24, pathProgressUpdate (stage 3)|
|game|`src/game/game_BC510.c`|3|func_1509093C (stage 5), func_150918EC, hudRadarDraw (stage 4)|
|game|`src/game/game_C2350.c`|1|func_1509629C (stage 3)|
|game|`src/game/game_C4DC0.c`|2|func_15097A8C, func_15099C14|
|game|`src/game/game_CDE80.c`|1|func_150A1DA0 (stage 3)|
|game|`src/game/game_D0960.c`|1|func_150A3504 (stage 3)|
|game|`src/game/game_EC420.c`|1|func_150BFA7C (stage 3)|
|game|`src/game/game_F2820.c`|1|func_150C56A4 (stage 3)|
|game|`src/game/game_F5D80.c`|2|func_150C8A68 (stage 3), func_150C8DB8 (stage 3)|
|game|`src/game/game_FBBF0.c`|1|func_150CE740 (stage 2)|
|main|`src/main/init_3C40.c`|1|func_80003C6C (stage 4)|
|main|`src/main/init_B1B0.c`|1|func_8000CEAC (stage 3)|

## Code quality

|Session|FAKE|goto|reviewed|
|---|--:|--:|---|
|2026-11-26 continue unit (eb00-fix + decomp-lead)|30|96|4/4826|
|2026-11-26 continue unit|49|89|454/4845|
|2026-11-27 continue unit|85|90|1560/4861|
|2026-11-28 continue unit|120|90|2081/4868|
|2026-11-29 continue unit|146|79|2252/4912|
|2026-11-29b continue unit|160|75|2314/4941|
|2026-11-30 continue unit|198|59|2692/4982|
|2026-11-30b continue unit|230|53|2859/5027|
|2026-12-01 continue unit|260|53|3077/5065|
|2026-12-02 continue unit|254|43|3561/5176|
|2026-12-03 continue unit|269|43|3938/5224|
|2026-12-05 continue unit|255|41|4092/5248|

## Static data

Data units start after code: every function of a segment matched first, then its `.data`/`.rodata`
moves to C following `skill://decomp-unit/data.md` (`tools/datadiff.py`, `tools/data_owners.py`,
`data_inc.us.txt`).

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
blocked), main 12. At the 2026-12-01 close: 352 (game 347, main 5). The table below is
`python3 tools/unit_check.py left` over every linked source, hand-written functions excluded: `(stage N)`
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
INFO literal at `0x800A315C`.

Pending declaration/data work to apply in the same merge as a function's C (2026-11-29, 2026-11-29b):
`func_1507C3E0` owns one switch split into three tables at `0x8009B4A0`/`0x8009B5B8`/`0x8009B674`
plus `257.0f` at `0x8009B688` (one whole-section placement); `func_15110CFC` (`0x800A2F20`) and
`func_15111AF4` (`jtbl_800A2F30`) each add a range to the `game_13D350` rodata split (the
`func_15111AF4` draft is at full 4; parked, its `--non-matching` build reports the extent change);
`func_1509D180` owns `0x8009F0D0..0x8009F1AC` (a const `u8` table, `jtbl_8009F0D4`, `-10000.0f`,
`20000.0f`) and `func_1506CE6C` owns `0x80099CD8..0x80099D44` (literals around `jtbl_80099CE8`);
`func_151B118C` reads `0.706f` as a literal (`D_800AA2F0`). Declaration levers:
`func_1505C7D8` is declared `s32 func_1505C7D8(s32 *, s32)`; `func_151B03B8` calls
`func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32)`. 2026-11-30 near misses, levers and
cleanup follow-ups: `drafts/cleanup/pending.md` "Follow-ups (2026-11-30 continue unit, decomp lead)"; 2026-12-01: "Follow-ups (2026-12-01 close, ...)".
Draft notes (`python3 tools/drafts.py show game <FUNC>`) hold each near-miss's closest diff; parks
count as unmatched.

|Segment|File|Unmatched|Functions|
|---|---|--:|---|
|game|`src/game/camera/camera_camera.c`|4|func_15123A54, func_15126378, func_151279A0 (stage 5), func_15128030 (stage 5)|
|game|`src/game/effects/characterflamethrower.c`|2|func_15196748 (stage 6, parked), func_15196B4C (stage 3)|
|game|`src/game/effects/colourframebuffer.c`|1|func_1515FDA0 (stage 3)|
|game|`src/game/effects/effects_sfx_w1_bee_cavern.c`|1|func_150BE494|
|game|`src/game/effects/effects_sight.c`|2|func_151CB110 (stage 1), func_151CC840 (stage 3)|
|game|`src/game/effects/holtenrope.c`|2|func_151B32C8, func_151B3FDC (stage 3)|
|game|`src/game/effects/pipeexplode.c`|1|func_150B2740|
|game|`src/game/game_100810.c`|3|func_150D3A68 (stage 5, parked), func_150D3FD4, func_150D4300|
|game|`src/game/game_1028F0.c`|1|func_150D5A6C|
|game|`src/game/game_103BE0.c`|1|func_150D6730 (stage 5, parked)|
|game|`src/game/game_104AE0.c`|1|func_150D7928|
|game|`src/game/game_105FC0.c`|2|func_150D942C, func_150DA67C|
|game|`src/game/game_109220.c`|1|func_150DC558|
|game|`src/game/game_10A350.c`|1|func_150DD640|
|game|`src/game/game_10C170.c`|1|func_150DECC0|
|game|`src/game/game_10EF60.c`|1|func_150E1D14|
|game|`src/game/game_1104D0.c`|1|func_150E3738|
|game|`src/game/game_111670.c`|1|func_150E4928 (stage 2)|
|game|`src/game/game_112F90.c`|1|func_150E5AE0|
|game|`src/game/game_1136E0.c`|1|func_150E63A0|
|game|`src/game/game_115F30.c`|1|func_150E93DC|
|game|`src/game/game_1188E0.c`|1|func_150EB8C4|
|game|`src/game/game_11A680.c`|2|func_150ED298 (stage 3), func_150ED748|
|game|`src/game/game_11D830.c`|2|func_150F03F8, func_150F16DC|
|game|`src/game/game_11FF10.c`|1|func_150F2A60 (stage 3)|
|game|`src/game/game_120950.c`|1|func_150F34F4|
|game|`src/game/game_124920.c`|2|func_150F78B4 (stage 3), func_150F81BC|
|game|`src/game/game_125A50.c`|1|func_150F892C|
|game|`src/game/game_127060.c`|3|func_150FA1B8, func_150FA520 (stage 5, parked), func_150FAAEC|
|game|`src/game/game_128D70.c`|1|func_150FB8C0|
|game|`src/game/game_12DAB0.c`|1|func_15100600|
|game|`src/game/game_12E540.c`|2|func_15101378, func_151019C4 (stage 3)|
|game|`src/game/game_130240.c`|1|func_15102EB8|
|game|`src/game/game_131A90.c`|1|func_15104634|
|game|`src/game/game_131F30.c`|2|func_15104A80, func_15104C44|
|game|`src/game/game_133190.c`|1|func_15105CE0|
|game|`src/game/game_135780.c`|1|func_151082D0|
|game|`src/game/game_1368C0.c`|2|func_151094FC, func_15109FB8|
|game|`src/game/game_137ED0.c`|1|func_1510AA44|
|game|`src/game/game_139FC0.c`|3|func_1510CE60 (stage 3), textureResourceLoad (stage 5), func_1510D404 (stage 3)|
|game|`src/game/game_13AE20.c`|1|func_1510DA84|
|game|`src/game/game_13BB20.c`|1|func_1510E950|
|game|`src/game/game_13D350.c`|2|func_15110CFC (stage 4), func_15111AF4 (stage 6)|
|game|`src/game/game_13F9D0.c`|2|func_15112A80 (stage 3), func_15114A1C (stage 3)|
|game|`src/game/game_142A70.c`|2|func_1511575C (stage 1), func_15116058 (stage 6)|
|game|`src/game/game_144C70.c`|1|func_15117F3C|
|game|`src/game/game_1478C0.c`|1|func_1511A410 (stage 6)|
|game|`src/game/game_1483E0.c`|7|func_1511B51C (stage 3), func_1511B7D4 (stage 4), func_1511BEBC (stage 2), func_1511CB44, func_1511D394 (stage 6), func_1511D9E4 (stage 6), func_1511DF6C|
|game|`src/game/game_14C3F0.c`|1|func_1511F4D0 (stage 6)|
|game|`src/game/game_14D110.c`|1|func_15120158|
|game|`src/game/game_14F8F0.c`|1|func_15122440 (stage 5, parked)|
|game|`src/game/game_156160.c`|1|func_15128CB0|
|game|`src/game/game_1570E0.c`|1|func_15129C30|
|game|`src/game/game_157840.c`|4|func_1512A390, func_1512AD54 (stage 6), func_1512B1B8, func_1512C20C|
|game|`src/game/game_159940.c`|1|func_1512C490|
|game|`src/game/game_15ABA0.c`|1|func_1512D980|
|game|`src/game/game_15B200.c`|1|func_1512DD50 (stage 3)|
|game|`src/game/game_15B5F0.c`|1|func_1512E140 (stage 3)|
|game|`src/game/game_15BD90.c`|1|func_1512E8E0|
|game|`src/game/game_15D730.c`|1|func_15130A9C|
|game|`src/game/game_15F680.c`|1|func_15132B80 (stage 6)|
|game|`src/game/game_168A90.c`|1|func_1513B5E0 (stage 3)|
|game|`src/game/game_169510.c`|4|func_1513D6FC (stage 3), func_1513E2AC (stage 3), func_1513F114 (stage 4), func_1513FAB4 (stage 5)|
|game|`src/game/game_16DC80.c`|1|func_151408A4|
|game|`src/game/game_16EE20.c`|3|func_15141A7C (stage 3), actorGetFacingBasis (stage 4), func_15145AD8 (stage 3)|
|game|`src/game/game_175250.c`|2|func_15147EB8 (stage 3), func_1514803C|
|game|`src/game/game_177480.c`|1|func_1514A594 (stage 6)|
|game|`src/game/game_177B50.c`|1|func_1514A6A0|
|game|`src/game/game_17CAF0.c`|3|func_15150400 (stage 4, parked), func_1515080C (stage 4, parked), func_15152520|
|game|`src/game/game_182140.c`|1|func_15154D80|
|game|`src/game/game_183640.c`|1|streakDraw (stage 6)|
|game|`src/game/game_1897A0.c`|2|func_1515C388, func_1515C6F4|
|game|`src/game/game_191C30.c`|1|func_15164F0C|
|game|`src/game/game_1944C0.c`|1|func_15168118 (stage 4, parked)|
|game|`src/game/game_197C20.c`|1|func_1516A7B0 (stage 3)|
|game|`src/game/game_197F20.c`|4|func_1516AA70, func_1516B6BC, func_1516C934, func_1516D0CC|
|game|`src/game/game_19A8B0.c`|3|func_1516D738 (stage 4), func_1516DB90, func_151700D8 (stage 4)|
|game|`src/game/game_19F150.c`|3|func_15171D4C (stage 6), func_151720C4 (stage 6), func_151725FC (stage 3)|
|game|`src/game/game_1A0790.c`|1|func_151733E4|
|game|`src/game/game_1A0E60.c`|1|func_151739B0 (stage 5)|
|game|`src/game/game_1A11B0.c`|1|func_151742EC|
|game|`src/game/game_1A1B40.c`|1|func_15174690 (stage 3)|
|game|`src/game/game_1A20A0.c`|3|func_15175958, func_1517685C, func_15176DF0|
|game|`src/game/game_1A48C0.c`|1|func_15177410|
|game|`src/game/game_1A5C00.c`|1|func_151787AC|
|game|`src/game/game_1A89B0.c`|2|func_1517BBAC, func_1517D7B0|
|game|`src/game/game_1AC2F0.c`|4|func_1517F564, func_1517FB9C, func_15180580, func_15181EE0|
|game|`src/game/game_1AFC80.c`|2|func_15182C5C, func_15182FDC|
|game|`src/game/game_1B1600.c`|3|func_15184368, func_15185F24, func_15186794|
|game|`src/game/game_1B5CC0.c`|3|func_15189118 (stage 3), func_151895F4 (stage 3), func_151897A4 (stage 5)|
|game|`src/game/game_1B9210.c`|1|func_1518BD60|
|game|`src/game/game_1BA1D0.c`|1|func_1518CD20|
|game|`src/game/game_1BA670.c`|1|func_1518D6E0|
|game|`src/game/game_1BB950.c`|1|func_1518E73C|
|game|`src/game/game_1BDC20.c`|2|func_15190898, func_15191520|
|game|`src/game/game_1C1150.c`|2|func_15193CA0, func_151951E0|
|game|`src/game/game_1CA420.c`|1|func_1519D454|
|game|`src/game/game_1CC440.c`|2|func_1519F7F0, func_1519FE6C|
|game|`src/game/game_1CE2F0.c`|2|func_151A1010 (stage 4), func_151A1FB4 (stage 3)|
|game|`src/game/game_1D0840.c`|1|func_151A37C0|
|game|`src/game/game_1D3420.c`|1|func_151A6068 (stage 6)|
|game|`src/game/game_1D3800.c`|1|func_151A6350 (stage 6)|
|game|`src/game/game_1D4E00.c`|1|func_151A7A90 (stage 1)|
|game|`src/game/game_1D6E80.c`|1|func_151AABC4 (stage 6, parked)|
|game|`src/game/game_1D9F10.c`|4|func_151ACBD4, func_151AD174, func_151AD92C, func_151AE3A8|
|game|`src/game/game_1DC150.c`|1|func_151AECA0|
|game|`src/game/game_1DD500.c`|2|func_151B03B8 (stage 3), func_151B118C (stage 3)|
|game|`src/game/game_1E37D0.c`|1|func_151B7328 (stage 6, parked)|
|game|`src/game/game_1E6B40.c`|2|func_151B9690 (stage 1), func_151B9964 (stage 3)|
|game|`src/game/game_1E73B0.c`|2|func_151BA084, func_151BA518|
|game|`src/game/game_1E9A30.c`|2|func_151BC794, func_151BDD8C|
|game|`src/game/game_1EBD00.c`|1|func_151BE850 (stage 5)|
|game|`src/game/game_1ED0F0.c`|1|func_151C0698|
|game|`src/game/game_1EF500.c`|1|func_151C3B0C|
|game|`src/game/game_1F3780.c`|2|func_151C62D0, func_151C6A28|
|game|`src/game/game_1FA770.c`|3|func_151CD4C0, func_151CD7BC, func_151CDE20|
|game|`src/game/game_1FC830.c`|4|func_151CF380, func_151CFA4C (stage 5), func_151D014C, func_151D09A8 (stage 1)|
|game|`src/game/game_1FEA80.c`|1|func_151D15D0|
|game|`src/game/game_1FF760.c`|1|func_151D22B0 (stage 5)|
|game|`src/game/game_204660.c`|1|func_151D7CD0|
|game|`src/game/game_20AE20.c`|10|func_151DDC20, func_151DE8F0 (stage 5), func_151DF574 (stage 4), func_151E1744 (stage 3), func_151E2834, func_151E3344, func_151E43DC (stage 4), func_151E565C, func_151E5FF4, func_151E6C1C|
|game|`src/game/game_215960.c`|7|func_151E89A0, func_151E966C, func_151EA15C, func_151EB06C (stage 6), func_151EC3E8 (stage 3), func_151EC648 (stage 4), func_151EE184|
|game|`src/game/game_2D540.c`|1|func_150000B0|
|game|`src/game/game_2DF70.c`|3|func_15000AD0, func_15002248 (stage 1), func_150028BC|
|game|`src/game/game_30E90.c`|2|func_150039E0, func_150045C4|
|game|`src/game/game_33990.c`|2|saveGameLoad (stage 2), saveGameErase (stage 3)|
|game|`src/game/game_3DF10.c`|1|func_15010A60|
|game|`src/game/game_40490.c`|1|func_150130B4|
|game|`src/game/game_43D00.c`|1|func_150169A0|
|game|`src/game/game_45B80.c`|2|func_150198FC, func_15019F20|
|game|`src/game/game_487D0.c`|1|func_1501B320 (stage 6)|
|game|`src/game/game_48FD0.c`|2|func_1501BBB8, saveRequestUpdate|
|game|`src/game/game_49D30.c`|6|func_1501D348, func_1501EC38, func_15020388 (stage 3), func_15020878 (stage 4), func_15020EC4, func_15022BA4 (stage 3)|
|game|`src/game/game_50D80.c`|5|func_150238D8, func_150242F8, func_1502460C, func_150265CC, func_15029BB8|
|game|`src/game/game_58F80.c`|3|func_1502C408 (stage 3), func_1502D824 (stage 3), func_1502DB84 (stage 1)|
|game|`src/game/game_5D2C0.c`|2|func_15030468, func_15031FC8|
|game|`src/game/game_61D10.c`|1|func_15034860|
|game|`src/game/game_623D0.c`|1|func_15035808 (stage 3)|
|game|`src/game/game_64120.c`|3|func_150379DC (stage 3), func_15038620, func_1503A830 (stage 3)|
|game|`src/game/game_68C70.c`|2|func_1503B9BC, func_1503CB98|
|game|`src/game/game_6CEA0.c`|1|func_1503FB40|
|game|`src/game/game_6D800.c`|1|func_15040A78 (stage 3)|
|game|`src/game/game_6EA90.c`|2|func_150417AC, func_150428D4|
|game|`src/game/game_70200.c`|1|func_15043384|
|game|`src/game/game_71820.c`|1|func_15044660 (stage 3)|
|game|`src/game/game_76E50.c`|1|func_150499A0 (stage 6)|
|game|`src/game/game_77BE0.c`|2|func_1504A730, func_1504B0FC|
|game|`src/game/game_79F10.c`|3|func_1504CB98, func_150511E8, func_15051558|
|game|`src/game/game_7FC10.c`|1|func_150528C8|
|game|`src/game/game_80B80.c`|3|func_150538CC, func_15054F74 (stage 6), func_1505528C|
|game|`src/game/game_83300.c`|11|func_150562FC (stage 6, parked), func_15056B08, func_15058898 (stage 3), func_1505A9AC, func_1505B9C4 (stage 3), func_1505C1E4 (stage 4), func_1505C7D8 (stage 6), func_1505E874 (stage 3), func_1505F298, func_150611E8 (stage 2), func_150619A8 (stage 3)|
|game|`src/game/game_90840.c`|2|func_150642AC, func_15065A5C|
|game|`src/game/game_981E0.c`|3|func_1506C460 (stage 5), func_1506CE6C (stage 6), func_15073FA0 (stage 5)|
|game|`src/game/game_A28B0.c`|4|func_15077508 (stage 3), scriptEvalActorCondition (stage 5), func_15079B30 (stage 5), func_1507AA48 (stage 5)|
|game|`src/game/game_A9820.c`|1|func_1507C3E0 (stage 3)|
|game|`src/game/game_AB760.c`|1|func_1507E2B0 (stage 6)|
|game|`src/game/game_AE1D0.c`|1|func_15080D20|
|game|`src/game/game_B21B0.c`|2|func_15084D70, actorPlaceAtEntry (stage 4, parked)|
|game|`src/game/game_B3020.c`|2|func_15086098 (stage 5), func_15086364|
|game|`src/game/game_B4080.c`|18|func_15086D94 (stage 3), func_15087350, func_150883B0 (stage 6), func_150888A8 (stage 6), func_1508907C (stage 5, parked), func_150891E8 (stage 3), func_1508A1BC (stage 3), func_1508A6FC, func_1508B2A8 (stage 6, parked), func_1508B3F8 (stage 6), func_1508BC20 (stage 3), func_1508BF14 (stage 4), func_1508C5B8 (stage 3), func_1508CAD8, func_1508D850 (stage 6, parked), func_1508DA1C (stage 6, parked), func_1508DC24, func_1508E89C (stage 4)|
|game|`src/game/game_BC510.c`|3|func_1509093C (stage 3), func_150918EC, func_15093B58|
|game|`src/game/game_C2350.c`|2|func_15095D34 (stage 3), func_1509629C|
|game|`src/game/game_C3E20.c`|1|func_15096A68 (stage 6)|
|game|`src/game/game_C4DC0.c`|2|func_15097A8C, func_15099C14|
|game|`src/game/game_C98F0.c`|1|func_1509C440|
|game|`src/game/game_CA630.c`|1|func_1509D180 (stage 5)|
|game|`src/game/game_CCD00.c`|1|func_1509F850 (stage 5)|
|game|`src/game/game_CDE80.c`|2|func_150A11C4 (stage 1), func_150A1DA0 (stage 3)|
|game|`src/game/game_D0960.c`|1|func_150A3504|
|game|`src/game/game_DDB60.c`|1|func_150B06B0|
|game|`src/game/game_E1280.c`|1|func_150B4710|
|game|`src/game/game_E4070.c`|1|func_150B7220 (stage 3)|
|game|`src/game/game_E4FF0.c`|1|func_150B7B40|
|game|`src/game/game_E6A10.c`|1|func_150B963C|
|game|`src/game/game_E8C10.c`|2|func_150BBB5C, func_150BD070|
|game|`src/game/game_EB020.c`|1|func_150BDB70 (stage 5)|
|game|`src/game/game_EC420.c`|1|func_150BFA7C (stage 3)|
|game|`src/game/game_EE710.c`|1|func_150C1260|
|game|`src/game/game_EF410.c`|2|func_150C2C00, func_150C3230|
|game|`src/game/game_F2820.c`|1|func_150C56A4 (stage 3)|
|game|`src/game/game_F4D20.c`|1|func_150C79BC (stage 4)|
|game|`src/game/game_F5D80.c`|4|func_150C88D0 (stage 5), func_150C8A68, func_150C8DB8, func_150CA150|
|game|`src/game/game_F9430.c`|1|func_150CBF80|
|game|`src/game/game_FBBF0.c`|1|func_150CE740|
|game|`src/game/game_FC9E0.c`|1|func_150CF800|
|main|`src/main/init_3C40.c`|1|func_80003C6C|
|main|`src/main/init_A420.c`|2|soundComputePanGain, soundComputePanGainOnPath|
|main|`src/main/init_B1B0.c`|1|func_8000CEAC|
|main|`src/main/init_EB00.c`|1|func_80010630|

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

## Static data

Data units start after code: every function of a segment matched first, then its `.data`/`.rodata`
moves to C following `skill://decomp-unit/data.md` (`tools/datadiff.py`, `tools/data_owners.py`,
`data_inc.us.txt`).

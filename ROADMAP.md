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
blocked), main 12. `(blocked)` marks functions the former Conker inventory blocked (reason in
`drafts/attempts.jsonl`, outcome `blocked`); `(uninventoried)` marks raw functions the former
inventory never listed.

Main mixed units: `src/main/init_3C40.c`, `init_A420.c`, `init_B1B0.c` and `init_EB00.c` were
`[0xOFF, asm]` ranges whose C was not linked; all four now link as mixed C (both gates pass).
`init_5AB0`, `init_6240`, `init_71D0`, `init_8120` and `src/debugger/tlb.c` stay asm: their
functions are hand-written (`handwritten_asm.json`).
`src/main/init_EB00.c` parses with a clang error (`conflicting types for 'func_8000FEF0'`,
`uv run tools/clint.py scan`): fix the declaration before cleanup work on that unit.

Unlinked sources: `src/game/game_1CFE10.c` (a withdrawn raw collection) is in no splat config;
its functions live in other units, so `tools/ledger.py rank` ignores it. The `main` asm-only
functions in `asm/us/38C0.s`, `39B0.s` and `50A0.s` below need a split
(`skill://decomp-unit/split.md`) before the ledger ranks them.

|Segment|File|Unmatched|Functions|
|---|---|--:|---|
|game|`src/game/camera/camera_camera.c`|8|func_15122C5C, func_15123568, func_15123A54, func_15125DB4, func_15126378, func_151277B0, func_151279A0, func_15128030|
|game|`src/game/effects/blood.c`|6|func_15134E48, func_15135480, func_15136404, func_15136F50, func_151382E0, func_1513A594|
|game|`src/game/effects/characterflamethrower.c`|10|func_15195868, func_15195AA8, func_15195DD4, func_15195FF0, func_15196748, func_15196B4C, func_15198110, func_1519897C, func_15199C34, func_1519A9A4|
|game|`src/game/effects/colourframebuffer.c`|1|func_1515FDA0|
|game|`src/game/effects/effects_sfx_w1_bee_cavern.c`|1|func_150BE494|
|game|`src/game/effects/effects_sight.c`|10|func_151C756C, func_151C9198, func_151C9F38, func_151CA6A0, func_151CAD28, func_151CB110, func_151CB5FC, func_151CC524, func_151CC840, func_151CCF08|
|game|`src/game/effects/holtenrope.c`|3|func_151B32C8, func_151B3FDC, func_151B4A14|
|game|`src/game/effects/light.c`|4|func_15160E30, func_15161F4C, func_1516295C, func_151630F4|
|game|`src/game/effects/pipeexplode.c`|1|func_150B2740|
|game|`src/game/game_100810.c`|3|func_150D3A68, func_150D3FD4, func_150D4300|
|game|`src/game/game_1028F0.c`|2|func_150D54C8, func_150D5A6C|
|game|`src/game/game_103BE0.c`|1|func_150D6730|
|game|`src/game/game_104AE0.c`|1|func_150D7928|
|game|`src/game/game_105FC0.c`|3|func_150D8FAC, func_150D942C, func_150DA67C|
|game|`src/game/game_108320.c`|1|func_150DAE70|
|game|`src/game/game_109220.c`|1|func_150DC558|
|game|`src/game/game_10A350.c`|1|func_150DD640|
|game|`src/game/game_10C170.c`|1|func_150DECC0|
|game|`src/game/game_10CD70.c`|1|func_150DF920|
|game|`src/game/game_10EF60.c`|2|func_150E1AB0, func_150E1D14|
|game|`src/game/game_1104D0.c`|1|func_150E3738|
|game|`src/game/game_111670.c`|3|func_150E4550, func_150E4928, func_150E5810|
|game|`src/game/game_112F90.c`|1|func_150E5AE0|
|game|`src/game/game_1136E0.c`|1|func_150E63A0|
|game|`src/game/game_115F30.c`|1|func_150E93DC|
|game|`src/game/game_1188E0.c`|1|func_150EB8C4|
|game|`src/game/game_119370.c`|1|func_150EBEC0|
|game|`src/game/game_11A680.c`|2|func_150ED298, func_150ED748|
|game|`src/game/game_11C2B0.c`|1|func_150EEF80|
|game|`src/game/game_11CC60.c`|1|func_150EFA4C|
|game|`src/game/game_11D830.c`|3|func_150F03F8, func_150F16DC, func_150F1D10|
|game|`src/game/game_11FF10.c`|1|func_150F2A60|
|game|`src/game/game_120950.c`|1|func_150F34F4|
|game|`src/game/game_121A20.c`|1|func_150F48D0|
|game|`src/game/game_122B60.c`|1|func_150F5A54|
|game|`src/game/game_124260.c`|1|func_150F6DE4|
|game|`src/game/game_124920.c`|2|func_150F78B4, func_150F81BC|
|game|`src/game/game_125A50.c`|1|func_150F892C|
|game|`src/game/game_127060.c`|3|func_150FA1B8, func_150FA520, func_150FAAEC|
|game|`src/game/game_128790.c`|1|func_150FB324|
|game|`src/game/game_128970.c`|1|func_150FB4C0 (blocked)|
|game|`src/game/game_128D70.c`|1|func_150FB8C0|
|game|`src/game/game_12A460.c`|1|func_150FCFD4|
|game|`src/game/game_12C1E0.c`|2|func_150FF474, func_150FF6E0|
|game|`src/game/game_12DAB0.c`|1|func_15100600 (blocked)|
|game|`src/game/game_12E540.c`|2|func_15101378, func_151019C4|
|game|`src/game/game_130240.c`|1|func_15102EB8|
|game|`src/game/game_130CB0.c`|1|func_15103828|
|game|`src/game/game_131A90.c`|1|func_15104634|
|game|`src/game/game_131F30.c`|2|func_15104A80, func_15104C44|
|game|`src/game/game_133190.c`|3|func_15105CE0, func_15106610, func_151070F8 (blocked)|
|game|`src/game/game_135780.c`|1|func_151082D0|
|game|`src/game/game_1368C0.c`|2|func_151094FC, func_15109FB8|
|game|`src/game/game_137ED0.c`|1|func_1510AA44|
|game|`src/game/game_139410.c`|2|func_1510BF60, func_1510C8A8|
|game|`src/game/game_139FC0.c`|3|func_1510CE60, func_1510D0EC, func_1510D404|
|game|`src/game/game_13ABD0.c`|1|func_1510D8C0|
|game|`src/game/game_13AE20.c`|2|func_1510DA84, func_1510E120|
|game|`src/game/game_13BB20.c`|1|func_1510E950|
|game|`src/game/game_13D350.c`|3|func_151108C4, func_15110CFC, func_15111AF4|
|game|`src/game/game_13F9D0.c`|5|func_15112520, func_15112A80, func_15113218, func_15114188, func_15114A1C|
|game|`src/game/game_142560.c`|1|func_15115368|
|game|`src/game/game_142A70.c`|3|func_1511575C, func_15115F68, func_15116058|
|game|`src/game/game_1435C0.c`|1|func_15116110|
|game|`src/game/game_143870.c`|1|func_1511650C|
|game|`src/game/game_143DE0.c`|1|func_15116EA4|
|game|`src/game/game_144C70.c`|4|func_151177C0, func_15117F3C, func_151193F4, func_151196D4|
|game|`src/game/game_1478C0.c`|2|func_1511A410, func_1511A494|
|game|`src/game/game_1483E0.c`|8|func_1511B07C, func_1511B51C, func_1511B7D4, func_1511BEBC, func_1511CB44, func_1511D394, func_1511D9E4, func_1511DF6C|
|game|`src/game/game_14BC30.c`|1|func_1511E780|
|game|`src/game/game_14C3F0.c`|1|func_1511F4D0|
|game|`src/game/game_14CE30.c`|1|func_1511F990|
|game|`src/game/game_14D110.c`|2|func_1511FC60, func_15120158|
|game|`src/game/game_14F8F0.c`|1|func_15122440|
|game|`src/game/game_156160.c`|1|func_15128CB0|
|game|`src/game/game_1570E0.c`|1|func_15129C30|
|game|`src/game/game_157840.c`|5|func_1512A390, func_1512AD54 (blocked), func_1512B1B8, func_1512B730, func_1512C20C|
|game|`src/game/game_159940.c`|1|func_1512C490|
|game|`src/game/game_15ABA0.c`|1|func_1512D980|
|game|`src/game/game_15B200.c`|2|func_1512DD50, func_1512DEA4|
|game|`src/game/game_15B5F0.c`|1|func_1512E140 (blocked)|
|game|`src/game/game_15BD90.c`|1|func_1512E8E0|
|game|`src/game/game_15D730.c`|1|func_15130A9C|
|game|`src/game/game_15F680.c`|3|func_151321D0, func_15132B80, func_15133894|
|game|`src/game/game_168A90.c`|1|func_1513B5E0|
|game|`src/game/game_169510.c`|9|func_1513CBF0, func_1513D6FC, func_1513DB00, func_1513E13C, func_1513E2AC, func_1513E6E8, func_1513F114, func_1513FAB4, func_151406AC|
|game|`src/game/game_16DC80.c`|2|func_151408A4, func_151412BC|
|game|`src/game/game_16EE20.c`|4|func_15141A7C, func_1514306C, func_15145740, func_15145AD8|
|game|`src/game/game_175250.c`|2|func_15147EB8, func_1514803C|
|game|`src/game/game_177480.c`|1|func_1514A594|
|game|`src/game/game_177B50.c`|1|func_1514A6A0|
|game|`src/game/game_1792D0.c`|1|func_1514BE20|
|game|`src/game/game_17CAF0.c`|3|func_15150400, func_1515080C, func_15152520|
|game|`src/game/game_182140.c`|2|func_15154D80, func_151555AC|
|game|`src/game/game_182C30.c`|1|func_15155CFC|
|game|`src/game/game_183640.c`|2|func_15156190, func_151564F8|
|game|`src/game/game_1844C0.c`|1|func_151572D0|
|game|`src/game/game_1897A0.c`|2|func_1515C388, func_1515C6F4|
|game|`src/game/game_18A8F0.c`|5|func_1515D6D0, func_1515D914, func_1515E888, func_1515EC78, func_1515FB70|
|game|`src/game/game_191C30.c`|1|func_15164F0C|
|game|`src/game/game_193130.c`|1|func_15165C80|
|game|`src/game/game_1944C0.c`|3|func_15167C58, func_15167E0C, func_15168118|
|game|`src/game/game_197C20.c`|1|func_1516A7B0|
|game|`src/game/game_197F20.c`|4|func_1516AA70, func_1516B6BC, func_1516C934, func_1516D0CC|
|game|`src/game/game_19A8B0.c`|5|func_1516D738, func_1516DB90, func_1516F548, func_1516FE1C, func_151700D8|
|game|`src/game/game_19EDA0.c`|1|func_151718F0|
|game|`src/game/game_19F150.c`|3|func_15171D4C, func_151720C4, func_151725FC|
|game|`src/game/game_1A0790.c`|2|func_151733D8, func_151733E4|
|game|`src/game/game_1A0E60.c`|1|func_151739B0|
|game|`src/game/game_1A11B0.c`|1|func_151742EC (blocked)|
|game|`src/game/game_1A1B40.c`|1|func_15174690|
|game|`src/game/game_1A20A0.c`|3|func_15175958, func_1517685C, func_15176DF0|
|game|`src/game/game_1A48C0.c`|2|func_15177410, func_15177A94|
|game|`src/game/game_1A5440.c`|2|func_15177F90 (blocked), func_15178268|
|game|`src/game/game_1A5C00.c`|1|func_151787AC|
|game|`src/game/game_1A7490.c`|1|func_1517A1EC|
|game|`src/game/game_1A8060.c`|1|func_1517ABB0|
|game|`src/game/game_1A89B0.c`|2|func_1517BBAC, func_1517D7B0|
|game|`src/game/game_1AC2F0.c`|4|func_1517F564, func_1517FB9C, func_15180580, func_15181EE0|
|game|`src/game/game_1AFC80.c`|2|func_15182C5C, func_15182FDC|
|game|`src/game/game_1B1600.c`|4|func_15184150, func_15184368, func_15185F24, func_15186794|
|game|`src/game/game_1B4A90.c`|2|func_15187A98, func_15187D6C|
|game|`src/game/game_1B5CC0.c`|4|func_15188F84, func_15189118, func_151895F4, func_151897A4|
|game|`src/game/game_1B74A0.c`|1|func_1518A094|
|game|`src/game/game_1B9210.c`|2|func_1518BD60, func_1518C0B8|
|game|`src/game/game_1BA1D0.c`|1|func_1518CD20|
|game|`src/game/game_1BA670.c`|1|func_1518D6E0|
|game|`src/game/game_1BB950.c`|1|func_1518E73C|
|game|`src/game/game_1BC650.c`|1|func_1518FC84|
|game|`src/game/game_1BDC20.c`|2|func_15190898, func_15191520|
|game|`src/game/game_1C0B10.c`|1|func_15193660|
|game|`src/game/game_1C1150.c`|2|func_15193CA0, func_151951E0 (blocked)|
|game|`src/game/game_1CA420.c`|1|func_1519D454|
|game|`src/game/game_1CC440.c`|3|func_1519F1C8, func_1519F7F0, func_1519FE6C|
|game|`src/game/game_1CDEC0.c`|1|func_151A0C0C|
|game|`src/game/game_1CE2F0.c`|6|func_151A1010, func_151A11E4, func_151A1998, func_151A1FB4, func_151A26EC (blocked), func_151A2C24 (blocked)|
|game|`src/game/game_1D0840.c`|1|func_151A37C0|
|game|`src/game/game_1D3420.c`|1|func_151A6068|
|game|`src/game/game_1D3800.c`|1|func_151A6350|
|game|`src/game/game_1D4E00.c`|3|func_151A7950, func_151A7A90, func_151A8624|
|game|`src/game/game_1D6E80.c`|1|func_151AABC4|
|game|`src/game/game_1D9F10.c`|5|func_151ACB60, func_151ACBD4, func_151AD174, func_151AD92C, func_151AE3A8|
|game|`src/game/game_1DC150.c`|1|func_151AECA0|
|game|`src/game/game_1DD500.c`|2|func_151B03B8, func_151B118C|
|game|`src/game/game_1DEF60.c`|1|func_151B1B34|
|game|`src/game/game_1E37D0.c`|2|func_151B65D4, func_151B7328|
|game|`src/game/game_1E6260.c`|1|func_151B8DB0|
|game|`src/game/game_1E6B40.c`|2|func_151B9690, func_151B9964|
|game|`src/game/game_1E73B0.c`|3|func_151BA084, func_151BA518, func_151BB0E0|
|game|`src/game/game_1E9A30.c`|3|func_151BC794, func_151BD43C, func_151BDD8C|
|game|`src/game/game_1EBD00.c`|1|func_151BE850|
|game|`src/game/game_1EBFD0.c`|1|func_151BECB8|
|game|`src/game/game_1EC390.c`|2|func_151BEEE0, func_151BF340|
|game|`src/game/game_1ED0F0.c`|1|func_151C0698|
|game|`src/game/game_1EF500.c`|1|func_151C3B0C|
|game|`src/game/game_1F3780.c`|2|func_151C62D0, func_151C6A28|
|game|`src/game/game_1FA770.c`|3|func_151CD4C0, func_151CD7BC, func_151CDE20|
|game|`src/game/game_1FC830.c`|5|func_151CF380, func_151CFA4C, func_151D014C, func_151D09A8, func_151D10E4|
|game|`src/game/game_1FEA80.c`|1|func_151D15D0|
|game|`src/game/game_1FF760.c`|1|func_151D22B0 (blocked)|
|game|`src/game/game_200930.c`|5|func_151D3480, func_151D3E6C, func_151D40D4, func_151D4794, func_151D5334|
|game|`src/game/game_203340.c`|2|func_151D5E90, func_151D61B0|
|game|`src/game/game_204310.c`|1|func_151D7000|
|game|`src/game/game_204660.c`|1|func_151D7CD0|
|game|`src/game/game_2062D0.c`|4|func_151D9014, func_151D9B8C, func_151DB5D0, func_151DBAA8|
|game|`src/game/game_20AE20.c`|1|func_151DD970|
|game|`src/game/game_20B0D0.c`|1|func_151DDC20|
|game|`src/game/game_20BDA0.c`|6|func_151DE8F0, func_151DF574, func_151E0424, func_151E0B70, func_151E1744, func_151E22BC|
|game|`src/game/game_20F9A0.c`|9|func_151E2834, func_151E3344, func_151E43DC, func_151E50C8, func_151E565C, func_151E5FF4, func_151E6C1C, func_151E7F60, func_151E81EC|
|game|`src/game/game_215960.c`|10|func_151E89A0, func_151E966C, func_151EA15C, func_151EB06C, func_151EB96C, func_151EC3E8, func_151EC648, func_151EDF4C, func_151EE184, func_151EEFF0|
|game|`src/game/game_2D540.c`|1|func_150000B0|
|game|`src/game/game_2DF70.c`|5|func_15000AD0, func_15001460, func_15001A08, func_15002248, func_150028BC|
|game|`src/game/game_305D0.c`|2|func_150031EC, func_15003570|
|game|`src/game/game_30E90.c`|3|func_150039E0, func_150045C4, func_150049A4|
|game|`src/game/game_32740.c`|1|func_15005818|
|game|`src/game/game_33990.c`|8|func_15006590, func_15006BEC, func_1500707C, func_15007168, func_15007360, func_15007440, func_15007558, func_15007778|
|game|`src/game/game_357F0.c`|1|func_15008340|
|game|`src/game/game_36680.c`|1|func_1500AF08|
|game|`src/game/game_3BA70.c`|1|func_1500E8C0|
|game|`src/game/game_3C740.c`|1|func_1500F40C|
|game|`src/game/game_3DF10.c`|1|func_15010A60|
|game|`src/game/game_3E890.c`|1|func_1501175C|
|game|`src/game/game_40490.c`|2|func_150130B4, func_15014094|
|game|`src/game/game_43D00.c`|1|func_150169A0|
|game|`src/game/game_44C40.c`|2|func_15017930, func_15017B20|
|game|`src/game/game_45880.c`|2|func_150183D0, func_15018500 (blocked)|
|game|`src/game/game_45B80.c`|2|func_150198FC, func_15019F20|
|game|`src/game/game_487D0.c`|1|func_1501B320 (blocked)|
|game|`src/game/game_48FD0.c`|2|func_1501BBB8, func_1501C57C|
|game|`src/game/game_49D30.c`|9|func_1501D348, func_1501E81C, func_1501EA18, func_1501EC38, func_15020388, func_15020878, func_15020EC4, func_1502178C, func_15022BA4|
|game|`src/game/game_50D80.c`|6|func_150238D8, func_150241B4, func_150242F8, func_1502460C, func_150265CC, func_15029BB8|
|game|`src/game/game_58F80.c`|7|func_1502C408, func_1502D824, func_1502DB84 (blocked), func_1502DF38, func_1502E4C4, func_1502F01C, func_1502F9FC|
|game|`src/game/game_5D2C0.c`|2|func_15030468, func_15031FC8|
|game|`src/game/game_61D10.c`|1|func_15034860|
|game|`src/game/game_623D0.c`|1|func_15035808|
|game|`src/game/game_63A20.c`|1|func_15036570|
|game|`src/game/game_64120.c`|9|func_15036CE8, func_15036F34, func_15037698, func_150379DC, func_150380C0, func_15038620, func_1503A08C, func_1503A678, func_1503A830|
|game|`src/game/game_68C70.c`|2|func_1503B9BC, func_1503CB98|
|game|`src/game/game_6A3D0.c`|1|func_1503CF20|
|game|`src/game/game_6B280.c`|1|func_1503DDD0|
|game|`src/game/game_6B320.c`|1|func_1503EB78|
|game|`src/game/game_6CEA0.c`|2|func_1503F9F0, func_1503FB40|
|game|`src/game/game_6D800.c`|3|func_150403C8 (blocked), func_15040A78, func_15040CC8|
|game|`src/game/game_6EA90.c`|2|func_150417AC, func_150428D4|
|game|`src/game/game_70200.c`|1|func_15043384|
|game|`src/game/game_71820.c`|2|func_15044660, func_15044B78|
|game|`src/game/game_75FC0.c`|1|func_15048C30|
|game|`src/game/game_76E50.c`|1|func_150499A0|
|game|`src/game/game_77BE0.c`|3|func_1504A730, func_1504B0FC, func_1504BE2C|
|game|`src/game/game_79F10.c`|3|func_1504CB98, func_150511E8, func_15051558|
|game|`src/game/game_7FC10.c`|1|func_150528C8|
|game|`src/game/game_803A0.c`|1|func_15052F9C|
|game|`src/game/game_80B80.c`|3|func_150538CC, func_15054F74, func_1505528C|
|game|`src/game/game_83300.c`|20|func_15055E50 (blocked), func_150562FC, func_15056B08, func_15058898, func_15058F24, func_1505A3A8, func_1505A9AC, func_1505B9C4, func_1505C1E4, func_1505C7D8, func_1505DADC, func_1505E650, func_1505E874, func_1505F298, func_15060F28, func_150611E8, func_150619A8, func_15061B4C, func_15062800, func_15062D10|
|game|`src/game/game_90840.c`|2|func_150642AC, func_15065A5C|
|game|`src/game/game_981E0.c`|12|func_1506B3B8, func_1506BF5C, func_1506C460, func_1506CE6C, func_1506D584, func_1506E46C, func_15070300, func_150721A4, func_15072B44, func_15072F10, func_15073118, func_15073FA0|
|game|`src/game/game_A28B0.c`|6|func_15075650, func_150768DC, func_15077508, func_15078A60, func_15079B30, func_1507AA48|
|game|`src/game/game_A9820.c`|1|func_1507C3E0|
|game|`src/game/game_A9D90.c`|1|func_1507E1D0|
|game|`src/game/game_AB760.c`|2|func_1507E2B0, func_1507E7E4|
|game|`src/game/game_AC030.c`|2|func_1507EFD0, func_1507F640|
|game|`src/game/game_AE1D0.c`|2|func_15080D20, func_1508114C|
|game|`src/game/game_AEB40.c`|6|func_15081E78, func_150825C0, func_15082A44, func_15083AC8, func_15084044, func_15084558|
|game|`src/game/game_B21B0.c`|3|func_15084D70, func_15085430 (blocked), func_15085710 (blocked)|
|game|`src/game/game_B3020.c`|2|func_15086098 (blocked), func_15086364|
|game|`src/game/game_B4080.c`|19|func_15086D94, func_15087350, func_150883B0, func_150888A8, func_15088F30, func_1508907C, func_150891E8, func_1508A1BC, func_1508A6FC, func_1508B2A8, func_1508B3F8, func_1508BC20, func_1508BF14, func_1508C5B8, func_1508CAD8, func_1508D850, func_1508DA1C, func_1508DC24, func_1508E89C (blocked)|
|game|`src/game/game_BC510.c`|9|func_1508F0D4, func_1508F9F4, func_150900F0, func_15090630, func_1509093C, func_150911F4, func_150918EC, func_150938BC, func_15093B58|
|game|`src/game/game_C2350.c`|2|func_15095D34, func_1509629C|
|game|`src/game/game_C3E20.c`|1|func_15096A68|
|game|`src/game/game_C4DC0.c`|2|func_15097A8C, func_15099C14|
|game|`src/game/game_C8950.c`|2|func_1509BE40, func_1509BFB0|
|game|`src/game/game_C98F0.c`|1|func_1509C440|
|game|`src/game/game_C9EC0.c`|1|func_1509CE64|
|game|`src/game/game_CA630.c`|2|func_1509D180, func_1509DBBC|
|game|`src/game/game_CB3D0.c`|2|func_1509DFC4, func_1509E3DC|
|game|`src/game/game_CBDB0.c`|1|func_1509E900|
|game|`src/game/game_CC4A0.c`|1|func_1509EFF0 (blocked)|
|game|`src/game/game_CCD00.c`|2|func_1509F850, func_1509FE0C|
|game|`src/game/game_CD5A0.c`|1|func_150A00F0|
|game|`src/game/game_CD860.c`|1|func_150A04D8|
|game|`src/game/game_CDE80.c`|7|func_150A09D0, func_150A11C4, func_150A1DA0, func_150A24C0, func_150A25D4, func_150A29C8, func_150A2E4C|
|game|`src/game/game_D0960.c`|1|func_150A3504|
|game|`src/game/game_D0F20.c`|6|func_150A3A70, func_150A3FC4, func_150A43E0, func_150A44F0, func_150A4B04, func_150A4FA0|
|game|`src/game/game_D2570.c`|3|func_150A50C0, func_150A515C (blocked), func_150A5AB8|
|game|`src/game/game_D3040.c`|3|func_150A5B90 (blocked), func_150A5E44 (blocked), func_150A613C|
|game|`src/game/game_D36C0.c`|5|func_150A6210, func_150A6354, func_150A6360, func_150A6500 (blocked), func_150A6760|
|game|`src/game/game_D3D10.c`|1|func_150A6860 (blocked)|
|game|`src/game/game_D4450.c`|5|func_150A6FA0, func_150A70C0, func_150A71C8, func_150A751C (blocked), func_150A76F0|
|game|`src/game/game_D4C20.c`|1|func_150A7770|
|game|`src/game/game_D4C40.c`|1|func_150A7790 (blocked)|
|game|`src/game/game_D4E10.c`|4|func_150A7960, func_150A7A00, func_150A7A14, func_150A7A48|
|game|`src/game/game_D5030.c`|1|func_150A7B80|
|game|`src/game/game_D5070.c`|1|func_150A7BC0|
|game|`src/game/game_D50C0.c`|1|func_150A7C10|
|game|`src/game/game_D5160.c`|1|func_150A7CB0|
|game|`src/game/game_D51B0.c`|1|func_150A7D00|
|game|`src/game/game_D5250.c`|1|func_150A7DA0|
|game|`src/game/game_D52A0.c`|1|func_150A7DF0 (blocked)|
|game|`src/game/game_D5500.c`|1|func_150A8050|
|game|`src/game/game_D5650.c`|5|func_150A81A0, func_150A81D0, func_150A94DC, func_150A9984, func_150A9B0C|
|game|`src/game/game_D7920.c`|1|func_150AA470|
|game|`src/game/game_D7980.c`|5|func_150AA4D0, func_150AA5A8, func_150AA644 (blocked), func_150AA9A0, func_150AAD98|
|game|`src/game/game_D86A0.c`|3|func_150AB1F0, func_150AC3E4, func_150AC9B0|
|game|`src/game/game_D9E70.c`|2|func_150AC9C0, func_150AD364|
|game|`src/game/game_DAC20.c`|1|func_150AD770|
|game|`src/game/game_DAC30.c`|2|func_150AD780, func_150AD78C|
|game|`src/game/game_DAD60.c`|1|func_150AD8B0|
|game|`src/game/game_DADB0.c`|2|func_150AD900, func_150AD930|
|game|`src/game/game_DAE10.c`|1|func_150AD960|
|game|`src/game/game_DAE50.c`|4|func_150AD9A0, func_150ADA20, func_150ADA68, func_150ADACC|
|game|`src/game/game_DAFA0.c`|2|func_150ADAF0, func_150AE280|
|game|`src/game/game_DBA60.c`|1|func_150AEB9C|
|game|`src/game/game_DDB60.c`|1|func_150B06B0|
|game|`src/game/game_DF260.c`|1|func_150B1DB0|
|game|`src/game/game_E1280.c`|2|func_150B4294, func_150B4710|
|game|`src/game/game_E2E00.c`|1|func_150B5950|
|game|`src/game/game_E3C90.c`|1|func_150B67E0|
|game|`src/game/game_E4070.c`|3|func_150B6C90, func_150B6E3C, func_150B7220|
|game|`src/game/game_E4FF0.c`|1|func_150B7B40|
|game|`src/game/game_E6A10.c`|1|func_150B963C|
|game|`src/game/game_E8C10.c`|2|func_150BBB5C, func_150BD070|
|game|`src/game/game_EB020.c`|1|func_150BDB70|
|game|`src/game/game_EC420.c`|1|func_150BFA7C|
|game|`src/game/game_EE710.c`|1|func_150C1260|
|game|`src/game/game_EF410.c`|2|func_150C2C00, func_150C3230|
|game|`src/game/game_F2820.c`|1|func_150C56A4|
|game|`src/game/game_F4890.c`|1|func_150C73E0|
|game|`src/game/game_F4D20.c`|2|func_150C79BC, func_150C7C90|
|game|`src/game/game_F52B0.c`|1|func_150C7E00|
|game|`src/game/game_F5D80.c`|4|func_150C88D0, func_150C8A68, func_150C8DB8, func_150CA150|
|game|`src/game/game_F8590.c`|1|func_150CB1F4|
|game|`src/game/game_F9430.c`|1|func_150CBF80|
|game|`src/game/game_FA360.c`|1|func_150CD59C|
|game|`src/game/game_FB600.c`|1|func_150CE150|
|game|`src/game/game_FBBF0.c`|1|func_150CE740|
|game|`src/game/game_FC9E0.c`|1|func_150CF800|
|game|`src/game/game_FD1D0.c`|2|func_150D01A0, func_150D0534|
|game|`src/game/game_FE9E0.c`|1|func_150D1530|
|main|`asm/us/38C0.s`|1|func_800038C0 (uninventoried)|
|main|`asm/us/39B0.s`|1|func_800039B0 (uninventoried)|
|main|`asm/us/50A0.s`|5|func_800050A0 (uninventoried), func_800051C8 (uninventoried), func_800051E8 (uninventoried), func_80005218 (uninventoried), func_800052A0 (uninventoried)|
|main|`src/main/init_3C40.c`|1|func_80003C6C|
|main|`src/main/init_A420.c`|2|func_8000A420, func_8000A750|
|main|`src/main/init_B1B0.c`|1|func_8000CEAC|
|main|`src/main/init_EB00.c`|1|func_80010630|

## Code quality

|Session|FAKE|goto|reviewed|
|---|--:|--:|---|

## Static data

Data units start after code: every function of a segment matched first, then its `.data`/`.rodata`
moves to C following `skill://decomp-unit/data.md` (`tools/datadiff.py`, `tools/data_owners.py`,
`data_inc.us.txt`).

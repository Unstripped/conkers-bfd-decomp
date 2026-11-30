# US game_20AE20 single translation unit (`0x1DD970:0x1E84B0`)

[Structural families](README.md) · [Evidence index](../../../README.md)

`src/game/game_20AE20.c` covers game code `0x1DD970:0x1E84B0` as one original translation
unit. Until 2026-11-29 the range was five source files with boundaries chosen from call-graph
families: `game_20AE20` (`0x1DD970`), `done/game_20B050` (`0x1DDBA0`), `game_20B0D0`
(`0x1DDC20`), `game_20BDA0` (`0x1DE8F0`) and `game_20F9A0` (`0x1E24F0`). Object evidence (one
`.bss`, one `.rodata` order, no inner padding) shows they were one file, so they were merged
(2026-11-29b, D4H). Its `.bss`, `0x800E0A80:0x800E0C30`, is defined in C and placed by
`config/game/us-rodata.ld`; see [the .bss layout record](../../../data-layout/game_20ae20_bss.md).
The research was done at base `5ce4e1d6` (D4C).

## 1. Stores that share one `lui` (same-TU signature, Q0184/Q0308/Q0458)

Scan: every `lui $at,%hi(X)` followed within 16 instructions by two or more `$at` stores to
different labels, across all game asm.

| function | former file | stores | one lui |
|---|---|---|---|
| func_151E81EC | game_20F9A0 | D_800E0BA4, BA0 / D_800E0BA8, BAC | yes (2 pairs) |
| func_151E50C8 | game_20F9A0 | D_800E0BE2, BE1, modeOptions | yes |
| func_151DD970 | game_20AE20 | D_800E0BE2, BE1, modeOptions | yes |

No other game function has a shared-lui store into `0x800E0A80:0x800E0C40`. Control test: an
extern declaration, incomplete `u8 *D_800E0BA0[]` or complete `[4]` (4-aligned), still gives one
`lui` per store. Only a defining TU produces this pattern, so `modeOptions` is defined in the TU
that holds both func_151DD970 (`0x151DD970`) and func_151E50C8 (`0x151E50C8`).

## 2. References to `0x800E0BA0:0x800E0C00`

Asm references (GLOBAL_ASM functions at the time of the research):
- game_20AE20/func_151DD970: BE1 BE2 BE3 modeOptions (shared-lui stores)
- game_20B0D0/func_151DDC20: BE3
- game_20BDA0: func_151DE8F0 textStringTable; func_151E0424 modeOptions; func_151E1744 BB0 BB1 (address and lb) BC8
- game_20F9A0: func_151E2834 BB8 (address, sb) BD0 modeOptions; func_151E3344 BE3 modeOptions textStringTable;
  func_151E43DC BC8 BDC textStringTable; func_151E50C8 BE1 BE2 BE3 modeOptions (shared lui);
  func_151E565C BB0 BE6 modeOptions; func_151E5FF4 BB8; func_151E81EC BA0..BAC (shared lui)
- game_215960: func_151E89A0 BB0 BCC; func_151E966C BB0; func_151EA15C BD3 textStringTable;
  func_151EC648 BA0 (one lui per access, extern user); func_151EE184 textStringTable
- other files (extern users, never shared lui): game_11A680 BCE, game_197F20 BDC, game_33990 BFC modeOptions,
  game_50D80 BF4, game_B21B0 BE3, game_B4080 BB8 BD0, game_BC510 BE7 BCC textStringTable,
  game_C4DC0 BB8, game_CCD00 BB1

C references (matched code; plain externs, so no shared-lui pattern):
- 20AE20: func_151DD9E4 modeOptions
- 20BDA0: func_151DF1BC BE9; func_151E0B70 BA0; func_151E22BC, func_151E2404 modeOptions
- 20F9A0: func_151E24F0 BCE BEE; func_151E30C4 BB1 BD1; func_151E327C BB1; func_151E51EC BDC;
  func_151E6964 BD3 BD4 BEA; func_151E6BFC BD3 BD4; func_151E7E9C BE9; func_151E5FAC BEB; func_151E7F60 BA0
- other files: done/game_20A990 func_151DD8C0 BD2; game_215960 func_151E966C BB0, func_151E84B0 BD3;
  done/game_34F20 BD1; game_1E73B0 BCE; game_33990 func_15007558 modeOptions; game_981E0 BCE;
  game_B4080 BD0 BE7; game_CB3D0 BD0 modeOptions; game_CCD00 BB1

## 3. `.bss` extent of the TU

Labels referenced only by the five former files run from `0x800E0A80` to `0x800E0C20`. The
previous TU, done/game_20A990, references up to `0x800E0A74`; the next TU, game_215960, owns
`0x800E0C30` onward. The TU's `.bss` is `0x800E0A80:0x800E0C30`; both ends are 16-aligned.

## 4. `.text` boundaries (retail game code)

| boundary | former file start | padding before |
|---|---|---|
| 0x1DD970 | game_20AE20 | 1 nop: TU start |
| 0x1DDBA0 | done/game_20B050 | none (func_151DDB94 `jr ra; nop` ends exactly here) |
| 0x1DDC20 | game_20B0D0 | none |
| 0x1DE8F0 | game_20BDA0 | none (an empty `jr ra; nop` function ends here) |
| 0x1E24F0 | game_20F9A0 | none |
| 0x1E84B0 | game_215960 | 2 nops: TU end |

None of the four inner boundaries has 16-byte padding. For real TU ends that has a chance of
about (1/4)^4. The former boundaries came from call-graph families
([callback groups](game_raw_code_selected_callback_groups.md),
[empty-stub splits](game_raw_reconciled_empty_stub_splits.md),
[dispatch controller core](game_raw_dispatch_controller_core.md),
[extended code-selected groups](game_raw_extended_code_selected_groups.md),
[structural families](game_raw_structural_families_continued.md)), not from object evidence.

## 5. `.rodata` (ROM bytes)

`0x800AB570..0x800AB7D0` tables (former 20F9A0 and 20BDA0); `0x800AB7D4..7FC` strings of
20B0D0; `0x800AB800..898` strings of 20BDA0; `0x800AB89C..98F` strings and tables of 20F9A0;
`0x800AB990..9E3` 20BDA0 late rodata (0.05f, jump tables; the two matched tables are linked at
`0x800AB994`); `0x800AB9E4..A8F` 20F9A0 late rodata (floats, jump tables); `0x800ABA90`
game_215960 starts, 16-aligned. 20BDA0's rodata is split around 20F9A0's, which is impossible
for separate IDO objects: an object's `.rodata`, including its late rodata, is contiguous. It is
the single-TU order: tables, then strings in function order (20B0D0, 20BDA0,
20F9A0), then late rodata in function order (20BDA0, 20F9A0).

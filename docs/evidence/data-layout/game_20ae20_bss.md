# US game_20AE20 `.bss` (`0x800E0A80:0x800E0C30`)

[Data and section layout](README.md) · [TU evidence](../boundaries/game/families/game_20ae20_single_tu.md)

`src/game/game_20AE20.c` is one original TU (game code `0x1DD970:0x1E84B0`, merged 2026-11-29b).
Three of its functions store with one `lui` into its own `.bss` (func_151DD970, func_151E50C8:
`modeOptions`; func_151E81EC: `D_800E0BA0`), which IDO emits only when the TU defines the object
(Q0184/Q0308/Q0458). So the file defines its whole `.bss`, and
`config/game/us-rodata.ld` places it:

```
.game_bss_20ae20 0x800E0A80 (NOLOAD) : SUBALIGN(16) { *game_20AE20.o(.bss) }
ASSERT(SIZEOF(.game_bss_20ae20) == 0x1B0, ...)
```

The placement script is read before the generated integrated script, so it claims the object's
`.bss`; without it the section would land in `.game_bss` after the game code (`0x151FA130`) and
every relocated access would change. The section is NOLOAD: no image byte is added. The ROM check
proves the layout only through the text relocations (the GLOBAL_ASM functions keep their absolute
labels, resolved by `PROVIDE` for interior labels); the map shows the object's `.bss` at
`0x800E0A80`.

## Extent

The previous TU (done/game_20A990) references up to `0x800E0A74`; the next one (game_215960) owns
`0x800E0C30` onward. Every label from `0x800E0A80` to `0x800E0C20` is referenced by this TU's
functions (and some by extern users elsewhere). Both ends are 16-aligned.

## Objects

Defined at file scope above every function, in address order, non-static, with their splat or
symbol-file names. Types follow the access widths of the reference asm (all 64 labels of the
range) and the matched C; sizes run to the next object, constrained by IDO's `.bss` alignment
(Q0395: `[3]` aligns 2, `[4..7]` aligns 4, 8 bytes and more align 8; scalars their size).

| address | object | evidence |
|---|---|---|
| 0x800E0A80 | `s16 D_800E0A80` | lh/sh (func_151E8214, func_151E82B8, func_151EB96C) |
| 0x800E0A82 | `s16 D_800E0A82` | lh/sh (func_151E3344) |
| 0x800E0A84 | `s8 D_800E0A84` | lb/sb (func_151E3344) |
| 0x800E0A85 | `s8 D_800E0A85` | lb/sb (func_151DDC20) |
| 0x800E0A86 | `s8 D_800E0A86` | lb/sb (func_151E4BD8, func_151E53E8) |
| 0x800E0A88 | `void (*D_800E0A88)(void)` | lw/sw, called (func_151E4EE8) |
| 0x800E0A8C | `u8 D_800E0A8C` | sb (func_151DE7D4); u8 load (func_151E562C) |
| 0x800E0A90 | `s32 menuStateTimer` | lw/sw |
| 0x800E0A94 | `u8 D_800E0A94` | lbu |
| 0x800E0A95 | `u8 D_800E0A95` | lbu/sb |
| 0x800E0A96 | `s8 D_800E0A96` | lb/sb |
| 0x800E0A97 | `u8 D_800E0A97` | lbu/sb |
| 0x800E0A98 | `u8 D_800E0A98` | lbu/sb through its address (func_151DDC20) |
| 0x800E0A99 | `s8 D_800E0A99` | lb through its address (func_151DDC20) |
| 0x800E0AA0 | `s16 D_800E0AA0[4]` | sh/lh at +0, +2 (func_151E2834, func_151EA15C); no label at 0xAA4, and an object ending at 0xA9A must be 8-aligned to start at 0xAA0, so 8 bytes |
| 0x800E0AA8 | `u8 D_800E0AA8` | lbu, or-mask, sb (func_151E2834, func_151E565C) |
| 0x800E0AA9 | `s8 D_800E0AA9` | lb/sb |
| 0x800E0AAA | `s8 D_800E0AAA` | sb -1 |
| 0x800E0AB0 | `s8 D_800E0AB0[16]` | func_151E2834 fills it with -1 in the same 16-step loop that clears 0xAC0..0xACF; lb/sb at +0..+3 |
| 0x800E0AC0 | `s8 D_800E0AC0[16]` | the loop above (end label 0xAD0); lb at +0..+3 (func_151E4BD8), address +4 (func_151E43DC) |
| 0x800E0AD0 | `u8 D_800E0AD0[0x20]` | bzero(0x20) (func_151E2834) |
| 0x800E0AF0 | `u8 D_800E0AF0[0x98]` | the menu state record `D_8008FDD4` points to (func_151E50C8); runs to the next label |
| 0x800E0B88 | `u8 **D_800E0B88` | lw/sw, allocated table (func_151E6964) |
| 0x800E0B8C | `u8 D_800E0B8C` | lbu/sb |
| 0x800E0B90 | `s8 D_800E0B90[4]` | indexed lb/sb (func_151E0B70) |
| 0x800E0B94 | `u8 menuState` | lbu everywhere; s8 parts only stored to it |
| 0x800E0B95..0x800E0B98 | `u8 D_800E0B95`..`D_800E0B98` | lbu/sb |
| 0x800E0B99 | `s8 D_800E0B99` | sb, lbu (func_15007B3C) |
| 0x800E0B9A | `s16 D_800E0B9A` | lh/sh |
| 0x800E0BA0 | `u8 *D_800E0BA0[4]` | four actor slots (func_151E0B70, func_151E7F60); shared-lui stores (func_151E81EC) |
| 0x800E0BB0 | `s8 D_800E0BB0` | lb (func_151E1744, func_151E89A0, func_151E966C); `addiu` in func_151E0B70 is the 0xBA0 loop end |
| 0x800E0BB1 | `s8 D_800E0BB1` | lb/sb |
| 0x800E0BB8 | `u8 D_800E0BB8[16]` | bzero(0x10) (func_151E2834); sb +0 (func_151E5FF4) |
| 0x800E0BC8 | `s8 D_800E0BC8[4]` | address taken (func_151E1744, func_151E43DC) |
| 0x800E0BCC | `s16 D_800E0BCC` | sh/lhu |
| 0x800E0BCE | `s8 D_800E0BCE[2]` | indexed sb (func_151E24F0) |
| 0x800E0BD0 | `s8 D_800E0BD0` | lb/sb |
| 0x800E0BD1 | `u8 D_800E0BD1` | lbu |
| 0x800E0BD2 | `s8 D_800E0BD2` | s8 in done/game_20A990 |
| 0x800E0BD3 | `s8 D_800E0BD3` | lb/sb |
| 0x800E0BD4 | `u8 *D_800E0BD4` | lw/sw |
| 0x800E0BD8 | `u8 **textStringTable` | lw |
| 0x800E0BDC | `u8 D_800E0BDC` | lbu/sb |
| 0x800E0BE0 | `s8 modeOptions[0x1C]` | 23 option bytes used here (func_151DD9E4 loop; 0xBE1..0xBF4 are element labels); shared-lui stores (func_151DD970, func_151E50C8); game_33990 copies 0x1C bytes (loop end label 0xBFC). 0x1C bytes is also what puts `D_800E0C00` at 0xC00: a 23-byte object ends at 0xBF7 and the next 8-aligned slot is 0xBF8 (tried: the object then sat at 0xBF8) |
| 0x800E0C00 | `s8 D_800E0C00[16]` | indexed lb/sb, cleared to 0xC10 (func_151DE8F0) |
| 0x800E0C10 | `s16 D_800E0C10[2]` | sh +0, +2 (func_151E2834); per-player index (func_151E43DC) |
| 0x800E0C18 | `s32 D_800E0C18[2]` | sw +0, +4 (func_151E2834); 8-aligned after 0xC14 |
| 0x800E0C20 | `s8 D_800E0C20` | lb/sb |

The gaps (0xA87, 0xA8D..0xA8F, 0xA9A..0xA9F, 0xAAB..0xAAF, 0xB8D..0xB8F, 0xB9C..0xB9F,
0xBB2..0xBB7, 0xBDD..0xBDF, 0xC14..0xC17, 0xC21..0xC2F) are IDO alignment padding of the next
object and the 16-byte section end.

## Check

`mips-linux-gnu-nm -n` of the compiled object lists the 51 objects at offsets 0x0..0x1A0 in
address order (the definitions sit above every function, so their symbol numbers follow address
order: Q1470, Q0565); `objdump -h` gives a 0x1B0-byte `.bss` with 16-byte alignment, which the
`ASSERT` pins. In the integrated map the section starts at `0x800E0A80`.

# US game_C8950 `.bss` (`0x800D2F60:0x800D2FB0`)

[Data and section layout](README.md)

`src/game/game_C8950.c` (game code `0x9B4A0`) defines `commandWords`, the argument buffer of the two
variadic command dispatchers `func_1509BE40` and `func_1509BFB0`. Each packs `descriptor`, `first` and the
remaining `va_arg` words into it, calls a handler table entry with its address, and restores
`commandWordCount`. Both store `commandWords[0]` (`sw %lo(commandWords)` at `0x1509BEA0`/`0x1509C010`) and
`commandWords[1]` (`D_800D2F64`) through ONE `lui $at` (`0x1509BE8C`/`0x1509BFFC`). IDO shares that `lui`
only when the TU defines the array (Q0184, Q0415); with `extern s32 commandWords[]` or a sized extern each
store gets its own `lui`, and as1 lifts the `[0]` store above `andi 0xF000` (full=11; continue unit
2026-12-01, D7J). So the file defines `s32 commandWords[20];` and `config/game/us-rodata.ld` places its
`.bss`, as for [game_CD5A0](game_cd5a0_bss.md):

```
.game_bss_c8950 0x800D2F60 (NOLOAD) : SUBALIGN(16) { *game_C8950.o(.bss) }
ASSERT(SIZEOF(.game_bss_c8950) == 0x50, ...)
```

| Object | Size | Type in C | References (reference split `reference/game/us/asm`) |
|---|---|---|---|
| `commandWords` | 0x50 | `s32[20]` | game_C8950 only (`9B4A0.s`): `func_1509BE40`/`func_1509BFB0` stores to `[0]` (`commandWords`) and `[1]` (`D_800D2F64`), the indexed varargs loop base `commandWords` (`addiu` at `0x1509BEC4`/`0x1509BF04`/`0x1509C034`/`0x1509C074`) and the handler argument (`0x1509BF84`/`0x1509C0F4`); game_CC4A0's C declares it extern |

## Extent

- **Start `0x800D2F60`.** 16-aligned. Below it, `D_800D2F58` is a word that game_C8950 (`9B4A0.s`) and
  game_CCD00 (`9F850.s`) both reference, so it is a separate global; no label in `0x800D2F5C:0x800D2F60` is
  referenced.
- **No split inside.** The only labels referenced in `0x800D2F60:0x800D2FB0` are `commandWords` and
  `D_800D2F64` (its element `[1]`), both from `9B4A0.s`.
- **End `0x800D2FB0`.** The next referenced label is `D_800D2FB0`, used only by game_C9EC0 (`9CA10.s`), so
  the array is at most 0x50 bytes; `s32[20]` fills exactly that, and 0x50 is the section size with no end pad.
  The varargs loop writes `count` words without a bound check, so the declared size records the extent, not a
  limit the code enforces.

Placing the object changes no image byte (NOLOAD); the gate proves the address through the matched functions'
text relocations. The symbol file keeps `commandWords = 0x800D2F60;` for the other references.

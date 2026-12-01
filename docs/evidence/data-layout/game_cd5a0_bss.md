# US game_CD5A0 `.bss` (`0x800D3010:0x800D3090`)

[Data and section layout](README.md)

`src/game/game_CD5A0.c` (game code `0xA00F0`, functions `func_150A00F0`..`func_150A0374`)
defines its own `.bss`. `func_150A00F0` clears the ten 0xC-byte records `D_800D3010` with a loop
IDO unrolled by four; the two leftover records are cleared before the loop, and their stores
share `lui $at` across symbols: `0x150A00F8` serves `sw $zero, D_800D3014` (`0x150A00FC`) and
`sb D_800D3010` (`0x150A0104`); `0x150A0108` serves `sw $zero, D_800D3018` (`0x150A010C`) and
`sb D_800D301C` (`0x150A0124`); `0x150A0128` serves `sw $zero, D_800D3020` (`0x150A012C`) and
`sw $zero, D_800D3024` (`0x150A0130`). IDO shares the `lui` only when the TU defines the array
(Q0415; as an extern the same C emits one `lui` per store, 3 instructions more). So the file
defines the array above every function and `config/game/us-rodata.ld` places it, as for
[game_E4070](game_e4070_bss.md) and [game_CDE80](game_cde80_float_constant.md):

```
.game_bss_cd5a0 0x800D3010 (NOLOAD) : SUBALIGN(16) { *game_CD5A0.o(.bss) }
ASSERT(SIZEOF(.game_bss_cd5a0) == 0x80, ...)
```

| Object | Size | Type in C | References (reference split `reference/game/us/asm`) |
|---|---|---|---|
| `D_800D3010` | 0x78 | `GameCD5A0Record[10]` (bitfield word, `field_4`, `field_8`) | game_CD5A0 only (`A00F0.s`): `func_150A00F0` elements `[0]` (`D_800D3010`, `D_800D3014`, `D_800D3018`), `[1]` (`D_800D301C`, `D_800D3020`, `D_800D3024`), loop start `&[2]` (`D_800D3028`), loop end `&[10]` (`D_800D3088`); `func_150A019C` base and end `D_800D3088`; `func_150A0264`, `func_150A02D0` indexed `[arg0]` (`D_800D3010`), `[arg0].field_4` (`D_800D3014`, `func_150A02D0` case 2 and `func_150A0374`) |

## Extent

- **Start `0x800D3010`.** The array starts 16-aligned. Below it, game_CCD00 (`9F850.s`,
  `func_1509F850`) stores the words `D_800D3000` and `D_800D3004`, ending at `0x800D3008`; no
  label in `0x800D3008:0x800D3010` is referenced and game_CD5A0 references nothing below
  `0x800D3010`.
- **No split inside.** Every reference into `0x800D3010:0x800D3088` comes from `A00F0.s`; the
  16-aligned addresses inside (`0x800D3020`..`0x800D3080`) fall in records the same functions
  index, so no other TU can start there.
- **End `0x800D3090`.** The array ends at `0x800D3088`; `D_800D3088` is only the loop-end address
  (`lui`/`addiu`, never loaded or stored), no label in `0x800D3088:0x800D3090` is referenced,
  and game_CDE80's `.bss` (the function-local `static u8` `D_800D3090`, `A09D0.s`) starts at
  `0x800D3090`. Size `0x78` plus 8 bytes of end pad = `0x80`.

Placing the object changes no image byte (NOLOAD); the gate proves the address through the
matched functions' text relocations. With the TU-defined array, the file's punned accesses
(`*(s32 *)((u8 *)D_800D3014 + arg0 * 0xC)`, the unused `extern D_800D3088`) become
`D_800D3010[arg0].field_4` indexing. Continue unit 2026-11-30b (D6M evidence).

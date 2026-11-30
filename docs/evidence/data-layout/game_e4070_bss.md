# US game_E4070 `.bss` (`0x800D9890:0x800D98C0`)

[Data and section layout](README.md)

`src/game/game_E4070.c` (game code `0xB6BC0`, functions `func_150B6BC0`..`func_150B791C`)
defines its own `.bss`. `func_150B6C90` clears the ten-slot effect-handle table `D_800D9898`
with a loop IDO unrolled by four: the two leftover stores `sw $zero, D_800D9898` (`0x150B6D04`)
and `sw $zero, D_800D989C` (`0x150B6D08`) share one `lui $at` (`0x150B6CF0`), which IDO emits only
when the TU defines the array (Q0184; an extern array gets one `lui` per store). So the file
defines the objects in address order above every function and `config/game/us-rodata.ld` places
them, as for [game_33990](game_33990_bss.md) and [game_20AE20](game_20ae20_bss.md):

```
.game_bss_e4070 0x800D9890 (NOLOAD) : SUBALIGN(16) { *game_E4070.o(.bss) }
ASSERT(SIZEOF(.game_bss_e4070) == 0x30, ...)
```

| Object | Size | Type in C | References (reference split `reference/game/us/asm`) |
|---|---|---|---|
| `D_800D9890` | 1 (+3 pad) | `s8` state | game_E4070 (`sb`/`lb`, `B6BC0.s`), game_50D80 `func_1502460C` (`sb`, `238D0.s`), game_3BA70 (`sb $zero`, `E5C0.s`) |
| `D_800D9894` | 4 | `void *` handle | game_E4070 (`B6BC0.s`), game_3BA70 (`sw $zero`, `E5C0.s`) |
| `D_800D9898` | 0x28 | `void *[10]` handles | game_E4070 only: elements `[0]`, `[1]`, `[2]` (`D_800D98A0`), `[3]` (`D_800D98A4`), `[4]`, `[8]`, indexed `[arg1]`, loop end `&D_800D9898[10]` (`D_800D98C0`) |

## Extent

- **Start `0x800D9890`.** The TU defines `D_800D9898`, which is not 16-aligned; a TU's `.bss`
  starts 16-aligned, so it starts at `0x800D9890` or lower. Below it, `D_800D9860` is a 0x24-byte
  collision record (`Game71820Hit`: game_1FC830 `1CF380.s`, and its `flags` byte `D_800D987C`
  from `12FE0.s`) ending at `0x800D9884`; game_E4070 references nothing in
  `0x800D9860:0x800D9890`, and no label in `0x800D9884:0x800D9890` is referenced. A start at
  `0x800D9860` would need game_E4070 to define that record and 12 unreferenced bytes before
  `D_800D9890`; the plain reading is a TU boundary at `0x800D9890`, so the TU owns `D_800D9890`
  and `D_800D9894` (other TUs reach them through the integrated link's PROVIDE lines).
- **End `0x800D98C0`.** The table ends at `0x800D98C0`, which is 16-aligned; no label in
  `0x800D98C0:0x800D98D0` is referenced, and the next object `D_800D98D0` belongs to later code
  (game_F21D0 `C4D20.s`, game_3BA70 `E5C0.s`, game_3C740 `F290.s`). Size `0x30`, no end pad.

Placing the objects changes no image byte (NOLOAD); the gate proves the addresses through the
matched functions' text relocations. With the TU-defined array, the file's former punned
accesses (`(&D_800D9898)[k]`, `D_800D98A4`, `&D_800D98C0`) become `D_800D9898[k]` indexing.
Continue unit 2026-11-30 (D5B evidence, lead carve).

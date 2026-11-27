# Game text zero-tail classification at `0x1EF000`

The 64-byte interval `0x1EF000:0x1EF040` of the game code image is a
zero-filled text tail. It follows `func_151EEFF0`, the last function of the
`game/game_215960` C unit (`lui at; sw zero,%lo(D_800E9D00)(at); jr ra; nop`,
ending exactly at the 16-aligned `0x1EF000`), and precedes the exact
`piread.o` object beginning at `0x1EF040`; see the
[SDK object evidence](../libraries/game_sdk_additional_objects.md). All sixteen
words are zero (range SHA-1 `c8d7d0ef0eedfa82d2ea1aa592845b9a6d4b02b7`, the
same bytes as the main tail at `0x226B0`).

IDO pads a unit's `.text` only to 16 bytes, so as C `game_215960.o` ends at
`0x1EF000` and these words cannot belong to its object; with the words inside
`func_151EEFF0`'s `GLOBAL_ASM` body the unit's C was 0x40 bytes short.

The canonical profile classifies the interval as `data` with explicit `.text`
linker ordering, preserving its exact position and bytes, following the
[main text zero tail](main_text_zero_tail_226b0.md). The neutral name
`game/data/padding_1EF000` describes the storage, not its unknown original
object owner. No function or source unit is invented for the tail and no
C-match credit is awarded.

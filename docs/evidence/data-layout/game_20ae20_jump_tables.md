# US game_20AE20 func_151E3344 option-menu switch tables and literals

[Data and section layout](README.md) · [func_151E22BC / func_151E2404 tables](game_20bda0_jump_table.md) ·
[TU evidence](../boundaries/game/families/game_20ae20_single_tu.md)

`func_151E3344` (game_20AE20, text base `0x151DD970`, `[0x1DD970, c, game/game_20AE20]`; object `.text` 0xAB40)
draws the mode-option menu: it lays out the rows selected by `mask` (when animating, along a `catmullRomEvaluate`
curve driven by `func_15047D60(D_8008FE38 * 3.14159f - 1.570795f) * 0.5f + 0.5f`), queues each row's label and
value through `hudLayoutQueue` by row kind, clamps `modeOptions` to `modeOptionMinimums` / `modeOptionMaximums`,
stores `0.075f` / `-0.075f` to `D_8008FE3C` on input bits 8 / 4, and when sliding offsets the cursor
arrows by `20.0f * func_15047D60(menuSlideOffset * 3.1415f)` and advances `menuSlideOffset` by
`0.1f * frameTicks`. It is the only reader of `D_800AB9E4`, `D_800AB9E8` and `D_800ABA1C` ... `D_800ABA28`
(`asm/nonmatchings/game_20AE20/func_151E3344.s`, one `%hi`/`%lo` pair each; no other reference function or
`src/` file names them), so the C spells them as the literals below. Two `switch`es on the row kind dispatch
through `jtbl_800AB9EC_game` and `jtbl_800ABA04_game` (`addiu -0x7A` / `sltiu 6`, kinds 0x7A ... 0x7F). With the
function in C (continue unit 2026-12-05, D11E; literals W11E) it is text-identical to the target; before linking
the object differs only in the `%lo` addends of its eight `.rodata` loads.

| Selector | `jtbl_800AB9EC_game` (`0x800AB9EC`) | Row text | `jtbl_800ABA04_game` (`0x800ABA04`) |
| --- | --- | --- | --- |
| 0x7A | `0x151E3AFC` | `D_800AB8A8` / `D_800AB8AC` by value | `0x151E3C38` (`offset += 2`) |
| 0x7B | `0x151E3B34` | `D_800AB8B0` / `D_800AB8B4` by `D_800E0BE3` | `0x151E3C38` |
| 0x7C | `0x151E3B7C` | `D_800AB8B8`, value * 1000 | `0x151E3C38` |
| 0x7D | `0x151E3BA4` | `D_800AB8BC` / string 0x73 by value | `0x151E3C38` |
| 0x7E | `0x151E3AE4` | `D_800AB8A4`, value | `0x151E3C38` |
| 0x7F | `0x151E3AC4` | string 0 or 1 by value | `0x151E3C38` |

The first table's case blocks follow source order (0x7F, 0x7E, 0x7A, 0x7B, 0x7C, 0x7D, ascending targets); the
second switch's six cases share one body, so all six words are equal.

## Object `.rodata` and ROM

IDO emits the object's `.rodata` in function order and, within `func_151E3344`, in code order, so the generated
`game_20AE20.o` holds 0xA0 bytes: `func_151E22BC`'s and `func_151E2404`'s tables (unchanged), then
`func_151E3344`'s words, then one zero alignment pair. 32 words carry `R_MIPS_32` relocations against `.text`;
object word + `0x151DD970` must equal the ROM word. Every word was compared with the checksum-validated US ROM
(SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`, `rom_game_data()` from
`scripts/verify_game_rodata.py`), and every `.rodata` `R_MIPS_HI16` / `R_MIPS_LO16` pair against the `lui` / load
immediates of the US ROM code.

| Object offset | Runtime address | Contents | ROM words | HI16 / LO16 site (`.text`) |
| --- | --- | --- | --- | --- |
| 0x0 ... 0x24 | `0x800AB994` | `func_151E22BC` table, 10 words (+ text base) | `151E2384` ... `151E23C0` | 0x4A00 / 0x4A08 |
| 0x28 ... 0x4C | `0x800AB9BC` | `func_151E2404` table, 10 words (+ text base) | `151E2490` ... `151E24BC` | 0x4B0C / 0x4B14 |
| 0x50 | `0x800AB9E4` | `3.14159f` | `40490FD0` | 0x5CF0 / 0x5CF4 |
| 0x54 | `0x800AB9E8` | `1.570795f` | `3FC90FD0` | 0x5CF8 / 0x5CFC |
| 0x58 ... 0x6C | `0x800AB9EC` | `jtbl_800AB9EC_game`, 6 words (+ text base) | `151E3AFC` ... `151E3AC4` | 0x6140 / 0x6148 |
| 0x70 ... 0x84 | `0x800ABA04` | `jtbl_800ABA04_game`, 6 words (+ text base) | `151E3C38` x 6 | 0x62B4 / 0x62BC |
| 0x88 | `0x800ABA1C` | `0.075f` | `3D99999A` | 0x6430 / 0x6434 |
| 0x8C | `0x800ABA20` | `-0.075f` | `BD99999A` | 0x6448 / 0x6460 |
| 0x90 | `0x800ABA24` | `3.1415f` | `40490E56` | 0x6798 / 0x67C0 |
| 0x94 | `0x800ABA28` | `0.1f` | `3DCCCCCD` | 0x6874 / 0x6878 |
| 0x98, 0x9C | `0x800ABA2C` | zero alignment | `3F5EB852 358637BD` (not this object's) | - |

The payload `0x800AB994..0x800ABA2B` equals the ROM contiguously, so the unit keeps one whole-object mapping:
`.game_rodata_20ae20 0x800AB994 (INFO)` with an exact 0xA0 size assertion and
`__game_rodata_20ae20_payload_size = 0x98`. The two ROM words under the object's alignment pair, `D_800ABA2C`
(0.87f) and `D_800ABA30` (1e-06f), are `extern f32` reads of `menuFadeOutUpdate` later in the same file, like
`D_800ABA34`: the build compares only the payload with the ROM, checks the alignment bytes zero-filled in the object
and overlays only the payload, so those ROM bytes stay as they are. `config/data/us.json` keeps the owner record at
`0x800AB994`. Had the six words stayed `extern`, the object's tables would sit eight bytes before their ROM words
and the unit would need a `scripts/split_game_rodata.py` layout.

A whole-unit link of the generated object (`.text` at `0x151DD970`, this mapping, the unit's `.data` and `.bss`
placements, every other relocated symbol from the integrated game ELF) reproduces the unit's ROM code byte for
byte, and `verify_game_rodata.verify` accepts both INFO sections.

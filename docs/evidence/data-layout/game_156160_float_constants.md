# US game_156160 camera follow constants and func_15128CB0 command switch table

`func_15129934` moves a follow camera toward its target, eases each axis and probes the floor below it. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_156160/func_15129934.s` address three consecutive words at
`0x800A3614..0x800A361F` (`15129A1C`/`15129A20`, `15129B7C`/`15129B80`, `15129BC0`/`15129BC4`). No other
reference function touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds these big-endian words, and each round trips as the literal used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A3614` | `3F99999A` | `1.2f` (vertical follow scale) |
| `0x800A3618` | `C61C4000` | `-10000.0f` (floor probe depth argument) |
| `0x800A361C` | `C61C4000` | `-10000.0f` (no-floor sentinel compare; IDO emits a separate word per use) |

With `extern f32 D_800A3614/18/1C` the deferred body scored CURRENT 2152; as literals the function is
`CURRENT (0)`.

Before `func_15128CB0` was matched, the generated `game_156160.o` had 0x10 bytes of `.rodata` (these three
constants and 4 zero alignment bytes, no data relocations), mapped whole as `.game_rodata_156160 0x800A3614 (INFO)`
with a 0x10 extent assertion and a 0xC payload; the preceding word `0x800A3610` was the extern `D_800A3610` of
`func_151298C0`. The next word, `0x800A3620` (`3C8EFA35`), is an extern of game_1570E0's `func_15129C30` and is not
owned here.

## func_15128CB0's command switch and the split (continue unit 2026-12-05)

`func_15128CB0` (the unit's first function: text base `0x15128CB0`, `[0x128CB0, c, game/game_156160]`; object `.text`
0x0, size 0xC10) drains the camera's command queue and switches on each command's type, 1 through 10: raw
`addiu t7,t6,-1` and `sltiu at,t7,0xA` (`15128DFC`/`15128E00`); other types branch to `15129878`, the loop test. Its
HI16/LO16 pair for `jtbl_800A35D8_game` is `15128E0C`/`15128E14` (object `.text` 0x15C / 0x164), so the table is 10
words at `0x800A35D8..0x800A35FF`. Its other raw pairs address `D_800A35D0` (`15128DB8`/`15128DBC`) and `D_800A35D4`
(`15128DC0`/`15128DC4`), both loaded once before the loop, and `D_800A3600` (`1512977C`/`15129780`). No other
reference function reads these words. The checksum-validated ROM holds:

| Address | Word | Content |
| --- | --- | --- |
| `0x800A35D0` | `4479C000` | `999.0f` (unset-heading sentinel) |
| `0x800A35D4` | `3C8EFA35` | `0.017453292f` (degrees to radians) |
| `0x800A35D8` | `151297C8` | case 1 |
| `0x800A35DC`..`0x800A35E4` | `15129878` x3 | cases 2-4: no arm, the loop test |
| `0x800A35E8` | `15128E20` | case 5 |
| `0x800A35EC` | `15128FA4` | case 6 |
| `0x800A35F0` | `15129454` | case 7 |
| `0x800A35F4` | `151293F0` | case 8 |
| `0x800A35F8` | `15129404` | case 9 |
| `0x800A35FC` | `15129414` | case 10 |
| `0x800A3600` | `C61C4000` | `-10000.0f` (floor probe depth argument) |
| `0x800A3604`..`0x800A360C` | `00000000` x3 | zero |
| `0x800A3610` | `3C360B61` | `0.011111111f` (1/90; `func_151298C0`, `151298F0`/`15129918`) |

Every table target lies inside `func_15128CB0`. IDO pads an object's `.rodata` to 16 bytes only at its end, so the
three zero words show that the original build ended an object after `func_15128CB0`; the unit stays one C file.
With `func_15128CB0` in C (continue unit 2026-12-05) it is text-identical to the target, and `D_800A3610` is written
as the literal `0.011111111f` in `func_151298C0`, its only reader: the text is unchanged (only the LO16 addends into
the object's own `.rodata` differ, and they resolve to the same addresses).

The generated `game_156160.o` now has 0x50 bytes of `.rodata` in function order: `999.0f` and `0.017453292f`
(object 0x0), the table (object 0x8, 10 `R_MIPS_32` words against `.text`), `-10000.0f` (0x30), the 1/90 literal
(0x34), `func_15129934`'s three constants (0x38..0x43) and 12 zero alignment bytes. Resolved at the text base, every
table word equals its ROM word, and every literal equals its ROM word. The object has no bytes for the ROM's zero
words, so it cannot be mapped at one address: `scripts/split_game_rodata.py` splits it into `.rodata.156160_0` (0x8
at `0x800A35D0`), `.rodata.156160_8` (0x28 at `0x800A35D8`, the table's one reviewed dispatch site),
`.rodata.156160_30` (0x4 at `0x800A3600`) and `.rodata.156160_34` (0x10 at `0x800A3610`), each mapped in
`config/game/us-rodata.ld` with an exact size assertion (see [game rodata literal
sub-pools](game_rodata_literal_sub_pools.md)). A table range covers only its relocated words, so the literals on
either side of the table are separate pools. The whole-object section, its 0x10 extent assertion and 0xC payload
symbol are retired, and `config/data/us.json` records the four owners. No reference assembly, compiler flag or
verifier change is involved.

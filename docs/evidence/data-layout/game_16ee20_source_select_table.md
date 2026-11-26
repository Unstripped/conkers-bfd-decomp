# US switch table for func_1514306C (game_16EE20)

`func_1514306C(arg0, arg1, arg2, sel)` picks a source word by the `u8` selector: the raw code subtracts 1, bounds
the index with `sltiu 6` and loads the target from `jtbl_800A562C_game` (HI16/LO16 at `1514308C` and `15143094`,
unit text offsets 0x171C / 0x1724). The six words, read from the US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with `rom_game_data` from
`scripts/verify_game_rodata.py`, are:

| Selector | Target | Result |
| --- | --- | --- |
| 1 | `0x151430B8` | `0` |
| 2 | `0x151430C0` | `D_80091564[arg1]` |
| 3 | `0x151430AC` | `D_80091514` |
| 4 | `0x151430A0` | `D_800915B0` |
| 5 | `0x151430D4` | `arg1` |
| 6 | `0x151430DC` | `*arg0` when below `0x10000000`, else `((s32 *)*arg0)[arg2]` |
| other | `0x15143108` | `D_80090B60[arg1].field0[arg2]` (bounds-check fall-through) |

The case bodies appear in the raw code in the order 4, 3, 1, 2, 5, 6, which is the source order of the C
`switch`. An older deferred candidate in the unit had selectors 1 to 4 in raw-code order and so mapped them to
the wrong bodies.

The table is 0x18 bytes with no alignment of its own; it occupies the gap between the `func_15141CC0` table
(`0x800A5430`, 0x40 bytes) and the unchanged extern literals at `0x800A5470..0x800A5627`, ending where the
`func_151441A4` table starts (`0x800A5648`). In the object's `.rodata` it lands at offset 0x258, between those two
tables, so the reviewed `scripts/split_game_rodata.py` layout gains the range `(0x258, 0x18, 0x171C, 0x1724)` and
every later range moves up by 0x18: the `func_151441A4` table to 0x270, the `func_151442FC` table to 0x284 and the
`func_1514470C` literal to 0x2BC. The object extent grows from 0x2B0 to 0x2C0 (0x2C0 payload, no alignment bytes).
`config/game/us-rodata.ld` names the sections by their new offsets (`.rodata.16ee20_258/_270/_284/_2bc`) with exact
size assertions, the runtime addresses of the existing ranges are unchanged, and `config/data/us.json` records the
new owner entry. `verify_game_rodata.py` compares all linked payloads, including the new table's relocated targets,
with the ROM. No `.text`, reference assembly or verifier change is involved.

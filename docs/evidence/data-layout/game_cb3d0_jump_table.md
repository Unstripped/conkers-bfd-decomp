# US switch table for game_CB3D0

`func_1509DFC4` dispatches its command selector 0 through 26 (`sltiu at,a1,0x1B`
at `0x1509DFD8`) through twenty-seven word-sized jump targets. The raw HI16/LO16
address pair (`jtbl_8009F304_game`, code offsets `0x9DFE4` and `0x9DFEC`)
identifies the table at `0x8009F304` in the separately loaded US game-data
archive.

| Selector | Target | Selector | Target |
| --- | --- | --- | --- |
| 0 | `0x1509DFF8` | 14 | `0x1509E13C` |
| 1 | `0x1509E008` | 15 | `0x1509E14C` |
| 2 | `0x1509E064` | 16 | `0x1509E160` |
| 3 | `0x1509E074` | 17 | `0x1509E1B0` |
| 4 | `0x1509E084` | 18 | `0x1509E1C8` |
| 5 | `0x1509E094` | 19 | `0x1509E1E4` |
| 6 | `0x1509E0A4` | 20 | `0x1509E1F8` |
| 7 | `0x1509E0B4` | 21 | `0x1509E20C` |
| 8 | `0x1509E0C4` | 22 | `0x1509E220` |
| 9 | `0x1509E0D4` | 23 | `0x1509E234` |
| 10 | `0x1509E0F8` | 24 | `0x1509E3AC` |
| 11 | `0x1509E108` | 25 | `0x1509E244` |
| 12 | `0x1509E118` | 26 | `0x1509E2F8` |
| 13 | `0x1509E12C` | | |

All twenty-seven words were read from the checksum-validated US ROM (normalized
SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) using `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`); every target lies
inside `func_1509DFC4`. The object contains a 112-byte `.rodata` section with
twenty-seven word relocations against `.text`, 108 payload bytes and four zero
alignment bytes.

The mapping in `config/game/us-rodata.ld` places this section at `0x8009F304`
as informational data with `SUBALIGN(4)`, an exact 112-byte size assertion and
a 108-byte payload-size symbol. The existing verifier compares every relocated
payload byte with the ROM and checks that the alignment bytes are zero. No
padding is added and no verification rule is changed.

The other member, `func_1509E3DC`, is still `GLOBAL_ASM`; its own table
starts right after this one at `0x8009F370` (ROM words `0x1509E408`,
`0x1509E424`, `0x1509E478`, ...) and stays an external reference. When that
function is matched in C with its `switch`, the unit's `.rodata` grows by its
table and the extent assertion must grow with it.

# US switch tables for game_CBDB0

The unit's `.rodata` holds two jump tables, in function order, at `0x8009F3F0`
in the separately loaded US game-data archive.

`func_1509E900` dispatches its command selector 0 through 18 (`sltiu at,t6,0x13`
at `0x1509E934`) through nineteen word-sized jump targets. The raw HI16/LO16
address pair (`jtbl_8009F3F0_game`, code offsets `0x9E940` and `0x9E948`)
identifies the table at `0x8009F3F0`.

| Selector | Target | Selector | Target |
| --- | --- | --- | --- |
| 0 | `0x1509E954` | 10 | `0x1509EBBC` |
| 1 | `0x1509E978` | 11 | `0x1509EC14` |
| 2 | `0x1509E988` | 12 | `0x1509E9C8` |
| 3 | `0x1509EA40` | 13 | `0x1509EC2C` |
| 4 | `0x1509EAD8` | 14 | `0x1509EC4C` |
| 5 | `0x1509EB18` | 15 | `0x1509EC88` |
| 6 | `0x1509EB28` | 16 | `0x1509ECE8` |
| 7 | `0x1509EB4C` | 17 | `0x1509ED48` |
| 8 | `0x1509EB80` | 18 | `0x1509ED54` |
| 9 | `0x1509EBAC` | | |

`func_1509ED74` dispatches its query selector 19 through 35 through seventeen
word-sized jump targets. The raw HI16/LO16 address pair (`jtbl_8009F43C_game`,
code offsets `0x9EDBC` and `0x9EDC4`) identifies the table at `0x8009F43C`,
directly after the first one.

| Selector | Target | Selector | Target |
| --- | --- | --- | --- |
| 19 | `0x1509EDD0` | 28 | `0x1509EEF0` |
| 20 | `0x1509EDE4` | 29 | `0x1509EF00` |
| 21 | `0x1509EE10` | 30 | `0x1509EF08` |
| 22 | `0x1509EE6C` | 31 | `0x1509EF10` |
| 23 | `0x1509EE90` | 32 | `0x1509EF18` |
| 24 | `0x1509EEB0` | 33 | `0x1509EF2C` |
| 25 | `0x1509EEB8` | 34 | `0x1509EF68` |
| 26 | `0x1509EED8` | 35 | `0x1509EFC8` |
| 27 | `0x1509EEE0` | | |

All thirty-six words were read from the checksum-validated US ROM (normalized
SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) using `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`); every target lies
inside the function that loads its table. The object contains a 144-byte
`.rodata` section with thirty-six word relocations against `.text`, 144 payload
bytes and no alignment bytes.

The mapping in `config/game/us-rodata.ld` places this section at `0x8009F3F0`
as informational data with `SUBALIGN(4)`, an exact 144-byte size assertion and
a 144-byte payload-size symbol. The existing verifier compares every relocated
payload byte with the ROM. No padding is added and no verification rule is
changed. (Until `func_1509E900` was matched in C the section held only the
second table and was placed at `0x8009F43C`.)

# US game_14BC30 func_1511E780 switch table, literals and double

`func_1511E780` (the unit's only function) dispatches a 0-13 selector (`sltiu at,v1,0xE` at `0x1511E8E4`) through a
14-word jump table. Its raw HI16/LO16 pair (`jtbl_800A331C_game`, `lui at` at `0x1511E8EC`, `lw t5` at `0x1511E8F4`;
object `.text` offsets `0x16C`/`0x174` from the unit start `0x1511E780`) addresses `0x800A331C` in the separately
loaded US game-data archive.

| Selector | Target | Selector | Target |
| --- | --- | --- | --- |
| 0 | `0x1511E900` | 7 | `0x1511EA48` |
| 1, 5, 9 | `0x1511EC24` (default arm) | 8 | `0x1511E9E0` |
| 2 | `0x1511E9E0` | 10 | `0x1511EAB0` |
| 3 | `0x1511E970` | 11 | `0x1511EAD8` |
| 4, 6 | `0x1511EA48` | 12 | `0x1511EBA8` |
| | | 13 | `0x1511EBD0` |

The function's literals follow: six single-precision words at `0x800A3354`..`0x800A3368` (`3C23D70A 3D23D70A 41490FDB
41490FDB 3C23D70A 3D23D70A`: 0.01f, 0.04f, 12.566371f, 12.566371f, 0.01f, 0.04f), a zero word at `0x800A336C`, and the
double `180.0` (`40668000 00000000`) at `0x800A3370`, read with `ldc1`. All words were read from the
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) with `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`).

The compiled `game_14BC30.o` has a 0x60-byte `.rodata` (alignment 16): the table (0x38), the six floats (0x18) and the
double at object offset 0x50, followed by eight zero bytes. In the ROM the table starts at an address that is 4 modulo
8, so the double sits one word later (`0x800A3370`, absolute 8-byte alignment) than a contiguous placement would put
it. `scripts/split_game_rodata.py` therefore splits the object (`game_14BC30` layout: table range with its HI16/LO16
sites, then two literal pools) into `.rodata.14bc30_0` at `0x800A331C`, `.rodata.14bc30_38` at `0x800A3354` and
`.rodata.14bc30_50` at `0x800A3370`, each with an exact extent assertion in `config/game/us-rodata.ld` and an owner in
`config/data/us.json`. No verification rule changes.

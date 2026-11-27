# US game_13D350 func_151108C4 switch table and literals

`func_151108C4` switches on the global selector `D_800BE9F0` (0 through 65, `sltiu at,t6,0x42` at `0x151108DC`)
through a 66-word jump table. Its raw HI16/LO16 pair (`jtbl_800A2E00_game`, `lui at` at `0x151108E8`, `lw t6` at
`0x151108F0`; object `.text` offsets `0xA48`/`0xA50` from the unit start `0x1510FEA0`) addresses `0x800A2E00` in the
separately loaded US game-data archive. Fifty-one selectors share the default arm `0x15110CE4`; the others are:

| Selector | Target | Selector | Target |
| --- | --- | --- | --- |
| 0 | `0x15110998` | 28 | `0x15110C38` |
| 6, 59 | `0x151108FC` | 45 | `0x15110C7C` |
| 7 | `0x15110A0C` | 48 | `0x15110CB0` |
| 11 | `0x15110B08` | 57 | `0x15110C74` |
| 12 | `0x15110964` | 60 | `0x15110A90` |
| 14 | `0x15110C6C` | 65 | `0x15110A88` |
| 19 | `0x15110BD8` | | |
| 20 | `0x15110930` | | |

The function's six single-precision literals follow the table at `0x800A2F08`, in first-use order:

| Address | Word | Value |
| --- | --- | --- |
| `0x800A2F08` | `C4898000` | `-1100.0f` |
| `0x800A2F0C` | `C4CE4000` | `-1650.0f` |
| `0x800A2F10` | `455A7000` | `3495.0f` |
| `0x800A2F14` | `458F1000` | `4578.0f` |
| `0x800A2F18` | `44984000` | `1218.0f` |
| `0x800A2F1C` | `44ED8000` | `1900.0f` |

The next word, `0x800A2F20` (`469C4000`, `20000.0f`), is read by the still-`GLOBAL_ASM` `func_15110CFC` and
`0x800A2F24` starts `func_15111858`'s pool ([record](game_13d350_float_constants.md)). All words were read from the
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) with `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`).

The compiled `game_13D350.o` has a 0x130-byte `.rodata`: the table (0x108), these literals (0x18), `func_15111858`'s
three literals (0xC) and four zero alignment bytes. Because `0x800A2F20` belongs to another function, the object is
split by `scripts/split_game_rodata.py` (`game_13D350` layout: table range with its HI16/LO16 sites, then two literal
pools) into `.rodata.13d350_0` at `0x800A2E00`, `.rodata.13d350_108` at `0x800A2F08` and `.rodata.13d350_120` at
`0x800A2F24`, each with an exact extent assertion in `config/game/us-rodata.ld` and an owner in
`config/data/us.json`. No verification rule changes.

# US switch table for game_33990

`func_15007168` resets the save-slot defaults. Its second loop walks the ten records behind `D_80082BBC` and
dispatches on the record index: the raw code bounds it with `sltiu 0xA` at `150071B8` and loads the target from
`jtbl_80095A00_game` (HI16/LO16 at `150071F0` and `150071F8`, unit text offsets 0xD10 / 0xD18), so the table holds
ten word-sized targets for selectors 0 through 9 in the separately loaded US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`).

| Selector | Target | Effect |
| --- | --- | --- |
| 0 | `0x15007204` | `f5 = 3` |
| 1, 2 | `0x15007214` | `f5 = 5` |
| 7 | `0x15007224` | `f5 = 0x14` |
| 5 | `0x15007234` | `f5 = 0x14`, `f2 = 0` |
| 8, 9 | `0x15007250` | `f5 = 3` |
| 3, 4, 6 | `0x1500725C` | no case (loop tail) |

The ten words were read from the ROM with `rom_game_data` from `scripts/verify_game_rodata.py`. The case bodies
appear in the raw code in the order 0, 1/2, 7, 5, 8/9, which is the source order of the C `switch`. The compiler
emits 0x28 payload bytes and 8 zero alignment bytes in a 0x30-byte `.rodata` section; no other function in the
unit produces rodata. `config/game/us-rodata.ld` maps `game_33990.o(.rodata)` to `0x80095A00` as an informational
section with `SUBALIGN(4)`, an exact 0x30-byte size assertion and a 0x28-byte payload-size symbol, and
`config/data/us.json` records the owner. The preceding `game_32740` pool ends at `0x800959EF`; the alignment bytes
at `0x80095A28..0x80095A2F` are zero in ROM, and the entrypoint table starts at `0x80095A30`. No reference assembly,
compiler flag or verifier change is involved.

An earlier attempt reached a matching candidate but was rejected by a since-retired table tool that required the
`sltiu` bound next to the index shift; the raw dispatch schedules the bound (`150071B8`) seven instructions ahead
of the shift (`150071D4`), which the current split/verify pipeline does not constrain.

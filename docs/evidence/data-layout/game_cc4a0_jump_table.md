# US switch table for game_CC4A0

`func_1509EFF0` dispatches a sound command on its type word (`cmd->type`, offset 4). When the type
is below 5 (`sltiu 5` at `1509F034`), it jumps through `jtbl_8009F480_game`. The HI16/LO16 pair is
at `1509F040` / `1509F048`, unit text offsets 0x50 / 0x58, and the unit starts at `0x1509EFF0`.
The five words were read from the checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with `rom_game_data`
from `scripts/verify_game_rodata.py`:

| Type | Target |
| --- | --- |
| 0 | `0x1509F08C` |
| 1 | `0x1509F054` |
| 2 | `0x1509F170` |
| 3 | `0x1509F1C4` |
| 4 | `0x1509F1F0` |

The C switch lists case 1 before case 0 because the bodies appear in that order in the text.
The compiled object's `.rodata` holds the five text-relative `R_MIPS_32` words plus 0xC zero
alignment bytes, and no other compiled function in the unit produces rodata. The words before
`0x8009F480` belong to `game_CBDB0`'s table. The ROM words `0x8009F494..0x8009F49F` are zero,
which is this object's own alignment padding. `config/game/us-rodata.ld` maps
`game_CC4A0.o(.rodata)` to `0x8009F480` as an informational section with `SUBALIGN(4)`, an exact
0x20-byte size assertion and a 0x14-byte payload-size symbol, and `config/data/us.json` records
the owner. No reference assembly, compiler flag or verifier change is involved.

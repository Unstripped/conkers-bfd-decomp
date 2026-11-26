# US switch table for game_6D800

`func_150403C8` walks an F3DEX2 display list and switches on each command's signed opcode byte.
The compiler biases the opcode by 0x2D (`addiu t0,t9,0x2D` at `1504043C`) and bounds it with
`sltiu 0x4D` at `1504044C`, so opcodes 0xD3 to 0x1F index the table. Out-of-range opcodes go to
`0x15040640`. The jump uses `jtbl_80098960_game`: the HI16/LO16 pair is at `15040474` / `1504047C`,
unit text offsets 0x124 / 0x12C, and the unit starts at `0x15040350`. The 0x4D words were read
from the checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with `rom_game_data` from
`scripts/verify_game_rodata.py`. Grouped by target:

| Target | Opcodes |
| --- | --- |
| `0x15040488` | 0xDE (G_DL) |
| `0x15040598` | 0xE7 (G_RDPPIPESYNC) |
| `0x150405A0` | 0xE4 0xE5 0xF6 0x06 0x07 0x10-0x1F |
| `0x150405AC` | 0x05 |
| `0x150405C4` | 0x01 |
| `0x150405D4` | 0xFD |
| `0x150405E4` | 0xFF |
| `0x150405EC` | 0xE2 0xE3 0xEC 0xED 0xEE 0xF7 0xF8 0xF9 0xFB 0xFC 0xFE |
| `0x150405F4` | 0xEA 0xEB |
| `0x150405FC` | 0xDB |
| `0x15040640` | 0x09-0x0F |
| `0x15040648` | 0xD3-0xDA 0xDC 0xDD 0xDF 0xE0 0xE1 0xE6 0xE8 0xE9 0xEF-0xF5 0xFA 0x00 0x02-0x04 0x08 |

The compiled object's `.rodata` holds the 0x4D text-relative `R_MIPS_32` words (0x134 bytes) plus
0xC zero alignment bytes. No other compiled function in the unit produces rodata. The words before
`0x80098960` belong to the previous unit, and its zero padding ends at `0x8009895F`. The ROM words
from `0x80098A94` are `func_15040A78`'s still-asm table `jtbl_80098A94_game`. They overlap this
object's alignment bytes only in the informational mapping, and the payload-size symbol excludes
them. `config/game/us-rodata.ld` maps `game_6D800.o(.rodata)` to `0x80098960` as an informational
section with `SUBALIGN(4)`, an exact 0x140-byte size assertion and a 0x134-byte payload-size symbol,
and `config/data/us.json` records the owner. No reference assembly, compiler flag or verifier
change is involved.

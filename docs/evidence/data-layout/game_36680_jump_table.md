# US switch table for game_36680

`func_15009334` handles a level point by its action type (`type >> 2`) and
dispatches types 9 through 24 through sixteen word-sized jump targets. The raw
HI16/LO16 address pair (`1500937C`/`15009384`) identifies `jtbl_80095B78_game`
in the separately loaded US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`).

| Type | Target | Type | Target |
| --- | --- | --- | --- |
| 9 | `0x15009390` | 17 | `0x150095C8` |
| 10 | `0x15009390` | 18 | `0x150095C8` |
| 11 | `0x150095C8` | 19 | `0x150095C8` |
| 12 | `0x150095C8` | 20 | `0x150095C8` |
| 13 | `0x150095C8` | 21 | `0x150095C8` |
| 14 | `0x150095C8` | 22 | `0x150095C8` |
| 15 | `0x15009538` | 23 | `0x150095C8` |
| 16 | `0x15009390` | 24 | `0x15009584` |

`0x150095C8` is the shared default. All sixteen words at
`0x80095B78..0x80095BB7` were checked against the checksum-validated US ROM.
The compiler emits them as text-relative `R_MIPS_32` entries. The float
constants from `0x80095BB8` stay extern reads in other members.

## Selector templates (continue unit 2026-12-03)

`func_1500A2AC` and `lightSpawnFlash` (`func_1500A2F4`) each pick a light
selector from a block-local `const u8` table: `{ 2, 3, 4, 5 }` indexed by
`effectId - 0x33` and `{ 0, 1 }` indexed by `effectId - 0x38`. The raw code
copies each table to the stack (`lw`/`sw` at `0x1500A2C4`/`0x1500A2D0`,
`lhu`/`sh` at `0x1500A30C`/`0x1500A318`) through the HI16/LO16 pairs at text
offsets 0x10EC/0x10F0 and 0x1134/0x1138, which address `0x80095B70` and
`0x80095B74`; the checksum-validated ROM holds `02030405` and `00010000` there
(the second table's two bytes and two zero alignment bytes). As `const` locals
(Q1823) IDO emits both templates first in the object `.rodata`, ahead of the
jump table of `func_15009334`, although that function precedes them in the
file: object offsets 0x0 and 0x4 hold the templates and the table moves to
object offset 0x8 (LO16 addend 0x8 at 0x1B4). The object `.rodata` is 0x50
bytes: 0x48 of payload and 8 zero alignment bytes, which would overlap the
non-zero words from `0x80095BB8` (`37800080 40490FDB`). The unit is therefore
a split object (`scripts/split_game_rodata.py`): `.rodata.36680_0` (0x4 at
`0x80095B70`), `.rodata.36680_4` (0x4 at `0x80095B74`) and `.rodata.36680_8`
(the table, 0x40 at `0x80095B78`, HI16/LO16 sites 0x1AC/0x1B4), each mapped
with an exact extent assertion in `config/game/us-rodata.ld` and owned in
`config/data/us.json`; the former whole-object section and payload-size symbol
are gone. The extern names `D_80095B70` and `lightFlashSelectors` are retired.

# US switch table for game_CCD00

[Data and section layout](README.md)

`func_1509FE0C` (game_CCD00) answers a flag/state query selected by its second argument through
`switch (arg1)` with cases `0x1A`..`0x2D`. IDO subtracts the lowest case (`addiu t6,a1,-0x1A` at `0x1509FE18`),
bounds the index with `sltiu at,t6,0x14` (`0x1509FE1C`), sends other values to the shared exit `0x150A00D4`
(returning 0), and loads the target through the HI16/LO16 pair at `0x1509FE2C`/`0x1509FE34`, which identifies the
table `jtbl_8009F500_game` at `0x8009F500` in the separately loaded US game-data archive.

The checksum-validated US ROM (game-data base `0x80082B20`) holds twenty distinct targets inside the function, one
per case, in case order:

| Case | Target | Case | Target |
| --- | --- | --- | --- |
| `0x1A` | `0x1509FE40` | `0x24` | `0x1509FFDC` |
| `0x1B` | `0x1509FE68` | `0x25` | `0x1509FFE8` |
| `0x1C` | `0x1509FE80` | `0x26` | `0x1509FFFC` |
| `0x1D` | `0x1509FE8C` | `0x27` | `0x150A0008` |
| `0x1E` | `0x1509FEE8` | `0x28` | `0x150A0020` |
| `0x1F` | `0x1509FEF8` | `0x29` | `0x150A0040` |
| `0x20` | `0x1509FF04` | `0x2A` | `0x150A0054` |
| `0x21` | `0x1509FF10` | `0x2B` | `0x150A0068` |
| `0x22` | `0x1509FF1C` | `0x2C` | `0x150A0098` |
| `0x23` | `0x1509FFD0` | `0x2D` | `0x150A00C8` |

With the function written as C (`switch` with those twenty cases; continue unit 2026-12-01, D7K), the generated
`game_CCD00.o` has an 80-byte `.rodata` section holding exactly this table: twenty word relocations against `.text`,
no alignment bytes, and every relocated word equal to the ROM word. The section ends at `0x8009F550`, where
game_CD860's constants start. `config/game/us-rodata.ld` maps it as `.game_rodata_ccd00 0x8009F500 (INFO)` with an
exact 0x50 size assertion and `__game_rodata_ccd00_payload_size = 0x50`; `config/data/us.json` records the owner.

## func_1509F850 table and the game_CCD00 split (continue unit 2026-12-02)

`func_1509F850` (text base `0x1509F850`) dispatches `switch (arg1)` cases 1..23 through `jtbl_8009F4A4_game` (HI16 at
object `.text` 0x24, LO16 at 0x2C), the 23 words directly before the table above. The checksum-validated ROM holds at
`0x8009F4A4`: `1509F908 1509F888 1509F968 1509F9F8 1509F9C0 1509FA24 1509FA38 1509FA68 1509FAA8 1509FB28 1509FB38
1509FBC4 1509FC0C 1509FC1C 1509FC38 1509FC94 1509FCE8 1509FD10 1509FD6C 1509FD98 1509FDA8 1509FDB8 1509FDD0`. With the
function in C (continue unit 2026-12-02, D8AC) the object `.rodata` is 0xB0 bytes: both tables (0x5C + 0x50, every
relocated word equal to its ROM word) and four zero alignment bytes that would overlap game_CD860's constants at
`0x8009F550`. `scripts/split_game_rodata.py` therefore splits it into `.rodata.ccd00_0` (0x5C at `0x8009F4A4`,
sites 0x24 / 0x2C) and `.rodata.ccd00_5c` (0x50 at `0x8009F500`, func_1509FE0C's sites 0x5DC / 0x5E4), each mapped
with an exact size assertion.

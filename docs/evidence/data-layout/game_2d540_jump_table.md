# US game_2D540 func_150000B0 switch table

[Data and section layout](README.md)

`func_150000B0` (game_2D540, text base `0x15000090`, `[0x90, c, game/game_2D540]`) dispatches `switch` over the mode
byte copied from `levelSettings + 0x38` (cases 0-4): the raw code bounds it with `sltiu 5` at `1500018C` (default
`1500020C`) and loads the target from `jtbl_80091A30_game` (HI16/LO16 at `15000198` and `150001A0`, object `.text`
0x108 / 0x110). The checksum-validated US ROM (game-data base `0x80082B20`) holds at `0x80091A30`:

| Case | Target | Effect |
| --- | --- | --- |
| 0, 4 | `0x150001B0` | `func_1000DEC4()` |
| 1 | `0x150001C4` | `levelJustLoaded` / `previousLevel` test |
| 2 | `0x150001AC` | flag = 1, falls into case 0 |
| 3 | `0x150001C0` | flag = 1, falls into case 1 |

followed by twelve zero bytes (`0x80091A44..0x80091A4F`) that no reference function reads; game_2DF70's
`jtbl_80091A50_game` starts at `0x80091A50`, and the MP3 decoder `.data` placement ends at `0x80091A1F`. With the
function in C (continue unit 2026-12-03, D9B) the object is text-identical and its `.rodata` is 0x20 bytes: five
`R_MIPS_32` words against `.text` (`120 134 11C 130 120`), each equal to its ROM word at the text base, and 12 zero
alignment bytes equal to the ROM's; the unit's other functions emit no rodata. `config/game/us-rodata.ld` maps it as
`.game_rodata_2d540 0x80091A30 (INFO)` with a 0x20 extent assertion and a 0x14 payload; `config/data/us.json`
records the owner.

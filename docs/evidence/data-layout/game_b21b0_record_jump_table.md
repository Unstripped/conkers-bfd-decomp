# US switch table for func_15085710 (game_B21B0)

`func_15085710` updates one field of a 0x1C-byte player record (`D_800D2138[player]`), chosen by its
second argument. The raw code bounds the selector with `sltiu 0xC` at `15085730` and loads the target
from `jtbl_8009D970_game`. The HI16/LO16 pair is at `1508573C` / `15085744`, unit text offsets
0xA3C / 0xA44, and the unit starts at `0x15084D00`. The twelve words were read from the US game-data
archive (ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with
`rom_game_data` from `scripts/verify_game_rodata.py`:

| Selector | Target |
| --- | --- |
| 0 | `0x15085750` |
| 1 | `0x1508576C` |
| 2 | `0x15085788` |
| 3 | `0x150857B8` |
| 4 | `0x15085804` |
| 5 | `0x15085840` |
| 6 | `0x1508585C` |
| 7 | `0x150858A8` |
| 8 | `0x150858EC` |
| 9 | `0x15085908` |
| 10 | `0x15085924` |
| 11 | `0x1508596C` |

`game_B21B0.o` already owned the reviewed `func_150859AC` selector table at `0x8009D9A0`
([record](game_b21b0_jump_table.md)). The new table precedes it in the object and in the ROM, ending
exactly where it starts. `.rodata` is now 0x30 + 0x1C payload bytes plus 4 zero alignment bytes
(0x50), split like the other multi-table units:
- `scripts/split_game_rodata.py` gains `game_B21B0: (0x50, [(0, 0x30, 0xA3C, 0xA44), (0x30, 0x1C, 0xCE4, 0xCEC)])`.
  The second range's sites are `func_150859AC`'s unchanged `150859E4` / `150859EC`.
- The Makefile adds `game_B21B0.o` to `GAME_SPLIT_RODATA_OBJS`.
- `config/game/us-rodata.ld` places `.rodata.b21b0_0` at `0x8009D970` and `.rodata.b21b0_30` at
  `0x8009D9A0` with exact 0x30 / 0x1C size assertions. They replace the old whole-section 0x20
  assertion and the 0x1C payload symbol.
- `config/data/us.json` records both owners.

`verify_game_rodata.py` compares both relocated tables with the ROM. No `.text`, reference assembly or
verifier change is involved.

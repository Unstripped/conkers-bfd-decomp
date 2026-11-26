# US switch table for func_1511B07C (game_1483E0)

`func_1511B07C` moves an actor between per-mode target positions. When the low two state bits are 2 or 3 it
dispatches on `mode = field3C & 0x3FF`: the raw code bounds the selector with `sltiu 8` at `1511B198` and loads the
target from `jtbl_800A3198_game` (HI16/LO16 at `1511B1A8` / `1511B1B0`, unit text offsets 0x278 / 0x280; the unit
starts at `0x1511AF30`). The eight words, read from the US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with `rom_game_data` from
`scripts/verify_game_rodata.py`, are `0x1511B1BC`, `0x1511B1D8`, `0x1511B1E8`, `0x1511B1FC`, `0x1511B204`,
`0x1511B228`, `0x1511B23C`, `0x1511B244` for selectors 0 to 7, the C cases in the same order.

`game_1483E0.o` already owned the reviewed `func_1511DD98` sound-event table at `0x800A3218`
([record](game_1483e0_jump_table.md)). The new table precedes it in the object, so `.rodata` is now 0x20 + 0xD8
payload bytes and 8 zero alignment bytes (0x100) and is split like the other multi-table units:
`scripts/split_game_rodata.py` gains `game_1483E0: (0x100, [(0, 0x20, 0x278, 0x280), (0x20, 0xD8, 0x2EAC, 0x2EB4)])`
(the second range's sites are `func_1511DD98`'s unchanged `1511DDDC` / `1511DDE4`), the Makefile adds
`game_1483E0.o` to `GAME_SPLIT_RODATA_OBJS`, and `config/game/us-rodata.ld` places `.rodata.1483e0_0` at
`0x800A3198` and `.rodata.1483e0_20` at `0x800A3218` with exact 0x20 / 0xD8 size assertions (the old whole-section
0xE0 assertion and 0xD8 payload symbol are replaced). The gap `0x800A31B8..0x800A3217` stays separately linked data
(`D_800A31B8` and neighbours). `config/data/us.json` records both owners. `verify_game_rodata.py` compares both
relocated tables with the ROM. No `.text`, reference assembly or verifier change is involved.

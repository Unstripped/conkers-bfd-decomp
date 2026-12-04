# func_151BFE84 (game, src/game/game_1ED0F0.c)
## Sites
game:151BFE84:other:7bf859 other: `((u8 *)&spawnBurst)[3] != 0` byte view of the s32 a3 home (sp+0x12C) for the third spawnBurst test. It reloads `lbu t0,0x12f(sp)` at 0x31c (and in the beqzl slot at 0x300) instead of reusing test 2's `lbu t9,0x12f(sp)` (0x2f8). Fixed: `u8 spawnBurst` parameter with bare truth tests.
## Attempts
2026-11-28 PolishgameC4 sonnet-5-5: pre-existing steer tagged (byte view of the s32 flag arg).
2026-12-01 sweep plain/recipe: no rewrite.
2026-12-04 CleanBundleGame6 opus-5-5: `u8 spawnBurst` + `spawnBurst != 0` in all three tests -> fdiff 1: frame 0x120 -> 0x128, test 2's lbu (v0) is CSE'd into test 3 and saved across func_151C0360 at sp+0x24 (Q1066).
2026-12-04 CleanBundleGame6 opus-5-5: `u8 spawnBurst` with each test bare or `!= 0` (8 combinations, variants.py try): 001, 011, 100, 101, 110, 111 score 0 (000 = 83, 010 = 85); kept 111 (all bare) -> whole-file fdiff 0. In-file redeclaration (line 376) retyped u8; caller func_151C1180 unchanged (passes `(u8)!(state->flags & 1)`).
## Untried ideas
(none: fixed)
## Evidence
spawnBurst home: `sw a3,300(sp)` at 0x25c; all three tests `lbu 303(sp)` (0x2a4, 0x2f8, 0x31c); frame 0x120 (addiu sp,-288 at 0x244).
Callers: func_151C1180 (same file) passes `(u8)!(state->flags & 1)`; game_CA630.c passes constant 1 under its own local declaration (stand-in `.scratch/CleanBundleGame6/standin_game_CA630.c` retypes it to u8, fdiff 0).

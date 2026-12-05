# func_1513BAE8 (game, src/game/game_168A90.c)
## Sites
game:1513BAE8:punned-cast:u9eaba (removed): (s8 *)&sp38 passed to func_1513B5E0
## Attempts
2026-12-05 decomp-lead-5 Cleanfunc_151B32C8 anthropic/claude-opus-5-5: func_1513B5E0 declared (Game168A90SpawnParams *, u8, s32, u8, s32) below the typedef (draft + pragma untouched), call passes &params; locals sp38/sp24 -> params/animation -> fdiff 0
## Untried ideas
none for the site; the other callers (game_135D00, game_1E73B0, game_3DF10) keep their own s8 * declarations of func_1513B5E0 with their own descriptor copies
## Evidence
0x1513BB8C addiu a0,sp,0x38 (params at sp+0x38, 0x3C bytes); draft reads arg0+0x30/+0x34 and copies 0x3C bytes

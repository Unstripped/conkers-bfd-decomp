# scriptOpJumpIfTargetGone (game, src/game/game_A28B0.c)
## Sites
game:1507813C:punned-cast:u529c8 punned-cast: `*(s32 *)((u8 *)&actors + index * 0x32C)` (removed in the copy)
## Attempts
2026-12-05 2026-12-05 continue unit (decomp-lead-5) CleanA28B0 anthropic/claude-opus-5-5: actors[index].field_0 with the s32 index local -> fdiff 0; direct u8 subscript measured 19
## Untried ideas
-
## Evidence
lbu v0,546(t6) 0x2d54, shift chain, lw t8,%lo(actors)(t8) 0x2d80

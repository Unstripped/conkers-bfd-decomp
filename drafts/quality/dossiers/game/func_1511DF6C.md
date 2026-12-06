# func_1511DF6C (game, src/game/game_1483E0.c)
## Sites
game:1511DF6C:other:3e9e23 other: `f32 y` held both bob sines (func_15047C00 results feeding 8.0f/12.0f mul.s) and the s16 obj->y converted once for the three height compares; a separate sine local grew the frame 0x78 -> 0x80 (fakehunt best=8 with a y_2 split). REMOVED.
## Attempts
2026-12-05 continue unit Cleanfunc_1511DF6C anthropic/claude-opus-5-5: dedicated `f32 sine` (declared in y's slot) for both sines, obj->y read inline at its three compares (Q1952: uopt CSEs the lh + cvt.s.w into the register y had) -> whole-object fdiff 0, frame 0x78.
## Untried ideas
none (site removed)
## Evidence
empty `else if (state->mode == 2) {}` is real: li at,2 / beq at .text 0x37cc (func+0x790) branches to the join.

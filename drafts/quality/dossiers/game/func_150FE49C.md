# func_150FE49C (game, src/done/game/game_12B7D0.c)
## Sites
game:150FE49C:punned-cast:u5771a punned-cast: (s32 *)&locals.source_ptr, the sources array emulated by two struct members
game:150FE49C:punned-cast:u5771a#2 punned-cast: (s32 *)&locals.input_ptr, the targets array
## Attempts
2026-11-30 cleanup Cleanfunc_150F97EC anthropic/claude-opus-5-5: struct locals wrapper replaced by Vec3f input; Vec3f output; f32 *sources[2]; f32 *targets[2]; (declaration order gives the target homes), matrixTransformOffsets declared as its definition (f32 **, f32 **, s32, s32), D_800A1FC8/D_800A1FD4 typed Vec3f and passed as &X.x -> fdiff 0
## Untried ideas
- none
## Evidence
- target homes: targets 0x28/0x2C (0x20/0x24 in func_150FE49C), sources next, output, input highest (Q0251); stores sources[0], sources[1], targets[0], targets[1] in that order

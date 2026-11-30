# func_150F97EC (game, src/done/game/game_126BD0.c)
## Sites
game:150F97EC:punned-cast:u66fe9 punned-cast: (s32 *)&source to a file-local matrixTransformOffsets(s32 *, s32 *, s32, s32); no codegen role (pointer view only)
game:150F97EC:punned-cast:u66fe9#2 punned-cast: (s32 *)&target, same call
## Attempts
2026-11-30 cleanup Cleanfunc_150F97EC anthropic/claude-opus-5-5: matrixTransformOffsets declared as its definition (f32 **, f32 **, s32, s32; game_16EE20.c), f32 *source/f32 *target passed as &source/&target, position f32[3], D_800A1C48/D_800A1C54 typed Vec3f (only users), source = &D_800A1C48.x, func_15102B38 declared (void *, u8, Vec3f *, Vec3f *, f32 *, ...) like game_10D7B0 so the (s32) argument casts go -> fdiff 0
## Untried ideas
- the 0x1D4 matrix pointer is still a raw *(s32 *)((u8 *)arg0 + 0x1D4) view (actor type pending)
## Evidence
- target frame 0x70: position 0x64, dimensions 0x58, source 0x54, target 0x50 (declaration order, first highest; Q0251)
- randomUnitFloat() * 1 is real: lui at,0x3f80 / mul.s at 0x130-0x140 (Q1810)

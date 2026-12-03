# func_150FFBDC (game, src/done/game/game_12CCF0.c)
## Sites
game:150FFBDC:punned-cast:u66673 punned-cast: `(s32 *)&sp1C` passed the address of an s32 * local to matrixTransformOffsets declared (s32 *, s32 *, s32, s32). FIXED.
## Attempts
2026-12-03 2026-12-02 cleanup Cleanfunc_150F20F0 anthropic/claude-opus-5-5: sweep plain/recipe nohit (no rewrite); owner prototype (f32 **, f32 **, s32, s32), extern D_800A2130 as Vec3f, param 3 retyped f32 * -> fdiff 0; stand-in (PROTO_SKIP + new declaration) fdiff 0.
## Untried ideas
none
## Evidence
source pointer (&D_800A2130) stored at sp+0x1C, target pointer (param 3) at sp+0x18, both passed by address with count 1 (game_126BD0 func_150F97EC shape).

# sightDestroyForCamera (game, src/game/effects/effects_sight.c)
## Sites
game:151C9ED4:warning:5115b0 warning W712: func_151A561C((void *)(s32)&sp24, 0x21) against func_151A561C(s32, u8). Fixed by retype.
game:151C9ED4:other:ce2246 (copy-only, pre-existing untagged, now tagged) other: func_151494E0((void *)(s32)&message, 0x21): integer round trip keeps the fourth argument the same uopt candidate as the three (s32)&message ones (s0 = sp+0x24).
## Attempts
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: (s32)&sp24 only for func_151A561C, other three (void *)(s32) -> full 11 (two candidates spilled to 0x1c/0x20(sp)); func_1515572C/func_151A561C (s32) + func_151494E0 &sp24 -> 13; all & except func_151A561C (s32) -> 12; s32 message = (s32)&sp24 local -> full 4 (frame 0x28 -> 0x30 only); void **message pointer local -> 12; func_15160274 declared (s32, u8) + three (s32)&message + func_151494E0 (void *)(s32)&message -> fdiff 0 (kept); same with &message for func_151494E0 -> addiu a0,sp,0x1c at the jal, frame 0x20 (fail); all four (s32)&message -> match but W712 on func_151494E0. variants scan: 0 variants.
## Untried ideas
func_151494E0 declared (s32, u8) in this TU (blocked: game_functions.h:74 declares (void *, u8); owner game_1765E0.c, callers pass pointers/NULL).
## Evidence
0x2d44 addiu s0,sp,0x24 once; move a0,s0 at 0x2d4c, 0x2d58, 0x2d64, 0x2d70; frame 0x28 with s0 at 0x18, ra 0x1c, message home 0x24. Q1976: a stack address CSE'd early means integer parameters.

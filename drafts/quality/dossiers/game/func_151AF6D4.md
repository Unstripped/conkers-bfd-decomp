# func_151AF6D4 (game, src/done/game/game_1DCA70.c)
## Sites
game:151AF6D4:punned-cast:u0a6bf punned-cast: *(s32 *)&position[2] for the third parameter of func_1514C678 under a file-local (f32, f32, s32, ...) declaration
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: sweep plain position[2] under the s32 declaration -> nohit (float-to-int conversion); func_1514C678 declared with its shared prototype (f32 third) -> fdiff 0; review: u8 buffer[0x20] + f32 ground -> Game71820Hit hit, bare block removed, casts dropped -> fdiff 0
## Untried ideas
func_1513D668 s32 parameters (owner src/game/game_169510.c) typed as pointers would drop the (s32)&packet, (s32)colors, (s32)hit.points casts
## Evidence
0x5e8 lw a2,0x12c(sp) (position[2] straight into a2, Q1902); hit at sp+0x100 (0x148 addiu a2,sp,0x100 for func_151AF5C0), hit.points at sp+0x104 (0x500 addiu t2,sp,0x104, func_1513D668 11th argument), hit.height read at 0x428 lwc1 f4,0x100(sp)

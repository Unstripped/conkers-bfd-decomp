# func_150E70EC (game, src/done/game/game_113D60.c)
## Sites
game:150E70EC:noop-arith:u001bc noop-arith: m2c `*(f32 *)((u8 *)arg3 + 0) = func_150484A0(*(f32 *)((u8 *)arg2 + 0), ...)` raw views of the emission (s0 = arg3) and delta (s1 = arg2) args; steered nothing (+0 folds into the lwc1/swc1 displacement)
game:150E70EC:noop-arith:u001bc#2 noop-arith: same statement (second raw view)
game:150E70EC:noop-arith:ucb807 noop-arith: `temp_fv1 = *(f32 *)((u8 *)arg2 + 0)` raw view of delta->x
## Attempts
2026-11-30 U Cleanfunc_150E70EC claude-opus: typed views `Vec3f *delta = arg2; Game113D60Emission *emission = arg3;` + field names, (f32) casts dropped, x/z field-read locals kept -> fdiff 0 (all 3 sites gone)
2026-11-30 U Cleanfunc_150E70EC claude-opus: alternative retyped params `(Vec3f *start, Vec3f *end, Vec3f *delta, Game113D60Emission *emission)` (the Game113D60MotionCallback type) -> fdiff 0 (.scratch/Cleanfunc_150E70EC/alt_retype_game_113D60.c; needs include/proto/game/game_113D60.h regen)
## Untried ideas
none needed
## Evidence
0x8ac lwc1 f2,0(s1); 0x8b0 lwc1 f16,8(s1); 0x8b4 lwc1 f14,4(s1): x and z are read before the call argument delta->y (named locals x, z); 0x8cc sqrt.s in the jal delay slot.

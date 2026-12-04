# soundComputePanGainOnPath (main, src/main/init_A420.c)
## Sites
main:8000A750:punned-cast:u13f0c, #2, #3, #4 punned-cast: `(f32 *)&direction` / `(f32 *)&relative` passed to func_850AD900 (dot) at fn+0x608 and fn+0x788; a0 = s5 = sp+0x88 (&direction, set at fn+0x544), a1 = sp+0x7C (&relative). No codegen role: object-pointer conversion, no ucode. FIXED (Vec3f locals + Vec3f * callee declarations).
main:8000A750:punned-cast:ueab4d, #2 punned-cast: `(f32 *)&direction` to func_850AD930 (length) at fn+0x640 / fn+0x794, a0 = s5. FIXED (same edit).
main:8000A750:punned-cast:ua4140, #2 punned-cast: discarded func_850AD900 call at fn+0x680 (target executes the jal, never reads f0). FIXED (same edit).
main:8000A750:punned-cast:u99b54, #2 punned-cast: func_85049148(&direction, t, &direction) at fn+0x7E4, a0 = a2 = s5, a1 = mfc1 of div.s. FIXED (same edit).
(review) hidden steer, no site key: `#define PATH_POINT(index, n) ((SpatialPoint *)((u8 *)pathPointTables[index] + (n) * sizeof(SpatialPoint)))`. FIXED: plain `pathPointTables[index][closest].x`.
## Attempts
2026-12-03 decomp-lead-4 continue unit, CleansoundComputePanGainOnPath, anthropic/claude-opus-5-5: anonymous structs -> Vec3f (`#include "game_vec.h"`), callee declarations f32 * -> Vec3f * -> fdiff 0.
2026-12-03 same: PATH_POINT byte-offset macro -> `&pathPointTables[index][n]` (fdiff 0), -> plain `pathPointTables[index][closest].x` with the macro deleted (fdiff 0, kept); `pathPointTables[index] + (n)` -> 509 diff lines; `(s32)` byte base -> 145.
2026-12-03 same: `(s16)(s32)` casts on selectedX/Y/Z dropped (variants try 0, fdiff 0); `(f32)` conversions also droppable (0) but kept: executed cvt.s.w.
2026-12-03 same: uninit initialisers: `lengthSquared = 0.0f` (top or declaration) 11 diff lines; leftDistance/rightDistance in the 0x7FFFFFFF chain 49-60; `= 0` 49/58.
2026-12-03 same: SpatialPoint -> include/game_path.h GameSpatialPoint (local typedef + extern deleted) -> fdiff 0, NOT applied (file-scope types item, proposed): `.scratch/CleansoundComputePanGainOnPath/v_path.c`.
## Untried ideas
none for hacks (0 sites). Polish: adopt game_path.h GameSpatialPoint (fdiff-proven above); stale "TODO: Implement" file header comment.
## Evidence
Frame 0xD0 (addiu sp,sp,-208 at fn+0x0). direction home sp+0x88..0x90 (swc1 at fn+0x55C/0x580/0x5A4), relative sp+0x7C..0x84; lengthSquared home sp+0x78 (lwc1 $f14 at fn+0x638 on the dot<0 path: original uninitialised read).
Callees are game routines reached through main jal (only bits 27..2 encoded): func_850AD900 = game func_150AD900 (game_DADB0.c handwritten: lwc1 0/4/8 of a0 and a1, mul.s/add.s = Vec3f dot), func_850AD930 = func_150AD930 (sum of squares, sqrt.s = Vec3f length), func_85049148 = vec3Scale 0x15049148 (game_75FC0.c: Vec3f *v = arg0, Vec3f *out = arg2).
In-place point steps: addiu v1,v1,-8 / addiu v0,v0,-8 at fn+0x530 (closest--), addiu v1,v1,8 / -8 at fn+0x698/0x69C. cfe ucode: `pathPointTables[index][n]` -> `ixa s32 i 8` (strength-reduced like the explicit multiply); `pathPointTables[index] + n` -> `ldc 3; shl` (recomputed): correction to Q2177.

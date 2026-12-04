# func_150DE6D8 (game, src/done/game/game_10B7D0.c)
## Sites
game:150DE6D8:noop-arith:u28a81 noop-arith: `*(f32 *)((u8 *)arg0 + 0) = ...` (m2c zero displacement); steers nothing: the target stores `swc1 $f4,0(s0)` at 0x428, the same displacement `*(f32 *)arg0` folds to (Q0512).
## Attempts
2026-12-04 2026-12-03 continue unit (decomp-lead-4) CleanBundleNoop1 anthropic/claude-opus-5-5: dropped `+ 0` (sweep plain/recipe hit) -> fdiff 0; also dropped the m2c no-op casts `(s16) (s32)`, `(f32)`, `(s32)` and wrote the three phase updates as `+=` -> fdiff 0 (whole file).
2026-12-04 same unit, review: parameter rename arg0 -> object (rename.py local) -> fdiff 0 (whole file), clint uninit 0.
## Untried ideas
typed view of the object (rotation f32[3] at 0, position s16[3] at 0x10 as in GameDE458State; 0x7C/0x80/0x84 are three s32 phase accumulators here, where func_150DE458 reads 0x7C as a texture-table kind): views stream (review).
## Evidence
target 0x3EC..0x48C: three `lw a0,0x7C/0x80/0x84(s0); sra 3; andi 0xFF` -> jal func_15048A40 (f32(u8)); results stored `sh` 0x12(s0) (trunc.w.s at 0x3FC), `swc1` 0(s0) (0x428), `swc1` 8(s0) (0x44C); phases advanced by frameTicks*12/*16/*24.

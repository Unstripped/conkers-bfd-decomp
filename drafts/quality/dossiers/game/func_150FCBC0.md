# func_150FCBC0 (game, src/done/game/game_129EE0.c)
## Sites
game:150FCBC0:punned-cast:u04177 punned-cast: ((s16 **)&D_800D9AA0)[arg0] reads a pointer table through a void * declaration
game:150FCBC0:punned-cast:ufdbdf punned-cast: (s16 *)&particle passed to func_1514FCE8(s16 *, u8, s32)
## Attempts
2026-11-30 cleanup Cleanfunc_150F97EC anthropic/claude-opus-5-5: D_800D9AA0 declared void *D_800D9AA0[] (game_40490.c spelling) -> region = D_800D9AA0[arg0]; func_1514FCE8(&particle.angle, 0xFF, 1): the first member is the s16 * the callee declares, as game_114B80/game_1E73B0/game_200930 pass &effect.field00 -> fdiff 0
## Untried ideas
- func_1514FCE8 (game_17CAF0.c) could take Game17CAF0RangeConfig * once that record is shared (owner change)
## Evidence
- lui s0 / addu s0,s0,s3 / lw s0,%lo(D_800D9AA0)(s0) at 0x1C8-0x1D0; a0 = s5 = sp+0x58 at 0x488 for func_1514FCE8

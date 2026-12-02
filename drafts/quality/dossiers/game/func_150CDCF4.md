# func_150CDCF4 (game, src/done/game/game_FB060.c)
## Sites
game:150CDCF4:punned-cast:u0e296 punned-cast: ((s16 *)&arg8)[1] read the low half (lh a0,0xca(sp) at 0x260) of the s32-declared stack parameter arg8 (slot 0xc8)
game:150CDCF4:punned-cast:uab937 punned-cast: ((u8 *)&arg14)[3] read the low byte (lbu a3,0xe3(sp) at 0x328) of the s32-declared stack parameter arg14 (slot 0xe0)
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: sweep plain arg8/arg14 under s32 parameters -> hit (fdiff 0); applied instead: parameters declared s16 arg8 / u8 arg14 (family precedent func_151B0050, func_150B2570) -> fdiff 0, both sites removed; review renames (particle/damping/random), shared func_15130374 prototype -> fdiff 0
## Untried ideas
none (no sites left)
## Evidence
0x260 lh a0,0xca(sp); 0x328 lbu a3,0xe3(sp); 0x330 jal func_15130374; damping word copied to particle+0xA8 (func_10022EC0 at 0x344)

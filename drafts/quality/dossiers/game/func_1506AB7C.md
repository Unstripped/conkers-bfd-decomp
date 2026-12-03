# func_1506AB7C (game, src/done/game/game_97F90.c)
## Sites
game:1506AB7C:noop-arith:u3c285 noop-arith: `*(s32 *)((u8 *)arg1 + 0)` / `(u8 *)arg1 + 4` / `+ 0x10` byte views of the message record; steered nothing (plain `+ 0` removal also matches)
## Attempts
2026-12-02 continue unit Cleanfunc_1506AB7C anthropic/claude-opus-5-5: arg1 typed Game97F90Impact {s32 collisionState; Vec3f position; s32 effectArg}, func_15103E40 declared with owner prototype (game_1312F0.c) -> fdiff 0 (fixed)
## Untried ideas
none left
## Evidence
0xa4 sw a1,44(sp); 0xa8 lw t6,44(sp); 0xb4 lw t7,16(t6); 0xb8 lw a1,0(t6); 0xc8 addiu a2,t6,4; 0xc4 li a3,1

# func_1506AC0C (game, src/done/game/game_97F90.c)
## Sites
game:1506AC0C:punned-cast:u8acc9 punned-cast: `(void **)&sp20` to a file-local `void **` declaration of func_151B7328; no codegen role
## Attempts
2026-12-02 continue unit Cleanfunc_1506AB7C anthropic/claude-opus-5-5: func_151B7328 declared with owner prototype void *(void *, u8, u32, u8, s32) (game_1E37D0.c draft, owner asm lbu 0x107/0x10F(sp)), record typed Game97F90ActorRef {struct127 *actor; u8 uniqueId}, parameter struct127 *actor -> fdiff 0 (fixed)
## Untried ideas
none left
## Evidence
0x144 addiu a0,sp,32; 0x148 sw t6,32(sp); 0x14c lbu t7,59(t6) (struct127.unique_id); 0x164 sb t7,36(sp)

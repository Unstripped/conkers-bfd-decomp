# effectReleaseViewBuffers (game, src/game/game_1844C0.c)
## Sites
game:151571C4:other:6c21dc other: `((s32 *)effect->attachment.views)[i]` s32 view: the integer value is a separate uopt node from the void * argument (v0 test temp, move a0,v0)
game:151571C4:other:bfdb4a other: `(s32)effect->attachment.shared` same conversion for the shared buffer
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_151A2B84 Cleanfunc_151A2B84 anthropic/claude-opus-5-5: plain void * test (`views[i] != NULL`), bare truth test, one buffer local, one local per role -> all score 12 (load straight into a0, beqzl)
2026-12-01 2026-12-01: cleanup Cleanfunc_151A2B84 Cleanfunc_151A2B84 anthropic/claude-opus-5-5: Game1844C0Attachment.views/shared retyped s32 (family typing of game_185560.c Game185560Node.attachments), (s32) stores in effectModelSpawn, (void *) argument conversion -> fdiff 0 (both removed)
## Untried ideas
none open
## Evidence
0x1e0 lw v0,0x104(s0); 0x1e4 beqz v0; 0x1e8 move a0,v0; 0x210 lw v0,0x114(t6); 0x218 move a0,v0 (pointer<->integer ucvt, Q1023)

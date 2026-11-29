# H1c functions (game, src/game/game_133190.c and src/game/game_B4080.c)
## Sites
game:151067B8:punned-cast:ub7c9a punned-cast: (void **)&vtx for func_151D5D60 generic void ** out parameter; vtx lives in 0xF4(sp)
removed in H1c: 15107E48 noop-arith uc6005/ubabdc; 15086BD0 noop-arith ubb225/#2; 151076A4 punned-cast u52b97/u065e5; 15106610 other 0ec87c (ORIG); 15106F98 warning abdc46 and punned-cast u02aae; 151070F8 other 206d3c
## Attempts
2026-11-28 H1c hack-stream H1 claude-opus: 151076A4 typed table + spawner->mode twice -> 16 bytes short; *mode twice -> OK
2026-11-28 H1c: 15106610 cursors direct 58; index-based dst/src 21-27 -> ORIG on the cursor copies
2026-11-28 H1c: 151067B8 void *buffer temp -> 215
2026-11-28 H1c: 15106F98 f32 roughness -> OK; void * result/return + void *object in 151070F8 -> OK, W712 gone; then (u8 *)object + 0x28 literal -> OK (mid reuse gone)
## Untried ideas
151067B8: a shared ruling for (void **)&typed generic out parameters
## Evidence
151076A4 lbu 0x68(a0) at 0x151076C0 and 0x151076D8; 15106610 or s1,s3 / or s0,s4 at 0x151066BC/0x151066C4; 151067B8 vtx home lw/sw 0xF4(sp) from 0x1510682C; 151070F8 addiu s0,s2,0x28 at 0x1510717C

# actorStopActionList (game, src/game/game_AEB40.c)
## Sites
game:150836CC:punned-cast:u86fff (removed) ((s32)((u8 *)arg0 - (u8 *)&actors) / 812) + 1
## Attempts
2026-11-30 cleanup Cleanfunc_15083AC8 Cleanfunc_15083AC8 anthropic/claude-opus-5-5: per-role rewrite variants: entry = list->entries; entry += 0x10 (10); for-init cursor (10); m2c shape with own entry local (10); arg1 - 1 inline (14); entries + i * 0x10 via actionLists[arg1] (2: base in v0 vs v1); list pointer + entries local + entries + i * 0x10 (0, kept); field compare needs subject-first order (Q0604)
## Untried ideas
none
## Evidence
0x2084-0x2094: lbu t8,4(s2); lw v1,0(s2); move s1,zero; blez t8; move s0,v1 (IV seeded from the base local)
0x20c0-0x20f8: subu t0,s5,s3; div zero,t0,s4 (s4 = 812 hoisted) with break 7/6; bnel t2,t3 (index+1 vs lbu 0x65)

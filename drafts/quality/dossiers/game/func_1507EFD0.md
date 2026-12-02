# func_1507EFD0 (game, src/game/game_AC030.c)
## Sites
none left. Removed in Cleanfunc_1507FEA0 (FAKE -> ORIG): game:1507EFD0:other:4149a3 (delay test via currentActor->playerData: lh t2,0x66(v0) off the reload lw v0,0x31C(a0)), game:1507EFD0:other:005aa3 (delay clear sh zero,0x66(v0) through the same playerData register)
## Attempts
2026-11-29 PolishgameAC030 claude-sonnet-5-5: both via the cached state pointer -> fails fdiff (keys de70de/adece9 before the ActorIdleAnimation retype)
2026-12-01 Cleanfunc_1507FEA0 claude-opus-5-5: variants try, state->delay per site: site 1 alone full=32, site 2 alone 86, both 86
2026-12-01 Cleanfunc_1507FEA0 claude-opus-5-5: sweep plain/recipe nohit on both keys; FAKE -> ORIG with cited offsets -> fdiff 0, clint uninit 0
## Untried ideas
none (no hack site left)
## Evidence
0x1507EFE8 lw t6,0x31C(a0) first playerData load; 0x1507EFEC sw zero,0x40(sp) count = 0 (address-taken local, kills available indirect loads, Q1835); 0x1507EFF0/0x1507EFF4 state = t6+0x58 kept at sp+0x94
0x1507F03C (beqzl delay slot) lw v0,0x31C(a0): playerData reload of the delay arm; 0x1507F058 lh t2,0x66(v0): delay read off playerData; 0x1507F064 lbu t3,0x78(v0): playerMode off the same register
0x1507F088 sh zero,0x66(v0): delay clear through playerData; 0x1507F08C lw t6,0x94(sp) then sh zero,2(t6) / sb zero,12(t6) at 0x1507F094/0x1507F098: timer/idlePhase through state

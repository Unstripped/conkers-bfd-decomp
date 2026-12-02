# func_1507FEA0 (game, src/game/game_AC030.c)
## Sites
none left. Removed in Cleanfunc_1507FEA0 (FAKE -> ORIG): game:1507FEA0:other:0080ae (delay read via actor->playerData, reload lw a1,0x31C(a2) + lh 0x66(a1)), game:1507FEA0:other:2c244c (delay - frameTicks store sh t2,0x66(a1) via the reloaded playerData), game:1507FEA0:other:c4eb28 (delay clear after jal func_1507FF94: reload lw t3,0x31C(a2) + sh zero,0x66(t3))
## Attempts
2026-11-29 PolishgameAC030 claude-sonnet-5-5: all three via the cached anim pointer -> fails fdiff (keys 8ce9c3/b59335/f3636a before the ActorIdleAnimation retype)
2026-12-01 Cleanfunc_1507FEA0 claude-opus-5-5: variants try, anim->delay per site: site 1 alone full=15, site 2 alone 38, site 3 alone 35, sites 2+3 44, all three 24 -> every cached spelling changes the target's own reload/store instructions
2026-12-01 Cleanfunc_1507FEA0 claude-opus-5-5: sweep plain/recipe nohit (no rewrite/no removal) on all three keys; uopt_trace -l6 run (coloring only, the reload is not a coloring outcome)
2026-12-01 Cleanfunc_1507FEA0 claude-opus-5-5: FAKE -> ORIG with cited offsets -> fdiff 0 (whole object), clint uninit 0
## Untried ideas
none (no hack site left)
## Evidence
0x1507FEAC lw a1,0x31C(a2) first playerData load; 0x1507FECC addiu v0,a1,0x58 (anim); stores that kill availability of actor->playerData (Q1217/Q1218): sb t7,0x13A(a2) at 0x1507FEDC, sh t1,2(v0) at 0x1507FF18, sh/sb through v0 at 0x1507FF24..0x1507FF34
0x1507FF20 (b delay slot) / 0x1507FF38 lw a1,0x31C(a2): playerData reload in both arms; 0x1507FF3C lh v0,0x66(a1): delay read (0x58 animation + 0xE delay off playerData, not 0xE off anim)
0x1507FF64 sh t2,0x66(a1): delay - frameTicks stored through the reloaded playerData
0x1507FF68 jal func_1507FF94, 0x1507FF70 lw a2,0x18(sp), 0x1507FF74 lw t3,0x31C(a2) reload after the call, 0x1507FF78 sh zero,0x66(t3)

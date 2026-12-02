# func_15085ABC (game, src/game/game_B21B0.c)
## Sites
game:15085ABC:punned-cast:u0a02c punned-cast: `((u8 (*)[0x32C])&actors)[i][0x1CA]` byte view of the actor health byte passed as func_15085710 argument 3. Fixed: `((struct127 *)actors)[i].health`.
## Attempts
2026-12-02 continue unit Cleanfunc_15085710 anthropic/claude-opus-5-5: `((struct127 *)actors)[i].health`, `((struct127 *)&actors)[i].health`, `actors[i * 0x32C + 0x1CA]` -> all full=0 (variants.py try); struct127 record view kept, whole-object fdiff 0, sweep: no site.
2026-12-02: variants.py scan --max 0: zeros only for style respellings (bare D_800D18A8 test, `4 > i`, i as u32/int).
## Untried ideas
`extern struct127 actors[]` in this file (blocked: the parked NON_MATCHING actorPlaceAtEntry block declares `extern u8 actors[]` above; shared actors retype belongs to the types stream).
## Evidence
Object offsets (function at 0xdbc): `li s2,812` 0xdfc, `lui/addiu s1,actors` 0xe00/0xe04, `multu s0,s2` 0xe1c, `sll a0,s0,16; sra t1,a0,16` 0xe20/0xe24 (s16 parameter), `addu t3,s1,t2` 0xe34, `jal func_15085710` 0xe38 with `lbu a2,458(t3)` in its slot 0xe3c.

# func_151D2DCC (game, src/done/game/game_1FFF60.c)
## Sites
game:151D2DCC:other:bf2446 other: `Game1FFF60Motion *obj = effect;` copy of the void * parameter makes a separate web coloured to a1
## Attempts
2026-11-28 PolishgameB1c: tagged (pre-existing steer)
2026-12-02 continue unit Cleanfunc_1506AB7C anthropic/claude-opus-5-5: typed parameter, K&R typed definition, void * parameter with casts -> all fdiff 1 (t6 base, lw a0 in final delay slot, one instruction short); variants.py scan best 4
2026-12-02 decomp-lead-3 ruling: typed local of a void * callback parameter used for every access is ordinary C; FAKE tag dropped, statement unchanged, whole-object fdiff 0 (diagnose fixed)
## Untried ideas
ruling request: typed view local of a void * callback parameter used for every access (target executes the extra move a0,a1 at 0x350)
## Evidence
0x330 lw a1,24(sp); 0x334 lw v0,44(a1); 0x348 lw a1,24(sp); 0x350 move a0,a1 (delay slot of effectNodeDestroyDefault); frame 0x18

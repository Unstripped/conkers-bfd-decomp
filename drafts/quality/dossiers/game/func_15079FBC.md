# func_15079FBC (game, src/game/game_A28B0.c)
## Sites
game:15079FBC:punned-cast:u468ee punned-cast: *(u8 *)((u8 *)&actors + 0x65) (lbu t6,0x65(v0) at 0x4bcc) -- removed (actors[0].linkedSlot)
game:15079FBC:punned-cast:u191ce punned-cast: *(f32 *)((u8 *)&actors + 0x44) (lwc1 $f4,0x44(v0) at 0x4be0) -- removed (actors[0].field_44)
game:15079FBC:punned-cast:u65832 punned-cast: same f32 view (lwc1 $f8,0x44(v0) at 0x4c68) -- removed
game:15079FBC:punned-cast:u6a201 punned-cast: same f32 view (beqzl delay slot lwc1 $f16,0x44(v0) at 0x4c64) -- removed
## Attempts
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: GameA28B0State pad20 carved (f32 field_44 at 0x44, u8 linkedSlot at 0x65; pad20[0x45] users renamed), actors typed -> fdiff --reloc-ok 0
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: GameA28B0NestedState pad0 carved (s8 field_4A, u16 field_4C) for the nested_31C views -> fdiff --reloc-ok 0
2026-11-30 continue-unit 2026-11-30b Cleanfunc_15078544 anthropic/claude-opus-5-5: variants scan on final body: only equivalent respellings, nothing to apply
## Untried ideas
0x218 script cursor field (u8 *) together with actorFindScript returning u8 * (defined in this file; callers game_A28B0.c x5, game_20AE20.c own declaration) to retire the two *(s32 *)(cur+0x218) views and the 20+ others in the file
0xF4 flags field (GameA28B0ScriptState already names it flags): carving padB1 at 0xF4 renumbers padB1[0x50]/[0x56] users in 4 other functions
field_44 -> forwardSpeed (scriptOpSetJumpVelocityToTarget: travelTime = distance / f44)
## Evidence
0x4bc0-0x4bc4 v0 = &actors held for every actors[0] read; 0x4c08 sb t7,0x232(t8) then 0x4c14 lbu a1,0x232(t9): field_232 re-read is real; 0x4c24 sw v0,0x218(t0), 0x4c2c lw t1,0x218(v1), 0x4c38 sw t2: two statements on the script cursor.

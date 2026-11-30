# findActorByUniqueId (game, src/game/game_AEB40.c)
## Sites
game:15083E90:punned-cast:ue41e0 (removed) u8 *actor = (u8 *)&actors; actor += 0x32C
## Attempts
2026-11-30 cleanup Cleanfunc_15083AC8 Cleanfunc_15083AC8 anthropic/claude-opus-5-5: struct127 *actor, actor++, named fields: arg0 == actor->unique_id swaps every bne/bnel pair; actor->unique_id == arg0 -> fdiff 0
## Untried ideas
none
## Evidence
loop peeled once and unrolled by 4 up to 26 records (li a1,26)

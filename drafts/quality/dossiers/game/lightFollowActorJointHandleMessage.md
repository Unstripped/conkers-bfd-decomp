# lightFollowActorJointHandleMessage (game, src/game/effects/light.c)
## Sites
game:15163FEC:punned-cast:u3651f punned-cast: link = (u8 *)&((LightOwnerState *)effect)->... byte view of the owner record. Removed (link typed LightOwnerRecord *).
game:15163FEC:other:a138f7 other: u8 *dst = link alias in the 0x2D else-if arm kept that arm's .endb between its last store and the b to the exit. Removed.
## Attempts
2026-11-27 Polishgamelight sonnet-5-5: removed the dst alias -> fdiff 1 (tagged FAKE)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: typed records, casts at use, no local in the 0x2D block -> full=3 (else-if sb into the b slot)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: s32 from = message.from declared with initialiser at the block top -> full=2 (swap.from loaded before link owner); s32 owner = link->owner at the block top -> full=2 (bnel a2,v1 instead of v1,a2)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: from assigned in the first test, link-first compares -> fdiff 0 (alternate copy alt_fieldlocals_light.c)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: LightOwnerSwap *swap view at the 0x2D block top, link-first compares; event-0 LightOwnerRecord *removed view + owner field-read local -> fdiff 0 (kept)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: event-0 view without the owner local -> full=18 (message owner must sit in v1)
## Untried ideas
(none open)
## Evidence
event 0: lw v1,0(a1) message owner (a variable: v1) then lw t7,0(v0) link owner, beq v1,t7; lbu t8,4(v0)/lbu t9,4(a1) (from 3d48).
0x2D: lw a2,0(v0) link owner before lw v1,0(a1) swap.from, bnel v1,a2; else lw t2,4(a1), bnel t2,a2; sw v1,0(v0) reuses swap.from; lbu t3,8(a1); sb t3,4(v0) at 0x3dc0 stays before b 0x3df4; lw ra.
handler index: effect+0x2D (lbu t4,45(a0) at 0x3DCC) indexes the callback table.

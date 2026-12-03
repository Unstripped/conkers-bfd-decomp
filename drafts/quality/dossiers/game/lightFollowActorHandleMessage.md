# lightFollowActorHandleMessage (game, src/game/effects/light.c)
## Sites
game:15161F4C:other:dc474e other: u8 *src = message alias in the event-0 arm (plus an untagged u8 *dst = link alias in the 0x2D else-if arm) kept the event-0 arm's .endb after the post-call reloads. Removed.
## Attempts
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: typed link (LightFollowActorState/LightFollowActorLink {owner, type, handler}) with casts at use and no event-0 local -> 0x1CEC-0x1CF4 differ (b 0x1D3C; lw a3 slot), text 17584 vs 17600
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: field-read local in the event-0 arm (owner of link or of message, either compare order) -> score 21 (local takes v1, t7-t0 renamed)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: typed per-event message views LightOwnerRecord *removed (event 0) and LightOwnerSwap *swap (0x2D), link-first 0x2D compares -> fdiff 0 (kept)
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: same with a from field-read local assigned in the first 0x2D test instead of the swap view -> fdiff 0 (alternate copy alt_fieldlocals_light.c)
## Untried ideas
(none open)
## Evidence
event 0: addiu v0,a3,24; lw t7,0(v0) link owner; lw t8,0(a1) message owner; beql t7,t8 (0x1CAC-0x1CBC); lbu t9,4(v0)/lbu t0,4(a1)/bnel t9,t0 (0x1CC4-0x1CCC); jal effectNodeDestroy 0x1CDC, reloads lw a1/lbu a2/lw a3 0x1CE4-0x1CEC, b 0x1D44 with lbu t5,29(a3) in the slot (0x1CF0/0x1CF4).
0x2D: lw a0,0(v0) link owner, lw v1,0(a1) swap.from, bnel v1,a0 (0x1D04-0x1D0C); else lw t3,4(a1), bnel t3,a0 (0x1D28/0x1D2C), sw v1,0(v0) reuses swap.from (0x1D34), lbu t4,8(a1)/sb (0x1D38/0x1D3C), falls into the callback load lbu t5,29(a3) at 0x1D40.

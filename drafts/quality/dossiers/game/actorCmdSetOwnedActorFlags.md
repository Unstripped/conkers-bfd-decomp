# actorCmdSetOwnedActorFlags (game, src/game/game_981E0.c)
## Sites
game:1506D958:punned-cast:u8fd48, u8fd48#2, u8fd48#3 punned-cast: `*(s32 *)((u8 (*)[0x32C])&actors)[i]`, `((u8 (*)[0x32C])&actors)[i][0xAB]`, `[0x65]` (loop test). FIXED (base e13b30a5).
game:1506D958:punned-cast:u7a265, ue142f punned-cast: `((u8 (*)[0x32C])&actors)[i][0x101] &= ~1; ... |= flag;`. FIXED (base e13b30a5).
## Attempts
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 3) anthropic/claude-opus-5-5: element pointer `actor = &((struct127 *)&actors)[i]` per pass (function-scope or block-scope local) -> 76 (text 73: the strength-reduced walker and the peeled/unrolled copies differ)
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 3) anthropic/claude-opus-5-5: indexed struct127 view `((struct127 *)&actors)[i].interaction_state / .unkAB / .linkedActorSlot / .unk101` at every access -> fdiff 0 (kept)
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 3) anthropic/claude-opus-5-5: variants.py scan of the final body: see scan_actorCmdSetOwnedActorFlags.txt
## Untried ideas
none open (no hack site left)
## Evidence
Loop of 25 is peeled at i = 0 (direct %lo(actors)+0xAB / +0x65 / +0x101 accesses at 0x2c50-0x2c90, one sb of (v & 0xfffe) | flag) and then unrolled 2x over a1 = &actors[1] stepping 0x658 (0x2ca4, 0x2cf8): lw 0(a1), lbu 0xab(a1), lbu 0x65(a1), lbu/andi/sb/or/sb 0x101(a1) at 0x2cd8-0x2cec. uopt builds that walker itself from the indexed global (Q1683, Q0769); a pointer local changes it.

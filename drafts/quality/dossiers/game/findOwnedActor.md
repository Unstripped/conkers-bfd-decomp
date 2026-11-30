# findOwnedActor (game, src/game/game_981E0.c)
## Sites
game:15072208:punned-cast:ue9fc3 `id = (((u8 *)owner - (u8 *)&actors) / 0x32C) + 1`; uef105 `id == ((u8 (*)[0x32C])&actors)[i][0x65]`; uf70a3 `return ((u8 (*)[0x32C])&actors)[i]`. All FIXED (base 576af1ae).
## Attempts
2026-11-30 2026-11-29b continue unit Cleanfunc_15073B38 (item 5) anthropic/claude-opus-5-5: struct pointer difference + indexed struct127 view for the test and `return &((struct127 *)&actors)[i]` -> 43 (the return builds a second address t0 + i*0x32C with its own IV a1 instead of the walker a1, Q1803)
2026-11-30 2026-11-29b continue unit Cleanfunc_15073B38 (item 5) anthropic/claude-opus-5-5: byte difference kept, indexed view -> 43 (same cause)
2026-11-30 2026-11-29b continue unit Cleanfunc_15073B38 (item 5) anthropic/claude-opus-5-5: element pointer `actor = &((struct127 *)&actors)[i]` for the test and the return (function-scope or block-scope), or `(struct127 *)&actors + i` at both -> fdiff 0; function-scope local kept
## Untried ideas
none open (no hack site left)
## Evidence
0x74e4 subu v0,a0,a1; div by 812 at 0x74ec (the struct127 pointer difference); peeled i = 0 at 0x74f4-0x7514; 4x-unrolled walker a1 = &actors[1] (0x7524) with return move v0,a1 / addiu v0,a1,812.. (0x7540, 0x7560, 0x7580, 0x75a0): one address serves the test and the return.

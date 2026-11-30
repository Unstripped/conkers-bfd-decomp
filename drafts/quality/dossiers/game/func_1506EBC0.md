# func_1506EBC0 (game, src/game/game_981E0.c)
## Sites
game:1506EBC0:punned-cast:uc0fd6, u1ad9f, u946bc, ud68be, u966ec, u16ecc, ue305b punned-cast: `*(T *)((u8 *)&actors + index * 0x32C + off)` for off 0x13D (test), 0x65, 0x13D, 0x3C, 0x20, 0x24, 0x1CC. All FIXED (base 64d45fe1) by the reconstruct below.
## Attempts
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 2) anthropic/claude-opus-5-5: reconstruct with struct127 element pointer `actor = &((struct127 *)&actors)[index]` for the test and the 6 stores -> 2 (store through the pointer kills currentActor in v1: extra lui/lw v1 at 0x3f10-0x3f18 before the final sb, Q0480)
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 2) anthropic/claude-opus-5-5: element pointer + `player = (struct127 *)currentActor` local -> 7
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 2) anthropic/claude-opus-5-5: indexed view `((struct127 *)&actors)[index].field` at every access + player local for currentActor -> v0/v1 swap (currentActor in v0, index sum in v1)
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 2) anthropic/claude-opus-5-5: indexed view at every access, `((struct127 *)currentActor)->unk13C` at its 3 uses -> fdiff 0 (kept)
2026-11-29 2026-11-29b continue unit Cleanfunc_15073B38 (item 2) anthropic/claude-opus-5-5: variants.py scan of the final body: see scan_func_1506EBC0.txt
## Untried ideas
none open (no hack site left)
## Evidence
0x3e94 lw v1 = currentActor once; 0x3ea0 lbu a0,0x13c(v1); 0x3ea4 addiu v0,a0,-100 before 0x3ea8 beqz a0; 0x3eac andi t6 (u8 index); 0x3ed4 addu a0 = &actors + index*0x32C once; stores sb 0x65, sb 0x13d, swc1 0x3c/0x20/0x24/0x1cc through a0; final sb zero,0x13c(v1) at 0x3ee4 (bnezl slot) and 0x3f14 with no reload of currentActor: the stores went through the named global, not a pointer local (Q0480).

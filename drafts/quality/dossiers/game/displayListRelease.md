# displayListRelease (game, src/done/game/game_1B9DB0.c)
## Sites
game:1518CA04:punned-cast:ub39c2 punned-cast: *(struct Game13AAE0ValueList **)((u8 *)&displayListDependencies + arg0 * 4) read an element of the s32-declared array as a pointer
game:1518CA04:punned-cast:u1eff9 punned-cast: *(s32 *)((u8 *)&displayListObjects + arg0 * 4) read an element as s32 for the (s32, s32) local func_100043B4 declaration
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: sweep plain/recipe -> no rewrite; extern displayListDependencies retyped struct Game13AAE0ValueList *[], func_100043B4 declared (void *, s32), both written as array indexing -> fdiff 0
## Untried ideas
none (no sites left)
## Evidence
0x13c sll v0,a1,2 (index computed once), 0x148 lw a0 from displayListDependencies, 0x150/0x154 v0 spilled to 0x1c(sp) across jal func_1510D630 and reused for displayListObjects at 0x168

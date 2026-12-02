# func_1507DB6C (game, src/game/game_A9D90.c)
## Sites
game:1507DB6C:other:c1899f other: (GameRenderView *)((u8 *)renderViews + playerIndex * 0x180) byte-offset view pointer kept addu v1,t7,t8 base-first
game:1507DB6C:other:0d488a other: (view->right + view->left) operand order for lwc1 0x30 before 0x2C
game:1507DB6C:other:483af4 other: (view->bottom + view->top) operand order for lwc1 0x28 before 0x24
## Attempts
2026-12-02 decomp-lead-3 Cleanfunc_1507D4F8 anthropic/claude-opus-5-5: view = &renderViews[playerIndex] (or renderViews + playerIndex), right + left -> full=5; with left + right -> 9
2026-12-02 decomp-lead-3 Cleanfunc_1507D4F8 anthropic/claude-opus-5-5: byte view kept, left + right / top + bottom -> 4
2026-12-02 decomp-lead-3 Cleanfunc_1507D4F8 anthropic/claude-opus-5-5: no view local, renderViews[playerIndex].f at each read, right + left -> 4
2026-12-02 decomp-lead-3 Cleanfunc_1507D4F8 anthropic/claude-opus-5-5: no view local, renderViews[playerIndex].left + .right, .top + .bottom -> fdiff 0 (kept); arg0 -> gdl rename by hand -> 0
## Untried ideas
none open: no FAKE left; (s32)&D_D0F stays (D_D0F is a relocated symbol passed to the s32 first parameter of textureResourceLoad)
## Evidence
obj offsets (func at 0x128c, frame 0x28): lw t7,renderViews at 0x1458; sll t8,s1,2; subu; sll t8,7 (0x145c-0x1464); addu v1,t7,t8 at 0x1468 (base first); lwc1 $f4,0x30 / $f6,0x2C / $f16,0x28 / $f18,0x24 at 0x146c-0x1478; add.s $f8,$f4,$f6 at 0x147c, add.s $f4,$f16,$f18 at 0x1488. Repeated named-array reads CSE the address base-first (Q0781); a named element pointer is offset-first.

# func_150AFDB0 (game, src/done/game/game_DC6B0.c)
## Sites
game:150AFDB0:punned-cast:ub01ec punned-cast: `((u8 **)&effectTraversalNext)[effectTraversalDepth] = ...` viewed the per-file `extern s32 effectTraversalNext;` as a pointer array; store target `sw t2,0(v0)` with `v0 = (depth << 2) + &effectTraversalNext` (offset-first addu at 0xbf8). Removed.
game:150AFDB0:punned-cast:u4868b punned-cast: reload `node = ((u8 **)&effectTraversalNext)[effectTraversalDepth];` (lw a0,0(v0) at 0xc10 bnel delay / 0xc34). Removed.
## Attempts
2026-11-30 2026-11-30b continue unit Cleanfunc_150AFDB0 anthropic/claude-opus-5-5: file-scope extern retyped `extern u8 *effectTraversalNext[];` (the type game_1B8F40.c, characterflamethrower.c, colourframebuffer.c use), both accesses written `effectTraversalNext[effectTraversalDepth]` -> fdiff 0 (whole object), clint uninit 0, cwarn 0.
## Untried ideas
A shared effect-node struct type for `node` (+8 next link, +0x3F owner actor index) instead of the u8 byte view (types stream; no shared header type yet).
## Evidence
0xbd8 sb t7 (depth+1); 0xbdc-0xbf8 sll/sra depth, sll t0,t9,2, lui/addiu t1 effectTraversalNext, addu v0,t0,t1; 0xbfc lw t2,8(a0); 0xc04 sw t2,0(v0); 0xc08 lbu t4,63(a0) vs lbu t3,0(s0) currentActorIndex; after effectNodeDestroy 0xc20 lb t5 depth, 0xc2c sll, 0xc30 addu v0,t6,t7, 0xc34 lw a0,0(v0); 0xc54 sb depth-1.

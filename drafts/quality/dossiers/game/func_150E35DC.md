# func_150E35DC (game, src/game/game_1104D0.c)
## Sites
game:150E35DC:punned-cast:ub01ec punned-cast: `((u8 **)&effectTraversalNext)[effectTraversalDepth] = *(u8 **)(node + 8)` indexed the s32-declared traversal stack as a pointer array; no codegen effect (lb t8,0(s3); sll; addu v0 at 0x610-0x620, sw t1,0(v0) at 0x62c)
game:150E35DC:punned-cast:u4868b punned-cast: `node = ((u8 **)&effectTraversalNext)[effectTraversalDepth]` re-read of the same slot after the call (lw a0,0(v0) at 0x638 in the bnel slot, lb/sll/addu/lw at 0x644-0x658)
## Attempts
2026-11-30 2026-11-30b-continue Cleanfunc_150E35DC anthropic/claude-opus-5-5: file extern `s32 effectTraversalNext` -> `void *effectTraversalNext[]`, both sites indexed directly -> fdiff 0 (both sites removed)
2026-11-30 2026-11-30b-continue Cleanfunc_150E35DC anthropic/claude-opus-5-5: review: node typed `Game1104D0Slot *` (struct tagged, `next` carved from pad1 at +0x08, layout unchanged), `node->next`/`node->index` for the +8/+0x48 byte views, parameter arg0 -> id -> fdiff 0
## Untried ideas
typed list-head table for `*(Game1104D0Slot **)(block + 0x9C)` (0x9C = type 0x27 * 4): needs a shared effectListHeads type (u8[] in most files; game_35D20.c has s32[2][104]) (review)
## Evidence
0x5fc-0x60c: depth++ (lb/addiu/sb through s3 = &effectTraversalDepth), head load lw a0,156(s2)
0x610-0x62c: v0 = &effectTraversalNext[depth]; sw node->next (lw t1,8(a0)) to 0(v0)
0x628/0x630-0x634: id == -1 (s1 = -1) or id == lbu 72(a0) -> jal func_150E3514
0x644-0x658: slot address recomputed after the call, node reloaded; 0x664-0x674: depth--, block += 0x1A0 until s4 = effectListHeads + 0x340

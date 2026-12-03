# func_151BE0AC (game, src/game/game_1E9A30.c)
## Sites
game:151BE0AC:goto:uf195b goto: `if (message->object == data->owner) goto hit;` jumps into the then-arm of the id test; cfe lowers it `fjp L1; ujp hit; L1:`, so the id test starts its own ucode block and ugen reloads message for it (`lw $9,36($sp)`, hoisted by as1 to 0x1b5c `lw t1,0x24(sp)`), separate from the owner test's `lw t8,0x24(sp)` at 0x1b58.
game:151BE0AC:punned-cast:u77a15 punned-cast: `(s32 *)&data->owner` (Game1E9A30Actor **) passed to effectOwnerLinkMessage's `s32 *` third parameter (game_1944C0.c); no code (`addiu a2,t3,40` at 0x1b50).
## Attempts
2026-12-01 Polishgame1E9A30 claude-sonnet-5-5: plain/recipe on u77a15 nohit (needs game_1944C0.c prototype).
2026-12-02 Cleanfunc_151BE0AC claude-opus-5-5: goto-free forms via variants.py try, all fail on the message reload (`lbu t1,4(t8)` reuses $24 instead of `lw t1,0x24(sp)`):
  `(message->object == data->owner) || (message->id == data->id)` -> full=6 (shape 1); operands swapped -> 10 / 7 / 11;
  else-arm early return -> 6; `!=`+`&&` + return -> 6; nested `!=` ifs + return -> 6; `!(a != b && c != d)` -> 6; switch (case 0x3B / default) -> 6;
  `if (messageType != 0x3B) {call; return;}` first -> 29; else-if with two effectNodeDestroy calls -> 30; arms swapped -> 29;
  ternary `(a == b) ? TRUE : (c == d)` -> 7, `(a != b) ? (c == d) : TRUE` -> 9; `s32 hit = a || b; if (hit)` -> 11;
  variants.py scan --max 0 of the || base: best 6 (switch, 0x3B swap).
  as1probe keep: || form ugen keeps `lw $24,36($sp)` for both `lw $25,0($24)` and `lbu $9,4($24)`; goto form reloads `lw $9,36($sp)` before `lbu $10,4($9)` (records 52-54).
  -> goto-hand kept (Q0591, Q1646).
## Untried ideas
none structured: only a label at the id test (Q1646-style FAKE label) or do/while(0)+break would add the block start; both are steers.
## Evidence
0x1b4c `bne t6,at` messageType != 0x3B; 0x1b54-0x1b68 B1: `lw a2,0x20(sp)`, `lw t8,0x24(sp)`, `lw t1,0x24(sp)`, `lw t7,0x28(a2)`, `lw t9,0(t8)`, `addiu a2,a2,0x28`; 0x1b6c `beq t7,t9,0x1b84`; 0x1b74-0x1b7c `lbu t0,4(a2)`, `lbu t2,4(t1)`, `bnel t0,t2,0x1bac`; shared tail 0x1b84 `jal effectNodeDestroy` (from beq 0x1b6c and the bnel fall-through); 0x1b94-0x1ba4 else arm `jal effectOwnerLinkMessage` with a2 = node+0x28 (0x1b50), a3 = a2+4, node at 16(sp).
uopt -zdbug:5: goto form 7 CFG nodes vs 6 for ||; params node/message/messageType stay in their homes (not coloured), only node+0x28 (bit 4) gets a register.

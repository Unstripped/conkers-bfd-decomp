# func_1513DF9C (game, src/game/game_169510.c)
## Sites
game:1513DF9C:goto:u05345 goto: `goto dispatch` from the else of the flag test (flags at +0x58 & 0x400000 clear): steered the fallthrough block b 0x1fe8 / move v0,zero at 0x1f60 ahead of the switch. Fixed.
game:1513DF9C:goto:ucaf88 goto: `default: goto unknown_type` -> own default block move v0,zero at 0x1fe4 (bound check beqz 0x1f70 and gap entries), laid out last before the dispatch 0x1fe8. Fixed.
game:1513DF9C:goto:u05345#2 goto: post-switch `goto dispatch` jumping over the unknown_type block. Fixed.
## Attempts
2026-11-30 2026-11-30: cleanup Cleanfunc_1513DF9C Cleanfunc_1513DF9C anthropic/claude-opus-5-5: if (flags & 0x400000) { switch ... default: index = 0; break; } else { index = 0; } -> variants try 6; same with default without break -> 6; default first -> 8; if (!(flags & 0x400000)) { index = 0; } else { switch ... default: index = 0; break; } -> 0, whole-object fdiff 0 (kept).
## Untried ideas
none (no hack site left); typing the effect node (+0x19 type byte, +0x58 flags) is a file-wide views item shared with func_1513CB58/func_1513CBA4.
## Evidence
0x1f50 lw t7,88(a0); 0x1f54 sll t8,t7,9; 0x1f58 bltzl t8,0x1f6c (lbu t9,25(a0) in the delay slot) -> switch; 0x1f60 b 0x1fe8 / move v0,zero = else arm laid out first.
0x1f6c sltiu at,t9,13; 0x1f70 beqz at,0x1fe4 -> default block 0x1fe4 move v0,zero falling into 0x1fe8.
0x1f8c-0x1fe0 case arms b 0x1fe8 + li v0,N in source order 12,11,0/2,1,5,6,3,7,8,9,4.
0x1fe8-0x1ff8 D_80089F64[index] via jalr t9 with a0/a1/a2 (a2 = event & 0xff from 0x1f44).

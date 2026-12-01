# func_1513EAD8 (game, src/game/game_169510.c)
## Sites
game:1513EAD8:punned-cast:u7e93a punned-cast: `*(u8 *)((u8 *)&flip + 3)` read the low byte of the s32 flip home (lbu t3,111(sp) at 0x2bc8). Fixed: `u8 flip` parameter + bare `if (flip)`.
game:1513EAD8:punned-cast:u0e869 -> game:1513EAD8:punned-cast:ufe0dc punned-cast: `(void **)&vertices` to func_151D5D60's generic void ** out-parameter; ordinary C (rulings.md), kept; vertices lives at sp+100 and is re-read per use.
## Attempts
2026-11-30 2026-11-30: cleanup Cleanfunc_1513DF9C Cleanfunc_1513DF9C anthropic/claude-opus-5-5: flip as u8 + if (flip) -> fdiff 0; u8 + if (flip != 0) -> fdiff 0; owner retyped Game169510ScaledOwner * (owner->buffers, owner->buffers[viewport], owner->templateData, owner->width...) -> fdiff 0; (s16)(s32) float casts dropped (implicit conversion) -> fdiff 0, cwarn 0 (kept); void *buffer out-local + vertices = buffer -> 158; void *result as the out-local + vertices = result -> 155; result dropped, return vertices -> 124; void *result declaration -> 0 (not kept, no gain).
## Untried ideas
none for the remaining (void **) site (ordinary C); retyping func_1513EDB4/func_1513EDE4 owner to Game169510ScaledOwner * (file polish).
## Evidence
0x2a88 sw a1,108(sp) (flip home), 0x2bc8 lbu t3,111(sp), 0x2c20 beqz t3: an ANSI u8 parameter left in memory, no entry andi (Q1894).
0x2aa8 addiu a3,sp,100 (&vertices), 0x2aac lw v0,100(sp), 0x2ab8 sw v0,96(sp) (result home), 0x2d3c lw v0,96(sp) (return result); vertices re-read lw tN,100(sp) at every store 0x2b04-0x2d34.
0x2a98 addiu a0,s0,256 (owner->buffers), 0x2ac4-0x2acc sll/addu/lw 256(v0) (owner->buffers[viewport]), 0x2ad0 addiu a1,s0,192 (owner->templateData).
Callers: func_1513EDB4 move a1,zero (0x2d70), func_1513EDE4 li a1,1 (0x2da0).

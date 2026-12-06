# func_151BEE94 (game, src/game/game_1EBFD0.c)
## Sites
game:151BEE94:noop-arith:u0b800 noop-arith: `*(s32 *)((u8 *)arg0 + 0)` byte view of the first word (lw t7,0(a0) at 0x151BEEA0/0x151BEEAC); no steer, plain form matches (removed)
## Attempts
2026-12-05 continue (decomp-lead-5) Cleanfunc_151BEE94 anthropic/claude-opus-5-5: sweep plain hit (drop + 0); applied with arg0 typed Game1EBFD0Actor * (record gains s32 active at 0x0, u8 field4 at 0x4 in pad0, size 0x32C kept) and named actor; in-file prototype retyped -> fdiff 0
## Untried ideas
none left in the body; field4 has no confirmed meaning (names stream)
## Evidence
0x151BEE94 li v0,255; lbu t6,0x127(a0) (player != 0xFF); lw t7,0(a0) (active != 0); lbu t8,4(a0) (!= 0xFF); returns 0/1. Only caller func_151BECB8 (actors[] walk, stride 0x32C); include/proto/game/game_1EBFD0.h is included by no file.

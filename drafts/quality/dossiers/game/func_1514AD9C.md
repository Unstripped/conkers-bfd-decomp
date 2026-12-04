# func_1514AD9C (game, src/game/game_177B50.c)
## Sites
game:1514AD9C:punned-cast:ubb239 punned-cast (fixed): `((u8 *)&arg1)[3]` read the low byte of arg1's home (`lbu t1,0x7F(sp)` at 0x894, home sw a1,0x7C(sp) at 0x704)
game:1514AD9C:other:6d95a8 other (pre-existing, now tagged): `particle.field20 = 0x6231; particle.field22 = 0x1A4D;` on one line lets as1 store field22 (`sh t7,0x52(sp)` at 0x714) before field20 (`sh t6,0x50(sp)` at 0x718)
## Attempts
2026-12-04 2026-12-03 continue unit CleanBundleGame9 anthropic/claude-opus-5-5: `u8 arg1` parameter + plain `arg1` argument (func_15149550 declares that parameter u8) -> fdiff 0 (Q1740/Q1897: a u8 parameter passed on reloads lbu from home+3); caller stand-in game_80B80.c with `(Vec3f *, u8, s32)` -> fdiff 0; one-line pair split onto two lines -> 2 (sh order swaps), swapped one line -> 4, swapped two lines -> 4; locals renamed x_scale/y_scale/random_y -> xScale/yScale/randomY -> 0
## Untried ideas
the two s16 fields as one record/array member written by a shared particle-init macro (func_1514AB5C has the same one-line pair, func_1514B034 the split one) (review)
## Evidence
0x70C li t6,0x6231; 0x710 li t7,0x1A4D; 0x714 sh t7,0x52(sp); 0x718 sh t6,0x50(sp); 0x894 lbu t1,0x7F(sp) -> sw t1,0x10(sp) (5th argument)

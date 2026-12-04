# func_150E5AE0 (game, src/game/game_112F90.c)
## Sites
game:150E5AE0:other:a4287f other: `func_151EF610() % 11 - chance == 0` gives uopt `uequ{0}{usub{roll}{chance}}`; ugen emits `bnel t8,s3` (roll left, 0x168 = 0x150E5C48) and burns one $t ring temp, so the later temps (lw t3 at 0x17c, mfhi t0 at 0x184, ... li t3/t4/t5 at 0x408-0x420) match.
## Attempts
2026-12-04 continue unit (decomp-lead-4) CleanBundleGame3 anthropic/claude-opus-5-5: natural `roll == chance` forms -> variants try full=25 each: `% 11 == chance`, `chance == % 11`, `chance > 9 ||`, `9 < chance ||`, parenthesised, `!(chance < 10 && % 11 != chance)`, `!(% 11 != chance)`; trace: uequ{chance M-60}{urem}: chance is put left (Q1895), bnel s3,t8 and every later $t one ring slot early.
2026-12-04 same: roll local `(roll = func_151EF610() % 11) == chance` (both operand orders, roll declared first/last) -> 25 (roll copy-propagated); `for (...; i++, chance -= 10)` -> 25; compare against the IV expression `chance - i * 10` (no decrement) -> 27 (IV still put left, bnel s3,t8).
2026-12-04 same: sign/width: `(u32)roll % 11`, `% 11U` -> 26 (divu); variants scan of the natural copy (81 variants, --max 0): chance u8/u16 -> 11 (still bnel s3,t9 plus andi masks), int -> 25, u32 -> 26, s8/s16 -> 33; all swap/arith/float/declswap -> 25.
2026-12-04 same: `chance - func_151EF610() % 11 == 0` -> 1 (ring right, operands reversed; a steer anyway).
2026-12-04 same: permuter 900 s from the natural `% 11 == chance` copy (hack-free weights), see ledger permute line.
## Untried ideas
none natural left: an equality of a register variable with an expression is always emitted variable-left (Q1895); the target needs a non-variable left operand at local optimisation plus one extra ring temp, which only the sub-compare-with-zero spelling gives.
## Evidence
0x148 slti at,s3,10; 0x14c beqz at,0x170; 0x154 jal func_151EF610; 0x15c li at,11; 0x160 div v0,at; 0x164 mfhi t8; 0x168 bnel t8,s3,0x494 (delay addiu s4,s4,1); loop tail 0x490 addiu s4,s4,1 / 0x494 bne s4,s8 / 0x498 addiu s3,s3,-10. Second constant: 0x2b8 lui at,0x4316 then two mtc1 at (0x2cc, 0x2d0): `height1 += 150` (int literal) vs `height2 += 150.0f` are two constants; `150.0f` for both CSEs them (full=3).

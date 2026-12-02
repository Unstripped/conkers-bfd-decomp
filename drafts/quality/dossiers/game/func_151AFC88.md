# func_151AFC88 (game, src/done/game/game_1DCA70.c)
## Sites
game:151AFC88:punned-cast:u7327e punned-cast: ((s16 *)&arg8)[1] (lh a0,0xca(sp) at 0x7d0)
game:151AFC88:punned-cast:uab937 punned-cast: ((u8 *)&arg14)[3] (lbu a3,0xe3(sp) at 0x8ac)
hidden steer (untagged): size = packet.size1; packet.size0 = size; a copy-propagated single-use local whose only effect was its frame word (dropping it shrinks the frame 0xa8 -> 0xa0)
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: parameters declared s16 arg8 / u8 arg14 -> fdiff 0; size spellings: size dropped -> frame 0xa0 (fdiff 1); size = expr; size1 store; positions; size0 store -> size0/size1 stores swap at 0x7b4/0x7bc (fdiff 1); size = expr after positions -> f-register ring shift at 0x788-0x7b0 (fdiff 1); size = expr; packet.size0 = size; packet.size1 = size; before the position copies (sibling func_150CDCF4 shape) -> fdiff 0 (kept)
## Untried ideas
none (no sites left)
## Evidence
0x7b4 swc1 f2,0x5c(sp) (size0), 0x7bc swc1 f2,0x60(sp) (size1) in the randomU32 delay slot, no reload of size1

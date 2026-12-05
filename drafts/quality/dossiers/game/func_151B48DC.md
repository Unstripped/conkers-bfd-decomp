# func_151B48DC (game, src/game/effects/holtenrope.c)
## Sites
game:151B48DC:other:20121c (removed: retagged ORIG): step = -(start - end) * 0.1f, the target executes the negation
## Attempts
2026-12-05 decomp-lead-5 Cleanfunc_151B32C8 anthropic/claude-opus-5-5: variants try: (end - start) * 0.1f text=8; 0.1f * (end - start) text=8; (start - end) * -0.1f text=8; -((start - end) * 0.1f) text=9; base -(start - end) * 0.1f text=0 -> FAKE retagged ORIG, fdiff 0
## Untried ideas
none (the neg.s is target behaviour)
## Evidence
0x151B48EC sub.s ft0,fv0(start),fv1(end); 0x151B4900 neg.s ft1,ft0; 0x151B4908 mul.s fa0,ft1,ft2 (ft2 = D_800AA3C4 = 0.1f)

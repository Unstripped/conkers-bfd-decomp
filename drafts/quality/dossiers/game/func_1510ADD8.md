# func_1510ADD8 (game, src/game/game_137ED0.c)
## Sites
game:1510ADD8:noop-arith:u574e0 noop-arith: m2c byte view *(f32 *)((u8 *)arg0 + 0) of the oscillator offset (lwc1 $f10,0(a0) at 0x414); fixed by the file-local Game137ED0Oscillator view
game:1510ADD8:noop-arith:ubf4bd noop-arith: the store of the new offset (swc1 $f2,0(a0) at 0x420); fixed by the same view
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_15148AF4 Cleanfunc_15148AF4 anthropic/claude-opus-5-5: typed view Game137ED0Oscillator (offset 0x0, offsetDelta 0x60, halfCycle 0x7C, phase 0x80) as the parameter type -> fdiff 0 for the view; separate period/phase locals in the else arm -> 4 ($f0/$f2 swapped at 0x470-0x490); period local plus osc->phase test and -= period -> fdiff 0 (kept)
## Untried ideas
none (no site left)
## Evidence
0x3f4 lwc1 $f12,128(a0) reloads phase after its store (osc->phase += ...; cosf(osc->phase)); 0x470 lwc1 $f2 D_800A26B8, 0x474 lwc1 $f0 phase, 0x480 c.le.s $f2,$f0, 0x490 sub.s $f4,$f0,$f2

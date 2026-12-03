# func_150D3FD4 (game, src/game/game_100810.c)
## Sites
game:150D3FD4:other:db5ccf other: typedef-only do-body scope; its .endb gives the loop-2 latch bnel with the loop-top addiu in the likely slot.
game:150D3FD4:other:9d596c other (pre-existing, now tagged): x1 reused as the loop-2 running length (fv0).
game:150D3FD4:other:220532 other (pre-existing, now tagged): distance reused as the loop-2 weight scale (fv1).
## Attempts
2026-12-03 2026-12-02 Cleanfunc_150D3A68 anthropic/claude-opus-5-5: typedef removed -> 6; do-body local sample -> 18 (frame 0x98); plus remaining/scale block locals -> 18 (frame 0xA0); remaining/scale only with typedef -> 18 (frame 0x98); scale only -> 18 (0x98); per-role rewrite with x1/y1/z1 dropped -> 30 (frame and loop 2 exact; loop-1 previous a1 -> v1, entry beq -> beql), variants scan of it (65) no gain; dx/dy/dz in their block 30; from in loop-1 body 51; i in loop-2 block 30; to dropped 55/67; dx/dy/dz dropped 80; total/inverse refined in place 25.
## Untried ideas
A loop-1 form that keeps previous in a1 without the x1/y1/z1 variables (uopt_trace of the F3a form: previous vs to/from priorities).
## Evidence
Frame 0x90: track 0x8C, samples 0x88, total 0x84, inverse 0x80, velocity 0x7C; 19 cfe words then 3 uopt words 0x38-0x43; fs0-fs3 saved. Loop 2: mov.s fv0,fs2 0x150D4294, mul.s fv1,ft2,fa0 0x150D429C, latch bnel v0,t2 with addiu v0,v0,-1 at 0x150D42D8.

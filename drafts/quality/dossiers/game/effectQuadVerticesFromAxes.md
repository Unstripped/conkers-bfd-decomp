# effectQuadVerticesFromAxes (game, src/game/game_169510.c)
## Sites
game:15140410:punned-cast:uae7a3 punned-cast: `(void **)&vertices` to doubleBufferAcquire s generic void ** out-parameter: ordinary C by rulings (callers across src/ pass Vtx_t, D9AMVertex, Game169510Vertex, Game169510ScaledVertex pointees).
## Attempts
2026-12-05 continue unit (decomp-lead-5) Cleanfunc_1513D6FC anthropic/claude-opus-5-5 (review, casts): typed owner view `Game169510RenderOwner *self = (Game169510RenderOwner *)owner;` at function scope with buffers/templateData typed 26, plus f32 *a/b axis views 36, self declared after bz (fields only) 6 (the new word shifts `fresh` 0x47 -> 0x43 and the uopt temps 0x3C/0x40 down a word), self in a bare block around the axis math 4.
## Untried ideas
- Retyping the s32 parameters (owner, axisA, axisB) needs stand-ins for game_10BC70.c, game_11FF10.c, game_124920.c, which pass `arg0 + 0x120` style s32 sums.
## Evidence
Frame 0x68; fresh at sp+0x47 (block local), vertices sp+0x64, result sp+0x60, temps sp+0x3C/0x40.

# sightBeamBuildVertices (game, src/game/effects/effects_sight.c)
## Sites
game:151C7E98:punned-cast:ua2067 (base udb7a2) punned-cast: (void **)&vertices to doubleBufferAcquire's generic void ** out-parameter; ordinary C by rulings.md; vertices is memory-resident at 0x84(sp).
## Attempts
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: raw (u8 *)effect offsets replaced by a SightBeamEffect view (halfWidth 0x30, start 0x34, end 0x40, vertexTemplate[4] 0xC0, buffers[4] 0x100, texture 0x110), definition retyped void * -> SightBeamEffect *, doubleBufferAcquire declared with its owner void ** prototype -> full 0 (variants try) / fdiff 0; both texture->flags & 2 and effect->texture.flags & 2 match; 12 redundant (s32) float-to-s16 store casts dropped -> full 0.
## Untried ideas
none for the out-parameter (ordinary C).
## Evidence
0xd44 addiu a3,sp,0x84 (&vertices) into doubleBufferAcquire; 0xd94 lw v0,0x84(sp); every later vertex access lw/sw 0x84(sp); result stored at 0x80(sp) (0xda4) and returned from it (0x1118).
0xd14 lbu t8,0x196(s0) and 0xd30 lbu t1,0x86(t0) (t0 = s0+0x110): two loads of texture.flags.

# func_151A3BE4 (game, src/game/game_1D0840.c)
## Sites
game:151A3BE4:punned-cast:u01e86 punned-cast: (void **)&vtx to doubleBufferAcquire (generic void ** out-parameter, ordinary per rulings)
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanBundleGame7 anthropic/claude-opus-5-5: diagnose nohit, no edit (ruling)
## Untried ideas
none for the site; the (Gfx *)/(s32) casts around effectGfxSetTexture need the owner game_16EE20.c retyped
## Evidence
addiu a3,sp,292 at 0x151A3C64, lw a0,292(sp) at 0x151A3C68 (vtx lives in its home)

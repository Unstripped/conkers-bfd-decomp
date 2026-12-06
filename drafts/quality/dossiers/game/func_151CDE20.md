# func_151CDE20 (game, src/game/game_1FA770.c)
## Sites
game:151CDE20:punned-cast:u73404 punned-cast: `(void **)&vtx` passed to doubleBufferAcquire's `void **` out-parameter. Ordinary C per rulings.md (generic `void **` out-parameter): no steer; kept unchanged.
## Attempts
2026-12-05 continue-unit Cleanfunc_151C2AD0 anthropic/claude-opus-5-5: diagnose only (no edit). Sweep plain/recipe nohit (no rewrite/removal), as expected for a required pointer conversion.
## Untried ideas
none for the site (the conversion is required by C: `D9LTrailVertex **` to `void **`).
## Evidence
Owner game_200930 `void doubleBufferAcquire(void **, s16, s32, void **, u8 *)`; callers pass different pointees through the 4th parameter (Vtx in game_1DFE00/holtenrope, D9AMVertex in game_10A350, D9LTrailVertex here, Game1C2AD0Vertex in game_1EF500), so it is a really generic out-parameter, not a retype candidate.

# func_151C2AD0 (game, src/game/game_1EF500.c)
## Sites
game:151C2AD0:punned-cast:u346d9 punned-cast: `(void **)&vertices` passed to doubleBufferAcquire's `void **` out-parameter. Ordinary C per rulings.md (generic `void **` out-parameter): no steer; kept unchanged.
## Attempts
2026-12-05 continue-unit Cleanfunc_151C2AD0 anthropic/claude-opus-5-5: diagnose only (no edit to the body). Sweep plain/recipe nohit (no rewrite/removal). The file-scope lightEffectCreate/typedef edit of the same copy leaves this body unchanged (fdiff 0).
## Untried ideas
none for the site. File-local `doubleBufferAcquire(void *, ...)` declaration differs from the owner's `void **` first parameter (harmless: `effect->buffers` decays to `void **`); a consolidation would be a file-scope edit.
## Evidence
Owner game_200930 `void doubleBufferAcquire(void **, s16, s32, void **, u8 *)`; callers pass Vtx, D9AMVertex, D9LTrailVertex, Game1C2AD0Vertex pointees through the 4th parameter (generic out-parameter).

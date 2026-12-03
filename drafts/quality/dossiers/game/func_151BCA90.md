# func_151BCA90 (game, src/game/game_1E9A30.c)
## Sites
game:151BCA90:punned-cast:uf7030 punned-cast: `(void **)&vtx` (Vtx_t **) passed as doubleBufferAcquire's `void **` out-parameter; no code: `addiu a3,sp,0xfc` in the jal slot at 0x588.
## Attempts
2026-12-01 Polishgame1E9A30 claude-sonnet-5-5: review fixed casts=5.
2026-12-02 Cleanfunc_151BE0AC claude-opus-5-5: ruled ordinary C (rulings.md `(void **)&typed` to a really generic `void **` out-parameter): callers pass Vtx_t * (game_12F400, game_133190, game_1DFE00), Game130240Vertex * (game_130240), CharacterFlamethrowerVertex * (characterflamethrower), Game169510ScaledVertex * (game_169510) and void * (game_108AE0); same ruling as game_1E37D0 ubbc88. Review: Gfx *arg1 renamed gdl (file-wide convention), fdiff 0.
## Untried ideas
none (ordinary C; clint still flags the line).
## Evidence
vtx lives in its home 0xfc(sp) all function long: `lw t7,0xfc(sp)` 0x58c and 46 more `0xfc(sp)` accesses (48 total with the addiu).

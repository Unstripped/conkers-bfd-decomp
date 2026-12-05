# effectQuadVerticesRotated (game, src/game/game_169510.c)
## Sites
game:1513EE14:punned-cast:u04a8e punned-cast: `(void **)&vertices` to doubleBufferAcquire s generic void ** out-parameter: ordinary C by rulings (callers pass several pointee types).
## Attempts
2026-12-05 continue unit (decomp-lead-5) Cleanfunc_1513D6FC anthropic/claude-opus-5-5: classified ordinary per rulings; review read top to bottom: typed owner, named locals, 12 executed float->s32 conversions only.
## Untried ideas
- none
## Evidence
vertices is address-taken (out-parameter) and lives in its frame slot; no other steer.

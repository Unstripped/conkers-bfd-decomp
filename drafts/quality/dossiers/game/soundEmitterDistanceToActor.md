# soundEmitterDistanceToActor (game, src/game/game_1A5C00.c)
## Sites
game:15178C9C:punned-cast:u311ff punned-cast: `actor = (actorIndex * 0x32C) + (u8 *)&actors;` byte-offset element address off `extern s32 actors` (removed)
## Attempts
2026-12-05 continue unit (decomp-lead-5) CleansoundEmitterUpdate anthropic/claude-opus-5-5: file scope `extern s32 actors;` -> `extern struct127 actors[];`, `actor = &actors[actorIndex]` (struct127 *), emitter typed D8AASoundEmitter (x/y/z), implicit f32/s32 conversions -> whole-object fdiff 0
2026-12-05 same: `actors + actorIndex` -> 0; direct `actors[actorIndex].x_position` reads, no pointer local -> 0
## Untried ideas
none (site removed)
## Evidence
0x574-0x5AC: index*0x32C as a sll/subu/addu shift chain on t8 (signed s32 index, no coloured 812, Q2257), then offset-first `addu a2,t8,t9` (t9 = &actors) at 0x5AC; fields read at 0x14/0x18/0x1C(a2); emitter x/y/z lw at 0x18/0x1C/0x20(v0). One 0x32C product only: no stride-constant sharing in this function.

# scriptOpTargetRandomActorOfKind (game, src/game/game_A28B0.c)
## Sites
game:1507A2F8:punned-cast:u259ad punned-cast: `state = (u8 *)&actors` cursor with `*(s32 *)state` / `state[4]` (removed in the copy)
## Attempts
2026-12-05 2026-12-05 continue unit (decomp-lead-5) CleanA28B0 anthropic/claude-opus-5-5: index loop actors[index].field_0/modelIndex -> fdiff 0; GameA28B0State * cursor measured 2 (Q0604 order), split pick local 11, inline pick 32
## Untried ideas
-
## Evidence
lbu t7,0(a1) / lbu t8,4(v1) 0x4f28/0x4f2c; slti exit 0x4f48 (Q0849); frame 0x40

# func_151A0AF8 (game, src/game/game_1CDEC0.c)
## Sites
game:151A0AF8:punned-cast:ua2ff2 punned-cast: `*(s32 *)&packet->field_8` matched a wrong local callee declaration (3rd param s32)
game:151A0AF8:punned-cast:uf8021 punned-cast: `*(u8 *)&packet->field_C` lbu read of an s8-typed field
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_151A2B84 Cleanfunc_151A2B84 anthropic/claude-opus-5-5: func_1514C678 local declaration corrected to the definition's prototype (game_1797A0.c: f32,f32,f32,f32,s16,s16,s16,u8,s32,f32,s32,u8) + Game1CDEC0Packet.field_C s8 -> u8 -> fdiff 0 (both removed)
## Untried ideas
none open
## Evidence
f32 in argument slot 3 travels in a2 either way (Q0026); target reads field_C with lbu

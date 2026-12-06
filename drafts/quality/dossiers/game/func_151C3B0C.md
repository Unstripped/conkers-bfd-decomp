# func_151C3B0C (game, src/game/game_1EF500.c)
## Sites
game:151C3B0C:punned-cast:ud8893 punned-cast: `lightEffectCreate((u8 *)&light, ...)` passed a file-local 5-byte light record through a `u8 *` declaration; removed in the copy (no codegen steer: a pointer conversion that emits no code).
## Attempts
2026-12-05 continue-unit Cleanfunc_151C2AD0 anthropic/claude-opus-5-5: file-scope `lightEffectCreate` declared as its light.c definition (`GameLightDescriptor *` first parameter), local `light` typed GameLightDescriptor (flags/updateIndex/lifetime/typeIndex at 0/1/2/4, the old field0/1/2/4 offsets), `&light` passed uncast, file-local Game1EF500EmitterLight typedef deleted -> whole-object fdiff exit 0, clint uninit 0, cfe warnings 0 -> 0.
## Untried ideas
arg5/arg6/arg7 (sprite field20, burst kind, quad field4C): names phase.
## Evidence
Switch on `kind` (.o 0x1b00-0x1b14): `beqz v0` (case 0), `beq v0,1`, `beql v0,5` are all compared by the target, so `case 0: case 5: default:` adds no compare beyond the target (ordinary).
Owner: src/game/effects/light.c `s32 lightEffectCreate(GameLightDescriptor *descriptor, s32 *position, ...)`; include/game_light.h GameLightDescriptor {s8 flags; s8 updateIndex; s16 lifetime; u8 typeIndex;}.

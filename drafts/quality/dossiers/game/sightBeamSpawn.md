# sightBeamSpawn (game, src/game/effects/effects_sight.c)
## Sites
game:151C756C:punned-cast:u64680 punned-cast: (u8 *)&glow to the file-local u8 * declaration of func_1516284C; no codegen role (stores sb/sb/sh/sb to the glow descriptor, address passed in a0). Fixed.
## Attempts
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: glow retyped ESBGlowHeader -> GameLightDescriptor, func_1516284C declared with its light.c owner prototype, &glow passed without a cast -> fdiff 0 (fixed); two no-op (void **) casts on &state.parts[0]/[3] dropped -> fdiff 0.
## Untried ideas
emitter parameter typed Sight71Parameters * (only caller sightBeamSpawnFromScenePoint passes its Sight71Parameters *; byte 0x14 is .disabled) would drop the raw emitter view, but needs the file-scope forward declaration above sightBeamSpawnFromScenePoint changed (review, not a site).
14 argN parameters wait for role names (arg10-12 -> field7E/80/82, arg17 -> field94 sound index into D_800AAC30, arg19/20 -> field98/9C widths).
## Evidence
Function matches; no FAKE/goto left.

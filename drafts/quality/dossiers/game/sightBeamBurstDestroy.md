# sightBeamBurstDestroy (game, src/game/effects/effects_sight.c)
## Sites
game:151C899C:punned-cast:u72e09 and u72e09#2 punned-cast: (u8 *)&light to the file-local u8 * declaration of lightEffectCreate. Fixed.
## Attempts
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: light retyped to GameLightDescriptor, lightEffectCreate declared with its light.c owner prototype, &light passed without a cast -> fdiff 0 (fixed). Review: state typed ESBBeamState * (triangle1/triangle2/field94), burst.triangle typed ESBTriangle, SightBurstTriangle deleted -> variants try full=12 text=0 reloc=12, fdiff (whole object and FUNC) OK.
## Untried ideas
A shared effect-node header type for the node bytes 0x1/0xC and the beam start/end/delta at 0x34/0x40/0x4C (the SightBeamEffect view would need named header fields).
## Evidence
Both actor != NULL tests are in the target: beqzl t7 at 0x1c80, beqz t9 at 0x1ce8.

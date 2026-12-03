# func_150EAB10 (game, src/done/game/game_117FC0.c)
## Sites
game:150EAB10:punned-cast:ucc2b2 punned-cast: `(u8 *)&descriptor` passed the file-local Game117FC0Descriptor to a per-file `lightEffectCreate(u8 *, ...)`; the definition (light.c) takes GameLightDescriptor * (game_light.h), same 6-byte layout.
## Attempts
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: GameLightDescriptor descriptor (flags/updateIndex/lifetime/typeIndex), lightEffectCreate(GameLightDescriptor *, ...), `&descriptor`, Game117FC0Descriptor deleted -> fdiff 0
2026-12-03 2026-12-02 Cleanfunc_1509D8FC anthropic/claude-opus-5-5: review: `random` reused for 1/length (unrelated role) -> dedicated `f32 inverse` in the slot of the pad `unusedB0` -> 0 (also 0 in the slot of `unused`); a new local beside the pads 44, a block-scoped `f32 inverse` 44; `*= 1.0f / length` twice 0 (not kept); `unused` -> `pad`
## Untried ideas
none
## Evidence
frame unchanged: the two s32 words keep their slots; inverse lives in an FP register

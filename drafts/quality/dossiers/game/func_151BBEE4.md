# func_151BBEE4 (game, src/game/game_1E73B0.c)
## Sites
game:151BBEE4:punned-cast:udbac7 punned-cast (FIXED): `lightEffectCreate((u8 *)&descriptor, ...)` through a file-local 5-field descriptor typedef; now the shared GameLightDescriptor and a GameLightDescriptor * declaration, no cast.
## Attempts
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: GameLightDescriptor descriptor (flags/updateIndex/lifetime/typeIndex) + lightEffectCreate(GameLightDescriptor *, ...) declaration, local typedef dropped -> fdiff 0 (kept)
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: retype origin to f32 * (two in-file declarations + `&center.x` in func_151BBA9C) -> fdiff 0, not applied (touches another function's body; proposed)
## Untried ideas
none
## Evidence
0x1ffc sb 3 -> sp+0x48, 0x2000 sb -1 -> sp+0x49, 0x2018 sh lifetime -> sp+0x4A, 0x201c sb zero -> sp+0x4C; 0x208c addiu a0,sp,72 (&descriptor); 0x2020/0x2034/0x2048 lwc1 0/4/8(a0) (origin as three floats).

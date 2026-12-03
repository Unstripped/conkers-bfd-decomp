# func_150EF38C (game, src/game/game_11C2B0.c)
## Sites
game:150EF38C:punned-cast:u1aa47 punned-cast: (f32 *)&D_800A15F0[link->slot * 0xC] -> removed (D_800A15F0[link->slot])
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: extern f32 D_800A15F0[][3] -> fdiff 0
## Untried ideas
actor/target record type (0x0 active word, 0x4 state byte, 0x14 Vec3f position, 0x3B group, 0x94 flags, 0x1D4 matrix; actors stride 0x32C): 11 views (types stream)
## Evidence
angle local holds two wrapped phases (same role); position/object locals hold one value each (Q0601)

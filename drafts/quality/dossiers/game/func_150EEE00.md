# func_150EEE00 (game, src/game/game_11C2B0.c)
## Sites
game:150EEE00:punned-cast:u05b40 punned-cast: (f32 *)&D_800A15F0[arg1 * 0xC] byte view of an f32 row table (row = arg1*12: sll 2/subu/sll 2 at 0x54-0x60, base addu at 0x74) -> removed
game:150EEE00:punned-cast:u15ea9 punned-cast: (u8 *)&work.descriptor passed to a u8 * lightEffectCreate declaration -> removed
hidden: struct work { position; descriptor; transformed; } wrapper only fixing the frame order -> removed; (u32) value cast on the 0x1D4 matrix word (no conversion) -> removed
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: extern f32 D_800A15F0[][3] + D_800A15F0[arg1] -> fdiff 0
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: GameLightDescriptor descriptor + lightEffectCreate(GameLightDescriptor *, ...) -> fdiff 0
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: work struct split into locals: (p,d,t) 9, (p,t,d) 14, (d,p,t) 14, (d,t,p) 10, (t,p,d) 9, (t,d,p) 0 (variants try); (u32) cast dropped -> 0; final fdiff 0
## Untried ideas
file-local actor record for arg0 (0x3B group, 0x94 flags, 0x1D4 matrix) shared with func_150EEF80/func_150EF38C (types stream)
## Evidence
0x50 lw v1,0x1D4(a0) once for both reads; 0x7c addu a2,t3,v1 (t3 = D_800A1638[arg1] << 6); frame: transformed sp+0x54, descriptor sp+0x4C..0x50, position sp+0x40; 0xb0-0xd8 trunc.w.s x3 (casts executed)

# func_15183ACC (game, src/done/game/game_1B0740.c)
## Sites
game:15183ACC:punned-cast:u05d8e punned-cast: entry +4 = field4, sw t3,4(v1) at 0x8b0. Removed.
game:15183ACC:punned-cast:u87ed6 punned-cast: entry +8 = field8, sw t4,8(v1) at 0x8c0. Removed.
game:15183ACC:punned-cast:u88ebb punned-cast: entry +0x10 address = &field10, addiu t6,v1,16 at 0x8cc -> sp+0x10 at 0x8d8. Removed.
## Attempts
2026-11-28 cleanup Clean151838B0b anthropic/claude-opus-5-5: typed fields (field4/field8 u8 *, &field10), param arg0 -> slot, NULL tests -> whole-object fdiff 0 (OK); variants scan 12 zeros.
## Untried ideas
Record type for func_1502B6BC's asset header (+0 u8 *, +8 u8 *, +0x10 display list s32, +0x18 s32) to drop the four header view casts (cross-file: definition in game_57FA0.c returns s32).
## Evidence
Frame 0x28; a0 homed at sp+0x28 (0x844) and reloaded (0x848, 0x8a8, 0x8f0); v1 = D_800DDE80 + slot*20 (0x854-0x860) spilled sp+0x20 across jal func_1502B6BC (0x890/0x894).
D_800DDF78[slot] store sw a0,0(v0) in the func_1510CE60 delay slot (0x8ec) with a0 = lw 16(t0) (0x8d4): the stored value is passed on, no reload of D_800DDF78.

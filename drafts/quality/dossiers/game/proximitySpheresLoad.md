# proximitySpheresLoad (game, src/done/game/game_32490.c)
## Sites
game:15004FE0:punned-cast:ue34e4 (base u0d41c) punned-cast: (s32 *)&source bridges the Game32490In * out-slot to the s32 *out parameter of func_1502B7F0; no steer.
## Attempts
2026-12-03 2026-12-02 Cleanfunc_151CEC10 claude-opus: proximitySpheres typed Game32490Out * (as game_6B280), sizeof divisor/size, unk6 -> u16 flags -> fdiff 0; site blocked on the owner retype.
## Untried ideas
Owner game_57FA0.c func_1502B7F0(void *out, ...) storing *(s32 *)out, or void **out with (void **)& callers (types stream; 7 caller files declare it differently).
## Evidence
source home sp+0x34 (sw zero at 0x10, a0 = sp+0x34 at 0x18), reloaded at every access: lw 0x34(sp) at 0x90, 0xb8, 0xdc, 0x110, 0x1ac; divu by 24 at 0x30.

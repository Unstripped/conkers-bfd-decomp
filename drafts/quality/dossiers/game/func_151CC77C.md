# func_151CC77C (game, src/game/effects/effects_sight.c)
## Sites
game:151CC77C:other:f51985 other: void *saved_arg0 parameter copy; only effect a frame word (0x30 -> 0x38). Fixed (s32 pad).
## Attempts
2026-11-28 Polishgamesight: arg0 used directly -> fdiff 1.
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: effect used directly -> full 8 (frame 0x38 -> 0x30, yaw/pitch homes shift 4 bytes; code otherwise identical); s32 pad in the copy's slot -> 0; pad first -> 0; pad after scaled -> 4. Kept the pad in the copy's slot; m2c locals renamed.
## Untried ideas
A view type for the effect payload (camera at 0x70, kind byte 0x20, outputs 0x60/0x64).
## Evidence
0x55e4 move a3,a0; 0x5620 sw a3,0x38(sp) / 0x5624 lw a3,0x38(sp) around directionToYawPitch (a0 home); yaw/pitch at 0x24/0x20(sp).

# lightPositionTiltedOffset (game, src/game/effects/light.c)
## Sites
game:151644F4:punned-cast:u7decc punned-cast: *(f32 *)&heightBits read an f32 out of an s32 parameter. Removed (parameter retyped f32).
## Attempts
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: s32 heightBits -> f32 height in the definition and the file-local prototype; caller lightUpdateTiltedOffset passes *(f32 *)(effect + 0x18) -> fdiff 0
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: locals struct {pad_28, matrix[12], input[3], pad_68, output[3]} -> f32 output[3]; f32 matrix[16]; with matrix[12..14] = anchor -> fdiff 0; output stores via LightObject view (no casts) -> fdiff 0
## Untried ideas
(none open)
## Evidence
callee: sw a2,128(sp) home at 0x4248, lw a2,128(sp) at 0x42A0 for matrixTransformPoint arg 3 (f32 after a pointer travels in a2, Q0026); angleX mtc1 a3,$f12 / mfc1 a1 at 0x4238/0x424C; translation stores swc1 92/96/100(sp) at 0x4278/0x4288/0x42A8 (matrix base sp+0x2C); output sp+0x6C..0x74.
caller lightUpdateTiltedOffset: lw a2,24(a0) at 0x41F8 unchanged.

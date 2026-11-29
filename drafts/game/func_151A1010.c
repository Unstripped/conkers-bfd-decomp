// func_151A1010 (src/game/game_1CE2F0.c): stage 4: full=156 text=153 reloc=0 shape=68; frame 0x78 and callee set match. arg2 is f32 (passed through a2 as float bits, homed+reloaded), so the direct call with the file's 28-param f32 prototype works (deferral's s32 arg2 + jalr cast was wrong). Remaining: target puts each s32 trunc in t0..t3 then sll var/sra tN/move var,tN into a0/a1/v0/v1; only xScale (global D_800A8D28 load blocks copy propagation) reproduces it; y70/y30/x100 get copy-propagated; interval/bounded need 2 narrowings (t4/t5), C gives 3; D_800A8D28 load hoisted first. Tried s16/s32 var widths, inline args, assignment-in-args, trunc placement before the if.
extern f32 D_800A8D28;
void func_151A1010(f32 arg0, f32 arg1, f32 arg2, s16 arg3, f32 arg4, f32 arg5, u8 arg6, s32 arg7) {
    s16 interval;
    s16 bounded;
    s32 y70;
    s32 y30;
    s32 xScale;
    s32 x100;

    interval = arg3 - 0x20;
    bounded = interval;
    if (interval <= 0) {
        bounded = 1;
    }
    y70 = 70.0f * arg5;
    y30 = 30.0f * arg5;
    xScale = D_800A8D28 * arg4;
    x100 = 100.0f * arg4;
    func_151A11CC(
        arg0, arg1, arg2, 250.0f * arg4,
        1.0f, (s16)y70, (s16)y30, (s16)xScale, (s16)x100, 0x12,
        1.0f, 90.0f * arg5, 20.0f * arg5, (s16)xScale, (s16)x100, bounded, 0x10,
        1.0f, (s16)y70, (s16)y30, (s16)xScale, (s16)x100, 15.0f * arg4, 10.0f * arg4,
        0x12, interval + 0x10, arg6, arg7);
}

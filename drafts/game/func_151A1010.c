// func_151A1010 (src/game/game_1CE2F0.c): stage 4: full=156 text=153 reloc=0 shape=68 (D3V draft unchanged; D8AW first pass). Diagnosis (uoptinput.c readnxtinst ~1678 + uoptcopy find_replacements): target keeps the four s32 truncs as unforwarded vars (t0-t3) and the interval test reads the var, i.e. neither vreg local is forwarded; natural vreg locals without ilod are always forwarded (only xScale's D_800A8D28 ilod blocks it). Tried: s16/s32 locals, s32->s16 copies, defs before the if, label before call, nested scope, struct-by-value scale param, param reassign (arg3 -= 0x20 homes arg3), local array (frame 0x90), 6 interval/bounded spellings (all 156-185). Permuter 600s (-j2) best 3380 vs 7896 only via semantically wrong reuse of xScale for interval (xScale = interval; if (xScale <= 0)); outputs in .scratch/D8AW/perm_1010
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

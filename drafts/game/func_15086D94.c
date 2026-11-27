// func_15086D94 (src/game/game_B4080.c): stage 3: full=189 text=189 reloc=0 shape=90 (215 vs 207 insns); old candidate without volatile arg2/arg3; frame 0x98 vs 0x90, extra saved s2, arg0 kept on its stack home instead of fs5, node base in s0 not t4; target uses ra as const reg, 0.0f in fs1, t in fs4 loaded/stored around the loop, best at sp+0x50 / t at sp+0x54 memory; f32[2] array and volatile spellings give the same diff; next: rewrite with named FP locals mirroring fa0/fa1/fv0/ft5 webs
f32 func_15086D94(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    volatile f32 sp54;
    volatile f32 sp50;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs2;
    f32 temp_fs3;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fs0;
    f32 var_fs4;
    f32 var_ft4;
    s16 temp_a0;
    s16 temp_a2;
    s16 temp_a3;
    s16 temp_v1_2;
    s32 temp_v0;
    s32 var_t0;
    s32 var_t3;
    u8 temp_v1;
    u8 *temp_a1;
    u8 *temp_t2;
    u8 *var_t1;

    temp_v0 = func_15085DA8(arg1);
    var_t3 = 0;
    sp50 = 100.0f;
    if (D_80087290 > 0) {
        var_fs4 = sp54;
        do {
            temp_t2 = (void *)((var_t3 * 0x10) + D_800D2350);
            if (*(u8 *)((u8 *)temp_t2 + 0xE) == 1) {
                var_t0 = 0;
                var_t1 = temp_t2;
                if (temp_v0 == *(u8 *)((u8 *)temp_t2 + 6)) {
                    do {
                        temp_v1 = *(u8 *)((u8 *)var_t1 + 9);
                        var_t0 += 1;
                        if ((temp_v1 != 0xFF) && (var_t3 < (s32) temp_v1)) {
                            temp_a1 = (void *)((temp_v1 * 0x10) + D_800D2350);
                            if (*(u8 *)(temp_a1 + 0xE) == 1) {
                                temp_a2 = *(s16 *)(temp_a1 + 4);
                                temp_v1_2 = *(s16 *)(temp_t2 + 4);
                                temp_a0 = *(s16 *)(temp_t2 + 0);
                                temp_a3 = *(s16 *)(temp_a1 + 0);
                                temp_fa0 = (f32)(temp_a2 - temp_v1_2);
                                temp_fs2 = (f32)temp_a0;
                                temp_fs3 = (f32)temp_v1_2;
                                temp_fa1 = -(f32)(temp_a3 - temp_a0);
                                temp_fv0 = -((temp_fs2 * temp_fa0) + (temp_fa1 * temp_fs3));
                                temp_ft5 = (arg0 * temp_fa0) + (arg2 * temp_fa1) + temp_fv0;
                                var_ft4 = temp_ft5;
                                temp_fv1 = ((arg0 + arg3) * temp_fa0) + ((arg2 + arg4) * temp_fa1) + temp_fv0;
                                var_fs0 = temp_fv1;
                                if (((temp_fv1 < 0.0f) && (temp_ft5 >= 0.0f)) ||
                                    ((temp_ft5 < 0.0f) && (temp_fv1 >= 0.0f))) {
                                    if (temp_fv1 < 0.0f) {
                                        var_fs0 = -temp_fv1;
                                    }
                                    if (temp_ft5 < 0.0f) {
                                        var_ft4 = -temp_ft5;
                                    }
                                    temp_fa0_2 = -temp_fa1;
                                    temp_fv1_2 = var_ft4 / (var_ft4 + var_fs0);
                                    var_fs4 = temp_fv1_2;
                                    temp_fa1 = temp_fa0;
                                    temp_fa0 = temp_fa0_2;
                                    temp_fv0_2 = -((temp_fs2 * temp_fa0) + (temp_fa1 * temp_fs3));
                                    temp_ft4 = (((temp_fv1_2 * arg3) + arg0) * temp_fa0) + (((temp_fv1_2 * arg4) + arg2) * temp_fa1) + temp_fv0_2;
                                    temp_fs0 = ((f32) temp_a3 * temp_fa0) + (temp_fa1 * (f32) temp_a2) + temp_fv0_2;
                                    if ((((temp_fs0 > 0.0f) && (temp_ft4 > 0.0f) && (temp_ft4 <= temp_fs0)) || ((temp_fs0 < 0.0f) && (temp_ft4 < 0.0f) && (temp_fs0 <= temp_ft4))) && (var_fs4 < sp50)) {
                                        sp50 = var_fs4;
                                    }
                                }
                            }
                        }
                        var_t1 += 1;
                    } while (var_t0 != 5);
                }
            }
            var_t3 += 1;
        } while (var_t3 < D_80087290);
        sp54 = var_fs4;
    }
    if (sp50 <= 1.0f) {
        return sqrtf((arg3 * arg3) + (arg4 * arg4)) * sp54;
    }
    return -1.0f;
}

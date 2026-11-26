// func_150611E8 (src/game/game_83300.c): stage 2: full=331 text=326 reloc=0 shape=96 (279 vs 247 lines); old-harness candidate only; target is a 4-way unrolled nearest-point search over s16 pairs (remainder loop first, a2 pointer IV, a3 index, t0 best distance, sp+0x30 best index); not restructured.
void func_150611E8(u8 *arg0, s32 arg1) {
    s32 sp30;
    f32 sp1C;
    f32 sp18;
    f32 var_ft4;
    f32 var_fv1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a1;
    s32 temp_a1_2;
    u8 *temp_a2;
    s16 temp_ft1;
    s16 temp_ft3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_a3;
    s32 var_t0;
    s32 var_t4;
    s32 var_t4_2;
    u16 temp_v0_7;
    u8 temp_t5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_v1_6;
    u8 *var_a2;
    u8 *var_a2_2;

    temp_t5 = *(u8 *)(D_800D2108 + arg1);
    if ((s32) temp_t5 >= 3) {
        temp_ft1 = (s32) *(f32 *)((u8 *)arg0 + 0x14);
        var_t0 = 0x7FFFFFFF;
        var_a3 = 0;
        temp_ft3 = (s32) *(f32 *)((u8 *)arg0 + 0x1C);
        for (var_a3 = 0; var_a3 < temp_t5; var_a3++) {
            var_a2 = *(u8 **)(D_800D2104 + arg1 * 4) + var_a3 * 8;
            temp_a0 = temp_ft1 - *(s16 *)(var_a2 + 0);
            temp_a1 = temp_ft3 - *(s16 *)(var_a2 + 4);
            if (temp_a0 * temp_a0 + temp_a1 * temp_a1 < var_t0) {
                sp30 = var_a3;
                var_t0 = temp_a0 * temp_a0 + temp_a1 * temp_a1;
            }
        }
        var_t4_2 = sp30;
        if ((var_t4_2 != 0) && (temp_t5 != (var_t4_2 + 1))) {
            temp_a2 = (void *)(*(u8 **)(D_800D2104 + (arg1 * 4)));
            if (var_t0 >= 0x6D61) {
                temp_a0_6 = (void *)(temp_a2 + (var_t4_2 * 8));
                temp_v0_5 = (s16) temp_ft1 - *(s16 *)((u8 *)temp_a0_6 + 8);
                temp_v1_4 = (s16) temp_ft3 - *(s16 *)((u8 *)temp_a0_6 + 0xC);
                temp_v0_6 = (s16) temp_ft1 - *(s16 *)((u8 *)temp_a0_6 + -8);
                temp_v1_5 = (s16) temp_ft3 - *(s16 *)((u8 *)temp_a0_6 + -4);
                if (((temp_v0_6 * temp_v0_6) + (temp_v1_5 * temp_v1_5)) < ((temp_v0_5 * temp_v0_5) + (temp_v1_4 * temp_v1_4))) {
                    var_t4_2 -= 1;
                }
            }
            temp_a0_7 = (void *)(temp_a2 + (var_t4_2 * 8));
            temp_v0_7 = *(u16 *)((u8 *)temp_a0_7 + 0xE);
            if (temp_v0_7 == 0) {
                var_fv1 = 8.0f;
            } else {
                var_fv1 = (f32)(u32)temp_v0_7;
            }
            var_ft4 = var_fv1 * D_8009968C;
            if (var_ft4 > 1.0f) {
                var_ft4 = 1.0f;
            }
            sp18 = var_ft4;
            sp1C = var_fv1;
            temp_v0_8 = func_1505A630((f32) (*(s16 *)((u8 *)temp_a0_7 + 8) - *(s16 *)((u8 *)temp_a0_7 + 0)), (f32) (*(s16 *)((u8 *)temp_a0_7 + 4) - *(s16 *)((u8 *)temp_a0_7 + 0xC)), 0);
            temp_v1_6 = (void *)(*(void **)((u8 *)arg0 + 0x31C));
            if ((temp_v1_6 != 0) && (var_fv1 > 20.0f)) {
                *(s16 *)((u8 *)temp_v1_6 + 0x68) = (s16) (temp_v0_8 | 1);
            }
            func_150593C4((s32) arg0, temp_v0_8 & 0xFFFF, var_fv1, var_ft4);
        }
    }
}

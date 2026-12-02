// func_151787AC (src/game/game_1A5C00.c): stage 1: full=190 text=185 reloc=3 shape=51 (Conker candidate unchanged, CURRENT 4852). Not reworked this pass. Analysis: sp60/64/68 are memory-resident f32 (x18->0x68, x1C->0x64, x20->0x60: first-declared-highest scalars, stored+reloaded), 23 named words above them (frame 0xC8); second-part px/py/pz uopt-coloured a3/a1/t0; D_800A71E4 kept in fs1 across func_150A6360 calls (literal or local); renderViews reloaded per iteration.
void func_151787AC(void *arg0) {
    volatile f32 sp68;
    volatile f32 sp64;
    volatile f32 sp60;
    u8 *var_s1;
    f32 temp_fa0;
    f32 temp_fa1;
    register f32 temp_fs1;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 temp_fv1;
    register f32 var_fs0;
    register f32 var_fs1;
    f32 var_ft5;
    s16 temp_v0;
    s16 temp_v0_3;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s32 var_t0;
    s16 var_v1;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s4;
    u16 temp_a0;
    f32 *temp_v0_2;
    f32 *temp_v0_4;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0x14);
    temp_a1 = *(s32 *)((u8 *)arg0 + 0x18);
    temp_a2 = *(s32 *)((u8 *)arg0 + 0x1C);
    temp_a3 = *(s32 *)((u8 *)arg0 + 0x20);
    *(s16 *)((u8 *)arg0 + 0x28) = temp_a1;
    *(s16 *)((u8 *)arg0 + 0x2A) = temp_a2;
    *(s16 *)((u8 *)arg0 + 0x2C) = temp_a3;
    if (temp_v0 == -0x8000) {
        temp_v0_2 = *(f32 **)((u8 *)arg0 + 0x10);
        var_ft5 = temp_v0_2[0];
        var_fs0 = temp_v0_2[1];
        var_fs1 = temp_v0_2[2];
    } else {
        var_fs1 = (f32) temp_v0;
        var_ft5 = (f32) *(s16 *)((u8 *)arg0 + 0x10);
        var_fs0 = (f32) *(s16 *)((u8 *)arg0 + 0x12);
    }
    var_s1 = viewFloatMatrices;
    sp68 = (f32) temp_a1;
    var_s0 = 0;
    temp_fa0 = var_ft5 - sp68;
    sp64 = (f32) temp_a2;
    temp_fa1 = var_fs0 - sp64;
    sp60 = (f32) temp_a3;
    temp_ft4 = var_fs1 - sp60;
    temp_fv0 = sqrtf((temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1) + (temp_ft4 * temp_ft4));
    if (temp_fv0 > 1.0f) {
        temp_fv1 = 16.0f / temp_fv0;
        *(s32 *)((u8 *)arg0 + 0x18) = (s32) (sp68 + temp_fa0 * temp_fv1);
        *(s32 *)((u8 *)arg0 + 0x1C) = (s32) (sp64 + temp_fa1 * temp_fv1);
        *(s32 *)((u8 *)arg0 + 0x20) = (s32) (sp60 + temp_ft4 * temp_fv1);
    }
    var_s4 = 0;
    var_s2 = 0;
    if (maxPlayerIndex >= 0) {
        temp_fs1 = D_800A71E4;
        do {
            if (func_150A6360(var_s0 + renderViews, var_s1,
                (f32)*(s32 *)((u8 *)arg0 + 0x18), (f32)*(s32 *)((u8 *)arg0 + 0x1C),
                (f32)*(s32 *)((u8 *)arg0 + 0x20), 100.0f, 100.0f, temp_fs1)) {
                var_s4 |= 1 << var_s2;
            }
            var_s2++;
            var_s0 += 0x180;
            var_s1 += 0x40;
        } while (maxPlayerIndex >= var_s2);
    }
    *(s8 *)((u8 *)arg0 + 0x36) = var_s4;
    if (*(u8 *)((u8 *)arg0 + 0x37) != 0) {
        temp_a0 = *(u16 *)((u8 *)arg0 + 0x2E);
        if (temp_a0 == 0) {
            *(u16 *)((u8 *)arg0 + 0x2E) = func_10010F88(0x4A2, 0x2710, 0, 0, 0,
                *(s32 *)((u8 *)arg0 + 0x18), *(s32 *)((u8 *)arg0 + 0x1C), *(s32 *)((u8 *)arg0 + 0x20), 0x64, 0x320);
        } else {
            func_1000F91C(temp_a0, 0x2710, 0, 0, 0,
                *(s32 *)((u8 *)arg0 + 0x18), *(s32 *)((u8 *)arg0 + 0x1C), *(s32 *)((u8 *)arg0 + 0x20), 0x64, 0x320);
        }
    }
    temp_v0_3 = *(s16 *)((u8 *)arg0 + 0x14);
    var_t0 = temp_v0_3;
    if (temp_v0_3 == -0x8000) {
        temp_v0_4 = *(f32 **)((u8 *)arg0 + 0x10);
        var_a3 = (s32)temp_v0_4[0];
        var_a1 = (s32)temp_v0_4[1];
        var_t0 = (s32)temp_v0_4[2];
    } else {
        var_a3 = *(s16 *)((u8 *)arg0 + 0x10);
        var_a1 = *(s16 *)((u8 *)arg0 + 0x12);
    }
    temp_v0_5 = var_a3 - *(s32 *)((u8 *)arg0 + 0x18);
    temp_v1 = (var_a1 + *(s16 *)((u8 *)arg0 + 0x30)) - *(s32 *)((u8 *)arg0 + 0x1C);
    temp_a0_2 = var_t0 - *(s32 *)((u8 *)arg0 + 0x20);
    if ((temp_v0_5 * temp_v0_5 + temp_v1 * temp_v1 + temp_a0_2 * temp_a0_2) >= 0x2711) {
        temp_v0_6 = *(s16 *)((u8 *)arg0 + 0x32);
        var_v1 = 0x640;
        if (temp_v0_6 != 0x640) {
            *(s16 *)((u8 *)arg0 + 0x32) = temp_v0_6 + frameTicks + 0x28;
            if (*(s16 *)((u8 *)arg0 + 0x32) >= 0x641) {
                goto block_23;
            }
        }
    } else {
        temp_v0_7 = *(s16 *)((u8 *)arg0 + 0x32);
        var_v1 = 0x320;
        if (temp_v0_7 != 0x320) {
            *(s16 *)((u8 *)arg0 + 0x32) = temp_v0_7 - frameTicks - 0x28;
            if (*(s16 *)((u8 *)arg0 + 0x32) < 0x320) {
block_23:
                *(s16 *)((u8 *)arg0 + 0x32) = var_v1;
            }
        }
    }
}

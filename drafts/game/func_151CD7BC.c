// func_151CD7BC (src/game/game_1FA770.c): stage 2: full=161 text=145 reloc=4 shape=59; only the retired tool's candidate (volatile spill locals) re-scored, not reworked; frame 0xE0 vs 0xC0; D_800AAFD8/DC/E0 loaded before the loop into fs5/fs4/f2 (Q1656: maybe C literals; check rodata)
s32 func_151CD7BC(u8 *arg0) {
    typedef struct { f32 x, z; } Position;
    Position position;
    volatile f32 spB0;
    volatile f32 spAC;
    volatile f32 spA8;
    volatile f32 sp90;
    volatile f32 sp84;
    u8 *sp6C;
    f32 stepX;
    f32 stepZ;
    f32 stepPhase;
    f32 stepAngle;
    f32 gravity;
    f32 acceleration;
    f32 baseVelocity;
    f32 step;
    f32 result;
    f32 temp_fs4;
    f32 temp_fs5;
    f32 temp_ft2;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 var_fa0;
    f32 var_fa1;
    f32 var_ft4;
    u8 *temp_s3;
    s8 temp_v1;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;

    temp_s1 = (void *)(*(void **)((u8 *)arg0 + 0x98));
    temp_s3 = *(u8 **)((u8 *)arg0 + 0x94);
    *(f32 *)((u8 *)temp_s1 + 8) = (f32) (*(f32 *)((u8 *)temp_s1 + 8) + (*(f32 *)((u8 *)temp_s1 + 0x10) * frameDelta));
    *(f32 *)((u8 *)temp_s1 + 0xC) = (f32) (*(f32 *)((u8 *)temp_s1 + 0xC) + (*(f32 *)((u8 *)temp_s1 + 0x14) * frameDelta));
    *(f32 *)((u8 *)temp_s1 + 8) = wrapAngle(*(f32 *)((u8 *)temp_s1 + 8));
    *(f32 *)((u8 *)temp_s1 + 0xC) = wrapAngle(*(f32 *)((u8 *)temp_s1 + 0xC));
    *(f32 *)((u8 *)temp_s1 + 0x2C) = (f32) (*(f32 *)((u8 *)temp_s1 + 0x2C) + (*(f32 *)((u8 *)temp_s1 + 0x30) * frameDelta));
    *(f32 *)((u8 *)temp_s1 + 0x2C) = wrapAngle(*(f32 *)((u8 *)temp_s1 + 0x2C));
    *(f32 *)((u8 *)temp_s1 + 0x40) = (f32) (*(f32 *)((u8 *)temp_s1 + 0x40) + (D_800AAFC8 * frameDelta));
    *(f32 *)((u8 *)temp_s1 + 0x3C) = (f32) (*(f32 *)((u8 *)temp_s1 + 0x3C) + ((D_800AAFCC + (randomUnitFloat() * D_800AAFD0)) * D_800AAFD4 * frameDelta));
    if (*(f32 *)((u8 *)temp_s1 + 0x3C) >= 16384.0f) {
        do {
            *(f32 *)((u8 *)temp_s1 + 0x3C) = (f32) (*(f32 *)((u8 *)temp_s1 + 0x3C) - 16384.0f);
        } while (*(f32 *)((u8 *)temp_s1 + 0x3C) >= 16384.0f);
    }
    temp_fv0 = *(f32 *)((u8 *)temp_s1 + 0x40);
    if (temp_fv0 > 1.0f) {
        temp_fs4 = 1.0f / temp_fv0;
        temp_v0 = (void *)(temp_s1 + 0x18);
        temp_ft4 = *(f32 *)((u8 *)temp_s1 + 0x20) + frameDelta;
        spAC = -(temp_ft4 * temp_fs4);
        position = *(Position *)(temp_s1 + 0x18);
        spB0 = temp_ft4;
        sp6C = temp_v0;
        temp_fs5 = ((func_15047D60(*(f32 *)((u8 *)temp_s1 + 8)) * *(f32 *)((u8 *)temp_s1 + 0)) + *(f32 *)((u8 *)arg0 + 0x10)) - *(f32 *)((u8 *)temp_s1 + 0x18);
        spA8 = ((func_15047D60(*(f32 *)((u8 *)temp_s1 + 0xC)) * *(f32 *)((u8 *)temp_s1 + 4)) + *(f32 *)((u8 *)arg0 + 0x18)) - *(f32 *)((u8 *)temp_s1 + 0x1C);
        result = func_15047D60(*(f32 *)(temp_s1 + 0x2C));
        var_fa0 = *(f32 *)(temp_s1 + 0x34);
        var_ft4 = spB0;
        temp_ft2 = ((result * *(f32 *)(temp_s1 + 0x28)) + *(f32 *)(temp_s1 + 0x24)) - var_fa0;
        sp90 = temp_ft2;
        var_fa1 = *(f32 *)((u8 *)temp_s1 + 0x3C);
        sp84 = var_fa1 - *(f32 *)((u8 *)temp_s1 + 0x38);
        if (*(f32 *)((u8 *)temp_s1 + 0x40) > 1.0f) {
            stepX = temp_fs5 * temp_fs4;
            stepZ = spA8 * temp_fs4;
            stepPhase = sp90 * temp_fs4;
            stepAngle = sp84 * temp_fs4;
            gravity = D_800AAFD8;
            acceleration = D_800AAFDC;
            baseVelocity = D_800AAFE0;
            do {
                temp_v0_2 = (void *)((*(s8 *)((u8 *)arg0 + 0x2E) * 0x1C) + temp_s3);
                *(f32 *)((u8 *)temp_v0_2 + 0) = position.x;
                *(f32 *)((u8 *)temp_v0_2 + 4) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
                *(f32 *)((u8 *)temp_v0_2 + 0xC) = baseVelocity;
                *(f32 *)((u8 *)temp_v0_2 + 0x10) = var_fa0;
                *(s16 *)((u8 *)temp_v0_2 + 0x14) = 0xFF;
                *(f32 *)((u8 *)temp_v0_2 + 0x18) = var_fa1;
                *(f32 *)((u8 *)temp_v0_2 + 8) = position.z;
                var_fa0 += stepPhase;
                var_fa1 += stepAngle;
                step = frameDelta;
                *(f32 *)(temp_v0_2 + 4) = *(f32 *)(temp_v0_2 + 4) + ((baseVelocity * step) + (acceleration * (step * step)));
                *(f32 *)(temp_v0_2 + 0xC) = baseVelocity + (gravity * frameDelta);
                *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(s8 *)((u8 *)arg0 + 0x2E) + 1);
                if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2E)) {
                    *(s8 *)((u8 *)arg0 + 0x2E) = 0;
                }
                temp_v1 = *(s8 *)((u8 *)arg0 + 0x2D);
                *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) + 1);
                if (temp_v1 == *(s8 *)((u8 *)arg0 + 0x2E)) {
                    *(s8 *)((u8 *)arg0 + 0x2D) = (s8) (temp_v1 + 1);
                    if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2D)) {
                        *(s8 *)((u8 *)arg0 + 0x2D) = 0;
                    }
                    *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) - 1);
                }
                position.x += stepX;
                var_ft4 += spAC;
                position.z += stepZ;
                *(f32 *)((u8 *)temp_s1 + 0x40) = (f32) (*(f32 *)((u8 *)temp_s1 + 0x40) - 1.0f);
            } while (*(f32 *)((u8 *)temp_s1 + 0x40) > 1.0f);
        }
        *(Position *)sp6C = position;
        *(f32 *)((u8 *)temp_s1 + 0x34) = var_fa0;
        *(f32 *)((u8 *)temp_s1 + 0x38) = var_fa1;
        *(f32 *)((u8 *)temp_s1 + 0x20) = var_ft4;
    }
    return 1;
}

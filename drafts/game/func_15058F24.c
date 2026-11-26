// func_15058F24 (src/game/game_83300.c): stage 4: score=none (2-param def conflicts with file proto (void*,f32,f32)); with 2-param def only f32 regalloc differs (temp_fa0 gets f18 not f12). BLOCKER: any unused 3rd param adds sw a2,0x18(sp) the target lacks -> hidden TU boundary or caller/proto change
extern f32 D_800994A4;
extern f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15058F24(void *arg0, f32 arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fa0 = arg1;
    temp_ft4 = 0.5f - arg1;
    if (arg1 >= 0.5f) {
        arg1 -= 0.5f;
    }
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x18);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x118) + 9.0f;
    if ((temp_fv1 < temp_fa1) || ((s32) *(u8 *)((u8 *)arg0 + 0xAD) >= 0x64)) {
        if (*(u8 *)((u8 *)arg0 + 0xAD) == 0) {
            *(f32 *)((u8 *)arg0 + 0x18) = temp_fa1;
            *(u8 *)((u8 *)arg0 + 0xAD) = 0x64U;
            *(f32 *)((u8 *)arg0 + 0x24) = (f32) (temp_ft4 * -6.0f);
            *(f32 *)((u8 *)arg0 + 0x20) = (f32) (*(f32 *)((u8 *)arg0 + 0x20) * temp_fa0);
        } else {
            if ((temp_fa1 + 100.0f) < temp_fv1) {
                *(u8 *)((u8 *)arg0 + 0xAD) = 0U;
            }
            if (temp_ft4 < 0.0f) {
                *(f32 *)((u8 *)arg0 + 0x24) = (f32) (temp_ft4 * -6.0f);
            } else {
                temp_fv1 = *(f32 *)((u8 *)arg0 + 0x18);
                temp_fa0 = temp_fv1 - ((temp_fa1 + 10.0f) - (120.0f * arg1));
                if ((fabsf(temp_fa0) < 2.0f) && (fabsf(*(f32 *)((u8 *)arg0 + 0x20)) < 2.0f)) {
                    *(f32 *)((u8 *)arg0 + 0x20) = 0.0f;
                    *(f32 *)((u8 *)arg0 + 0x24) = 1.0f;
                    *(f32 *)((u8 *)arg0 + 0x18) = (f32) (temp_fv1 - (temp_fa0 * D_800994A4));
                } else {
                    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x20);
                    if (temp_fa0 > 0.0f) {
                        if (temp_fv0 > 0.0f) {
                            *(f32 *)((u8 *)arg0 + 0x24) = (f32) (temp_ft4 * 6.0f);
                            *(f32 *)((u8 *)arg0 + 0x20) = (f32) (temp_fv0 * 0.5f);
                        }
                    } else {
                        temp_fv1 = temp_ft4 * 80.0f;
                        if (temp_fv1 < temp_fv0) {
                            *(f32 *)((u8 *)arg0 + 0x20) = temp_fv1;
                        }
                        *(f32 *)((u8 *)arg0 + 0x24) = (f32) (temp_ft4 * -6.0f);
                    }
                }
            }
        }
        temp_fv1 = -100.0f * arg1;
        if (*(f32 *)((u8 *)arg0 + 0x20) < temp_fv1) {
            *(f32 *)((u8 *)arg0 + 0x20) = temp_fv1;
        }
    }
}

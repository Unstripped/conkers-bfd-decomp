// func_15058F24 (src/game/game_83300.c): stage 4: full=21 text=21 reloc=0 shape=0 (137 lines both, frame 0x10, fs0 only). 2-param def (void*, f32). arg-copy temp_fa0 now f12 via separate 'diff' local (single-var temp_fa0 merged both webs -> f18). Remaining: D_800994A4 read via named local new_var (candidate, f14) vs target ring temp f6 (ring names downstream shift: mtc1 f6/f10 vs f10/f4); without new_var (spelling lottery: it renumbers FP candidates) usub/diff colouring regresses (full=66, extra mov.s/mtc1 zero). Tried inline diff expr (a-b>0 folds to compare), register f32, new_var placement/ptr, 0x18-store-first. NOTE the call-site cast ((void(*)(void*,f32,f32))func_15058F24)(...) emits lui/addiu t9 + jalr, not jal: it breaks func_15059140, so the caller cannot use it
extern f32 D_800994A4;
extern f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15058F24(void *arg0, f32 arg1) {
    f32 temp_fa0;
    f32 diff;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_fv1;
    f32 new_var;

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
                diff = temp_fv1 - ((temp_fa1 + 10.0f) - (120.0f * arg1));
                if ((fabsf(diff) < 2.0f) && (fabsf(*(f32 *)((u8 *)arg0 + 0x20)) < 2.0f)) {
                    new_var = D_800994A4;
                    *(f32 *)((u8 *)arg0 + 0x20) = 0.0f;
                    *(f32 *)((u8 *)arg0 + 0x24) = 1.0f;
                    *(f32 *)((u8 *)arg0 + 0x18) = (f32) (temp_fv1 - (diff * new_var));
                } else {
                    if (diff > 0.0f) {
                        if ((*(f32 *)((u8 *)arg0 + 0x20)) > 0.0f) {
                            *(f32 *)((u8 *)arg0 + 0x24) = (f32) (temp_ft4 * 6.0f);
                            *(f32 *)((u8 *)arg0 + 0x20) = (f32) (*(f32 *)((u8 *)arg0 + 0x20) * 0.5f);
                        }
                    } else {
                        temp_fv1 = temp_ft4 * 80.0f;
                        if (temp_fv1 < (*(f32 *)((u8 *)arg0 + 0x20))) {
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

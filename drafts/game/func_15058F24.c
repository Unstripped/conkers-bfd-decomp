// func_15058F24 (src/game/game_83300.c): stage 5: full=9 text=9 reloc=0 shape=1 (G83Near, was 21); deadsweep dead statement `if (D_800994A4 && D_800994A4) {}` (FAKE) between the 0x24 and 0x20 stores of the diff>0 arm fixes frame/FP colouring; left: new_var (D_800994A4 candidate, f14) where target has ring f6 (inline D read breaks the frame: 3 extra callee-saved FP regs), and the x20 reload (lwc1 f8,32(a0)) where the target reuses f0. Definition is 2-param (void *, f32): file decl at the GLOBAL_ASM+0x? line and its caller func_15059140 (3 args) need the orchestrator: a 3-param def adds sw a2,24(sp), a 2-param def fails whole-file cfe (redeclaration + extra argument).
extern f32 D_800994A4;
extern f32 fabsf(f32);
#pragma intrinsic(fabsf)

// deadsweep round 1: full=9 text=9 inserted `if (D_800994A4 && D_800994A4) {}` at line 40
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
                            if (D_800994A4 && D_800994A4) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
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

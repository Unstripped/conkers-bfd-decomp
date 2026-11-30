// func_150A1DA0 (src/game/game_CDE80.c): stage 1: score=none (m2c starter only, never compiled). Sibling notes: coefficient fields 0x24..0x30 are cos/sin pairs reused in f12/f2 (same var reused per rotation stage), rotated z in f18.
s32 func_150A1DA0(f32 arg0, f32 arg1, s32 arg2) {
    s16 sp5E;
    s16 sp5C;
    s16 sp5A;
    s16 sp58;
    f32 sp44;
    f32 sp40;
    f32 sp38;
    f32 sp34;
    f32 sp2C;
    f32 sp24;
    f32 sp20;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fa0_3;
    f32 temp_fa0_4;
    f32 temp_fa0_5;
    f32 temp_fa1;
    f32 temp_fa1_2;
    f32 temp_fa1_3;
    f32 temp_ft1;
    f32 temp_ft3_3;
    f32 temp_ft4;
    f32 temp_ft4_2;
    f32 temp_ft4_3;
    f32 temp_ft4_4;
    f32 temp_ft5;
    f32 temp_ft5_2;
    f32 temp_ft5_3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 temp_fv1_5;
    f32 temp_fv1_6;
    f32 var_fa0;
    f32 var_fa1;
    s16 var_t0;
    s32 temp_ft0;
    s32 temp_ft0_2;
    s32 temp_ft0_3;
    s32 temp_ft1_2;
    s32 temp_ft2;
    s32 temp_ft2_2;
    s32 temp_ft3;
    s32 temp_ft3_2;
    s32 temp_t2;
    s32 temp_v0;
    s32 temp_v1;

    var_fa0 = arg0;
    var_fa1 = arg1;
    if ((arg1->unk14 == 1) || (arg0 == NULL) || ((bitwise s32) arg1 == 0)) {
        goto block_35;
    }
    var_t0 = 0;
    sp2C = (f32) arg1->unk0;
    sp5E = (s16) (s32) (arg0->unk14 - sp2C);
    temp_fv0 = arg0->unk18;
    sp24 = (f32) arg1->unk2;
    sp5C = (s16) (s32) (temp_fv0 - sp24);
    sp20 = (f32) arg1->unk4;
    sp5A = (s16) (s32) (arg0->unk1C - sp20);
    if (arg2 != 0) {
        var_t0 = arg0->unkE4;
    }
    if (!(arg1->unk16 & 1) || (((f32) (s32) temp_fv0 - arg0->unk180) <= 5.0f)) {
        temp_t2 = arg1->unk15 & 3;
        switch (temp_t2) {                          /* irregular */
        case 0:
            if ((D_8009F644 < arg1->unkC) || (D_8009F644 < arg1->unk10)) {
                temp_fa0 = arg1->unk30;
                temp_fv0_2 = (f32) sp5E;
                temp_fv1 = arg1->unk2C;
                var_fa1 = (f32) sp5A;
                sp44 = temp_fv0_2;
                sp5E = (s16) (s32) ((temp_fv0_2 * temp_fa0) - (var_fa1 * temp_fv1));
                temp_ft5 = (var_fa1 * temp_fa0) + (sp44 * temp_fv1);
                var_fa0 = arg1->unk28;
                temp_fv1_2 = arg1->unk24;
                temp_ft4 = (f32) sp5C;
                sp5A = (s16) (s32) ((temp_ft5 * var_fa0) - (temp_ft4 * temp_fv1_2));
                sp5C = (s16) (s32) ((temp_ft4 * var_fa0) + (temp_ft5 * temp_fv1_2));
            }
            sp58 = var_t0;
            if ((func_150AD960(var_fa0, var_fa1, sp5E, sp5A, 0, 0) < (arg1->unk6 + var_t0)) && (sp5C > 0) && (sp5C < arg1->unk8)) {
                return 0;
            }
            goto block_35;
        case 1:
            sp58 = var_t0;
            if (func_150AD9A0(sp5E, sp5C, sp5A, arg0) < (arg1->unk6 + var_t0)) {
                return 0;
            }
            goto block_35;
        case 2:
            temp_fa0_2 = arg1->unk30;
            temp_fv0_3 = (f32) sp5E;
            temp_fv1_3 = arg1->unk2C;
            temp_fa1 = (f32) sp5A;
            sp44 = temp_fv0_3;
            temp_ft0 = (s32) ((temp_fv0_3 * temp_fa0_2) - (temp_fa1 * temp_fv1_3));
            sp5E = (s16) temp_ft0;
            temp_v0 = arg1->unk6;
            if (((s16) temp_ft0 < (temp_v0 + var_t0)) && ((-temp_v0 - var_t0) < (s16) temp_ft0)) {
                temp_fa0_3 = arg1->unk28;
                temp_fv1_4 = arg1->unk24;
                temp_ft4_2 = (f32) sp5C;
                temp_ft5_2 = (temp_fa1 * temp_fa0_2) + (sp44 * temp_fv1_3);
                sp44 = temp_ft4_2;
                temp_v1 = arg1->unkA;
                temp_ft0_2 = (s32) ((temp_ft5_2 * temp_fa0_3) - (temp_ft4_2 * temp_fv1_4));
                if (((s16) temp_ft0_2 < (temp_v1 + var_t0)) && ((-temp_v1 - var_t0) < (s16) temp_ft0_2)) {
                    temp_ft3 = (s32) ((sp44 * temp_fa0_3) + (temp_ft5_2 * temp_fv1_4));
                    if (((s16) temp_ft3 < arg1->unk8) && ((s16) temp_ft3 > 0)) {
                        return 0;
                    }
                }
            }
            goto block_35;
        case 3:
            temp_fa0_4 = arg1->unk30;
            temp_fv1_5 = arg1->unk2C;
            temp_fv0_4 = (f32) sp5E;
            temp_fa1_2 = (f32) sp5A;
            sp44 = temp_fv0_4;
            temp_ft4_3 = (f32) (s16) (s32) (arg0->unk2C - sp2C);
            temp_ft5_3 = (f32) (s16) (s32) (arg0->unk34 - sp20);
            sp38 = temp_ft4_3;
            temp_ft2 = (s32) ((temp_fv0_4 * temp_fa0_4) - (temp_fa1_2 * temp_fv1_5));
            sp5E = (s16) temp_ft2;
            temp_ft3_2 = (s32) ((temp_ft4_3 * temp_fa0_4) - (temp_ft5_3 * temp_fv1_5));
            temp_ft3_3 = (temp_fa1_2 * temp_fa0_4) + (sp44 * temp_fv1_5);
            sp40 = temp_ft3_3;
            temp_ft1 = (temp_ft5_3 * temp_fa0_4) + (sp38 * temp_fv1_5);
            sp34 = temp_ft1;
            temp_ft4_4 = (f32) sp5C;
            temp_fa0_5 = arg1->unk28;
            temp_fv1_6 = arg1->unk24;
            sp44 = temp_ft4_4;
            temp_fv0_5 = (f32) (s16) (s32) (arg0->unk30 - sp24);
            temp_ft2_2 = (s32) ((temp_ft3_3 * temp_fa0_5) - (temp_ft4_4 * temp_fv1_6));
            sp38 = temp_fv0_5;
            temp_ft1_2 = (s32) ((temp_ft1 * temp_fa0_5) - (temp_fv0_5 * temp_fv1_6));
            if (((s16) temp_ft1_2 < 0) && ((s16) temp_ft2_2 >= 0)) {
                temp_fa1_3 = (f32) (s16) temp_ft1_2 / (f32) ((s16) temp_ft1_2 - (s16) temp_ft2_2);
                if (fabsf((f32) (s16) temp_ft3_2 + (temp_fa1_3 * (f32) ((s16) temp_ft2 - (s16) temp_ft3_2))) < (f32) arg1->unk6) {
                    temp_ft0_3 = (s32) ((sp38 * temp_fa0_5) + (sp34 * temp_fv1_6));
                    temp_fv0_6 = (f32) (s16) temp_ft0_3 + (temp_fa1_3 * (f32) ((s16) (s32) ((sp44 * temp_fa0_5) + (temp_ft3_3 * temp_fv1_6)) - (s16) temp_ft0_3));
                    if ((temp_fv0_6 >= 0.0f) && (temp_fv0_6 < (f32) arg1->unk8)) {
                        return 0;
                    }
                }
            }
            goto block_35;
        }
    } else {
block_35:
        return 1;
    }
}

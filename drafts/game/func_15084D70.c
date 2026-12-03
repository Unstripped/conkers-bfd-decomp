// func_15084D70 (src/game/game_B21B0.c): stage 1: score=none; D8AW mapped but wrote no C (budget spent matching func_151CB110/func_151CC840). Facts: returns s32 (1 if D_800D212C table null, else 0); frame 0x98 with only ra saved: every loop value spilled around randomUnitFloat (sp 0x30-0x88); actors[i] stride 0x32C, D_800CC5EC = actors+0x31C (inner) label in relocs; entry table stride 0x18; local u8 sp44[] candidate list; m2c starter below
/* raw m2c starter (not compiled) */
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */
f32 randomUnitFloat(f32, f32, u8, s32, u8 *, s32);  /* extern */
extern void *D_8008FDD4;
extern f32 D_8009D960;
extern f32 D_8009D964;
extern ? D_800CC5EC;
extern u8 D_800D18A8;
extern s32 D_800D2120;
extern s32 D_800D2124;
extern s32 D_800D2128;
extern s32 D_800D212C;
extern s8 D_800DDE38;
extern s8 D_800E0BE3;
extern ? actors;
extern s32 currentLevel;
extern u8 multiplayerActive;
extern s8 playerActorCount;

s32 func_15084D70(f32 arg0, f32 arg1, s32 arg2, void *arg3, void *arg4, u8 *arg5, u8 *arg6, s32 *arg7, s32 *arg8, s32 *arg10) {
    s32 sp94;
    u8 *sp88;
    s32 sp84;
    s32 sp80;
    f32 sp7C;
    f32 sp78;
    s32 sp6C;
    s32 sp68;
    u8 sp44;
    f32 sp40;
    f32 sp3C;
    void *sp34;
    u8 *sp30;
    ? *var_v0_3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fa0;
    f32 var_fa0_2;
    f32 var_fa1;
    f32 var_ft2;
    f32 var_v1_2;
    s16 *temp_t7_3;
    s16 *temp_v1_2;
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_t6;
    s32 temp_t7_8;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_t1;
    s32 var_t3;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_2;
    s8 var_t4;
    u8 *var_t2;
    u8 var_a3;
    u8 var_v1;
    void *temp_t2;
    void *temp_t7;
    void *temp_t7_2;
    void *temp_t7_4;
    void *temp_t7_5;
    void *temp_t7_6;
    void *temp_t7_7;
    void *temp_t8;
    void *temp_t8_2;
    void *temp_t8_3;
    void *temp_t9;
    void *temp_t9_2;
    void *temp_t9_3;
    void *temp_t9_4;
    void *var_a2;

    var_fa0 = arg0;
    var_fa1 = arg1;
    sp94 = 1;
    if (currentLevel == 0x2B) {
        sp94 = 0;
        D_800D18A8 = 0;
    }
    if ((multiplayerActive != 0) && (D_8008FDD4->unk42 == 0) && (D_800E0BE3 != 0)) {
        sp94 = 0;
    }
    var_v0 = 1;
    if ((bitwise s32) arg0 != 0xFF) {
        if ((bitwise s32) arg1 == -1) {
            temp_t7 = *(&D_800CC5EC + ((bitwise s32) arg0 * 0x32C));
            arg1 = (bitwise f32) temp_t7->unk11B;
        }
        if (sp94 != 0) {
            (*(&D_800CC5EC + ((bitwise s32) arg0 * 0x32C)))->unk11B = 0;
        }
    }
    temp_t6 = (bitwise s32) arg1 & 0xFFF;
    arg1 = (bitwise f32) temp_t6;
    if ((temp_t6 >= D_800D2128) || (temp_t6 < 0)) {
        arg1 = 0.0f;
    }
    var_a1 = D_800D212C;
    if (var_a1 != 0) {
        if ((multiplayerActive != 0) && (D_800D18A8 != 0)) {
            temp_t2 = ((bitwise s32) arg0 * 0x32C) + &actors;
            var_a3 = temp_t2->unk128;
            var_a2 = temp_t2->unk31C;
            var_t3 = 0;
            var_t5 = 0;
            if (var_a3 == 0) {
                var_v0_2 = D_800D2120;
            } else {
                var_v0_2 = D_800D2124;
            }
            var_v1 = 0;
            if (D_800D2128 > 0) {
                do {
                    if ((1 << var_v1) & var_v0_2) {
                        (&sp44)[var_t3] = var_v1;
                        var_t3 += 1;
                    }
                    var_v1 += 1;
                } while ((s32) var_v1 < D_800D2128);
            }
            var_fa1 = 0.0f;
            var_t4 = var_a2->unk1B0;
            sp34 = temp_t2;
            var_t1 = 0;
            if (var_t3 > 0) {
                var_t2 = &sp44;
                do {
                    temp_a1 = *var_t2;
                    if (var_t4 != temp_a1) {
                        temp_v1 = playerActorCount;
                        var_fa0_2 = D_8009D960;
                        if (temp_v1 > 0) {
                            var_v0_3 = &actors;
                            do {
                                if (var_a3 != var_v0_3->unk128) {
                                    temp_v1_2 = (s16 *) (D_800D212C + (temp_a1 * 0x18));
                                    temp_fv0 = var_v0_3->unk14 - (f32) temp_v1_2->unk0;
                                    temp_fv1 = var_v0_3->unk1C - (f32) temp_v1_2->unk4;
                                    temp_fv0_2 = (temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1);
                                    if (temp_fv0_2 < var_fa0_2) {
                                        var_fa0_2 = temp_fv0_2;
                                    }
                                }
                                var_v0_3 += 0x32C;
                            } while ((u32) var_v0_3 < (u32) ((temp_v1 * 0x32C) + &actors));
                        }
                        sp88 = (u8 *) var_a3;
                        sp80 = var_t1;
                        sp30 = var_t2;
                        sp6C = var_t3;
                        sp68 = (s32) var_t4;
                        sp84 = var_t5;
                        sp7C = var_fa0_2;
                        sp78 = var_fa1;
                        temp_fv0_3 = randomUnitFloat(var_fa0_2, var_fa1, temp_a1, 0x18, (u8 *) var_a3);
                        temp_fv1_2 = temp_fv0_3 * 500.0f;
                        var_fa0 = var_fa0_2 + (temp_fv1_2 * temp_fv1_2);
                        if (var_fa1 < var_fa0) {
                            var_t5 = var_t1;
                            var_fa1 = var_fa0;
                        }
                    }
                    var_t1 += 1;
                    var_t2 += 1;
                } while (var_t1 != var_t3);
                var_a2 = sp34->unk31C;
            }
            if ((D_8008FDD4->unk42 != 0) || (D_800E0BE3 == 0)) {
                arg1 = (bitwise f32) (&sp44)[var_t5];
            }
            var_a2->unk1B0 = (bitwise s8) arg1;
            arg2 = 0;
            var_a1 = D_800D212C;
        }
        var_v1_2 = arg1;
        if ((arg2 != 0) && (temp_t9 = (void *) (var_a1 + ((bitwise s32) arg1 * 0x18)), temp_v0 = temp_t9->unk16, (temp_v0 != 0))) {
            var_v1_2 = (bitwise f32) temp_v0;
            if ((temp_v0 == -1) || (temp_v0 >= D_800D2128)) {
                var_v1_2 = arg1;
            }
            if (arg10 != NULL) {
                temp_t8 = (void *) (var_a1 + ((bitwise s32) var_v1_2 * 0x18));
                temp_v0_2 = temp_t8->unk15;
                if (temp_v0_2 >= 0) {
                    *arg10 = 0;
                    var_a1 = D_800D212C;
                } else if (temp_v0_2 == -1) {
                    *arg10 = 0;
                    var_a1 = D_800D212C;
                } else {
                    *arg10 = 1;
                    var_a1 = D_800D212C;
                }
            }
        } else if (arg2 != 0) {
            temp_t9_2 = (void *) (var_a1 + ((bitwise s32) arg1 * 0x18));
            if (temp_t9_2->unk16 == 0) {
                D_800DDE38 = 2;
            }
        }
        temp_lo = (bitwise s32) var_v1_2 * 0x18;
        temp_t8_2 = (void *) (var_a1 + temp_lo);
        arg4->unk0 = (f32) temp_t8_2->unk8;
        temp_t7_2 = (void *) (D_800D212C + temp_lo);
        arg4->unk4 = (f32) temp_t7_2->unkC;
        temp_t8_3 = (void *) (D_800D212C + temp_lo);
        arg4->unk8 = (f32) temp_t8_3->unk10;
        temp_t7_3 = (s16 *) (D_800D212C + temp_lo);
        arg3->unk0 = (s16) *temp_t7_3;
        temp_t7_4 = (void *) (D_800D212C + temp_lo);
        arg3->unk2 = (s16) temp_t7_4->unk2;
        temp_t7_5 = (void *) (D_800D212C + temp_lo);
        arg3->unk4 = (s16) temp_t7_5->unk4;
        temp_t7_6 = (void *) (D_800D212C + temp_lo);
        *arg5 = temp_t7_6->unk6;
        temp_t7_7 = (void *) (D_800D212C + temp_lo);
        *arg6 = temp_t7_7->unk7;
        temp_t9_3 = (void *) (D_800D212C + temp_lo);
        *arg7 = (s32) temp_t9_3->unk14;
        temp_t9_4 = (void *) (D_800D212C + temp_lo);
        *arg8 = (s32) temp_t9_4->unk15;
        if ((multiplayerActive != 0) && (D_800D18A8 == 0)) {
            temp_t7_8 = *arg6;
            var_ft2 = (f32) temp_t7_8;
            if ((s32) temp_t7_8 < 0) {
                var_ft2 += 4294967296.0f;
            }
            sp40 = var_ft2 * D_8009D964 * 0.0078125f;
            sp3C = (randomUnitFloat(var_fa0, var_fa1, (u8) arg4, var_a1, arg6, 0x18) * 80.0f) - 40.0f;
            arg3->unk0 = (s16) (s32) ((f32) arg3->unk0 + (func_15047D60(sp40) * sp3C));
            arg3->unk4 = (s16) (s32) ((f32) arg3->unk4 + (func_15047C00(sp40) * sp3C));
        }
        if (((bitwise s32) arg0 != 0xFF) && (sp94 != 0)) {
            (*(&D_800CC5EC + ((bitwise s32) arg0 * 0x32C)))->unk11B = (bitwise s8) arg1;
        }
        var_v0 = 0;
    }
    return var_v0;
}

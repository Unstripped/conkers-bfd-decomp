// func_15082A44 (src/game/game_AEB40.c): stage 1: score=none; not attempted this round (budget spent on the four priority functions); m2c starter only
void *actorAllocateSlot();                          /* extern */
? actorResetSlot(void *);                           /* extern */
? actorStartActionList(void *, u8, ?, ?);           /* extern */
void *func_10003C40(?, ?, ?, ?);                    /* extern */
? func_100226F0(void *, ?);                         /* extern */
? func_1503DA9C(void *, u8, ?, ?);                  /* extern */
? func_1506160C(void *, ?, ?, ?, s32);              /* extern */
? func_150829D8(void *);                            /* extern */
? func_150832AC(void *);                            /* extern */
? func_15083384(void *, s8);                        /* extern */
? func_150837D4(s32, s32, ?);                       /* extern */
? func_150838EC(void *, ?, ?, ?);                   /* extern */
? func_150839B8(void *, s32, void *, s8);           /* extern */
? func_15084488(void *, u8, s32);                   /* extern */
? func_15084C30(void *);                            /* extern */
s8 func_15084CB0(s32);                              /* extern */
s8 func_150859AC(s16, ?, u8);                       /* extern */
? func_1514D15C(void *);                            /* extern */
s8 func_151E5F64(u8);                               /* extern */
extern u8 D_80038080;
extern ? D_8008FE44;
extern u8 D_800A7230;
extern ? D_800A7240;
extern s8 D_800C67F0;
extern ? D_800D2040;
extern s32 D_800D210C;
extern s8 D_800D2130;
extern s16 D_800D2132;
extern ? actors;
extern s32 currentLevel;
extern u8 multiplayerActive;
extern s8 playerActorCount;

s32 func_15082A44(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp64;
    s32 sp34;
    s32 sp2C;
    f32 temp_ft5;
    f32 temp_fv0;
    s16 temp_t4;
    s16 temp_v0_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_lo;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t5;
    s32 temp_t6;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 var_a1_2;
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v0_6;
    s8 var_v1;
    u8 *var_v1_2;
    u8 var_a1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0;
    void *temp_v0_8;
    void *var_s0;

    if (*(D_800D210C + arg1) & ~0x80) {
        return 0;
    }
    sp64 = (s32) arg0->unk4;
    if (arg4 != 0) {
        temp_a0 = (arg4 * 0x32C) - 0x32C + &actors;
        var_s0 = temp_a0;
        actorResetSlot(temp_a0);
    } else if ((arg1 != -1) && (arg1 < playerActorCount)) {
        temp_a0_2 = (arg1 * 0x32C) + &actors;
        var_s0 = temp_a0_2;
        actorResetSlot(temp_a0_2);
    } else {
        var_s0 = actorAllocateSlot();
    }
    temp_lo = (s32) (var_s0 - &actors) / 812;
    if (temp_lo == 0x19) {
        return 0;
    }
    if ((s8) arg1 != -1) {
        if (arg0->unk0 & 0x21) {
            *(D_800D210C + (s8) arg1) = temp_lo + 1;
        } else {
            *(D_800D210C + (s8) arg1) = temp_lo + 0x81;
        }
        var_s0->unk13F = (s8) arg1;
        if ((s8) arg1 < playerActorCount) {
            var_s0->unk127 = (s8) arg1;
        } else {
            var_s0->unk127 = -1;
        }
    }
    var_s0->unk144 = arg0;
    sp34 = temp_lo;
    sp2C = temp_lo + 1;
    func_15084488(arg0, (u8) var_s0->unk13F, arg3);
    if ((sp34 < playerActorCount) || (sp64 == 0x98) || (sp64 == 0x28)) {
        temp_v0 = func_10003C40(0x1C0, 1, 0, 0);
        var_s0->unk31C = temp_v0;
        func_100226F0(temp_v0, 0x1C0);
        var_s0->unk31C->unk1B8 = 5.0f;
    }
    var_s0->unk1D0 = 2;
    var_s0->unk3B = (u8) arg0->unk28;
    var_s0->unk14C = (f32) arg0->unk20;
    var_s0->unk150 = (f32) arg0->unk24;
    var_s0->unk154 = (f32) arg0->unk20;
    var_s0->unk158 = (f32) arg0->unk24;
    var_s0->unk0 = (s32) arg0->unk3;
    var_s0->unk14 = (f32) arg0->unk6;
    temp_ft5 = var_s0->unk14;
    var_s0->unk18 = (f32) arg0->unk8;
    temp_fv0 = var_s0->unk18;
    var_s0->unk212 = 0xFFU;
    var_s0->unk20F = 0xFFU;
    var_s0->unk210 = 0xFFU;
    var_s0->unk211 = 0xFFU;
    var_s0->unk128 = 0xFFU;
    var_s0->unk2C = temp_ft5;
    var_s0->unk30 = temp_fv0;
    var_s0->unk1CC = temp_fv0;
    var_s0->unk1C = (f32) arg0->unkA;
    var_s0->unk34 = (f32) var_s0->unk1C;
    temp_v0_2 = arg0->unk0;
    if ((temp_v0_2 & 6) || (temp_v0_2 & 4) || (temp_v0_2 & 2)) {
        func_1506160C(var_s0, 4, 0, 0, 0);
    }
    var_s0->unk232 = (u8) arg0->unkD;
    if ((arg1 < playerActorCount) && (*(&D_8008FE44 + arg1) == -2)) {
        var_s0->unk31C->unk84 = 1;
        var_s0->unk232 = 1U;
    }
    temp_a2 = (u8) var_s0->unk127;
    if (temp_a2 != 0xFF) {
        var_s0->unk128 = func_151E5F64(temp_a2);
        var_s0->unk31C->unk19A = (s8) D_800D2130;
        var_s0->unk31C->unk1AF = 0x40;
        var_s0->unk31C->unk1B0 = -1;
    }
    var_s0->unk1CA = (s8) (arg0->unkE & 0xF);
    temp_t6 = arg0->unkF;
    var_s0->unk221 = 1;
    var_s0->unk1E5 = temp_t6;
    var_s0->unk1E6 = temp_t6;
    var_s0->unk23C = (u8) arg0->unk1C;
    var_s0->unk23D = (u8) arg0->unk1D;
    temp_t4 = arg0->unkC << 8;
    temp_v0_3 = temp_t4 & 0xFFFF;
    var_s0->unk76 = temp_t4;
    var_s0->unk7A = temp_v0_3;
    var_s0->unk78 = temp_v0_3;
    var_s0->unk40 = (f32) ((f32) (temp_v0_3 + 0x4000) * 0.005493164f);
    var_s0->unk24 = 6.0f;
    var_s0->unk140 = (s8) arg2;
    temp_t9 = arg0->unk18;
    var_s0->unkF8 = temp_t9;
    var_v0 = temp_t9;
    if (temp_t9 & 0x200000) {
        var_v0 = temp_t9;
        var_s0->unk224 = (s16) (s32) var_s0->unk18;
    }
    if (var_v0 & 0x10000000) {
        var_v0 = var_s0->unkF8;
        var_s0->unk38 = (s16) (s32) (var_s0->unk18 - 500.0f);
    }
    if (var_v0 & 0x800000) {
        D_800C67F0 = 1;
    }
    var_s0->unk1E4 = (u8) arg0->unk11;
    var_s0->unk1DD = 0x78;
    var_s0->unk1DE = 0x78;
    var_s0->unk1DF = 0x78;
    var_s0->unk1E0 = 0xFF;
    var_s0->unk1E1 = 0xFF;
    var_s0->unk1E2 = 0xFF;
    var_s0->unk23E = 4;
    var_s0->unk246 = 1;
    var_s0->unk247 = 0x64;
    var_s0->unk248 = 0x64;
    var_s0->unk1FC = (u8) (var_s0->unk1FC | 2);
    var_s0->unk66 = (u8) arg0->unk10;
    func_150839B8(var_s0, sp64, arg0, 1);
    temp_v0_4 = arg0->unk13;
    var_s0->unk92 = (s16) (((temp_v0_4 & 0x80) << 8) | (temp_v0_4 & 0x7F));
    var_s0->unk90 = (s16) arg0->unk14;
    func_150837D4(sp34, sp64, 1);
    if (sp64 != 0xFF) {
        func_150838EC(var_s0, 0, 0, 0x3F800000);
    } else {
        var_s0->unk5 = 3;
    }
    if (var_s0->unkF8 & 0x4000) {
        func_1503DA9C(var_s0, var_s0->unk4, 0, 0);
    }
    temp_v0_5 = arg0->unk29;
    if (temp_v0_5 != 0) {
        actorStartActionList(var_s0, temp_v0_5, 0x3F800000, 0);
    }
    temp_a2_2 = (u8) var_s0->unk127;
    if (temp_a2_2 != 0xFF) {
        var_s0->unk1CA = func_150859AC((s16) temp_a2_2, 4, temp_a2_2);
        var_s0->unkB2 = (s16) D_800D2132;
        func_150829D8(var_s0);
        func_15083384(var_s0, func_150859AC(unksp36, 1));
    }
    temp_t1 = var_s0->unk66 & 0xC;
    if ((temp_t1 == 8) || (temp_t1 == 0xC)) {
        func_150832AC(var_s0);
    } else {
        var_s0->unk314 = 0;
    }
    var_s0->unk288 = func_15084CB0(sp64);
    if (multiplayerActive != 0) {
        temp_v0_6 = func_151E5F64((u8) var_s0->unk127);
        var_v1 = temp_v0_6;
        if (temp_v0_6 >= 4) {
            var_v1 = 3;
        }
        if (sp64 == 0x3B) {
            var_s0->unk68 = (s8) (var_v1 + 1);
        } else if (sp64 == 0x77) {
            var_s0->unk68 = (s8) (var_v1 + 0x10);
        }
    }
    if ((D_80038080 == 0) && (currentLevel != 0x1D) && (arg0->unk2E == 0xFF)) {
        var_a1 = var_s0->unk2C9;
        if (var_a1 == 0) {
            var_a1 = 1;
        }
        var_v0_2 = 0;
        if ((s32) var_a1 > 0) {
            temp_v1 = var_a1 & 3;
            if (temp_v1 != 0) {
                do {
                    temp_t5 = *(var_s0->unk2C4 + var_v0_2);
                    var_v0_2 += 1;
                    *(&D_800D2040 + temp_t5) = 0xFF;
                } while (temp_v1 != var_v0_2);
                if (var_v0_2 != var_a1) {
                    goto block_66;
                }
            } else {
block_66:
                do {
                    *(&D_800D2040 + *(var_s0->unk2C4 + var_v0_2)) = 0xFF;
                    *(&D_800D2040 + (var_s0->unk2C4 + var_v0_2)->unk1) = 0xFF;
                    *(&D_800D2040 + (var_s0->unk2C4 + var_v0_2)->unk2) = 0xFF;
                    temp_t2 = (var_s0->unk2C4 + var_v0_2)->unk3;
                    var_v0_2 += 4;
                    *(&D_800D2040 + temp_t2) = 0xFF;
                } while (var_v0_2 != var_a1);
            }
        }
    }
    if (currentLevel == 0x1D) {
        var_s0->unk66 = (u8) (var_s0->unk66 & 0xFFDF);
    }
    func_1514D15C(var_s0);
    temp_v0_7 = func_150849A0(var_s0);
    var_a1_2 = 0;
    var_v1_2 = &D_800A7230;
loop_71:
    temp_t8 = *var_v1_2;
    var_v1_2 += 8;
    if (temp_v0_7 == temp_t8) {
        var_a1_2 = 1;
    } else if (var_v1_2 != &D_800A7240) {
        goto loop_71;
    }
    if (var_a1_2 != 0) {
        temp_v0_8 = func_10003C40(0xC, 1, 0, 2);
        var_s0->unk260 = temp_v0_8;
        if (temp_v0_8 != NULL) {
            temp_v0_8->unk8 = 0;
            temp_v0_8->unk9 = 0xFFU;
            temp_v0_8->unk0 = 0.0f;
            temp_v0_8->unk4 = 1.0f;
        }
    }
    func_15084C30(var_s0);
    return sp2C;
}

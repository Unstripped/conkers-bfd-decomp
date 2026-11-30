// func_1502DB84 (src/game/game_58F80.c): stage 1: score=none (raw m2c starter, not attempted by D4G: budget spent on the five other functions); callee func_15033FE0 is void (GameCommand *, s32) (src/done/game/game_61490.c); DF38 calls func_1502DB84(f32 *matrix, s32 index); frame 0x420 with args homed and locals memory-resident.
? func_100226F0(? *, u16, ? *, s32 *);              /* extern */
? func_1502D824(?, void *, ? *);                    /* extern */
? func_1502FD70(void *);                            /* extern */
? func_15033FE0(? *, s32, ? *);                     /* extern */
s32 func_150838EC(void *, ?, ?, ?);                 /* extern */
? func_150A81D0(s32 *, s32, void *, s32, s32, ? *, ? *, s32); /* extern */
s32 modelLoadBank01Resources(u8, ?, s32, ?, s32);   /* extern */
extern ? D_8008422C;
extern s32 D_80088554;
extern s32 D_80088558;
extern u8 D_800C35EA;
extern u16 D_800C3E7A;
extern u16 D_800C3E7C;
extern s32 D_800C3E88;
extern s32 D_800C3E8C;
extern s8 D_800C3FFA;
extern ? D_800C4BE0;
extern ? D_800C4ED0;
extern ? D_800D19A0;
extern ? actors;
extern s32 jtbl_8008857C_game;
extern ? modelInfoTable;

void func_1502DB84(s32 arg0, s32 arg1) {
    ? sp3CC;
    s32 sp3C8;
    ? *sp3C4;
    s32 sp3BC;
    ? sp98;
    ? sp54;
    s32 sp38;
    s32 *sp34;
    void **sp30;
    f32 temp_ft2;
    f32 temp_ft4;
    f32 temp_fv0;
    s16 var_v0_2;
    s32 *temp_a3;
    s32 *temp_v1;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t9;
    s32 temp_v0;
    u8 *var_v0;
    u8 var_a0;
    void **temp_v1_2;
    void *temp_s0;
    void *temp_t3;
    void *temp_t5;
    void *temp_v0_2;

    temp_s0 = (arg1 * 0x32C) + &actors;
    temp_t9 = temp_s0->unk4;
    temp_t1 = temp_t9 * 4;
    temp_v1 = temp_t1 + &D_800D19A0;
    sp3C4 = NULL;
    sp38 = temp_t1;
    sp3C8 = (s32) temp_t9;
    if (*temp_v1 == 0) {
        sp34 = temp_v1;
        if (modelLoadBank01Resources(temp_t9, 0, temp_s0->unk144, 1, (s32) temp_s0->unkAC) != 0) {
            temp_s0->unk1D4 = 0;
            return;
        }
        if (*temp_v1 == 0) {
            temp_s0->unk1D4 = 0;
            return;
        }
        goto block_5;
    }
block_5:
    if (((temp_s0->unk2D0 != NULL) || (func_150838EC(temp_s0, 0, 0, 0x3F800000) == 0)) && ((temp_a3 = (sp3C8 * 2) + &D_800C4ED0, (((s32) *temp_a3 < 2) != 0)) || (temp_s0->unk2D0 != NULL))) {
        sp34 = temp_a3;
        temp_v0 = func_1502DB20(sp3C8);
        sp3BC = temp_v0;
        if ((u32) (D_800C3E7C << 6) < (u32) ((D_800C3E88 + (temp_v0 << 6)) - D_800C3E8C)) {
            temp_s0->unk1D4 = 0;
            return;
        }
        sp34 = temp_a3;
        func_1502FD70(temp_s0);
        temp_s0->unk1D4 = (s32) D_800C3E88;
        temp_v1_2 = sp38 + &modelInfoTable;
        temp_t3 = *temp_v1_2;
        if (temp_t3->unk29 != 0) {
            D_800C3FFA = 0;
            sp30 = temp_v1_2;
            func_100226F0(&sp54, *temp_a3, &sp54, temp_a3);
            temp_t5 = *sp30;
            var_v0 = *(&D_8008422C + (temp_t5->unk29 * 4));
            var_a0 = *var_v0;
            if (var_a0 != 0xFF) {
                do {
                    temp_t0 = var_v0->unk1;
                    var_v0 += 2;
                    *(&sp54 + var_a0) = temp_t0;
                    var_a0 = *var_v0;
                } while (var_a0 != 0xFF);
            }
            sp3C4 = &sp54;
        }
        func_15033FE0(&sp3CC, arg1, &sp54);
        func_1502D824(0, temp_s0, &sp98);
        if (D_800C35EA != 1) {
            var_v0_2 = (s16) (s32) (temp_s0->unk150 * (f32) temp_s0->unkCC);
        } else {
            var_v0_2 = 0;
        }
        func_150A81D0(&D_800C3E88, arg0, temp_s0->unk2D0, *(&D_800C4BE0 + sp38), sp3BC, &sp3CC, sp3C4, (s32) var_v0_2);
        temp_s0->unk7C = (s16) jtbl_8008857C_game;
        if (D_80088558 != 0) {
            temp_fv0 = (f32) D_80088554 / 32768.0f;
            if (temp_s0->unk1FC & 4) {
                temp_s0->unk1F8 = (f32) (temp_s0->unk1F8 - ((f32) D_80088558 * 0.03125f));
            }
            temp_ft2 = temp_s0->unk1F8;
            temp_s0->unk1F8 = temp_fv0;
            temp_s0->unk1F4 = (f32) (temp_fv0 - temp_ft2);
            if (temp_s0->unk1FC & 2) {
                temp_ft4 = temp_s0->unk3C;
                temp_s0->unk1FC = (u8) (temp_s0->unk1FC & 0xFFFC);
                temp_s0->unk1F4 = temp_ft4;
            } else {
                temp_s0->unk1FC = (u8) (temp_s0->unk1FC | 1);
            }
            if (temp_s0->unk246 & 0x40) {
                temp_v0_2 = temp_s0->unk2D0;
                temp_v0_2->unk10 = (f32) ((temp_s0->unk3C / ((temp_s0->unk14C * ((f32) D_80088558 * 0.03125f)) / temp_v0_2->unk18)) * 0.5f);
            }
        }
        D_800C3E7A += sp3BC;
    }
}

// func_150EEF80 (src/game/game_11C2B0.c): stage 1: score=none; not attempted this round (lead wrap-up): raw m2c starter only. Notes: 0x170 frame, s0-s5+fs0 saved; builds a 0x44-byte descriptor (sp+0xD0) copied to result+0x110, two-pass func_151A7950 loop over u8 counter at 0x78, then func_15149130/func_150EFEC8/func_150F0198 children
? func_10022EC0(void *, void **, ?);                /* extern */
s32 func_15083E90(?);                               /* extern */
f32 func_150ADA68();                                /* extern */
s32 func_150EFEC8(void *, u8, ?, ?, s32, void *, s32, s32); /* extern */
s32 func_150F0198(?, ?, ?, ?, void *, s32, s32);    /* extern */
void *func_1513D2F0(s8 *, ? *, ?, ?, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
s32 func_151A7950(s16 *, ?, s32, s32);              /* extern */
extern f32 D_800A1814;
extern f32 D_800A1818;
extern ? D_800A4AA0;
extern ? D_800A5480;

void *func_150EEF80(void *arg0, u8 arg1, s32 arg2, s32 arg3) {
    s16 sp16A;
    s16 sp168;
    s32 sp164;
    s8 sp160;
    s32 sp15C;
    s8 sp15B;
    s8 sp15A;
    s8 sp159;
    s8 sp158;
    s32 sp154;
    f32 sp150;
    f32 sp14C;
    f32 sp148;
    ? sp13C;
    ? sp130;
    f32 sp12C;
    f32 sp128;
    s8 sp127;
    s8 sp126;
    s8 sp125;
    s8 sp124;
    s32 sp120;
    s32 sp11C;
    s16 sp118;
    s16 sp116;
    s8 sp115;
    s8 sp114;
    f32 sp110;
    f32 sp10C;
    ? sp100;
    s8 spE8;
    f32 spE4;
    f32 spE0;
    u8 spDD;
    s8 spDC;
    s32 spD8;
    u8 spD4;
    void *spD0;
    s8 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    s8 sp99;
    s8 sp98;
    f32 sp94;
    s8 sp93;
    s8 sp92;
    s8 sp91;
    s8 sp90;
    f32 sp8C;
    s8 sp88;
    f32 sp84;
    f32 sp80;
    s16 sp7E;
    s16 sp7C;
    u8 sp78;                                        /* compiler-managed */
    void *sp74;
    u8 sp70;
    void *sp6C;
    f32 sp68;
    void *sp64;
    f32 temp_fs0;
    f32 temp_ft1;
    s32 temp_s3;
    s8 temp_t4;
    void *temp_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;

    temp_s3 = arg2 & 0xFF;
    if (arg0 == NULL) {
        return NULL;
    }
    if ((s32) arg1 >= 2) {
        return NULL;
    }
    temp_fs0 = D_800A1814;
    spE0 = func_150ADA68() * temp_fs0;
    temp_ft1 = func_150ADA68() * temp_fs0;
    spD0 = arg0;
    spE4 = temp_ft1;
    spD4 = arg0->unk3B;
    spD8 = func_15083E90(0x12);
    spDC = 0x12;
    spDD = arg1;
    sp100.unk0 = (s32) D_800A5480.unk0;
    sp100.unk4 = (s32) D_800A5480.unk4;
    sp100.unk8 = (s32) D_800A5480.unk8;
    spE8 = 0;
    sp114 = 0x94;
    sp115 = 7;
    sp116 = 0x2203;
    sp118 = 0x12C;
    sp11C = 0;
    sp120 = 0;
    sp124 = 0xFF;
    sp125 = 0xFF;
    sp126 = 0xFF;
    sp127 = 0xFF;
    sp110 = 1.0f;
    sp12C = 1.0f;
    sp10C = 0.0f;
    sp148 = 0.0f;
    sp14C = 0.0f;
    sp150 = 0.0f;
    sp128 = 100.0f;
    sp130.unk0 = (s32) D_800A5480.unk0;
    sp130.unk4 = (s32) D_800A5480.unk4;
    sp130.unk8 = (s32) D_800A5480.unk8;
    sp13C.unk0 = (s32) D_800A5480.unk0;
    sp13C.unk4 = (s32) D_800A5480.unk4;
    sp13C.unk8 = (s32) D_800A5480.unk8;
    sp154 = 0x046C0008;
    sp158 = 0xFF;
    sp159 = 0xFF;
    sp15A = 0;
    sp15B = 7;
    sp15C = 0;
    sp160 = 0xFF;
    sp164 = 0;
    sp168 = 1;
    sp16A = 0xFF;
    temp_v0 = func_1513D2F0(&sp114, &D_800A4AA0, 0x1D, 0, 0, 0x1C, 0, 0, 0, 0x44, temp_s3, arg3);
    if (temp_v0 != NULL) {
        temp_s0 = temp_v0 + 0x110;
        func_10022EC0(temp_s0, &spD0, 0x44);
        sp7C = 0x12C;
        sp7E = 9;
        sp80 = 1.0f;
        sp84 = 1.0f;
        sp88 = 0;
        sp90 = 0xFF;
        sp91 = 0xDC;
        sp92 = 0xA0;
        sp93 = 0xC8;
        sp98 = 0;
        sp99 = -1;
        sp9C = 0.0f;
        spA0 = 0.0f;
        spA4 = 0.0f;
        spA8 = 0.0f;
        spAC = 0.0f;
        spB0 = 0.0f;
        spB4 = 0.0f;
        spB8 = 0.0f;
        spBC = 0.0f;
        spC0 = 0.0f;
        spC4 = 1.0f;
        sp6C = arg0;
        sp8C = D_800A1818;
        sp94 = 40.0f;
        sp74 = temp_v0;
        spC8 = 1;
        sp78 = 0;
        sp70 = arg0->unk3B;
        do {
            (temp_s0 + (sp78 * 4))->unk1C = func_151A7950(&sp7C, 0x10, temp_s3 & 0xFF, arg3);
            temp_v1 = (temp_s0 + (sp78 * 4))->unk1C;
            if (temp_v1 != NULL) {
                func_10022EC0(temp_v1->unk60, &sp6C, 0x10);
            }
            temp_t4 = (sp78 + 1) & 0xFF;
            sp78 = temp_t4;
        } while (temp_t4 < 2);
        sp64 = temp_v0;
        sp68 = 0.0f;
        temp_v0_2 = func_15149130(0x12C, -1, 0x22, -1, 0U, 0x20U, 8, (u8) temp_s3, arg3);
        temp_s0->unk24 = temp_v0_2;
        if (temp_v0_2 != NULL) {
            func_10022EC0(temp_v0_2 + 0x28, &sp64, 8);
        }
        temp_s0->unk28 = func_150EFEC8(arg0, arg1, 0xFF, 0xD9, 0xA0, temp_v0, temp_s3, arg3);
        temp_s0->unk2C = func_150F0198(0x46, 0xFF, 0x82, 0, temp_v0, temp_s3, arg3);
    }
    return temp_v0;
}

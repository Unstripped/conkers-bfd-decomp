// func_151D014C (src/game/game_1FC830.c): stage 1: score=none; not attempted this unit (budget); raw m2c starter only
/* raw m2c starter (not compiled) */
void *cameraGetPosition(s16);                       /* extern */
? doubleBufferAcquire(void *, s16, ?, void **, s32); /* extern */
s32 effectGfxSetCombine(s32, ?, s8 *);              /* extern */
s32 effectGfxSetEnvColor(s32, ?, ?, ?, s32, s8 *);  /* extern */
s32 effectGfxSetGeometryMode(void *, ?, ?);         /* extern */
void *effectGfxSetOtherMode(s32, s32, s32, s8 *);   /* extern */
s32 effectGfxSetTexture(s32, ? *, ?, ?, s32, s32, s32, s32, s32, s8 *, s32); /* extern */
f32 func_15047D60(f32, f32);                        /* extern */
? matrixTransformOffset(? *, f32 *, s32);           /* extern */
extern ? D_80091154;
extern ? D_800AAF5C;
extern ? D_800AAF74;
extern ? D_800AAF80;
extern f32 D_800AB050;
extern f32 D_800AB054;
extern f32 D_800AB058;
extern f32 D_800AB05C;
extern f32 D_800AB060;
extern f32 D_800AB064;
extern f32 D_800AB068;
extern ? renderModePresets;
extern s32 textureLutMode;

void *func_151D014C(void *arg0, void *arg1, s16 arg2) {
    void *sp140;
    s8 sp13B;
    f32 sp124;
    f32 sp120;
    f32 sp11C;
    f32 sp10C;
    f32 sp100;
    f32 spFC;
    f32 spF8;
    f32 spF4;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD4;
    f32 spD0;
    f32 spCC;
    f32 sp88;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fa1;
    f32 temp_fa1_2;
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_fs1_2;
    f32 temp_fs2;
    f32 temp_fs3;
    f32 temp_fs3_2;
    f32 temp_fs4;
    f32 temp_fs5;
    f32 temp_ft4;
    f32 temp_ft4_2;
    f32 temp_ft5;
    f32 temp_ft5_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 var_fa1;
    f32 var_fs0;
    f32 var_fs2;
    s32 *temp_s0;
    s32 temp_ft0;
    s32 temp_ft0_2;
    s32 var_s2;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s2;
    void *temp_s3;
    void *temp_t1;
    void *temp_t5;
    void *temp_t9;
    void *temp_v0;
    void *var_s1;

    var_s1 = arg0;
    temp_s0 = arg1->unk28;
    temp_s3 = arg1 + 0x28;
    if ((temp_s0->unk0 == 0) || (temp_s3->unk4 != temp_s0->unk3B)) {
        arg1->unkE = -1;
        return var_s1;
    }
    if (temp_s0->unk1D4 == 0) {

    } else {
        doubleBufferAcquire(arg1 + 0x14, arg2, 0x1C0, &sp140, 0);
        if (sp140 == NULL) {

        } else {
            sp13B = 1;
            matrixTransformOffset((temp_s3->unkD * 0xC) + &D_800AAF5C, &sp10C, temp_s0->unk1D4 + 0x80);
            matrixTransformOffset(&D_800AAF74, &sp100, (*(&D_800AAF80 + temp_s3->unkD) << 6) + temp_s0->unk1D4);
            temp_s2 = cameraGetPosition(arg2);
            temp_v0 = effectGfxSetOtherMode(effectGfxSetEnvColor(effectGfxSetCombine(effectGfxSetTexture(effectGfxSetGeometryMode(var_s1, 0x200005, 0x60600), &D_80091154, 0, 0, 0, 0, 0x7F, 0, 0, &sp13B, 3), 0x3B, &sp13B), 0xFF, 0xFF, 0xFF, (s32) temp_s3->unkC, &sp13B), textureLutMode | 0x80000 | 0x2CA0, renderModePresets.unk1C | renderModePresets.unk18, &sp13B);
            spF4 = sp100 - sp10C;
            var_s1 = temp_v0;
            spF8 = sp104 - sp110;
            spFC = sp108 - sp114;
            spD0 = vec3Length(&spF4);
            temp_fs0 = ((spF4 * 0.5f) + sp10C) - temp_s2->unk0;
            sp88 = spF4;
            temp_fs1 = ((spF8 * 0.5f) + sp110) - temp_s2->unk4;
            var_s2 = 0;
            temp_fs2 = ((spFC * 0.5f) + sp114) - temp_s2->unk8;
            temp_fa1 = (spF8 * temp_fs2) - (temp_fs1 * spFC);
            var_fs2 = 0.0f;
            temp_ft4 = (spFC * temp_fs0) - (temp_fs2 * spF4);
            var_fs0 = 0.0f;
            temp_ft5 = (spF4 * temp_fs1) - (temp_fs0 * spF8);
            temp_fs3 = (temp_fa1 * temp_fa1) + (temp_ft4 * temp_ft4) + (temp_ft5 * temp_ft5);
            if (temp_fs3 == 0.0f) {
                sp11C = 0.0f;
                sp120 = 0.0f;
                sp124 = 0.0f;
            } else {
                temp_fv1 = (35.0f * temp_s3->unk8) / sqrtf(temp_fs3);
                sp11C = temp_fa1 * temp_fv1;
                sp120 = temp_ft4 * temp_fv1;
                sp124 = temp_ft5 * temp_fv1;
            }
            var_fa1 = 20.0f;
            temp_fs3_2 = spF4 * D_800AB050;
            temp_fs4 = spF8 * D_800AB050;
            temp_fs5 = spFC * D_800AB050;
            if (spD0 < 20.0f) {
                spCC = 0.0f;
            } else if (spD0 < 70.0f) {
                spCC = (spD0 - 20.0f) * D_800AB054 * D_800AB058;
            } else {
                spCC = D_800AB05C;
            }
            spDC.unk0 = sp10C.unk0;
            spDC.unk4 = (s32) sp10C.unk4;
            spDC.unk8 = (s32) sp10C.unk8;
            spD4 = 0.0f;
            do {
                temp_fv1_2 = 1.0f - (func_15047D60(var_fs0, var_fa1) * spCC);
                temp_fa0 = sp11C * temp_fv1_2;
                sp140->unk0 = (s16) (s32) (temp_fa0 + spDC);
                sp140->unk2 = (s16) (s32) ((sp120 * temp_fv1_2) + spE0);
                temp_ft0 = (s32) var_fs2;
                sp140->unk4 = (s16) (s32) ((sp124 * temp_fv1_2) + spE4);
                sp140->unkC = 0xFFU;
                sp140->unkD = 0xFFU;
                sp140->unkE = 0xFFU;
                sp140->unkF = 0xFFU;
                sp140->unk8 = 0;
                sp140->unkA = (s16) temp_ft0;
                temp_t5 = sp140 + 0x10;
                sp140 = temp_t5;
                temp_t1 = temp_t5 + 0x10;
                sp140->unk10 = (s16) (s32) (spDC - temp_fa0);
                temp_t5->unk2 = (s16) (s32) (spE0 - (sp120 * temp_fv1_2));
                temp_t5->unkC = 0xFFU;
                temp_t5->unkD = 0xFFU;
                temp_t5->unkE = 0xFFU;
                temp_t5->unkF = 0xFFU;
                temp_t5->unk8 = 0x7C0;
                temp_t5->unkA = (s16) temp_ft0;
                temp_t5->unk4 = (s16) (s32) (spE4 - (sp124 * temp_fv1_2));
                sp140 = temp_t1;
                temp_fs1_2 = var_fs0 + D_800AB060;
                var_s2 += 1;
                temp_fv1_3 = 1.0f - (func_15047D60(temp_fs1_2) * spCC);
                temp_fa0_2 = sp11C * temp_fv1_3;
                sp140->unk0 = (s16) (s32) ((spDC + temp_fs3_2) - temp_fa0_2);
                temp_fa1_2 = sp120 * temp_fv1_3;
                sp140->unk2 = (s16) (s32) ((spE0 + temp_fs4) - temp_fa1_2);
                temp_ft4_2 = sp124 * temp_fv1_3;
                sp140->unk4 = (s16) (s32) ((spE4 + temp_fs5) - temp_ft4_2);
                temp_t1->unkC = 0xFFU;
                sp140->unkD = 0xFFU;
                sp140->unkE = 0xFFU;
                sp140->unkF = 0xFFU;
                sp140->unk8 = 0x7C0;
                temp_ft5_2 = var_fs2 + D_800AB064;
                temp_ft0_2 = (s32) temp_ft5_2;
                sp140->unkA = (s16) temp_ft0_2;
                temp_t9 = sp140 + 0x10;
                sp140 = temp_t9;
                sp140->unk10 = (s16) (s32) (spDC + temp_fs3_2 + temp_fa0_2);
                sp140->unk2 = (s16) (s32) (spE0 + temp_fs4 + temp_fa1_2);
                sp140->unk4 = (s16) (s32) (spE4 + temp_fs5 + temp_ft4_2);
                sp140->unkC = 0xFFU;
                sp140->unkD = 0xFFU;
                sp140->unkE = 0xFFU;
                temp_t9->unkF = 0xFFU;
                sp140->unk8 = 0;
                sp140->unkA = (s16) temp_ft0_2;
                sp140 += 0x10;
                var_s1->unk0 = 0x01004008;
                temp_s1 = var_s1 + 8;
                var_s1->unk4 = (void *) (sp140 - 0x40);
                temp_s1_2 = temp_s1 + 8;
                var_s1->unk8 = 0x05000204;
                temp_s1->unk4 = 0;
                temp_s1->unk8 = 0x05000406;
                temp_s1_2->unk4 = 0;
                var_s1 = temp_s1_2 + 8;
                var_fa1 = spE0 + temp_fs4;
                var_fs0 = temp_fs1_2;
                var_fs2 = temp_ft5_2;
                spDC += temp_fs3_2;
                spE0 = var_fa1;
                spE4 += temp_fs5;
                spD4 += D_800AB068;
            } while (var_s2 != 6);
        }
    }
    return var_s1;
}

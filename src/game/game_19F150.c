#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19F150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15171D4C
 * - func_151720C4
 * - func_151725FC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game19F150Object {
    u8 pad0[0x16];
    s16 field_16;
    u8 pad18[0x0E];
    s16 field_26;
    u8 pad28[0x0E];
    s16 field_36;
    u8 pad38[0x0E];
    s16 field_46;
    u8 pad48[8];
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u16 field_56;
    u8 field_58;
    s8 field_59;
} Game19F150Object;

Game19F150Object *func_15171CA0(s16 arg0, u16 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, s32 arg7) {
    Game19F150Object *var_v1;

    var_v1 = func_15167A68(arg5 == 0 ? 0xF : 0x43, arg7, 0x60, 1, arg6, 1);
    if (var_v1 == 0) {
        return 0;
    }
    var_v1->field_50 = arg0;
    var_v1->field_52 = 0;
    var_v1->field_54 = arg4;
    var_v1->field_56 = arg1;
    var_v1->field_58 = arg2;
    var_v1->field_59 = arg3;
    var_v1->field_16 = 0;
    var_v1->field_26 = 0;
    var_v1->field_36 = 0;
    var_v1->field_46 = 0;
    return var_v1;
}
typedef struct Game171D4CGeometry {
    u8 pad00[0x10];
    s16 values[0x1E];
} Game171D4CGeometry;

Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_15172B20(s32, f32, f32, f32, f32, s32, s32, u8);
extern u8 *effectTextureResources[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15171D4C CURRENT (3005) */
void func_15171D4C(f32 arg0, f32 arg1, f32 arg2, s16 arg3,
                    u16 arg4, u8 arg5, f32 arg6, s32 arg7,
                    s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                    u8 arg12, s32 arg13) {
    Game19F150Object *object;
    Game19F150Object *saved;
    Game171D4CGeometry *geometry;
    f32 radius;
    s16 y;
    s16 left;
    s16 right;
    s16 bottom;
    s16 top;
    s16 uv;
    u8 *descriptor;

    object = func_15171CA0(arg3, arg4, arg5, arg9, arg10, arg11,
                            arg12, arg13);
    if (object != 0) {
        if (!(arg9 & 2)) {
            saved = object;
            if (func_15172B20((s32)((u8 *)object + 0x10), arg0, arg1,
                              arg2, arg6, arg7, arg8,
                              *(u16 *)(effectTextureResources[object->field_58] + 6)) == 0) {
                effectNodeDestroy(saved);
            }
        } else {
            geometry = (Game171D4CGeometry *)object;
            radius = (f32)arg8;
            y = (s16)(s32)arg1;
            geometry->values[(0x42 - 0x10) / 2] = y;
            geometry->values[(0x32 - 0x10) / 2] = y;
            geometry->values[(0x22 - 0x10) / 2] = y;
            geometry->values[(0x12 - 0x10) / 2] = y;
            left = (s16)(s32)(arg0 - radius);
            geometry->values[(0x40 - 0x10) / 2] = left;
            geometry->values[(0x10 - 0x10) / 2] = left;
            right = (s16)(s32)(radius + arg0);
            bottom = (s16)(s32)(arg2 - radius);
            top = (s16)(s32)(radius + arg2);
            geometry->values[(0x48 - 0x10) / 2] = 0x2000;
            geometry->values[(0x30 - 0x10) / 2] = right;
            geometry->values[(0x20 - 0x10) / 2] = right;
            geometry->values[(0x18 - 0x10) / 2] =
                geometry->values[(0x48 - 0x10) / 2];
            geometry->values[(0x24 - 0x10) / 2] = bottom;
            geometry->values[(0x14 - 0x10) / 2] = bottom;
            geometry->values[(0x44 - 0x10) / 2] = top;
            geometry->values[(0x34 - 0x10) / 2] = top;
            descriptor = effectTextureResources[arg5];
            geometry->values[(0x2A - 0x10) / 2] = 0x2000;
            uv = (*(u16 *)(descriptor + 6) + 0x100) << 5;
            geometry->values[(0x38 - 0x10) / 2] = uv;
            geometry->values[(0x28 - 0x10) / 2] = uv;
            geometry->values[(0x1A - 0x10) / 2] =
                geometry->values[(0x2A - 0x10) / 2];
            descriptor = effectTextureResources[arg5];
            uv = (*(u16 *)(descriptor + 8) + 0x100) << 5;
            geometry->values[(0x4A - 0x10) / 2] = uv;
            geometry->values[(0x3A - 0x10) / 2] = uv;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15171D4C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_19F150/func_15171D4C.s")
Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_151725FC(s32, s32, f32, f32, f32, f32, s32, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1510E82C(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32);
extern f32 D_800A7154;
extern f32 D_800A7158;

void func_15171F04(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   s16 arg4, u16 arg5, u8 arg6, s32 arg7, s32 arg8,
                   s32 arg9, s32 arg10, u8 arg11, s32 arg12) {
    Game19F150Object *object;

    object = func_15171CA0(arg4, arg5, arg6, arg8, arg9, arg10,
                           (u8)arg11, arg12);
    if (object != 0) {
        if (func_151725FC((s32)((u8 *)object + 0x10), arg3, arg0, arg1,
                          arg2, 0.0f, arg7,
                          *(u16 *)((u8 *)effectTextureResources[object->field_58] + 6)) == 0) {
            effectNodeDestroy(object);
        }
    }
}
extern s32 frameTicks;

void func_15171FC0(Game19F150Object *arg0) {
    s16 temp_v0;
    s32 temp_v0_2;

    temp_v0 = arg0->field_50;
    if (temp_v0 < -1) {
        arg0->field_50 = temp_v0 + 1;
        if (arg0->field_50 == -1) {
            effectNodeDestroy(arg0);
        }
    } else {
        if (temp_v0 == 0) {
            arg0->field_50 = -3;
            return;
        }
        if (temp_v0 != -1) {
            if (!((u8) arg0->field_59 & 4)) {
                if (frameTicks < temp_v0) {
                    arg0->field_50 = temp_v0 - frameTicks;
                } else {
                    arg0->field_50 = 0;
                }
            }
            arg0->field_52 += arg0->field_54;
            temp_v0_2 = effectTextureResources[arg0->field_58][4];
            if (((s16) arg0->field_52 / 256) >= (s32) temp_v0_2) {
                if ((u8) arg0->field_59 & 4) {
                    arg0->field_50 = -3;
                    return;
                }
                arg0->field_52 = (temp_v0_2 << 8) - 0x100;
            }
        }
    }
}
typedef struct R5BCmd {
    u32 w0;
    u32 w1;
} R5BCmd;

R5BCmd *spriteLoadTexture(R5BCmd *, u8 *, s32, s32 *, s32, s32, s32, s32, s32);
R5BCmd *effectGfxSetOtherMode(R5BCmd *, s32, s32, s32 *);
extern s32 textureLutMode;
extern s32 D_800DD1B4;
extern s32 D_800DD1B8;
extern s16 effectCachedTextureMode;
extern s16 effectCachedPrimRed;
extern s16 effectCachedPrimGreen;
extern s16 effectCachedPrimBlue;
extern s16 effectCachedPrimAlpha;

R5BCmd *func_151720C4(R5BCmd *arg0, Game19F150Object *arg1, s32 arg2) {
    s32 mode2;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s32 cur;
    s32 sel;
    s32 sp98[7];
    u32 tex;
    s32 idx;
    s32 flag;
    u8 *entry;
    s32 sp84;
    s32 sp80;
    u32 word;

    flag = 1;
    if (arg1->field_50 >= 2) {
        entry = effectTextureResources[arg1->field_58];
        idx = arg1->field_52 >> 8;
        word = *(u32 *)entry;
        tex = word;
        if (word >= 0x10000000) {
            tex = ((u32 *)word)[idx];
            idx = 0;
        }
        if (tex != D_800DD1B4 || idx != D_800DD1B8) {
            arg0 = spriteLoadTexture(arg0, entry, arg1->field_52, sp98, 0, 0, 0, 2, 3);
            D_800DD1B4 = tex;
            D_800DD1B8 = idx;
        }
        cur = effectCachedTextureMode & 0xF;
        sel = effectCachedTextureMode & 0xF0;
        if (!((u8)arg1->field_59 & 1)) {
            idx = 1;
        } else {
            idx = 2;
        }
        if (entry[0xA] == 5) {
            idx += 2;
        }
        if (cur != idx) {
            cur = idx;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            flag = 0;
            switch (idx) {
            case 1:
                sp84 = 0;
                sp80 = 0x504DD8;
                break;
            case 2:
                sp84 = 0;
                sp80 = 0x504B50;
                break;
            case 3:
                sp84 = 0x100000;
                sp80 = 0x0C184DD8;
                break;
            case 4:
                sp84 = 0x100000;
                sp80 = 0x0C184B50;
                break;
            }
            { R5BCmd *c = arg0++; c->w0 = 0xE2001E01; c->w1 = 0; }
            { R5BCmd *c = arg0++; c->w0 = 0xD9EEFFFF; c->w1 = 0; }
        }
        arg0 = effectGfxSetOtherMode(arg0, sp84 | 0x80000 | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x30, sp80, &flag);
        if (!((u8)arg1->field_59 & 8)) {
            if (entry[0xA] == 0) {
                if (arg1->field_56 != 0) {
                    mode2 = 0x10;
                } else {
                    mode2 = 0x20;
                }
            } else if (entry[0xA] == 5) {
                if (arg1->field_56 != 0) {
                    mode2 = 0x60;
                } else {
                    mode2 = 0x50;
                }
            } else {
                mode2 = 0x30;
            }
        } else {
            mode2 = 0x40;
        }
        if (sel != mode2) {
            sel = mode2;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            switch (mode2) {
            case 0x10:
                { R5BCmd *c = arg0++; c->w0 = 0xFC30B261; c->w1 = 0xFF67FFFF; }
                break;
            case 0x20:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFB3FF; c->w1 = 0xFF64FE7F; }
                break;
            case 0x30:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFF97FF; c->w1 = 0xFF2DFEFF; }
                break;
            case 0x40:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFFFFF; c->w1 = 0xFFFCF279; }
                break;
            case 0x50:
                { R5BCmd *c = arg0++; c->w0 = 0xFCFFB5FF; c->w1 = 0xFFFCFE38; }
                break;
            case 0x60:
                { R5BCmd *c = arg0++; c->w0 = 0xFC30B5FF; c->w1 = 0xFFFFFE38; }
                break;
            }
        }
        effectCachedTextureMode = cur | sel;
        r = (arg1->field_56 >> 8) & 0xF8;
        g = (arg1->field_56 >> 3) & 0xF8;
        b = (arg1->field_56 << 2) & 0xF8;
        if (arg1->field_50 >= 0x1A) {
            a = 0xFF;
        } else {
            a = arg1->field_50 * 10;
        }
        if (r != effectCachedPrimRed || g != effectCachedPrimGreen || b != effectCachedPrimBlue || a != effectCachedPrimAlpha) {
            effectCachedPrimRed = r;
            effectCachedPrimGreen = g;
            effectCachedPrimBlue = b;
            effectCachedPrimAlpha = a;
            if (flag != 0) {
                { R5BCmd *c = arg0++; c->w0 = 0xE7000000; c->w1 = 0; }
            }
            { R5BCmd *c = arg0++; c->w0 = 0xFA000100; c->w1 = ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF); }
        }
        { R5BCmd *c = arg0++; c->w0 = 0x01004008; c->w1 = (u32)((u8 *)arg1 + 0x10); }
        { R5BCmd *c = arg0++; c->w0 = 0x05000204; c->w1 = 0; }
        { R5BCmd *c = arg0++; c->w0 = 0x05000406; c->w1 = 0; }
    }
    return arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_19F150/func_151725FC.s")
s32 func_15172B20(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, u8 arg7) {
    f32 scale;
    f32 sp50;
    f32 cosv;
    s32 sp48;
    f32 sp44;
    s32 sp40;
    f32 angle;

    angle = (arg4 - 90.0f) * D_800A7154;
    sp50 = func_15047C00(angle);
    cosv = func_15047D60(angle);
    scale = (f32)arg5;
    arg1 += scale * cosv;
    arg3 += scale * sp50;
    func_1510E82C((s32)&sp40, 0, (s32)&sp44, 0, (s32)&sp48, 0,
                  arg1, arg2, arg3, arg2, 0, 0);
    if (sp40 == 0) {
        return 0;
    }
    if (sp44 == D_800A7158) {
        return 0;
    }
    return func_151725FC(arg0, sp40, arg1, sp44, arg3, arg4, arg6, arg7);
}

// func_15168118 (src/game/game_1944C0.c): stage 3: full=174 text=166 reloc=0 shape=60; same insn count (337) and all named-local offsets match target (locals struct 0x80, block-scoped renderMode/combineMode u8 at 0x57/0x56 in the 0x100 arm = Q1650 b-delay fix, type block-scoped in else arm), but frame 0xA0 vs 0xA8 (2 bottom temp words missing: cfe/uopt temps). Remaining: target hoists 0x10000000 into v1 at entry + one code-free ring burn before changed=1 (ring t3 vs t2), view reloaded into a2 (mine a0), part-2 base/scaleX regs (target v0/a0), texture in a1 for the color compares, ring offsets. Fixed so far: index-form presets word0|word1 (gives or word1,word0), inline D_800D2C9C|0x2000|0xC00|0x80|0x20 args (direct a1), prim color u8 locals (v0/v1/t0 colouring), (D3HTexture*) compares var-first. Needs func_15168118 returning s32 (caller game_1A5C00 prototype).
typedef struct D3HTexture {
    s32 *frames;
    u8 pad4[6];
    u8 type;
} D3HTexture;

typedef struct D3HRenderObj {
    u8 pad0[0x10];
    D3HTexture *texture;
    u32 renderMode;
    s32 yawOffset;
    s16 frame;
    u8 pad1E[2];
    s16 values[3];
    u8 pad26[0xE];
    s16 scaleX;
    s16 scaleY;
    u8 pad38[4];
    u8 primRed, primGreen, primBlue, primAlpha;
    u8 envRed, envGreen, envBlue;
    u8 pad43;
    u16 flags;
} D3HRenderObj;

typedef struct D3HRenderLocals {
    s32 mode;
    u8 pad4[7];
    u8 changed;
    u8 padC[8];
    s16 values[5];
    u8 pad1E[3];
    u8 flags;
} D3HRenderLocals;

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 *func_15142B7C(s32 *, s32, s32);
s32 *func_1513F4E4(s32 *, u8, u8 *);
void *func_15142CF0(void *, s32, s32, s32, s32, s32, s32, u8 *);
void *func_15142C10(void *, s32, s32, s32, s32, u8 *);
extern s32 D_800D2C9C;
extern f32 D_800A6CA0;
extern f32 D_800A6CA4;
extern u8 D_800907FC[];
extern u8 D_8009053C[];

s32 func_15168118(s32 gdl, D3HRenderObj *obj, s16 view) {
    D3HTexture *texture;
    D3HRenderLocals locals;
    s32 *frames;
    s32 frameData;
    s32 value;
    f32 angle;
    struct108 *camera;
    s32 base;
    s32 red, green, blue;
    u8 primRed, primGreen, primBlue, primAlpha;

    locals.flags = 0;
    if (obj->flags & 4) {
        locals.flags = 1;
    }
    if (obj->flags & 8) {
        locals.flags |= 2;
    }
    locals.changed = 1;
    texture = obj->texture;
    frames = texture->frames;
    if (frames < (s32 *)0x10000000) {
        frameData = (s32)frames;
    } else {
        frameData = frames[obj->frame >> 8];
    }
    gdl = func_15142E24(gdl, (s32)texture, obj->frame << 8, 2, 0x100, 0x100, frameData, 5,
                        (s32)locals.values, &locals.changed, 3);
    locals.values[0] = obj->values[0];
    locals.values[1] = obj->values[1];
    locals.values[2] = obj->values[2];
    value = obj->scaleX;
    if (value < 0) {
        angle = fabsf(cameras[view].viewYawDegrees + (f32)(obj->yawOffset & 0xFF) * 1.40625f);
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle >= 180.0f) {
            angle -= 180.0f;
        }
        if (angle >= 90.0f) {
            angle = 180.0f - angle;
        }
        value = (f32)value * angle * D_800A6CA0;
        if (value < 0x400) {
            value = 0x400;
        }
    }
    locals.values[3] = value;
    value = obj->scaleY;
    if (value < 0) {
        camera = &cameras[view];
        base = (obj->scaleX < 0) ? 0 : obj->scaleX;
        value = fabsf(camera->unk388) * (f32)(base + value) * D_800A6CA4 - (f32)value;
    }
    locals.values[4] = value;
    if (obj->flags & 0x100) {
        u8 preset;
        u8 combineMode;

        preset = obj->renderMode;
        combineMode = (obj->renderMode & 0xFFFF0000) >> 16;
        gdl = (s32)func_15142B7C((s32 *)gdl, 5, 0);
        gdl = (s32)func_1513F4E4((s32 *)gdl, combineMode, &locals.changed);
        gdl = (s32)func_15142FBC((void *)gdl, ((obj->flags & 0x200) ? 0x100000 : 0) | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                 renderModePresets[preset].word0 | renderModePresets[preset].word1 | 4, &locals.changed);
    } else {
        u8 type;

        type = obj->texture->type;
        if (type != 5) {
            gdl = (s32)func_1513F4E4((s32 *)gdl, 0xD, &locals.changed);
            gdl = (s32)func_15142FBC((void *)gdl, D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[3].word0 | renderModePresets[3].word1 | 4, &locals.changed);
        } else if (type == 3) {
            gdl = (s32)func_1513F4E4((s32 *)gdl, 0xE, &locals.changed);
            gdl = (s32)func_15142FBC((void *)gdl, D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[3].word0 | renderModePresets[3].word1 | 4, &locals.changed);
        } else if (obj->flags & 0x10) {
            gdl = (s32)func_1513F4E4((s32 *)gdl, 0xD, &locals.changed);
            gdl = (s32)func_15142FBC((void *)gdl, D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[18].word0 | renderModePresets[18].word1 | 4, &locals.changed);
        } else {
            gdl = (s32)func_1513F4E4((s32 *)gdl, 0xF, &locals.changed);
            gdl = (s32)func_15142FBC((void *)gdl, D_800D2C9C | 0x100000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                     renderModePresets[17].word0 | renderModePresets[17].word1 | 4, &locals.changed);
        }
    }
    primRed = obj->primRed;
    primGreen = obj->primGreen;
    primBlue = obj->primBlue;
    primAlpha = obj->primAlpha;
    gdl = (s32)func_15142CF0((void *)gdl, 1, 0, primRed, primGreen, primBlue, primAlpha, &locals.changed);
    if (obj->flags & 1) {
        red = obj->envRed;
        green = obj->envGreen;
        blue = obj->envBlue;
    } else if (obj->texture == (D3HTexture *)D_800907FC) {
        red = 0x80;
        green = 0x80;
        blue = 0xFF;
    } else if (obj->texture == (D3HTexture *)D_8009053C) {
        red = 0xFF;
        green = 0xFF;
        blue = 0xFF;
    } else {
        red = 0;
        green = 0;
        blue = 0;
    }
    return (s32)func_15095760(func_15142C10((void *)gdl, red, green, blue, 0, &locals.changed), locals.values);
}

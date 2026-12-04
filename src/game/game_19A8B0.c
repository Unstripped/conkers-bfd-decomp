#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19A8B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1516D738
 * - func_1516DB90
 * - func_151700D8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game19A8B0Link {
    u8 pad0[4];
    s16 status;
} Game19A8B0Link;

typedef struct Game19A8B0Motion {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 velocityY;
    u8 pad1A[5];
    u8 alpha;
    u8 pad20[3];
    u8 kind;
    u8 active;
    u8 yFraction;
    s8 velocityXHigh;
    u8 velocityXLow;
    s8 velocityZHigh;
    u8 velocityZLow;
    u8 xFraction;
    u8 zFraction;
    u8 sizeHigh;
    u8 sizeLow;
    u8 pad2E[2];
    struct Game19A8B0Link *link;
} Game19A8B0Motion;

void func_1516D99C(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, s16, s16, s16, s16, u16, u8, u8, u8, u8, s16, u16, u16, u8, u8, u8, u8, u8, s32, u8, u8, u8, s32);

void func_1516D4E8(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, s16 arg23, s16 arg24, u8 arg25, s16 arg26, s32 arg27, s32 arg28, u8 arg29, s32 arg30);

s32 func_151EF610();

extern u8 frameSteps;
extern u8 D_800DD2A0[4];
extern u8 D_800DD2A1;
extern u8 D_800DD2A2;
extern u8 D_800DD2A3;

void func_1516D400(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 4; i++) {
        if (D_800DD2A0[i] < 0xFF) {
            v = D_800DD2A0[i] + frameSteps;
            if (v >= 0x100) {
                v = 0xFF;
            }
            D_800DD2A0[i] = v;
        }
    }
}

void *triggerVolumeCreate(s32, void *, s32, s32, s32, s32, s32, s32, s32);

void func_1516D4E8(s16 x, s16 y, s16 z, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 alpha, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 velocityXHigh, u8 velocityXLow, u8 velocityZHigh, u8 velocityZLow, u8 xFraction, u8 zFraction, u8 sizeHigh, u8 sizeLow, u8 arg21, u8 arg22, s16 scaleX, s16 scaleY, u8 active, s16 velocityY, s32 arg27, s32 arg28, u8 arg29, s32 row) {
    Game19A8B0Motion *result;
    s32 kind;

    kind = arg27 ? 0x67 : 0x12;
    result = func_15167A68(kind, row, 0x34, 0, arg29, 1);
    if (result != 0) {
        result->x = x;
        result->y = y;
        result->z = z;
        result->pad1A[0] = arg3;
        result->pad1A[1] = arg4;
        result->pad1A[2] = arg5;
        result->pad1A[3] = arg6;
        result->pad1A[4] = arg7;
        result->alpha = alpha;
        result->pad20[0] = arg9;
        result->pad20[1] = arg10;
        result->pad20[2] = arg11;
        result->kind = arg12;
        result->scaleX = scaleX;
        result->scaleY = scaleY;
        result->active = active;
        result->velocityY = velocityY;
        result->yFraction = 0;
        result->velocityXHigh = velocityXHigh;
        result->velocityXLow = velocityXLow;
        result->velocityZHigh = velocityZHigh;
        result->velocityZLow = velocityZLow;
        result->xFraction = xFraction;
        result->zFraction = zFraction;
        result->sizeHigh = sizeHigh;
        result->sizeLow = sizeLow;
        result->pad2E[0] = arg21;
        result->pad2E[1] = arg22;
        if (arg28 != 0) {
            result->link = triggerVolumeCreate(-1, 0, arg28, 0x14, 0x14, 0x14, 0, (s32)&result->x, (s32)&result->scaleX);
            return;
        }
        result->link = 0;
    }
}

extern s32 frameTicks;
extern s32 (*D_8008CBA0[])(Game19A8B0Motion *);

void func_1516D678(Game19A8B0Motion *arg0) {
    s32 value;
    Game19A8B0Link *link;

    value = arg0->active;
    if (value != 0) {
        value -= frameTicks;
        if (value < 0) {
            value = 0;
        }
        arg0->active = value;
    }
    if (D_8008CBA0[arg0->kind](arg0) == 1) {
        link = arg0->link;
        if (link != 0) {
            link->status = 0;
        }
        effectNodeDestroy(arg0);
        return;
    }
    value = arg0->y;
    value <<= 8;
    value += arg0->yFraction;
    value += arg0->velocityY * frameTicks;
    arg0->y = value >> 8;
    value = (u8)value;
    arg0->yFraction = value;
}
typedef struct Game19A8B0Resource {
    u8 pad0[0xA];
    u8 type;
} Game19A8B0Resource;

typedef struct Game19A8B0Command {
    u32 word0;
    u32 word1;
} Game19A8B0Command;

typedef struct Game19A8B0Sprite {
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 padB[2];
    u8 flags;
} Game19A8B0Sprite;

extern Game19A8B0Resource *effectTextureResources[];
extern s32 textureLutMode;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern s8 D_800D2DAB;
extern s16 effectCachedTextureMode;
extern s16 effectCachedEnvRed;
extern s16 effectCachedEnvGreen;
extern s16 effectCachedEnvBlue;
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void *effectGfxSetOtherMode(void *, s32, s32, u8 *);
void *spriteDrawWorld(void *, Game19A8B0Sprite *, u8, u8);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#if 0 /* CONKER_DEFERRED_CANDIDATE func_1516D738 CURRENT (2078) */
Game19A8B0Command *func_1516D738(Game19A8B0Command *arg0, Game19A8B0Motion *arg1, s32 arg2) {
    struct {
        s32 renderFlags;
        u8 pad4[0x18];
        s32 sync;
        Game19A8B0Resource *resource;
        u8 pad24[4];
        Game19A8B0Sprite sprite;
        u8 pad36[6];
    } local;
    s16 mode;
    u8 red;
    u8 green;
    u8 blue;

    local.sync = 0;
    D_800D2DAB = 0;
    local.resource = effectTextureResources[arg1->pad1A[0]];
    arg0 = (Game19A8B0Command *)effectGfxSetTexture((s32)arg0, (s32)local.resource, arg1->pad1A[1] << 8,
        2, 0x100, 0x100, 0, 6, (s32)&local.sprite, (u8 *)&local.sync, 3);
    mode = local.resource->type == 5 ? 2 : 1;
    if (mode != effectCachedTextureMode) {
        if (local.sync == 0) {
            { Game19A8B0Command *command = arg0++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
            local.sync = 1;
        }
        effectCachedTextureMode = mode;
        if (mode == 1) {
            local.renderFlags = 0;
            { Game19A8B0Command *command = arg0++; command->word0 = 0xFC30B261; command->word1 = 0x5566FF7F; }
        } else {
            local.renderFlags = 0x100000;
            { Game19A8B0Command *command = arg0++; command->word0 = 0xFC30B5FF; command->word1 = 0x5FFEFE38; }
        }
    }
    arg0 = effectGfxSetOtherMode(arg0, local.renderFlags | textureLutMode | 0x2C00, 0x5049DC, (u8 *)&local.sync);
    local.sprite.x = arg1->x;
    local.sprite.y = arg1->y;
    local.sprite.z = arg1->z;
    local.sprite.scaleX = arg1->scaleX;
    local.sprite.scaleY = arg1->scaleY;
    local.sprite.alpha = arg1->alpha;
    local.sprite.flags = 0;
    D_800D2DA8 = arg1->pad1A[2];
    D_800D2DA9 = arg1->pad1A[3];
    D_800D2DAA = arg1->pad1A[4];
    red = arg1->pad20[0];
    green = arg1->pad20[1];
    blue = arg1->pad20[2];
    if (red != effectCachedEnvRed || green != effectCachedEnvGreen || blue != effectCachedEnvBlue) {
        effectCachedEnvRed = red;
        effectCachedEnvGreen = green;
        effectCachedEnvBlue = blue;
        if (local.sync == 0) {
            { Game19A8B0Command *command = arg0++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
        }
        { Game19A8B0Command *command = arg0++; command->word0 = 0xFB000000; command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(0, 0, 8); }
    }
    return spriteDrawWorld(arg0, &local.sprite, green, blue);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1516D738 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_19A8B0/func_1516D738.s")

typedef struct Game19A8B0Emitter {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 scaleTargetX;
    s16 scaleTargetY;
    s16 angle;
    u16 spread;
    u16 timer;
    u16 flags;
    u8 data[0x25];
    u8 pad49[3];
} Game19A8B0Emitter;

void func_1516D99C(s16 x, s16 y, s16 z, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, u8 arg23, u8 arg24, u8 arg25, u8 arg26, s16 scaleX, s16 scaleY, s16 scaleTargetX, s16 scaleTargetY, u16 arg31, u8 arg32, u8 arg33, u8 arg34, u8 arg35, s16 angle, u16 spread, u16 flags, u8 arg39, u8 arg40, u8 arg41, u8 arg42, u8 arg43, s32 arg44, u8 arg45, u8 arg46, u8 arg47, s32 row) {
    s32 var_a0;
    u16 timer;
    Game19A8B0Emitter *temp_v0;

    if (arg44 != 0) {
        var_a0 = 0x66;
    } else {
        var_a0 = 0x11;
    }
    temp_v0 = func_15167A68(var_a0, row, 0x4C, 0, arg47, 1U);
    if (temp_v0 != 0) {
        temp_v0->x = x;
        temp_v0->y = y;
        temp_v0->z = z;
        temp_v0->scaleX = scaleX;
        temp_v0->scaleY = scaleY;
        temp_v0->scaleTargetX = scaleTargetX;
        temp_v0->scaleTargetY = scaleTargetY;
        temp_v0->data[0x0] = arg3;
        temp_v0->data[0x1] = arg4;
        temp_v0->data[0x2] = arg5;
        temp_v0->data[0x3] = arg6;
        temp_v0->data[0x4] = arg7;
        temp_v0->data[0x6] = arg9;
        temp_v0->data[0x7] = arg10;
        temp_v0->data[0x8] = arg11;
        temp_v0->data[0x5] = arg8;
        temp_v0->data[0x9] = arg12;
        temp_v0->data[0xA] = arg13;
        temp_v0->data[0xB] = arg14;
        temp_v0->data[0xC] = arg15;
        temp_v0->data[0xD] = arg16;
        temp_v0->data[0xE] = arg17;
        temp_v0->data[0xF] = arg18;
        temp_v0->data[0x10] = arg19;
        temp_v0->data[0x11] = arg20;
        temp_v0->data[0x12] = arg21;
        temp_v0->data[0x13] = arg22;
        temp_v0->data[0x14] = arg23;
        temp_v0->data[0x15] = arg24;
        temp_v0->data[0x16] = arg25;
        timer = arg31;
        temp_v0->data[0x17] = arg26;
        temp_v0->timer = timer;
        temp_v0->data[0x18] = timer;
        temp_v0->data[0x19] = arg32;
        temp_v0->data[0x1A] = arg33;
        temp_v0->data[0x1B] = arg34;
        temp_v0->data[0x1C] = arg35;
        temp_v0->angle = angle;
        temp_v0->spread = spread;
        temp_v0->flags = flags;
        temp_v0->data[0x1D] = arg39;
        temp_v0->data[0x1E] = 0;
        temp_v0->data[0x1F] = arg40;
        if ((arg44 != 0) && (arg41 >= 4)) {
            arg41 = 3;
        }
        temp_v0->data[0x20] = arg41;
        temp_v0->data[0x21] = arg42;
        temp_v0->data[0x22] = arg43;
        temp_v0->data[0x23] = arg45;
        temp_v0->data[0x24] = arg46;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_19A8B0/func_1516DB90.s")
void func_1516E778(u32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    func_1516D99C(arg0 >> 16, arg0 & 0xFFFF, 0, arg2,
        0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0,
        8, 8, 1, 0, 0, 0, 0, 0x155, 0x155, 0x155, 0x155, arg1,
        0x1E, 0, 0xFF, 0x28, 0x168, 0x18, 0x21, 4, 0, 1,
        0, 0, 0, 0, 0, arg3, arg4);
}
extern u8 D_800A6E00[];
extern u8 D_800A6E0C[];

s32 func_1516E8CC(Game19A8B0Motion *arg0) {
    s32 value;
    s32 progress;
    s32 index;
    u8 *threshold;
    u8 *color;
    void *cursor;
    f32 amount;
    f32 remaining;

    cursor = arg0; // FAKE: cursor starts as arg0 and is reused as the colour row pointer; the loop bound reads velocityXHigh through it
    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value != 0xFF) {
            value += frameTicks << 5;
            if (value >= 0x100) {
                value = 0xFF;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= frameTicks * 0x10;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    value = arg0->scaleX;
    value += frameTicks * 0xA;
    arg0->scaleY = value;
    arg0->scaleX = value;
    progress = arg0->active;
    if (arg0->active == 0) {
        progress = arg0->active + (arg0->alpha >> 5);
    } else {
        progress += 8;
    }
    index = (u8)arg0->velocityXHigh;
    if (index < (u8)arg0->velocityXHigh + 8) {
        threshold = D_800A6E00 + index;
        do {
            if (progress >= *threshold) {
                amount = (f32)(progress - *threshold) / (f32)(threshold[-1] - *threshold);
                cursor = D_800A6E0C + index * 3;
                color = cursor;
                remaining = 1.0f - amount;
                arg0->pad1A[2] = (u32)((f32)(u32)color[0] * remaining + (f32)(u32)color[-3] * amount);
                arg0->pad1A[3] = (u32)((f32)(u32)color[1] * remaining + (f32)(u32)color[-2] * amount);
                arg0->pad1A[4] = (u32)((f32)(u32)color[2] * remaining + (f32)(u32)color[-1] * amount);
                break;
            }
            index++;
            threshold++;
        } while (index < (u8)((Game19A8B0Motion *)cursor)->velocityXHigh + 8);
    }
    return 0;
}

void func_1516ECA4(void) {
}




s32 func_1516ECAC(Game19A8B0Motion *arg0) {
    s32 size;
    s32 product;
    s32 var_v1;

    var_v1 = arg0->alpha;
    if (arg0->active != 0) {
        if (var_v1 != 0xFF) {
            var_v1 += frameTicks << 7;
            if ((s32) var_v1 >= 0x100) {
                var_v1 = 0xFF;
            }
            arg0->alpha = var_v1;
        }
    } else if (var_v1 != 0) {
        var_v1 -= frameTicks * (u8)arg0->velocityXHigh;
        if ((s32) var_v1 < 0) {
            var_v1 = 0;
        }
        arg0->alpha = var_v1;
    }
    if ((arg0->active == 0) && (var_v1 == 0)) {
        return 1;
    }
    size = (arg0->sizeHigh << 8) | arg0->sizeLow;
    product = size * var_v1;
    arg0->scaleY = product >> 7;
    arg0->scaleX = product >> 7;
    return 0;
}
extern u8 D_800CC2D4[];

void func_1516ED68(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    s32 state;

    state = *(u8 *)((u32)D_800CC2D4 + (u32)arg0 * 0x32CU);
    if (state != 0x3A) {
        return;
    }
    func_1516D99C(5, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 8,
        0, 0, 0, 0, 0, 0, 0, 0x124, 0x124, 0, 0, arg1,
        0, 0, arg0, 0xC, 0, 0, 0x81, 2, 0, 1,
        0, 0, 0, 5, 0, arg2, arg3);
}
void func_1516EED4(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    if (arg0 < 4 && D_800DD2A0[arg0] >= arg1) {
        D_800DD2A0[arg0] = 0;
        func_1516D99C(0, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
            0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0, 0, 0x1E,
            0, 0, arg0, 0x14, 0, 0, 0x81, 8, 0, 1,
            0, 0, 0, 0xC, 0, arg2, arg3);
    }
}
typedef struct Game19A8B0Table {
    u8 value[11];
} Game19A8B0Table;

extern const Game19A8B0Table D_8008CBC4;
extern const Game19A8B0Table D_8008CBD0;
extern const Game19A8B0Table D_8008CBDC;
extern const Game19A8B0Table D_8008CBE8;
void motionVelocityXZDamp(s32, s32);

s32 func_1516F024(Game19A8B0Motion *arg0) {
    s32 pad[2];
    s32 alpha;
    s32 limit;
    s32 mode;
    Game19A8B0Table damping;
    Game19A8B0Table growth;
    Game19A8B0Table maximum;
    Game19A8B0Table fade;
    s32 size;

    damping = D_8008CBC4;
    growth = D_8008CBD0;
    maximum = D_8008CBDC;
    fade = D_8008CBE8;
    mode = arg0->sizeHigh;
    alpha = arg0->alpha;
    if (arg0->active != 0) {
        limit = maximum.value[mode];
        if (alpha != limit) {
            alpha += frameTicks * 0x10;
            if (limit < alpha) {
                alpha = limit;
            }
            arg0->alpha = alpha;
        }
    } else if (alpha != 0) {
        alpha -= frameTicks * fade.value[mode];
        if (alpha < 0) {
            alpha = 0;
        }
        arg0->alpha = alpha;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    size = arg0->scaleX;
    size += frameTicks * growth.value[mode];
    arg0->scaleY = size;
    arg0->scaleX = size;
    if (mode == 3) {
        arg0->velocityY = 0x64;
    }
    motionVelocityXZDamp((s32)arg0, damping.value[mode]);
    return 0;
}

void func_1516F1C0(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    func_1516D99C(2, 0, 0, 0x2D, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        0xA, 0xA, arg0, 0x3C, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 4, 2, arg2, arg3);
}
void func_1516F2F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    func_1516D99C(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        4, 4, arg0, 0x10, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 1, 0, arg4, arg5);
    func_1516D99C(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 3,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, 7,
        4, 4, arg0, arg2, 0, 0, 0x81, 5, 0, 1,
        0, 0, 0, 1, arg3, arg4, arg5);
}
extern u8 D_1000EBC4;

void func_1516F548(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, u8 arg15, s32 arg16) {
    func_1516D99C(arg0, arg1, arg2, 0xD, 0, 0x67, 0x17, 0xD,
        0, 0, 0x12, 0, 2, arg4, 0, arg6, 0, 0, 0, arg10,
        0, 0, 0, 0, 0, 0, 0, (arg7 << 12) / 4096, (arg7 << 12) / 4096,
        (arg8 << 12) / 4096, (arg8 << 12) / 4096,
        arg3, arg9, 0x14, 0xFF, 0x10, arg5, 0xC8, 1, 0, 0, 1,
        0, 0, 0, 0, 0, arg15, arg16);
    func_1516D99C(arg0, arg1, arg2, 0xD, 0, 0x67, 0x17, 0xD,
        0, 0, 0x12, 0, 2, arg4, 0, arg6, 0, 0, 0, arg11,
        0, 0, 0, 0, 0, 0, 0, (arg7 << 12) / 4096, (arg7 << 12) / 4096,
        (arg8 << 12) / 4096, (arg8 << 12) / 4096,
        arg3, arg9, 0x14, 0xFF, 0x10, arg5, 0xC8, 1, 6, 0, 1,
        0, 0, 0, 0, 0, arg15, arg16);
    func_1000FA64(7, arg0, arg1, arg2, 0x36B0, 0x3E8, 0x64, &D_1000EBC4, arg3, 0, 0, 0);
}




void func_1516F864(Game19A8B0Motion *arg0) {
    s32 x;
    s32 velocity;
    s32 z;

    x = arg0->x;
    x <<= 8;
    x += arg0->xFraction;
    velocity = arg0->velocityXHigh;
    velocity <<= 8;
    velocity += arg0->velocityXLow;
    x += velocity * frameTicks;
    arg0->x = x >> 8;
    x = (u8)x;
    arg0->xFraction = x;
    z = arg0->z;
    z <<= 8;
    z += arg0->zFraction;
    velocity = arg0->velocityZHigh;
    velocity <<= 8;
    velocity += arg0->velocityZLow;
    z += velocity * frameTicks;
    arg0->z = z >> 8;
    z = (u8)z;
    arg0->zFraction = z;
}

void motionVelocityXDamp(Game19A8B0Motion *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = arg0->velocityXHigh;
    temp_v0 <<= 8;
    temp_v0 += arg0->velocityXLow;
    temp_v0 *= arg1;
    temp_v0 >>= 8;
    arg0->velocityXHigh = temp_v0 >> 8;
    temp_v0 = (u8)temp_v0;
    arg0->velocityXLow = temp_v0;
}
void motionVelocityZDamp(Game19A8B0Motion *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = arg0->velocityZHigh;
    temp_v0 <<= 8;
    temp_v0 += arg0->velocityZLow;
    temp_v0 *= arg1;
    temp_v0 >>= 8;
    arg0->velocityZHigh = temp_v0 >> 8;
    temp_v0 = (u8)temp_v0;
    arg0->velocityZLow = temp_v0;
}
void motionVelocityXZDamp(s32 arg0, s32 arg1) {
    motionVelocityXDamp((Game19A8B0Motion *)arg0, arg1);
    motionVelocityZDamp((Game19A8B0Motion *)arg0, arg1);
}
void func_1516F984(Game19A8B0Motion *arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_v0;

    motionVelocityXZDamp((s32)arg0, arg1);
    temp_t6 = arg1;
    temp_v0 = arg0->velocityY;
    temp_v0 = (temp_v0 * temp_t6) >> 8;
    arg0->velocityY = temp_v0;
}
s32 func_1516F9C4(Game19A8B0Motion *arg0) {
    s32 alpha;
    s32 scale;

    alpha = arg0->alpha;
    if (arg0->active != 0) {
        if (alpha != 0xFF) {
            alpha += frameTicks * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            arg0->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= frameTicks * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            arg0->alpha = alpha;
        }
        scale = alpha << 9;
        arg0->scaleY = scale >> 8;
        arg0->scaleX = scale >> 8;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    func_1516F984(arg0, 0xF0);
    return 0;
}
void func_1516FA88(s16 arg0, s16 arg1, s16 arg2, s32 arg3, u8 arg4, s32 arg5) {
    func_1516D99C(arg0, arg1, arg2, 0x1B, 0, 0xFF, 0xFF, 0xFF,
        0, 0xFF, 0xFF, 0xFF, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0x400, 0x400, 0, 0, 2,
        0, 0, 0xFF, 0xF, 0, 0, 9, 0, 0xFF, 0xA, 0x5A,
        5, arg3, 0, 0, arg4, arg5);
}
typedef struct Game19A8B0Color {
    u8 pad0[0x14];
    s16 scaleX;
    s16 scaleY;
    u8 pad18[4];
    u8 red, green, blue, alpha;
    u8 pad20[4];
    u8 active;
    u8 pad25;
    u8 fromRed, fromGreen, fromBlue;
    u8 toRed, toGreen, toBlue;
    u8 phase;
    s8 scaleXStep, scaleYStep;
    u8 fadeShift;
} Game19A8B0Color;

s32 func_1516FBCC(Game19A8B0Color *arg0) {
    s32 value;
    s16 scale;
    s32 color;
    s32 target;

    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value != 0xFF) {
            value += frameTicks * 0x10;
            if (value >= 0x100) {
                value = 0xFF;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= frameTicks << arg0->fadeShift;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    value = arg0->scaleXStep;
    value *= frameTicks;
    arg0->scaleX += value;
    value = arg0->scaleYStep;
    value *= frameTicks;
    scale = arg0->scaleX;
    arg0->scaleY += value;
    if (scale <= 0 || scale <= 0) { // FAKE: duplicated scale <= 0 test (a second compare of the same register); one test gives fdiff 1
        arg0->scaleY = 0;
        arg0->scaleX = arg0->scaleY;
        return 1;
    }
    value = arg0->phase;
    value += frameTicks;
    if (value >= 0x80) {
        value = 0x7F;
    }
    color = arg0->fromRed;
    arg0->phase = value;
    value *= 2;
    target = arg0->toRed;
    arg0->red = (((target - color) * value) >> 8) + color;
    color = arg0->fromGreen;
    target = arg0->toGreen;
    arg0->green = (((target - color) * value) >> 8) + color;
    color = arg0->fromBlue;
    target = arg0->toBlue;
    arg0->blue = (((target - color) * value) >> 8) + color;
    return 0;
}
s32 func_1516FD50(Game19A8B0Motion *arg0) {
    s32 alpha;
    s32 scale;

    alpha = arg0->alpha;
    if (arg0->active != 0) {
        if (alpha != 0xFF) {
            alpha += frameTicks * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            arg0->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= frameTicks * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            arg0->alpha = alpha;
        }
        scale = alpha << 9;
        arg0->scaleY = scale >> 8;
        arg0->scaleX = scale >> 8;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    arg0->velocityY += (s8)arg0->sizeHigh;
    return 0;
}
extern u8 actors[];

void func_1516FE1C(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    s32 kind;
    s16 upper;
    s16 lower;
    s32 mode;
    s32 flags;
    s32 index;
    s32 *actor;

    actor = (s32 *)(arg0 * 0x32C + actors);
    flags = 0;
    index = 0;
    if (*actor == 1) {
        upper = 4;
        lower = 0;
        kind = 0x19;
        mode = 1;
    } else {
        upper = (s32)(actor + 5) >> 16;
        lower = (s32)(actor + 5) & 0xFFFF;
        arg0 = 0xFF; // FAKE: parameter reused for the 0xFF argument of the else branch; a separate local gives fdiff 1
        mode = 0x21;
    }
    do {
        if (index == 1) {
            kind = 0x1B;
            flags = 8;
        }
        func_1516D99C(upper, lower, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0xAA, 0xAA, 0xAA, 0xAA, arg1, 0x1E, 0,
            arg0, 0x1E, 0x168, 0x18, mode, 4,
            0, 1, 0, 0, 0, kind, 0, arg2, arg3);
        index++;
    } while (index != 2);
}

void func_15170034(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 mask;
    f32 other;
    f32 sine;
    f32 cosine;
    s32 angle;

    mask = (arg0 & 0x40) ? 0x3F : 0x7F;
    angle = randomU32() & mask;
    *arg2 = func_150489B0(angle);
    cosine = func_15048A40(angle);
    angle = randomU32() & 0xFF;
    sine = func_150489B0(angle);
    other = func_15048A40(angle);
    *arg1 = cosine * other;
    *arg3 = cosine * sine;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_19A8B0/func_151700D8.s")
extern u16 D_800CC34A;

void func_15170500(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6) {
    f32 x;
    f32 y;
    f32 z;
    u8 angle;
    f32 factor;
    f32 cosine;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 random;

    if (arg4 == 0) {
        arg3 = D_800CC34A;
    }
    random = func_151EF610() % 50;
    angle = arg3;
    x = func_150489B0(angle);
    cosine = func_15048A40(angle);
    z = -cosine;
    y = 0.0f;
    factor = func_150489B0((u8)random);
    x *= factor;
    z *= factor;
    y += y;
    x += x;
    z += z;
    if (arg4 != 0) {
        vx = (s32) (x * 256.0f);
        vz = (s32) (z * 256.0f);
        vy = (s32) (y * 256.0f);
        func_1516D4E8((s32) arg0, (s32) arg1, (s32) arg2, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 6, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 1, 0x200, 0x166, 0xFF, vy - 0x32, 0, 0, (u8) (s32) arg5, arg6);
        return;
    }
    vx = (s32) (x * 256.0f);
    vz = (s32) (z * 256.0f);
    vy = (s32) (y * 256.0f);
    func_1516D99C((s32) arg0, (s32) arg1, (s32) arg2, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 6, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x200, 0x166, 0, 0, 0x14, 0, 0, 0xFF, 0xFF, vy - 0x32, 0xC8, 9, 1, 0, 1, 0x32, 0x14, 0, 0, 0, (u8) (s32) arg5, arg6);
}


s32 func_151707E0(Game19A8B0Motion *arg0) {
    s32 pad;
    s32 value;
    s32 x;
    s32 z;

    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value == 0) {
            arg0->active = (randomU32() % 25U) + 0xC8;
        }
        if (value != 0xFE) {
            value += (u32)frameTicks << 6;
            if (value >= 0xFF) {
                value = 0xFE;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= (u32)frameTicks * 0x10;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    func_1516F864(arg0);
    if (arg0->pad2E[1] != 0) {
        motionVelocityXDamp(arg0, (func_151EF610() % 32) + 0xE6);
        motionVelocityZDamp(arg0, (func_151EF610() % 32) + 0xE6);
    } else {
        x = arg0->velocityXHigh;
        x *= 256;
        x += arg0->velocityXLow;
        z = arg0->velocityXHigh;
        z *= 256;
        z += arg0->velocityXLow;
        if (x * x + z * z >= 0x7D1) {
            motionVelocityXDamp(arg0, (func_151EF610() % 32) + 0xDC);
            motionVelocityZDamp(arg0, (func_151EF610() % 32) + 0xDC);
        }
    }
    arg0->velocityY = 0;
    return 0;
}


void func_151709B4(s32 arg0, s32 arg1, s32 arg2, s32 count, f32 speed, u8 arg5, s32 arg6) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    s16 sx = arg0;
    s16 sy = arg1;
    s16 sz = arg2;

    for (i = 0; i < count; i++) {
        func_15170034(0x40, &x, &y, &z);
        x *= speed;
        y *= 2.0f * speed;
        z *= speed;
        vx = (s32)x;
        vz = (s32)z;
        vy = (s32)y;
        func_1516D4E8(sx, sy, sz, 0x2F, 0, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0, 0, 7, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0x28, vy, 0, 0, arg5, arg6);
    }
}

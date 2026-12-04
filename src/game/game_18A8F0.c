#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_18A8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1515D6D0
 * - lightsBuildViewCommands
 * - func_1515E888
 * - func_1515EC78
 * - func_1515FB70
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game18A8F0Node {
    u8 pad0[0xC];
    struct Game18A8F0Node *next;
} Game18A8F0Node;

typedef struct Game18A8F0ListNode {
    struct Game18A8F0ListNode *next;
} Game18A8F0ListNode;

typedef struct Game18A8F0ValueNode {
    s32 value;
    f32 field_4;
    f32 field_8;
    s32 field_C;
} Game18A8F0ValueNode;

typedef struct Game18A8F0Light {
    struct Game18A8F0Light *next;
    u8 field4;
    u8 red;
    u8 green;
    u8 blue;
    u8 field8;
    u8 field9;
    u8 fieldA;
    u8 id;
    u8 fieldC;
    u8 padD[1];
    s16 x;
    s16 y;
    s16 z;
    s16 cachedPos[4][3];
    s8 field2C;
    s8 field2D;
    s8 field2E;
    u8 intensity;
    u8 field30;
    u8 pad31[3];
} Game18A8F0Light;

extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_100226F0(void *arg0, s32 arg1);
extern void *lightList;

void *effectAttachmentSharedCreate(void) {
    void *allocation;

    allocation = func_10003C40(0x10, 1, 2, 0);
    func_100226F0(allocation, 0x10);
    return allocation;
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);

void *effectAttachmentViewBufferCreate(s32 count) {
    void *allocation;

    allocation = func_10003C40((count * 0x60), 1, 2, 0);
    func_100226F0(allocation, (count * 0x60));
    return allocation;
}
extern u8 defaultLightColor[];
extern u8 defaultLightPriority;
extern s32 defaultLightActive;

void lightSetDefaultColor(s32 red, s32 green, s32 blue, u8 priority) {
    if (priority >= defaultLightPriority) {
        defaultLightColor[0] = red;
        defaultLightColor[1] = green;
        defaultLightColor[2] = blue;
        defaultLightActive = 1;
        defaultLightPriority = priority;
    }
}
void *lightListAppend(void) {
    Game18A8F0Light *node;
    Game18A8F0Light *cursor;

    node = func_10003C40(0x34, 1, 2, 2);
    if (node != 0) {
        func_100226F0(node, 0x34);
        if (lightList != 0) {
            cursor = lightList;
            while (cursor->next != 0) {
                cursor = cursor->next;
            }
            cursor->next = node;
        } else {
            lightList = node;
        }
        node->next = 0;
    }
    return node;
}
void *lightCreate(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void *func_1515D5AC(s32 x, s32 y, s32 z, s32 intensity, s32 red, s32 green, s32 blue, s32 arg7, s32 arg8, u8 id) {
    return lightCreate(x, y, z, intensity, red, green, blue, arg7, arg8, id);
}
void *lightListAppend();                              /* extern */

void *lightCreate(s32 x, s32 y, s32 z, s32 intensity, s32 red, s32 green, s32 blue, s32 arg7, s32 arg8, u8 id) {
    Game18A8F0Light *light;

    light = lightListAppend();
    if (light != 0) {
        light->field4 = 0;
        light->red = red;
        light->green = green;
        light->blue = blue;
        light->field8 = arg7;
        light->field9 = arg8;
        light->id = id;
        light->fieldA = 0;
        light->x = x;
        light->y = y;
        light->z = z;
        light->intensity = intensity;
        light->field2C = 0x7F;
        light->field2D = 0;
        light->field2E = 0;
    }
    return light;
}
void func_1515D69C(void) {
    Game18A8F0Light *light;

    light = lightList;
    if (light != 0) {
        do {
            light->fieldC = 0;
            light->field30 = 0;
            light = light->next;
        } while (light != 0);
    }
}
void func_1515D6C8(void) {

}
extern s32 renderViews;
extern u8 drawBufferIndex;
extern s32 D_800DCD10[];
void func_1515EF74(s32);

typedef struct Game18A8F0Command {
    u32 w0;
    u32 w1;
} Game18A8F0Command;

#define GAME18A8F0_PACK(hi, lo) (((hi) << 16) | ((lo) & 0xFFFF))
#define GAME18A8F0_INT(x) ((x) >> 16)
#define GAME18A8F0_FRAC(x) ((x) & 0xFFFF)

Game18A8F0Command *func_1515D6D0(Game18A8F0Command *arg0, s32 arg1) {
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB020000; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    func_1515EF74((u32)renderViews + arg1 * 0x180 + (drawBufferIndex << 6) + 0x100);
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100000; command->w1 = GAME18A8F0_PACK(GAME18A8F0_INT(D_800DCD10[0]), GAME18A8F0_INT(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100008; command->w1 = GAME18A8F0_PACK(GAME18A8F0_INT(D_800DCD10[0]), GAME18A8F0_INT(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100004; command->w1 = GAME18A8F0_PACK(GAME18A8F0_INT(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10000C; command->w1 = GAME18A8F0_PACK(GAME18A8F0_INT(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100010; command->w1 = GAME18A8F0_PACK(GAME18A8F0_FRAC(D_800DCD10[0]), GAME18A8F0_FRAC(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100018; command->w1 = GAME18A8F0_PACK(GAME18A8F0_FRAC(D_800DCD10[0]), GAME18A8F0_FRAC(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100014; command->w1 = GAME18A8F0_PACK(GAME18A8F0_FRAC(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10001C; command->w1 = GAME18A8F0_PACK(GAME18A8F0_FRAC(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100020; command->w1 = GAME18A8F0_PACK(0, 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100024; command->w1 = GAME18A8F0_PACK(D_800DCD10[3], 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100028; command->w1 = GAME18A8F0_PACK(0, 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10002C; command->w1 = GAME18A8F0_PACK(D_800DCD10[3], 0); }
    return arg0;
}

f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

extern struct108 *cameras;
extern s8 viewTintLightDirection[4][3];
void func_1515E278(s32, s32, s32, s32, u8 *, u32, s32);
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
void func_1515EC78(Game18A8F0Light *, s32, u8 *, s32, s32, s32, s32);
extern u8 D_800DCD40[];

u32 *lightsBuildViewCommands(u32 *cursor, s32 view, s32 x, s32 y, s32 z, u32 colorFlags, s32 base, s32 count,
                   u8 *ambient, u8 *countOut, s32 mask, u8 *prevColor, s32 flags, Game18A8F0Light **lightsOut) {
    s32 i;
    Game18A8F0Light *light;
    s32 numFound;
    s32 pad;
    s32 viewBit;
    s16 pos[3];
    u8 color[3];
    u8 tint[3];
    Game18A8F0Light *lights[12];
    s32 dist[11];
    s32 distSq;
    u8 colorA[3];
    u8 colorB[3];
    u8 amountA;
    u8 amountB;

    viewBit = 1 << view;
    func_1515E278(x, y, z, mask, color, colorFlags, flags);
    if (flags & 2) {
        func_1515E43C(x, y, z, mask, colorA, colorB, &amountA, &amountB);
        for (i = 0; i < 3; i++) {
            u8 level;

            level = (((0xFF - color[i]) * amountA) >> 8) + color[i];
            tint[i] = (colorA[i] * level) >> 8;
            level = (((0xFF - color[i]) * amountB) >> 8) + color[i];
            color[i] = (colorB[i] * level) >> 8;
        }
    }
    for (i = 0; i < 3; i++) {
        if (prevColor != NULL) {
            if (!(flags & 8)) {
                color[i] = (color[i] + prevColor[i] * 3) >> 2;
            }
            prevColor[i] = color[i];
        }
        ambient[i] = ambient[i + 4] = color[i];
    }
    for (i = 0; i < count; i++) {
        dist[i] = 0x7FFFFFFF;
    }
    if (!(flags & 1)) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    } else {
        f32 len;
        f32 d[3];

        d[0] = cameras[view].lookAtX - cameras[view].x_position;
        d[1] = cameras[view].lookAtY - cameras[view].y_position;
        d[2] = cameras[view].lookAtZ - cameras[view].z_position;
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (len != 0) {
            len = 1000.0f / len;
            pos[0] = d[0] * len + x;
            pos[1] = d[1] * len + y;
            pos[2] = d[2] * len + z;
        } else {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
        }
    }
    numFound = 0;
    for (light = lightList; light != NULL; light = light->next) {
        s32 lpos[3];
        s32 j;

        if (!(light->fieldC & viewBit) && !(flags & 0x20) && (light->field8 & 1)) {
            continue;
        }
        if (!(light->field8 & mask)) {
            continue;
        }
        if (light->field9 != 0) {
            continue;
        }
        if (light->fieldA & viewBit) {
            continue;
        }
        j = count - 1; // FAKE: dead store; creates the count - 1 expression ahead of flags & 4, so PRE emits andi flags,4 after the count - 1 addiu in the field4 test (bnez delay slot)
        if (light->field4 == 0) {
            lpos[0] = light->x;
            if (lpos[0] != -0x8000) {
                lpos[1] = light->y;
                lpos[2] = light->z;
            } else {
                f32 *source = (f32 *)((light->z & 0xFFFF) | (light->y << 16));

                lpos[0] = source[0];
                lpos[1] = source[1];
                lpos[2] = source[2];
            }
            distSq = (pos[0] - lpos[0]) * (pos[0] - lpos[0]) + (pos[1] - lpos[1]) * (pos[1] - lpos[1]) + (pos[2] - lpos[2]) * (pos[2] - lpos[2]);
            if (!(flags & 4) && (light->intensity << 17) < distSq) {
                distSq = 0x7FFFFFFF;
            }
        }
        if (flags & 4) {} else {} // FAKE: flags & 4 anticipated at the sort join (PRE hoists it into the field4 test) and three more uopt blocks (count/flags/cursor in s1/s2/s3)
        for (i = 0; i < count - 1; i++) {
            if (distSq < dist[i]) {
                for (j = count - 2; j > i; j--) {
                    dist[j] = dist[j - 1];
                    lights[j] = lights[j - 1];
                }
                dist[i] = distSq;
                lights[i] = light;
                if (numFound != count - 1) {
                    numFound++;
                }
                break;
            }
        }
    }
    if (count != 0) {
        if (numFound & 1) {
            pad = 1;
            if (lightsOut != NULL) {
                lightsOut[numFound] = NULL;
            }
        } else {
            pad = 0;
        }
        if (countOut != NULL) {
            if (pad) {
                *countOut = (numFound + pad + 1) | 0x80;
            } else {
                *countOut = numFound + pad + 1;
            }
        }
        { u32 *command = cursor; cursor += 2; command[0] = 0xDB020000; command[1] = (numFound + pad + 1) * 0x30; }
    } else {
        if (countOut != NULL) {
            *countOut = numFound;
        }
        { u32 *command = cursor; cursor += 2; command[0] = 0xDB020000; command[1] = numFound * 0x30; }
    }
    if (count != 0) {
        u8 *record;

        record = (u8 *)(((drawBufferIndex * count + numFound) * 0x30) + base);
        record[8] = viewTintLightDirection[view][0];
        record[9] = viewTintLightDirection[view][1];
        record[10] = viewTintLightDirection[view][2];
        if (flags & 2) {
            record[0] = record[4] = tint[0];
            record[1] = record[5] = tint[1];
            record[2] = record[6] = tint[2];
        } else {
            record[0] = record[4] = 0;
            record[1] = record[5] = 0;
            record[2] = record[6] = 0;
        }
        record -= numFound * 0x30;
        for (i = 0; i < numFound; i++) {
            light = lights[i];
            if (lightsOut != NULL) {
                lightsOut[i] = light;
            }
            if (flags & 0x20) {
                light->fieldC |= viewBit;
            } else {} // FAKE: one more final-loop block drops flags & 0x20 below the 0xDC280000 constant (t4/t3)
            if (light->field4 == 0) {
                func_1515EC78(light, view, record, x, y, z, flags);
            }
            { u32 *command = cursor; cursor += 2; command[0] = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)record; }
            record += 0x30;
        }
        if (pad != 0) {
            u32 *command = cursor; cursor += 2; command[0] = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)D_800DCD40;
        }
        { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((i + pad + 1) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((drawBufferIndex * count + i) * 0x30) + base; }
        { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((i + pad + 2) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)ambient; }
    }
    return cursor;
}
struct Game18A8F0SearchNode;
typedef struct Game18A8F0SearchEntry {
    u8 pad0[0x14];
    u8 field_14;
    u8 field_15;
    u8 pad16[2];
    u32 field_18;
    u32 field_1C;
} Game18A8F0SearchEntry;

Game18A8F0SearchEntry *func_1515EB84(s32, s32, s32, s32,
                                     struct Game18A8F0SearchNode *);
extern u8 D_800DCD23;
extern struct Game18A8F0SearchNode *pointType15List;

void func_1515E278(s32 x, s32 y, s32 z, s32 mask, u8 *color, u32 flags, s32 options) {
    Game18A8F0SearchEntry *result;
    s32 i;
    s32 value;
    u8 tint[3];
    u8 colorA[3];
    u8 colorB[3];
    u8 amountA;
    u8 amountB;
    u8 *out;
    s32 scale;
    u8 level;

    result = func_1515EB84(x, y, z, mask, pointType15List);
    if (result != NULL) {
        color[0] = result->field_18 & 0xFF;
        color[1] = (result->field_18 >> 8) & 0xFF;
        color[2] = (result->field_18 >> 16) & 0xFF;
    } else {
        scale = 0x100 - (((flags >> 5) & 3) << 6);
        out = color;
        for (i = 0; i < 3; i++) {
            *out++ = (defaultLightColor[i] * scale) >> 8;
        }
    }
    if (options & 0x10) {
        func_1515E43C(x, y, z, mask, colorA, colorB, &amountA, &amountB);
        out = color;
        for (i = 0; i < 3; i++) {
            level = (((0xFF - *out) * amountA) >> 8) + *out;
            tint[i] = (colorA[i] * level) >> 8;
            level = (((0xFF - *out) * amountB) >> 8) + *out;
            *out = (colorB[i] * level) >> 8;
            value = *out + ((tint[i] * 7) >> 3);
            if (value >= 0x100) {
                value = 0xFF;
            }
            *out = value;
            out++;
        }
    }
}
extern u8 fallbackColorA[];
extern u8 fallbackColorB[];
extern u8 fallbackAmountA;
extern u8 fallbackAmountB;
extern struct Game18A8F0SearchNode *pointType24List;

void func_1515E43C(s32 x, s32 y, s32 z, s32 unused, u8 *colorA,
                   u8 *colorB, u8 *amountA, u8 *amountB) {
    Game18A8F0SearchEntry *result;

    result = func_1515EB84(x, y, z, 0, pointType24List);
    if (result != 0) {
        colorA[0] = result->field_18 & 0xFF;
        colorA[1] = (result->field_18 >> 8) & 0xFF;
        colorA[2] = (result->field_18 >> 16) & 0xFF;
        colorB[0] = result->field_1C & 0xFF;
        colorB[1] = (result->field_1C >> 8) & 0xFF;
        colorB[2] = (result->field_1C >> 16) & 0xFF;
        *amountA = (result->field_1C >> 24) & 0xFF;
        *amountB = (result->field_18 >> 24) & 0xFF;
    } else {
        colorA[0] = fallbackColorA[0];
        colorA[1] = fallbackColorA[1];
        colorA[2] = fallbackColorA[2];
        colorB[0] = fallbackColorB[0];
        colorB[1] = fallbackColorB[1];
        colorB[2] = fallbackColorB[2];
        *amountA = fallbackAmountA;
        *amountB = fallbackAmountB;
    }
}

u32 *func_1515E544(u32 *cursor, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    s32 count;
    s32 special;
    s32 index;

    count = arg3 & 0x7F;
    if (count != arg3) {
        special = 1;
    } else {
        special = 0;
    }
    { u32 *command = cursor; cursor += 2; command[0] = 0xDB020000; command[1] = count * 0x30; }
    for (index = 0; index < count - special - 1; index++) {
        u32 *command = cursor; cursor += 2; command[0] = ((((u32)(index * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((drawBufferIndex * arg2 + index) * 0x30) + arg1;
    }
    if (special != 0) {
        u32 *command = cursor; cursor += 2; command[0] = ((((u32)(index * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)D_800DCD40;
    }
    { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((index + special + 1) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((drawBufferIndex * arg2 + index) * 0x30) + arg1; }
    { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((index + special + 2) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = arg4; }
    return cursor;
}

extern u8 D_800D9E21;
extern Game18A8F0Light *D_800D9E28[];

void func_1515E888(s32 arg0, s32 x, s32 y, s32 z, s32 mode, u8 *color, u32 flags, s32 options) {
    s32 pad[2];
    f32 position[3];
    f32 channels[3];
    f32 numerator;
    f32 distance;
    f32 amount;
    f32 fx;
    f32 fy;
    f32 fz;
    s32 numLights;
    s32 count;
    s32 index;
    s32 value;
    Game18A8F0Light **slot;
    Game18A8F0Light *light;

    func_1515E278(x, y, z, mode, color, flags, options);
    channels[0] = color[0];
    channels[1] = color[1];
    channels[2] = color[2];
    fx = x;
    fy = y;
    fz = z;
    index = 0;
    numLights = D_800D9E21 & 0x7F;
    count = numLights - 1;
    if (count > 0) {
        slot = D_800D9E28;
        for (;;) {
            light = *slot;
            index++;
            if (light != NULL) {
                position[0] = light->x;
                position[1] = light->y;
                position[2] = light->z;
                numerator = light->intensity * 2048.0f;
                distance = ((position[0] - fx) * (position[0] - fx) + (position[1] - fy) * (position[1] - fy)) + (position[2] - fz) * (position[2] - fz);
                amount = numerator / distance;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                channels[0] += amount * light->red;
                channels[1] += amount * light->green;
                channels[2] += amount * light->blue;
            }
            slot++;
            if (index == count) {
                break;
            }
        }
    }
    value = channels[0];
    if (value >= 0x100) {
        value = 0xFF;
    }
    color[0] = value;
    value = channels[1];
    if (value >= 0x100) {
        value = 0xFF;
    }
    color[1] = value;
    value = channels[2];
    if (value >= 0x100) {
        value = 0xFF;
    }
    color[2] = value;
}

typedef struct Game18A8F0SearchActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    u8 pad38[0x148];
    f32 field_180;
    u8 pad184[0x1A8];
} Game18A8F0SearchActor;

typedef struct Game18A8F0SearchNode {
    struct Game18A8F0SearchNode *next;
    Game18A8F0SearchEntry *entry;
} Game18A8F0SearchNode;

s32 func_150A1DA0(Game18A8F0SearchActor *, Game18A8F0SearchEntry *, s32);

Game18A8F0SearchEntry *func_1515EB84(s32 x, s32 y, s32 z, s32 mask,
                                     Game18A8F0SearchNode *list) {
    Game18A8F0SearchActor actor;
    Game18A8F0SearchEntry *entry;

    actor.x = (f32)x;
    actor.y = (f32)y;
    actor.field_180 = (f32)y;
    actor.field_30 = (f32)y;
    actor.field_2C = (f32)x;
    actor.z = (f32)z;
    actor.field_34 = (f32)z;
    if (list != 0) {
        do {
            entry = list->entry;
            if ((entry->field_14 == 0) &&
                ((mask == 0) || (((entry->field_18 >> 24) & mask) != 0)) &&
                (((entry->field_15 >> 2) == 0x18) ||
                 ((entry->field_18 >> 31) == 0)) &&
                (func_150A1DA0(&actor, entry, 0) == 0)) {
                return list->entry;
            }
            list = list->next;
        } while (list != 0);
    }
    return 0;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern u8 viewFloatMatrices[];

void func_1515EC78(Game18A8F0Light *light, s32 slot, u8 *output, s32 x, s32 y, s32 z, s32 flags) {
    s32 i;
    f32 transformed[3];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    s32 normal[3];
    s32 position[3];
    f32 *source;

    position[0] = light->x;
    if (position[0] != -0x8000) {
        position[1] = light->y;
        position[2] = light->z;
    } else {
        source = (f32 *)((light->z & 0xFFFF) | (light->y << 16));
        position[0] = source[0];
        position[1] = source[1];
        position[2] = source[2];
    }
    if (flags & 2) {
        dx = position[0] - x;
        dy = position[1] - y;
        dz = position[2] - z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance != 0) {
            distance = 127.0f / distance;
            dx *= distance;
            dy *= distance;
            dz *= distance;
        } else {
            dx = 127.0f;
            dy = 0.0f;
            dz = 0.0f;
        }
        normal[0] = dx;
        normal[1] = dy;
        normal[2] = dz;
    } else {
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 127;
    }
    if (light->field30 & (1 << slot)) {
        position[0] = light->cachedPos[slot][0];
        position[1] = light->cachedPos[slot][1];
        position[2] = light->cachedPos[slot][2];
    } else {
        matrixTransformPoint(viewFloatMatrices + (slot << 6), position[0], position[1], position[2],
                             &transformed[0], &transformed[1], &transformed[2]);
        position[0] = transformed[0];
        position[1] = transformed[1];
        position[2] = transformed[2];
        light->cachedPos[slot][0] = position[0];
        light->cachedPos[slot][1] = position[1];
        light->cachedPos[slot][2] = position[2];
        light->field30 |= 1 << slot;
    }
    for (i = 0; i < 3; i++) {
        output[i] = (&light->red)[i];
        output[i + 4] = (&light->red)[i];
        output[i + 8] = normal[i];
        ((s16 *)(output + 0x20))[i] = position[i];
        ((s16 *)(output + 0x28))[i] = position[i];
    }
    output[0xC] = light->intensity;
}

f32 matrixFixedElementToFloat(s32, s32);
void func_1515F040(f32, s32);
void func_1515F0AC(f32, s32);
void func_1515EF74(s32 matrix) {
    func_1515F040(1.0f / matrixFixedElementToFloat(matrix, 0), 0);
    func_1515F040(1.0f / matrixFixedElementToFloat(matrix, 5), 1);
    func_1515F040(1.0f / matrixFixedElementToFloat(matrix, 0xA), 2);
    func_1515F0AC(-matrixFixedElementToFloat(matrix, 0xE), 3);
}
f32 matrixFixedElementToFloat(s32 matrix, s32 index) {
    s32 value;
    s16 *element;

    element = (s16 *)matrix + index;
    value = *element;
    element += 0x10;
    value = *(u16 *)element | (value * 0x10000);
    return (f32)value * 0.000015258789f;
}
extern s32 D_800DCD10[];

void func_1515F040(f32 value, s32 index) {
    if (value >= 32767.0f) {
        value = 32767.0f;
    } else if (value < -32768.0f) {
        value = -32768.0f;
    }
    value *= 65536.0f;
    D_800DCD10[index] = (s32) value;
}
extern s32 D_800DCD10[];

void func_1515F0AC(f32 value, s32 index) {
    if (value >= 32767.0f) {
        value = 32767.0f;
    } else if (value < -32768.0f) {
        value = -32768.0f;
    }
    D_800DCD10[index] = (s32) value;
}
void func_10004074(s32);

void lightListRemove(Game18A8F0ListNode *node) {
    Game18A8F0ListNode *current;
    Game18A8F0ListNode *previous;

    current = lightList;
    previous = 0;
    if (current != node) {
        do {
            previous = current;
            current = current->next;
        } while (current != node);
    }
    if (previous != 0) {
        previous->next = current->next;
    } else {
        lightList = current->next;
    }
    func_10004074((s32)current);
}
void lightSetDisabledById(s32 id, u8 arg1) {
    Game18A8F0Light *light;

    light = lightList;
    if (light != 0) {
        do {
            if (id == light->id) {
                light->field9 = arg1;
            }
            light = light->next;
        } while (light != 0);
    }
}
f32 scenePointVolumeFootprintArea(void *);
extern Game18A8F0ValueNode *func_10003C6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

Game18A8F0ValueNode *func_1515F1B0(s32 arg0) {
    Game18A8F0ValueNode *node;

    node = func_10003C6C(0x10, 1, 2, 0, 1);
    if (node == 0) {
        return 0;
    }
    node->value = arg0;
    if (arg0 != 0) {
        node->field_4 = scenePointVolumeSize((void *) arg0);
    } else {
        node->field_4 = 0.0f;
    }
    if (arg0 != 0) {
        node->field_8 = scenePointVolumeFootprintArea((void *) arg0);
    } else {
        node->field_8 = 0.0f;
    }
    node->field_C = 0;
    return node;
}
void func_1515F25C(Game18A8F0Node **head, Game18A8F0Node *node) {
    node->next = *head;
    *head = node;
}
extern void (*D_8008B090[])(void *, void *);

void func_1515F270(void *arg0, void *arg1) {
    void (*callback)(void *, void *);
    s32 selector;

    selector = *(s32 *)((u8 *)arg1 + 0x18);
    if ((selector >= 0) && (selector < 0xC)) {
        callback = D_8008B090[selector];
        if (callback != 0) {
            callback(arg0, arg1);
        }
    }
}
s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_1515F2B8(void *arg0, s32 unused) {
    func_1505D024(arg0, 0x6001D, *(u16 *)((u8 *)arg0 + 0x7A), -1);
}
typedef struct {
    u8 pad_0[0x3B];
    u8 field_3B;
} Game18A8F0State;

typedef struct {
    u8 pad_0[0x1C];
    s32 field_1C;
} Game18A8F0Selection;

extern void (*D_8008B0C0[])(void);

void func_1515F2E8(Game18A8F0State *arg0, Game18A8F0Selection *arg1) {
    s32 selector;

    if (arg0->field_3B == 1) {
        selector = arg1->field_1C;
        if ((selector >= 0) && (selector < 3)) {
            D_8008B0C0[selector]();
        }
    }
}
extern f32 defaultLightBlendRed;
extern f32 defaultLightBlendGreen;
extern f32 defaultLightBlendBlue;

void func_1515F338(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = defaultLightColor[0];
    g = defaultLightColor[1];
    b = defaultLightColor[2];
    if (defaultLightBlendRed != 97.0f) {
        defaultLightBlendRed += (97.0f - defaultLightBlendRed) * 0.5f;
        r = (u8)(u32)defaultLightBlendRed;
    }
    if (defaultLightBlendGreen != 96.0f) {
        defaultLightBlendGreen += (96.0f - defaultLightBlendGreen) * 0.5f;
        g = (u8)(u32)defaultLightBlendGreen;
    }
    if (defaultLightBlendBlue != 98.0f) {
        defaultLightBlendBlue += (98.0f - defaultLightBlendBlue) * 0.5f;
        b = (u8)(u32)defaultLightBlendBlue;
    }
    lightSetDefaultColor(r, g, b, 0);
}
void func_1515F5C4(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = defaultLightColor[0];
    g = defaultLightColor[1];
    b = defaultLightColor[2];
    if (defaultLightBlendRed != 229.0f) {
        defaultLightBlendRed += (229.0f - defaultLightBlendRed) * 0.5f;
        r = (u8)(u32)defaultLightBlendRed;
    }
    if (defaultLightBlendGreen != 253.0f) {
        defaultLightBlendGreen += (253.0f - defaultLightBlendGreen) * 0.5f;
        g = (u8)(u32)defaultLightBlendGreen;
    }
    if (defaultLightBlendBlue != 160.0f) {
        defaultLightBlendBlue += (160.0f - defaultLightBlendBlue) * 0.5f;
        b = (u8)(u32)defaultLightBlendBlue;
    }
    lightSetDefaultColor(r, g, b, 0);
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                        /* extern */
extern f32 D_800A6530;
extern f32 frameDelta;
extern f32 defaultLightPulsePhase;

void func_1515F850(s32 arg0, s32 arg1) {
    f32 wave;
    f32 targetRed;
    f32 targetGreen;
    f32 targetBlue;
    u8 color[3];

    color[0] = defaultLightColor[0];
    color[1] = defaultLightColor[1];
    color[2] = defaultLightColor[2];
    wave = func_15047D60(defaultLightPulsePhase);
    targetRed = (wave * 29.5f) + 127.5f;
    targetGreen = (wave * 71.0f) + 109.0f;
    targetBlue = (wave * 26.0f) + 26.0f;
    defaultLightPulsePhase += D_800A6530 * frameDelta;
    defaultLightPulsePhase = wrapAngle(defaultLightPulsePhase);
    if (targetRed != defaultLightBlendRed) {
        defaultLightBlendRed += (targetRed - defaultLightBlendRed) * 0.5f;
        color[0] = (u8) (u32) defaultLightBlendRed;
    }
    if (targetGreen != defaultLightBlendGreen) {
        defaultLightBlendGreen += (targetGreen - defaultLightBlendGreen) * 0.5f;
        color[1] = (u8) (u32) defaultLightBlendGreen;
    }
    if (targetBlue != defaultLightBlendBlue) {
        defaultLightBlendBlue += (targetBlue - defaultLightBlendBlue) * 0.5f;
        color[2] = (u8) (u32) defaultLightBlendBlue;
    }
    lightSetDefaultColor((s32) color[0], (s32) color[1], (s32) color[2], 0);
}
void func_1515FB70(Game18A8F0State *arg0, Game18A8F0Selection *arg1) {
    s32 selector;

    if (arg0->field_3B == 1) {
        selector = arg1->field_1C;
        if ((selector >= 0) && (selector < 3)) { // FAKE: empty dispatch test: the target keeps only lw/bltz at 0x1515FB80; the `< 3` bound (copied from func_1515F2E8) is not in the target and only keeps the >= 0 test alive (Q1893)
        }
    }
}
void func_1515FB94(void *arg0, s32 unused) {
    func_1505D024(arg0, 0x6002D, *(u16 *)((u8 *)arg0 + 0x7A), -1);
}
typedef struct Game18A8F0Actor {
    u8 pad0[0x7A];
    u16 field_7A;
    u8 pad7C[0x2B0];
} Game18A8F0Actor;

typedef struct Game18A8F0LookupResult {
    u8 pad0[0x98];
    Game18A8F0Actor *actor_98;
} Game18A8F0LookupResult;

Game18A8F0LookupResult *func_15105C24(s32);
extern Game18A8F0Actor actors[];

void func_1515FBC4(Game18A8F0Actor *arg0, s32 arg1) {
    Game18A8F0LookupResult *result;
    Game18A8F0Actor *actor = 0;
    s32 actor_index;

    result = func_15105C24(arg1);
    if (result != 0) {
        actor = result->actor_98;
    }
    if (actor != 0) {
        actor_index = actor - actors;
    } else {
        actor_index = -1;
    }
    func_1505D024(arg0, 0x6002E, arg0->field_7A, actor_index);
}
s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_1515FC34(s32 arg0, s32 unused) {
    func_1505D024((void *)arg0, 0x33, 0xC000, -1);
}
struct Blood36C3CActor;
void actorSpawnHitFragments(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(u8 *);
void func_1507CD64(u8 *, s32);
s32 func_150AD960(s16, s16, s32, s32);
extern f32 D_800A6534;

void func_1515FC60(u8 *actor, u8 *arg1) {
    s32 distance;
    f32 limit;
    f32 scaled;

    if (*(u8 **)(actor + 0x31C) != 0 && (*(u8 **)(actor + 0x31C))[0x120] == 0) {
        if (*(u32 *)(arg1 + 0x1C) != 0) {
            scaled = (f32)*(u32 *)(arg1 + 0x1C) * D_800A6534;
            distance = func_150AD960(*(s16 *)arg1, *(s16 *)(arg1 + 4),
                                     (s32)*(f32 *)(actor + 0x14),
                                     (s32)*(f32 *)(actor + 0x1C));
            limit = (f32)*(s16 *)(arg1 + 6) * scaled - (f32)*(s16 *)(actor + 0xE4);
            if ((f32)distance < limit) {
                return;
            }
        }
        func_1505D024(actor, 0x2F, 0, -1);
        actorSpawnHitFragments((struct Blood36C3CActor *)actor, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(actor);
        func_1507CD64(actor, 6);
    }
}

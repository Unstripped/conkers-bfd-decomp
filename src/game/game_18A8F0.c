#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_18A8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1515D6D0
 * - func_1515D914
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
    s8 field4;
    u8 red;
    u8 green;
    u8 blue;
    s8 field8;
    s8 field9;
    s8 fieldA;
    u8 id;
    s8 fieldC;
    u8 padD[1];
    s16 x;
    s16 y;
    s16 z;
    u8 pad14[0x2C - 0x14];
    s8 field2C;
    s8 field2D;
    s8 field2E;
    u8 intensity;
    s8 field30;
    u8 pad31[3];
} Game18A8F0Light;

extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_100226F0(void *arg0, s32 arg1);
extern void *lightList;

void *func_1515D440(void) {
    void *allocation;

    allocation = func_10003C40(0x10, 1, 2, 0);
    func_100226F0(allocation, 0x10);
    return allocation;
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);

void *func_1515D480(s32 count) {
    void *allocation;

    allocation = func_10003C40((count * 0x60), 1, 2, 0);
    func_100226F0(allocation, (count * 0x60));
    return allocation;
}
extern u8 defaultLightColor[];
extern u8 D_800DCD27;
extern s32 D_800DCD7C;

void func_1515D4D4(s32 red, s32 green, s32 blue, u8 priority) {
    if (priority >= D_800DCD27) {
        defaultLightColor[0] = red;
        defaultLightColor[1] = green;
        defaultLightColor[2] = blue;
        D_800DCD7C = 1;
        D_800DCD27 = priority;
    }
}
void *func_1515D520(void) {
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
void *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void *func_1515D5AC(s32 x, s32 y, s32 z, s32 intensity, s32 red, s32 green, s32 blue, s32 arg7, s32 arg8, u8 id) {
    return func_1515D5F8(x, y, z, intensity, red, green, blue, arg7, arg8, id);
}
void *func_1515D520();                              /* extern */

void *func_1515D5F8(s32 x, s32 y, s32 z, s32 intensity, s32 red, s32 green, s32 blue, s32 arg7, s32 arg8, u8 id) {
    Game18A8F0Light *light;

    light = func_1515D520();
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

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1515D6D0 CURRENT (290) */
Game18A8F0Command *func_1515D6D0(Game18A8F0Command *arg0, s32 arg1) {
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB020000; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    func_1515EF74((u32)renderViews + arg1 * 0x180 + (drawBufferIndex << 6) + 0x100);
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100000; command->w1 = (((D_800DCD10[0] >> 16) << 16) | ((D_800DCD10[1] >> 16) & 0xFFFF)); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100008; command->w1 = (((D_800DCD10[0] >> 16) << 16) | ((D_800DCD10[1] >> 16) & 0xFFFF)); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100004; command->w1 = ((D_800DCD10[2] >> 16) << 16); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10000C; command->w1 = ((D_800DCD10[2] >> 16) << 16); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100010; command->w1 = (((D_800DCD10[0] & 0xFFFF) << 16) | (D_800DCD10[1] & 0xFFFF)); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100018; command->w1 = (((D_800DCD10[0] & 0xFFFF) << 16) | (D_800DCD10[1] & 0xFFFF)); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100014; command->w1 = ((D_800DCD10[2] & 0xFFFF) << 16); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10001C; command->w1 = ((D_800DCD10[2] & 0xFFFF) << 16); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100020; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100024; command->w1 = ((D_800DCD10[3] & 0xFFFF) << 16); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100028; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10002C; command->w1 = ((D_800DCD10[3] & 0xFFFF) << 16); }
    return arg0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1515D6D0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_18A8F0/func_1515D6D0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_18A8F0/func_1515D914.s")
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
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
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
extern u8 D_800DCD24[];
extern u8 D_800DCD28[];
extern u8 D_800DCD3C;
extern u8 D_800DCD3D;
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
        colorA[0] = D_800DCD24[0];
        colorA[1] = D_800DCD24[1];
        colorA[2] = D_800DCD24[2];
        colorB[0] = D_800DCD28[0];
        colorB[1] = D_800DCD28[1];
        colorB[2] = D_800DCD28[2];
        *amountA = D_800DCD3C;
        *amountB = D_800DCD3D;
    }
}
extern u8 D_800DCD40[];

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

void func_1515E278(s32, s32, s32, s32, u8 *, u32, s32);
extern u8 D_800D9E21;
extern u8 *D_800D9E28[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1515E888 CURRENT (12477) */
void func_1515E888(s32 arg0, s32 x, s32 y, s32 z, s32 mode,
                   u8 *color, u32 flags, s32 options) {
    f32 channels[3];
    f32 position[3];
    f32 dx, dy, dz, amount;
    s32 count, index, value;
    u8 **slot;
    u8 *light;

    func_1515E278(x, y, z, mode, color, flags, options);
    channels[0] = (f32)(u32)color[0];
    channels[1] = (f32)(u32)color[1];
    channels[2] = (f32)(u32)color[2];
    index = 0;
    count = (D_800D9E21 & 0x7F) - 1;
    if (count > 0) {
        slot = D_800D9E28;
        do {
            light = *slot;
            index++;
            if (light != 0) {
                position[0] = *(s16 *)(light + 0xE);
                position[1] = *(s16 *)(light + 0x10);
                position[2] = *(s16 *)(light + 0x12);
                dz = position[2] - (f32)z;
                dx = position[0] - (f32)x;
                dy = position[1] - (f32)y;
                amount = ((f32)(u32)light[0x2F] * 2048.0f) /
                         (dz * dz + (dx * dx + dy * dy));
                if (amount > 1.0f) amount = 1.0f;
                channels[0] += amount * (f32)(u32)light[5];
                channels[1] += amount * (f32)(u32)light[6];
                channels[2] += amount * (f32)(u32)light[7];
            }
            slot++;
        } while (index != count);
    }
    value = (s32)channels[0];
    if (value >= 256) value = 255;
    color[0] = value;
    value = (s32)channels[1];
    if (value >= 256) value = 255;
    color[1] = value;
    value = (s32)channels[2];
    if (value >= 256) value = 255;
    color[2] = value;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1515E888 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_18A8F0/func_1515E888.s")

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
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
extern u8 D_800D9C10[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1515EC78 CURRENT (6744) */
void func_1515EC78(u8 *light, s32 slot, u8 *output, s32 x, s32 y,
                   s32 z, s32 flags) {
    f32 transformed[3];
    s32 position[3];
    s32 normal[3];
    u32 mask;

    position[0] = *(s16 *)(light + 0xE);
    if (position[0] != -0x8000) {
        position[1] = *(s16 *)(light + 0x10);
        position[2] = *(s16 *)(light + 0x12);
    } else {
        f32 *source;
        source = (f32 *)(((u32)*(s16 *)(light + 0x12) & 0xFFFFU) |
                         ((u32)*(s16 *)(light + 0x10) << 16));
        position[0] = (s32)source[0];
        position[1] = (s32)source[1];
        position[2] = (s32)source[2];
    }
    if (flags & 2) {
        f32 dx, dy, dz, distance, scale;
        dx = (f32)(s32)((u32)position[0] - (u32)x);
        dy = (f32)(s32)((u32)position[1] - (u32)y);
        dz = (f32)(s32)((u32)position[2] - (u32)z);
        distance = sqrtf((dx * dx + dy * dy) + dz * dz);
        if (distance != 0.0f) {
            scale = 127.0f / distance;
            dx *= scale;
            dy *= scale;
            dz *= scale;
        } else {
            dz = 0.0f;
            dx = 127.0f;
            dy = 0.0f;
        }
        normal[0] = (s32)dx;
        normal[1] = (s32)dy;
        normal[2] = (s32)dz;
    } else {
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 127;
    }
    mask = 1U << slot;
    if (light[0x30] & mask) {
        u8 *cache;
        cache = (u8 *)((u32)light + (u32)(slot * 6));
        position[0] = *(s16 *)(cache + 0x14);
        position[1] = *(s16 *)(cache + 0x16);
        position[2] = *(s16 *)(cache + 0x18);
    } else {
        u8 *cache;
        matrixTransformPoint(D_800D9C10 + (slot << 6),
                     (f32)position[0], (f32)position[1], (f32)position[2],
                     transformed, transformed + 1, transformed + 2);
        position[0] = (s32)transformed[0];
        position[1] = (s32)transformed[1];
        position[2] = (s32)transformed[2];
        cache = (u8 *)((u32)light + (u32)(slot * 6));
        *(s16 *)(cache + 0x14) = position[0];
        *(s16 *)(cache + 0x16) = position[1];
        *(s16 *)(cache + 0x18) = position[2];
        light[0x30] |= mask;
    }
    {
        u8 *half_output, *color, *byte_output;
        s32 *direction, *point;
        half_output = output;
        color = light;
        direction = normal;
        point = position;
        byte_output = output;
        do {
            point++;
            byte_output++;
            byte_output[-1] = color[5];
            byte_output[3] = color[5];
            color++;
            direction++;
            half_output += 2;
            byte_output[7] = direction[-1];
            *(s16 *)(half_output + 0x1E) = point[-1];
            *(s16 *)(half_output + 0x26) = point[-1];
        } while (point != position + 3);
    }
    output[0xC] = light[0x2F];
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1515EC78 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_18A8F0/func_1515EC78.s")

f32 func_1515F008(s32, s32);
void func_1515F040(f32, s32);
void func_1515F0AC(f32, s32);
void func_1515EF74(s32 matrix) {
    func_1515F040(1.0f / func_1515F008(matrix, 0), 0);
    func_1515F040(1.0f / func_1515F008(matrix, 5), 1);
    func_1515F040(1.0f / func_1515F008(matrix, 0xA), 2);
    func_1515F0AC(-func_1515F008(matrix, 0xE), 3);
}
f32 func_1515F008(s32 matrix, s32 index) {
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

void func_1515F10C(Game18A8F0ListNode *node) {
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
void func_1515F170(s32 id, u8 arg1) {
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
f32 func_15144598(void *);
extern Game18A8F0ValueNode *func_10003C6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

Game18A8F0ValueNode *func_1515F1B0(s32 arg0) {
    Game18A8F0ValueNode *node;

    node = func_10003C6C(0x10, 1, 2, 0, 1);
    if (node == 0) {
        return 0;
    }
    node->value = arg0;
    if (arg0 != 0) {
        node->field_4 = func_1514462C((void *) arg0);
    } else {
        node->field_4 = 0.0f;
    }
    if (arg0 != 0) {
        node->field_8 = func_15144598((void *) arg0);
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
extern f32 D_800DCD94;
extern f32 D_800DCD98;
extern f32 D_800DCD9C;

void func_1515F338(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = defaultLightColor[0];
    g = defaultLightColor[1];
    b = defaultLightColor[2];
    if (D_800DCD94 != 97.0f) {
        D_800DCD94 += (97.0f - D_800DCD94) * 0.5f;
        r = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 96.0f) {
        D_800DCD98 += (96.0f - D_800DCD98) * 0.5f;
        g = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 98.0f) {
        D_800DCD9C += (98.0f - D_800DCD9C) * 0.5f;
        b = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(r, g, b, 0);
}
void func_1515F5C4(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = defaultLightColor[0];
    g = defaultLightColor[1];
    b = defaultLightColor[2];
    if (D_800DCD94 != 229.0f) {
        D_800DCD94 += (229.0f - D_800DCD94) * 0.5f;
        r = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 253.0f) {
        D_800DCD98 += (253.0f - D_800DCD98) * 0.5f;
        g = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 160.0f) {
        D_800DCD9C += (160.0f - D_800DCD9C) * 0.5f;
        b = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(r, g, b, 0);
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                        /* extern */
extern f32 D_800A6530;
extern f32 frameDelta;
extern f32 D_800DCDA0;

void func_1515F850(s32 arg0, s32 arg1) {
    f32 wave;
    f32 targetRed;
    f32 targetGreen;
    f32 targetBlue;
    u8 color[3];

    color[0] = defaultLightColor[0];
    color[1] = defaultLightColor[1];
    color[2] = defaultLightColor[2];
    wave = func_15047D60(D_800DCDA0);
    targetRed = (wave * 29.5f) + 127.5f;
    targetGreen = (wave * 71.0f) + 109.0f;
    targetBlue = (wave * 26.0f) + 26.0f;
    D_800DCDA0 += D_800A6530 * frameDelta;
    D_800DCDA0 = wrapAngle(D_800DCDA0);
    if (targetRed != D_800DCD94) {
        D_800DCD94 += (targetRed - D_800DCD94) * 0.5f;
        color[0] = (u8) (u32) D_800DCD94;
    }
    if (targetGreen != D_800DCD98) {
        D_800DCD98 += (targetGreen - D_800DCD98) * 0.5f;
        color[1] = (u8) (u32) D_800DCD98;
    }
    if (targetBlue != D_800DCD9C) {
        D_800DCD9C += (targetBlue - D_800DCD9C) * 0.5f;
        color[2] = (u8) (u32) D_800DCD9C;
    }
    func_1515D4D4((s32) color[0], (s32) color[1], (s32) color[2], 0);
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_1515FB70 CURRENT (725) */
void func_1515FB70(void *arg0, void *arg1) {
    if ((*(u8 *)((u8 *)arg0 + 0x3B) == 1) && (*(s32 *)((u8 *)arg1 + 0x1C) >= 0)) {

    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1515FB70 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_18A8F0/func_1515FB70.s")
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
void func_15136C3C(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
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
        func_15136C3C((struct Blood36C3CActor *)actor, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(actor);
        func_1507CD64(actor, 6);
    }
}

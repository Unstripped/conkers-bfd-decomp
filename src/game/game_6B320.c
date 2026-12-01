#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_6B320.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503EB78
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game6B320MaskPair {
    u32 first;
    u32 second;
} Game6B320MaskPair;

extern u8 actors[];
extern Game6B320MaskPair *D_8008446C[];
void func_1503DF0C(s32, s32, s32, s32);

void func_1503DE70(void *actor, s32 type, s32 group) {
    s32 actorIndex;

    actorIndex = ((u8 *)actor - actors) / 812;
    if (group != -1) {
        func_1503DF0C(actorIndex, type, (&D_8008446C[type][group])->first, (&D_8008446C[type][group])->second);
        return;
    }
    func_1503DF0C(actorIndex, type, -1, -1);
}
typedef struct Game6B320Particle {
    f32 initial[9];
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    f32 gravity;
    u8 active;
    u8 reserved_65[3];
} Game6B320Particle;

typedef struct {
    Game6B320Particle *bones;
    u32 maskLow;
    u32 maskHigh;
    s16 timer;
    u8 type;
    u8 state;
} Game6B320Slot;

extern Game6B320Slot actorDebrisSlots[];
extern u8 D_80098914[];
extern s32 frameTicks;
extern s8 *D_80084454[];

void func_1503DF0C(s32 actorIndex, s32 type, s32 maskLow, s32 maskHigh) {
    Game6B320Slot *slot;

    slot = &actorDebrisSlots[actorIndex];
    slot->maskLow |= maskLow;
    slot->maskHigh |= maskHigh;
    slot->type = type;
    slot->state = 2;
}
void *func_10003C40(s32, s32, s32, s32);
s32 func_1503E1F4(s32, s32);
void func_1503E3C4(s32, s32, s32, Game6B320Particle *, s32);
void func_1503EA54(s32);
void func_1503E82C(s32);
extern void (*D_80084430[])(void *, s32);
extern void (*D_8008443C[])(s32);
extern void (*D_80084448[])(s32);

void func_1503DF48(s32 actorIndex) {
    Game6B320Slot *slot;
    Game6B320Particle *allocated;
    Game6B320Particle *particle;
    u8 *actor;
    s8 *list;
    s32 state;
    s32 count;
    s32 i;

    slot = &actorDebrisSlots[actorIndex];
    state = slot->state;
    if (state == 2) {
        actor = actors + actorIndex * 0x32C;
        actor[0x74] |= 0x80;
        state = 3;
        if (*(s32 *)(actor + 0x1D4) == 0) {
            return;
        }
    }
    if (state == 3) {
        count = D_80098914[slot->type];
        if (slot->bones == 0) {
            allocated = func_10003C40(count * 0x68, 1, 0, 0);
            if (allocated == 0) {
                return;
            }
            slot->bones = allocated;
            for (i = 0; i < count; i++) {
                allocated[i].active = 0;
            }
        }
        list = D_80084454[slot->type];
        for (i = 0; i < count; i++) {
            if (list[i] == -2) {
                continue;
            }
            particle = &slot->bones[i];
            if (func_1503E1F4(i, actorIndex) == 0 || particle->active != 0) {
                continue;
            }
            func_1503E3C4(actorIndex, i, 0, particle, 0);
            D_80084430[slot->type](particle, actorIndex);
            particle->active = 1;
        }
        D_8008443C[slot->type](actorIndex);
        state = 1;
        slot->state = 1;
    }
    if (state == 1) {
        D_80084448[slot->type](actorIndex);
        if (slot->state != 0) {
            func_1503EA54(actorIndex);
            func_1503E82C(actorIndex);
        }
    }
}
typedef struct Game6B320MaskColumn {
    u32 bits;
    u8 pad4[0xC];
} Game6B320MaskColumn;

extern Game6B320MaskColumn D_800C6664[];
extern Game6B320MaskColumn D_800C6668[];

s32 func_1503E1F4(s32 index, s32 actorIndex) {
    if (index < 0x20) {
        if (D_800C6664[actorIndex].bits & (1U << index)) {
            return 1;
        }
    } else {
        if (D_800C6668[actorIndex].bits & (1U << index)) {
            return 1;
        }
    }
    return 0;
}
extern u8 *D_80084460[];
void func_10004074(s32);

void func_1503E260(s32 actorIndex) {
    s32 i;
    u8 *list;
    s32 count;

    if (actorDebrisSlots[actorIndex].state != 0) {
        list = D_80084460[actorDebrisSlots[actorIndex].type];
        if (list != 0) {
            count = D_80098914[actorDebrisSlots[actorIndex].type];
            for (i = 0; i < count; i++) {
                if (list[i] != 0xFF && func_1503E1F4(i, actorIndex) != 0) {
                    *(s32 *)(actors + actorIndex * 0x32C + 0x94) |= 1 << list[i];
                }
            }
        }
        actorDebrisSlots[actorIndex].state = 0;
        if (actorDebrisSlots[actorIndex].bones != 0) {
            func_10004074((s32)actorDebrisSlots[actorIndex].bones);
        }
        actorDebrisSlots[actorIndex].bones = 0;
        (actors + actorIndex * 0x32C)[0x74] &= 0xFF7F;
    }
}
/* Call context: func_10023A10: unique active project prototype */
/* Call context: decomposeMatrix: unique active declaration in the allowed source */
/* Call context: func_150A7A48: unique active declaration in the allowed source */
void func_10023A10(void *, void *, s32);
void decomposeMatrix(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150A7A48(void *, void *, void *);

void func_150499A0(void *, void *);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

void func_1503E3C4(s32 actorIndex, s32 boneIndex, s32 boneOffset, Game6B320Particle *particle, s32 ignoreParent) {
    s8 parentIndex;
    f32 matrix[4][4];
    f32 inverse[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    f32 length;
    u8 *actor;

    actor = (actorIndex * 0x32C) + actors;
    func_10023A10(*(u8 **)(actor + 0x1D4) + ((boneIndex + boneOffset) << 6), (u8 *)matrix, 0x40);
    if (ignoreParent != 0) {
        parentIndex = -1;
    } else {
        parentIndex = D_80084454[actorDebrisSlots[actorIndex].type][boneIndex];
    }
    if (parentIndex != -1) {
        func_150499A0(*(u8 **)(actor + 0x1D4) + (parentIndex << 6), inverse);
        matrix[1][3] = 0.0f;
        matrix[0][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
        func_150A7A48((u8 *)matrix, inverse, (u8 *)matrix);
    }
    decomposeMatrix((u8 *)matrix, (s32)&particle->initial[0], (s32)&particle->initial[1], (s32)&particle->initial[2],
                  (s32)&particle->initial[3], (s32)&particle->initial[4], (s32)&particle->initial[5],
                  (s32)&particle->initial[6], (s32)&particle->initial[7], (s32)&particle->initial[8]);
    particle->position[1] = particle->initial[1];
    particle->position[2] = particle->initial[2];
    particle->rotation[0] = particle->initial[3];
    x = particle->initial[0];
    particle->rotation[1] = particle->initial[4];
    particle->position[0] = x;
    particle->rotation[2] = particle->initial[5];
    particle->scale[0] = particle->initial[6];
    particle->scale[1] = particle->initial[7];
    particle->scale[2] = particle->initial[8];
    dx = x - *(f32 *)(actor + 0x14);
    dy = (particle->position[1] - *(f32 *)(actor + 0x18)) - 30.0f;
    dz = particle->position[2] - *(f32 *)(actor + 0x1C);
    length = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    if (length == 0.0f) {
        length = 1.0f;
    }
    length = 1.0f / length;
    particle->velocityX = dx * length;
    particle->velocityY = dy * length;
    particle->velocityZ = dz * length;
}
f32 func_150484A0(f32, f32);
/* Used-input contract: raw callers set only f12; the matched callee
 * overwrites its other reconstructed parameter before every read. */
f32 func_150487E0(f32);
void vec3Scale(void *, f32, void *);
f32 func_150AD780(f32);
void func_150AD8B0(f32 *, f32 *, f32 *);
f32 func_150AD900(f32 *, f32 *);
f32 func_150AD930(f32 *);

void decomposeMatrix(u8 *source, s32 outPosX, s32 outPosY, s32 outPosZ,
                   s32 outAngleX, s32 outAngleY, s32 outAngleZ, s32 outScaleX,
                   s32 outScaleY, s32 outScaleZ) {
    f32 matrix[4][4];
    s32 i;
    f32 cross[3];
    f32 pad;
    f32 length;
    f32 angle_x;
    f32 angle_y;
    f32 angle_z;
    f32 pad2;

    func_10023A10(source, matrix, 0x40);
    *(f32 *)outPosX = matrix[3][0];
    *(f32 *)outPosY = matrix[3][1];
    *(f32 *)outPosZ = matrix[3][2];
    for (i = 0; i < 3; i++) {
        length = func_150AD930(matrix[i]);
        if (length == 0.0f) {
            length = 0.0001f;
        }
        if (i == 0) {
            *(f32 *)outScaleX = length;
        } else if (i == 1) {
            *(f32 *)outScaleY = length;
        } else {
            *(f32 *)outScaleZ = length;
        }
        vec3Scale(matrix[i], 1.0f / length, matrix[i]);
    }
    func_150AD8B0(matrix[1], matrix[2], cross);
    if (func_150AD900(matrix[0], cross) < 0.0f) {
        *(f32 *)outScaleX = -*(f32 *)outScaleX;
        *(f32 *)outScaleY = -*(f32 *)outScaleY;
        *(f32 *)outScaleZ = -*(f32 *)outScaleZ;
        for (i = 0; i < 3; i++) {
            matrix[i][0] = -matrix[i][0];
            matrix[i][1] = -matrix[i][1];
            matrix[i][2] = -matrix[i][2];
        }
    }
    angle_y = func_150487E0(-matrix[0][2]);
    if (func_150AD780(angle_y) != 0.0f) {
        angle_x = func_150484A0(matrix[1][2], matrix[2][2]);
        angle_z = func_150484A0(matrix[0][1], matrix[0][0]);
    } else {
        angle_x = func_150484A0(matrix[1][0], matrix[1][1]);
        angle_z = 0.0f;
    }
    *(f32 *)outAngleX = angle_x * 57.295776f;
    *(f32 *)outAngleY = angle_y * 57.295776f;
    *(f32 *)outAngleZ = angle_z * 57.295776f;
}
/* Call context: func_15043EC8: matched US definition in src/done/game/game_71240.c */
/* Call context: func_150A7A48: unique active project prototype */
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150A7A48(void *, void *, void *);

void func_150A7CB0(void *, f32, f32, f32);
void func_150A7DA0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);

void func_1503E82C(s32 actorIndex) {
    s32 count;
    s32 i;
    s8 *list;
    s32 parentIndex;
    u8 *bone;
    f32 matrix[4][4];

    if (*(s32 *)((actorIndex * 0x32C) + actors + 0x1D4) != 0) {
        count = D_80098914[actorDebrisSlots[actorIndex].type];
        list = D_80084454[actorDebrisSlots[actorIndex].type];
        for (i = 0; i < count; i++) {
            if ((list[i] == -2) || (actorDebrisSlots[actorIndex].bones[i].active == 0)) {
                continue;
            }
            bone = *(u8 **)((actorIndex * 0x32C) + actors + 0x1D4) + (i << 6);
            parentIndex = D_80084454[actorDebrisSlots[actorIndex].type][i];
            if (parentIndex != -1) {
                func_150A7DA0(matrix, actorDebrisSlots[actorIndex].bones[i].position[0], actorDebrisSlots[actorIndex].bones[i].position[1], actorDebrisSlots[actorIndex].bones[i].position[2]);
                func_150A7A48(matrix, *(u8 **)((actorIndex * 0x32C) + actors + 0x1D4) + (parentIndex << 6), matrix);
                func_150A8050(bone, actorDebrisSlots[actorIndex].bones[i].rotation[0], actorDebrisSlots[actorIndex].bones[i].rotation[1], actorDebrisSlots[actorIndex].bones[i].rotation[2]);
                func_150A7A48(bone, matrix, bone);
                func_150A7CB0(matrix, actorDebrisSlots[actorIndex].bones[i].scale[0], actorDebrisSlots[actorIndex].bones[i].scale[1], actorDebrisSlots[actorIndex].bones[i].scale[2]);
                func_150A7A48(matrix, bone, bone);
            } else {
                func_150A8050(bone, actorDebrisSlots[actorIndex].bones[i].rotation[0], actorDebrisSlots[actorIndex].bones[i].rotation[1], actorDebrisSlots[actorIndex].bones[i].rotation[2]);
                func_15043EC8(bone, actorDebrisSlots[actorIndex].bones[i].scale[0], actorDebrisSlots[actorIndex].bones[i].scale[1], actorDebrisSlots[actorIndex].bones[i].scale[2], actorDebrisSlots[actorIndex].bones[i].position[0], actorDebrisSlots[actorIndex].bones[i].position[1], actorDebrisSlots[actorIndex].bones[i].position[2]);
            }
        }
    }
}
void func_1503EA54(s32 actorIndex) {
    s32 count;
    s32 i;
    f32 dt;
    Game6B320Particle *p;

    count = D_80098914[actorDebrisSlots[actorIndex].type];
    dt = frameTicks;
    for (i = 0; i < count; i++) {
        if (actorDebrisSlots[actorIndex].bones[i].active == 0) {
            continue;
        }
        if (D_80084454[actorDebrisSlots[actorIndex].type][i] != -1) {
            continue;
        }
        p = &actorDebrisSlots[actorIndex].bones[i];
        p->position[0] += p->velocityX * dt;
        p->position[1] += p->velocityY * dt;
        p->position[2] += p->velocityZ * dt;
        p->rotation[0] += p->spinX * dt;
        p->rotation[1] += p->spinY * dt;
        p->rotation[2] += p->spinZ * dt;
        p->velocityY += p->gravity * dt;
    }
}

void func_1503EB70(void) {
}
extern f32 D_80098920;
extern f32 D_80098924;

void func_1503EB78(Game6B320Particle *particle, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    f32 spread[3];
    s32 mask;
    s32 base;
    f32 scale;

    /* arg1 and arg2 both prefer f12 (float parameters passed in a1/a2); the first one
     * coloured takes it, and the in-place arg2 (3 refs) outranks arg1 (1 ref) unless arg1
     * gets two more references (Q1417; ties go to the lower bit, arg1). */
    if (arg1 != 0.0f) { // FAKE: dead use raises arg1's priority so it colours f12 before arg2
    }
    if (arg1 != 0.0f) { // FAKE: as above
    }
    if (arg3 != 0) {
        mask = 0x80;
        base = 0x7F;
    } else {
        mask = 0xFF;
        base = 0;
    }
    scale = arg1 * D_80098920;
    arg2 *= D_80098920;
    spread[0] = scale;
    spread[2] = scale;
    spread[1] = arg2;
    if (arg3 != 0) { // FAKE: no-code block boundary before the loop; without it the frame grows by an 8-byte uopt temp (0x68)
    }
    for (i = 0; i < 3; i++) {
        (&particle->velocityX)[i] *= (f32)(s32)((randomU32() & mask) + base) * spread[i] + 2.0f;
    }
    for (i = 0; i < 3; i++) {
        (&particle->spinX)[i] = (f32)((s32)(randomU32() & 0xFF) - 0x80) * 0.03125f;
    }
    particle->gravity = D_80098924;
}
void collisionSelectSet(s32);
s32 func_1510F8D8(s32, s32, s32, s32 *);
extern f32 D_80098928;
extern f32 D_8009892C;

void func_1503ECA0(s32 actorIndex) {
    Game6B320Slot *slot;
    Game6B320Particle *particle;
    f32 floor;
    f32 velocityY;
    s32 index;
    s32 count;

    collisionSelectSet(0);
    slot = &actorDebrisSlots[actorIndex];
    count = D_80098914[slot->type];
    for (index = 0; index < count; index++) {
        if (slot->bones[index].active != 0) {
            particle = &slot->bones[index];
            if (D_80084454[slot->type][index] == -1 && particle->gravity != 0.0f) {
                floor = func_1510F8D8((s32)particle->position[0], (s32)particle->position[1],
                                      (s32)particle->position[2], 0) + 5;
                if (particle->position[1] < floor) {
                    velocityY = particle->velocityY;
                    particle->position[1] = floor;
                    if (velocityY < -4.0f) {
                        particle->velocityX = particle->velocityX * 0.8f;
                        particle->velocityY = velocityY * -0.5f;
                        particle->velocityZ = particle->velocityZ * 0.8f;
                        particle->spinX = particle->spinX * -1.0f;
                        particle->spinY = particle->spinY * 0.4f;
                        particle->spinZ = particle->spinZ * -1.0f;
                    } else {
                        particle->spinZ = 0.0f;
                        particle->spinY = 0.0f;
                        particle->spinX = 0.0f;
                        particle->gravity = 0.0f;
                        particle->velocityZ = 0.0f;
                        particle->velocityY = 0.0f;
                        particle->velocityX = 0.0f;
                    }
                }
            }
        }
    }
}
void func_1503EEB8(void) {

}
void actorDestroy(u8 *, s32);
void func_1503ECA0(s32);

void func_1503EEC0(s32 actorIndex) {
    Game6B320Slot *slot;
    s32 timer;

    func_1503ECA0(actorIndex);
    slot = &actorDebrisSlots[actorIndex];
    timer = slot->timer;
    timer -= frameTicks;
    slot->timer = timer;
    if (timer <= 0) {
        actorDestroy(actors + (actorIndex * 0x32C), 1);
    }
}
s32 func_1503EF4C(s32 type, s32 group, s32 actorIndex) {
    Game6B320MaskPair *base;
    u32 tmp1;
    u32 *tmp2;
    Game6B320MaskPair *pair;
    u32 first;

    base = D_8008446C[type];
    pair = (Game6B320MaskPair *)((u8 *)base + (group * sizeof(*pair)));
    first = pair->first;
    tmp2 = &D_800C6668[actorIndex].bits;
    if ((first == 0 || D_800C6664[actorIndex].bits & (tmp1 = first)) && (((*pair).second == 0) || *tmp2 & (*pair).second)) { // FAKE: tmp1 copy and (*pair).second spelling steer the mask test scheduling
        return 1;
    }
    return 0;
}
extern u8 D_80098914[];

void func_1503EFC4(s32 actorIndex) {
    Game6B320Slot *slot;
    s32 count;
    s32 i;

    slot = &actorDebrisSlots[actorIndex];
    slot->timer = 0x78;
    count = D_80098914[slot->type];
    for (i = 0; i < count; i++) {
        slot->bones[i].velocityY =
            (f32)((s32)(randomU32() % 20U) - 5);
    }
}
/* Call context: func_1503EB78: unique active project prototype */
void func_1503EB78(Game6B320Particle *, f32, f32, s32);

void func_1503F078(void *particle, s32 unused) {
    func_1503EB78(particle, 2.0f, 2.0f, 0);
}
void func_1503EB78(Game6B320Particle *arg0, f32 arg1, f32 arg2, s32 arg3);

void func_1503F0AC(void *particle, u8 unused) {
    func_1503EB78(particle, 1.0f, 2.0f, 1);
}
/* Call context: func_1503EB78: unique active project prototype */

void func_1503F0D8(void *particle, s32 unused) {
    func_1503EB78(particle, 2.06f, 3.0f, 1);
}
typedef struct {
    s32 field_0;
    u8 pad_4[0x328];
} Game6B320EntityRecordField94;

extern Game6B320EntityRecordField94 D_800CC364[];

void func_1503F108(s32 actorIndex) {
    actorDebrisSlots[actorIndex].timer = 0x8C;
    D_800CC364[actorIndex].field_0 = 6;
    actorDebrisSlots[actorIndex].bones[4].velocityY = 10.0f;
}
s32 func_1503EF4C(s32, s32, s32);
typedef struct Game6B320TimerColumn {
    s16 value;
    u8 pad2[0xE];
} Game6B320TimerColumn;

extern Game6B320TimerColumn D_800C666C[];

void func_1503F16C(s32 actorIndex) {
    u8 *actor;

    D_800C666C[actorIndex].value = 0x12C;
    if (func_1503EF4C(2, 0, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) |= 0x40;
        *(s32 *)(actor + 0x94) &= ~0x200;
    }
    if (func_1503EF4C(2, 1, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) |= 0x80;
        *(s32 *)(actor + 0x94) &= ~0x100;
    }
    if (func_1503EF4C(2, 2, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) &= ~0x400;
    }
}
void func_1503E260(s32);

void func_1503F2B0(s32 actorIndex) {
    Game6B320Slot *slot;
    u8 *actor;

    func_1503ECA0(actorIndex);
    slot = &actorDebrisSlots[actorIndex];
    slot->timer -= frameTicks;
    if (slot->timer > 0) {
        return;
    }
    func_1503E260(actorIndex);
    if (func_1503EF4C(2, 0, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) |= 8;
    }
    if (func_1503EF4C(2, 1, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) |= 4;
    }
    if (func_1503EF4C(2, 2, actorIndex) != 0) {
        actor = actors + actorIndex * 0x32C;
        *(s32 *)(actor + 0x94) |= 2;
    }
}
void *func_10022EC0(void *, const void *, u32);
void func_151EFEB8(void *, s32);
extern u8 matricesAreFixedPoint;

void func_1503F404(s32 matrix, s32 outPosX, s32 outPosY, s32 outPosZ, s32 outAngleX,
                   s32 outAngleY, s32 outAngleZ, s32 outScaleX, s32 outScaleY, s32 outScaleZ) {
    u8 matrixCopy[0x40];

    if (matricesAreFixedPoint != 0) {
        func_151EFEB8(matrixCopy, matrix);
    } else {
        func_10022EC0(matrixCopy, (void *)matrix, 0x40U);
    }
    decomposeMatrix(matrixCopy, outPosX, outPosY, outPosZ, outAngleX, outAngleY, outAngleZ, outScaleX, outScaleY, outScaleZ);
}

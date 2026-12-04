#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_14C3F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_complete_11ef40.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1511F4D0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 x, y, z, radius, angle, dx, dz;
    s16 timer;
    u8 pad1E[6];
} Game11EF40Motion;

s32 func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 getPathNodePosition(s32, f32 *, f32 *, f32 *);
s32 findPathNodeById(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 maxPlayerIndex, frameTicks;
extern f32 D_800A3378;
extern u8 actors[];
extern s32 cameras;

void func_1511EF40(u8 *object) {
    u8 *player;
    f32 x, y, z, angle;
    Game11EF40Motion *motion;
    u8 *actor;
    f32 dx;

    if (*(Game11EF40Motion **)(object + 0x7C) == NULL) {
        motion = *(Game11EF40Motion **)(object + 0x7C) = (Game11EF40Motion *)func_10003C40(0x24, 1, 0, 0);
        func_100226F0(motion, 0x24);
    } else {
        motion = *(Game11EF40Motion **)(object + 0x7C);
    }
    if (motion->timer > 0) {
        motion->timer -= frameTicks;
        if (motion->timer <= 0) {
            actor = (u8 *)cameras + *(s32 *)(object + 0x84) * 0x9A0;
            cameraPopState(actor, 0xA);
        }
    }
    if (*(s32 *)(object + 0x80) == 1) {
        player = actors + *(s32 *)(object + 0x84) * 0x32C;
        *(s16 *)(object + 0x10) = (s32)*(f32 *)(player + 0x14);
        *(s16 *)(object + 0x12) = (s16)*(f32 *)(player + 0x18) + 100;
        *(s16 *)(object + 0x14) = (s32)*(f32 *)(player + 0x1C);
        getPathNodePosition(findPathNodeById(0x28), &x, &y, &z);
        motion->dx = (x - *(f32 *)(player + 0x14)) * 0.5f;
        dx = motion->dx;
        motion->dz = (z - *(f32 *)(player + 0x1C)) * 0.5f;
        angle = motion->dz;
        motion->x = *(f32 *)(player + 0x14) + dx;
        motion->y = *(f32 *)(player + 0x18) + 100.0f;
        motion->z = *(f32 *)(player + 0x1C) + angle;
        motion->radius = sqrtf(dx * dx + angle * angle);
        motion->angle = -90.0f;
        *(s32 *)(object + 0x80) = 2;
        return;
    }
    if (*(s32 *)(object + 0x80) == 2) {
        if (maxPlayerIndex >= *(s32 *)(object + 0x84)) {
            actor = (u8 *)cameras + *(s32 *)(object + 0x84) * 0x9A0;
            if (*(s32 *)(actor + 0x2C) != 0x400000) {
                cameraPushState(actor, 0x400000, 0, *(s32 *)(actor + 0x134), 0xA);
            }
            *(f32 *)(actor + 0x2BC) = *(s16 *)(object + 0x10);
            *(f32 *)(actor + 0x2C0) = *(s16 *)(object + 0x12);
            *(f32 *)(actor + 0x2C4) = *(s16 *)(object + 0x14);
            *(Vec3f *)(actor + 0x2A4) = *(Vec3f *)(actor + 0x2BC);
            *(f32 *)(actor + 0x2F8) = 0.0f;
            *(f32 *)(actor + 0x300) = 0.0f;
            *(f32 *)(actor + 0x2FC) = 300.0f;
            motion->timer = 60;
        }
        angle = (motion->angle * D_800A3378) / 180.0f;
        *(s16 *)(object + 0x12) = (s32)(func_15047C00(angle) * motion->radius + motion->y);
        dx = func_15047D60(angle);
        *(s16 *)(object + 0x10) = (s32)(motion->x + motion->dx * dx);
        *(s16 *)(object + 0x14) = (s32)(motion->z + motion->dz * dx);
        motion->angle += (f32)frameTicks;
        if (motion->angle > 90.0f) {
            motion->angle = 90.0f;
            *(s32 *)(object + 0x80) = 0;
            *(s8 *)(object + 0x6E) = 1;
            if (maxPlayerIndex >= *(s32 *)(object + 0x84)) cameraPopState(actor, 0xA);
        }
    }
}

void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placedObjectBuildTransform();
extern s32 currentLevel;

void func_1511F31C(u8 *arg0) {
    u8 transform[0x48];
    f32 x;
    f32 y;
    f32 z;
    void *object;
    u16 type;

    type = *(u16 *)(arg0 + 0x3E);
    if ((*(u16 *)(arg0 + 0x54) == 0x8005) && (currentLevel == 0x35)) {
        object = placedObjectFindById(type);
        if (object != 0) {
            placedObjectBuildTransform(transform, object);
            matrixTransformPoint(transform, -3.0f, 223.0f, 549.0f, &x, &y, &z);
            *(s16 *)(arg0 + 0x10) = (s16)(s32)x;
            *(s16 *)(arg0 + 0x12) = (s16)(s32)y;
            *(s16 *)(arg0 + 0x14) = (s16)(s32)z;
        }
    }
}
extern s32 frameTicks;

void func_1511F3E8(void *object) {
    s32 temp_t2;
    s32 temp_v1;

    if (*(s32 *)((u8 *)object + 0x7C) == 0) {
        temp_t2 = *(s32 *)((u8 *)object + 0x3C);
        *(s32 *)((u8 *)object + 0x80) = (s32) (((temp_t2 >> 0x10) & 0xFFFF) * 0x3C);
        *(s32 *)((u8 *)object + 0x7C) = 1;
    }
    temp_t2 = *(s32 *)((u8 *)object + 0x3C);
    temp_v1 = *(s32 *)((u8 *)object + 0x80);
    temp_t2 = (temp_t2 & 0xFFFF) * 0x3C;
    if (temp_v1 != 0) {
        if (frameTicks < temp_v1) {
            *(s32 *)((u8 *)object + 0x80) = (s32) (temp_v1 - frameTicks);
            return;
        }
        *(s32 *)((u8 *)object + 0x80) = 0;
        *(s32 *)((u8 *)object + 0x84) = temp_t2;
        return;
    }
    if (frameTicks < *(s32 *)((u8 *)object + 0x84)) {
        *(s32 *)((u8 *)object + 0x84) -= frameTicks;
        *(s8 *)((u8 *)object + 0x8A) = (s8) ((s32) (*(s32 *)((u8 *)object + 0x84) * 0xFF) / temp_t2);
        return;
    }
    *(s8 *)((u8 *)object + 0x6E) = 1;
}
void func_1511F4D0(u8 *object) {
    s32 mode;
    s32 low;
    s32 high;
    s32 extent;
    s32 next;
    s32 offset;
    s32 pad;
    s32 base[2];

    mode = object[0x73] & 3;
    low = object[0x73] & 4;
    if (low == 4) {
        if (mode == 2) {
            mode = 0;
        } else if (mode == 1) {
            mode = 3;
        }
    }
    extent = *(s32 *)(object + 0x3C);
    extent *= *(f32 *)(object + 0x30);
    low = *(s32 *)(object + 0x84) & 0xFFFF;
    high = (*(s32 *)(object + 0x84) >> 16) & 0xFFFF;
    if (*(s32 *)(object + 0x7C) == 0) {
        *(s32 *)(object + 0x7C) = ((*(s16 *)(object + 0x12) & 0xFFFF) << 16) | (*(s16 *)(object + 0x10) & 0xFFFF);
        if (mode == 3) {
            low = 13;
            high = 13;
        } else {
            high = 0;
            low = 0;
        }
    }
    base[0] = (s16)(*(s32 *)(object + 0x7C) & 0xFFFF);
    base[1] = (s16)((*(s32 *)(object + 0x7C) >> 16) & 0xFFFF);
    if (mode == 2) {
        next = low + frameTicks;
        low = (next < 13) ? next : 13;
        if (low >= 9) {
            next = high + frameTicks;
            if (next < 13) {
                high = next;
            } else {
                high = 13;
                mode = 3;
            }
        }
    } else if (mode == 1) {
        next = high - frameTicks;
        high = (next > 0) ? next : 0;
        if (high < 4) {
            next = low - frameTicks;
            if (next > 0) {
                low = next;
            } else {
                low = 0;
                mode = 0;
            }
        }
    }
    *(s16 *)(object + 0x12) = base[1] + (low * extent) / 13;
    *(s16 *)(object + 0xB2) = base[1] - ((extent + 1) * low) / 13;
    offset = (high * extent) / 13;
    *(s16 *)(object + 0x150) = base[0] - offset;
    *(s16 *)(object + 0x1F0) = base[0] + offset;
    *(s32 *)(object + 0x84) = (low & 0xFFFF) | ((high & 0xFFFF) << 16);
    object[0x73] &= ~3;
    object[0x73] |= mode;
}

void func_1511F768(s32 *object, s32 unused) {
    if (object[0x20] == 0) {
        object[0x20] = 1;
    }
}
f32 func_15047C00(f32);
extern u8 levelJustLoaded;

void func_1511F788(void *object) {
    s32 state;
    f32 bob;
    s32 limit;
    f32 angle;
    s16 base;

    base = (s16)(s32)(*(f32 *)((u8 *)object + 0x18) + (f32)*(s16 *)((u8 *)object + 0x12));
    limit = *(s32 *)((u8 *)object + 0x3C);
    limit = limit * 60 / 60;
    if (levelJustLoaded != 0) {
        *(s32 *)((u8 *)object + 0x7C) = randomU32() & 0xFFFF;
    }
    angle = (f32)*(s32 *)((u8 *)object + 0x7C) * 0.005493164f;
    bob = func_15047C00(angle) * 25.0f;
    *(f32 *)((u8 *)object + 0x18) = bob;
    *(s32 *)((u8 *)object + 0x7C) += frameTicks * 10;
    state = *(s32 *)((u8 *)object + 0x80);
    if (state == 1) {
        *(s32 *)((u8 *)object + 0x84) += frameTicks;
        if (limit < *(s32 *)((u8 *)object + 0x84)) {
            *(s32 *)((u8 *)object + 0x80) = 2;
        }
    } else if (state == 2) {
        *(s16 *)((u8 *)object + 0x12) -= frameTicks;
        if (*(s16 *)((u8 *)object + 0x12) < -10000) {
            *(u8 *)((u8 *)object + 0x6E) = 1;
        }
    }
    *(s16 *)((u8 *)object + 0x5C) = (s32)((*(f32 *)((u8 *)object + 0x18) + (f32)*(s16 *)((u8 *)object + 0x12)) - (f32)base);
}
/* Call context: placedObjectFindById: unique active project prototype */

void placedObjectCopyPositionFromObject(void *object) {
    u8 *temp_v0;

    temp_v0 = placedObjectFindById(*(u8 *)((u8 *)object + 0x3F));
    if (temp_v0 != 0) {
        *(s16 *)((u8 *)object + 0x10) = (s16) *(s16 *)((u8 *)temp_v0 + 0x10);
        *(s16 *)((u8 *)object + 0x12) = (s16) *(s16 *)((u8 *)temp_v0 + 0x12);
        *(s16 *)((u8 *)object + 0x14) = (s16) *(s16 *)((u8 *)temp_v0 + 0x14);
    }
}

#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A48C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15177410
 * - func_15177A94
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct R4C1A48C0Vtx {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
} R4C1A48C0Vtx;

typedef struct R4C1A48C0Item {
    u8 id;
    u8 flags;
    u8 mode;
    u8 pad3;
    u8 f4[0x14];
    u8 f18[8];
    s32 f20;
    s32 f24;
    s32 f28;
} R4C1A48C0Item;

typedef struct R4C1A48C0Object {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    s16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    u8 pad18[8];
    R4C1A48C0Vtx *f20[2];
    R4C1A48C0Vtx *f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[0x37];
    u8 f6F;
} R4C1A48C0Object;

void *placedObjectFindById(u8);
void func_150A6FA0(void *, u16, u8 *, s32, s32, void *);
void func_150A70C0(void *, u16, u8 *, s32, void *);
void func_150A71C8(void *, u16, u8 *, u8 *, s32, void *);
void func_150A7360(void *, u16, u8 *, u8 *, s32, s32, void *);
void func_150A751C(void *, u16, u8 *, s32, s32, s32, void *);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placedObjectBuildTransform(void *, void *);
extern R4C1A48C0Item *D_800DD410[2];
extern u8 D_800DD418;
extern u8 drawBufferIndex;

typedef struct D9JItemParams {
    f32 falloff;
    f32 strength;
    s16 radius;
    s16 x;
    s16 y;
    s16 z;
    s16 f10;
    s8 f12;
    s8 f13;
} D9JItemParams;
#define D9J_PARAMS(item) ((D9JItemParams *)(item)->f4)

void *func_10003C40(s32, s32, s32, s32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A71C0;
extern f32 D_800A71C4;
extern f32 D_800A71C8;
extern f32 D_800A71CC;
extern f32 D_800A71D0;

void func_15177410(u8 flags, u8 id, s16 x, s16 y, s16 z, f32 angle, u16 radius, f32 strength, s8 arg8, s8 arg9,
                   u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15) {
    R4C1A48C0Item *item;
    R4C1A48C0Object *obj;
    s32 i;
    s32 shared;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 pos[3];
    f32 distSq;
    s32 magnitude;
    s32 distance;
    R4C1A48C0Item *other;
    f32 cosine;
    f32 sine;
    f32 radians;
    u8 heading;

    item = func_10003C40(0x2C, 1, 0, 0);
    if (item == NULL) {
        return;
    }
    D_800DD410[D_800DD418++] = item;
    obj = placedObjectFindById(id);
    item->id = id;
    item->flags = flags;
    shared = 0;
    for (i = 0; i < D_800DD418 - 1; i++) {
        other = D_800DD410[i];
        if (other->id == id) {
            shared = 1;
            break;
        }
    }
    item->mode = shared;
    pos[0] = x - obj->f10;
    pos[1] = y - obj->f12;
    pos[2] = z - obj->f14;
    D9J_PARAMS(item)->x = pos[0];
    D9J_PARAMS(item)->y = pos[1];
    D9J_PARAMS(item)->z = pos[2];
    D9J_PARAMS(item)->radius = radius;
    D9J_PARAMS(item)->strength = strength;
    D9J_PARAMS(item)->f10 = 0;
    D9J_PARAMS(item)->f12 = arg8;
    D9J_PARAMS(item)->f13 = arg9;
    if (radius != 0) {
        scale = D_800A71C0;
        D9J_PARAMS(item)->falloff = 1.0f / ((radius * scale) * (radius * scale));
    } else {
        D9J_PARAMS(item)->falloff = 0.0f;
        scale = D_800A71C4;
    }
    if ((flags & 3) == 1) {
        item->f18[0] = arg10;
        item->f18[1] = arg11;
        item->f18[2] = arg12;
        item->f18[3] = arg13;
        item->f18[4] = arg14;
        item->f18[5] = arg15;
    }
    item->f24 = (s32)func_10003C40(obj->f16, 1, 0, 0);
    if ((flags & 3) == 2) {
        item->f28 = (s32)func_10003C40(obj->f16, 1, 0, 0);
    }
    if ((flags & 4) == 4) {
        item->f20 = (s32)func_10003C40(obj->f16 * 4, 1, 0, 0);
    }
    if ((flags & 0x10) == 0x10) {
        radians = -angle * D_800A71C8;
        sine = func_15047D60(radians);
        cosine = func_15047C00(radians);
        heading = angle * D_800A71CC;
    }
    for (i = 0; i < obj->f16; i++) {
        if ((flags & 0x10) == 0) {
            dx = obj->f28[i].x - pos[0];
            dy = obj->f28[i].y - pos[1];
            dz = obj->f28[i].z - pos[2];
            dx *= dx;
            dy *= dy;
            dz *= dz;
            distSq = dx + dy + dz;
            if (distSq) {
                distSq = sqrtf(distSq);
            }
            magnitude = distSq * scale;
            distance = magnitude;
        } else if ((flags & 0x10) == 0x10) {
            dx = obj->f28[i].x - pos[0];
            dz = obj->f28[i].z - pos[2];
            dz = -dx * sine + dz * cosine;
            magnitude = dz * scale;
            distance = magnitude;
            if (magnitude < 0) {
                magnitude = -magnitude;
            }
        }
        ((u8 *)item->f24)[i] = arg9 * distance;
        if ((flags & 4) == 4) {
            magnitude = magnitude - radius * scale;
            if (magnitude >= 0) {
                ((f32 *)item->f20)[i] = 0.0f;
            } else {
                ((f32 *)item->f20)[i] = D9J_PARAMS(item)->falloff * strength * (magnitude * magnitude);
            }
        }
        if ((flags & 3) == 2) {
            if ((flags & 0x10) == 0x10) {
                ((u8 *)item->f28)[i] = heading;
            } else {
                radians = func_150484A0(dx, dz);
                ((u8 *)item->f28)[i] = radians * D_800A71D0;
            }
        }
    }
}

void func_15177A94(void) {
    s32 i;
    s32 j;
    R4C1A48C0Item *item;
    R4C1A48C0Object *obj;
    u8 matrix[0x40];
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < D_800DD418; i++) {
        item = D_800DD410[i];
        obj = placedObjectFindById(item->id);
        if (obj->f6F & 0xF) {
            void *src;

            if (item->mode == 0) {
                src = obj->f28;
            } else {
                src = obj->f20[drawBufferIndex];
            }
            if ((item->flags & 3) == 1) {
                if ((item->flags & 4) == 4) {
                    func_150A7360(obj->f20[drawBufferIndex], obj->f16, item->f4, item->f18, item->f24, item->f20, src);
                } else {
                    func_150A71C8(obj->f20[drawBufferIndex], obj->f16, item->f4, item->f18, item->f24, src);
                }
            } else if ((item->flags & 3) == 0) {
                if ((item->flags & 4) == 4) {
                    func_150A6FA0(obj->f20[drawBufferIndex], obj->f16, item->f4, item->f24, item->f20, src);
                } else {
                    func_150A70C0(obj->f20[drawBufferIndex], obj->f16, item->f4, item->f24, src);
                }
            } else if ((item->flags & 3) == 2 && (item->flags & 4) == 4) {
                func_150A751C(obj->f20[drawBufferIndex], obj->f16, item->f4, item->f28, item->f24, item->f20, src);
            }
        }
    }
    for (i = 0; i < D_800DD418; i++) {
        item = D_800DD410[i];
        if (((R4C1A48C0Object *)placedObjectFindById(item->id))->f6F & 0xF) {
            if (item->mode == 0) {
                obj = placedObjectFindById(item->id);
                if (obj->f0 == 0.0f && obj->f4 == 0.0f && obj->f8 == 0.0f && obj->f2C == 1.0f && obj->f30 == 1.0f && obj->f34 == 1.0f) {
                    for (j = 0; j < obj->f16; j++) {
                        obj->f20[drawBufferIndex][j].x = obj->f28[j].x + obj->f10;
                        obj->f20[drawBufferIndex][j].y = obj->f20[drawBufferIndex][j].y + obj->f12;
                        obj->f20[drawBufferIndex][j].z = obj->f28[j].z + obj->f14;
                    }
                } else {
                    placedObjectBuildTransform(matrix, obj);
                    for (j = 0; j < obj->f16; j++) {
                        matrixTransformPoint(matrix, (f32)obj->f28[j].x, (f32)obj->f20[drawBufferIndex][j].y, (f32)obj->f28[j].z, &x, &y, &z);
                        obj->f20[drawBufferIndex][j].x = (s32)x;
                        obj->f20[drawBufferIndex][j].y = (s32)y;
                        obj->f20[drawBufferIndex][j].z = (s32)z;
                    }
                }
            }
        }
        if (i == 3) {} // FAKE: extra reference to i so uopt colours it (fp) ahead of the strength-reduced pointer
    }
}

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

#pragma GLOBAL_ASM("asm/nonmatchings/game_1A48C0/func_15177410.s")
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

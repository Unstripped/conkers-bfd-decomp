#include "types.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_30E90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150039E0
 * - func_150045C4
 * - func_150049A4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_30E90/func_150039E0.s")
extern s32 placedObjects;
extern u8 D_800DBF88;
extern s32 D_800DBF8C;
extern s32 D_800DBF90;

void func_15004574(void) {
    void *temp_v1;

    if (D_800DBF88 != 0xFF) {
        temp_v1 = (u8 *)placedObjects + (D_800DBF88 * 0xA0);
        D_800DBF8C = *(s32 *)((u8 *)temp_v1 + 0x1C);
        D_800DBF90 = *(s32 *)((u8 *)temp_v1 + 0x28);
    }
}

void func_150045BC(void) {
}
void func_10023A10(void *, void *, s32);
void func_15004A4C(void);
void func_150A44F0(s32, void *, s32);
void func_150A7790(void *, s32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7BC0(void *);
void func_1511490C(void *, void *);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void collisionSelectSet(s32);
void func_151150B0(s32);
void func_15116058(void *);
void func_15116110(void *);
extern s32 *placedObjectMatrixBuffers[];
extern f32 D_800959D0, D_800959D4;
extern u8 drawBufferIndex;
extern s16 D_800D37E0;
extern u8 D_800DBF08[], D_800DBF48[];
extern s32 placedObjectCount;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150045C4 CURRENT (2577) */
void func_150045C4(s32 arg0) {
    s32 index;
    s32 count;
    f32 matrix[16];
    s32 offset;
    s32 flags;
    f32 height;
    s32 hit;
    f32 x, y, z;
    s32 vertexIndex;
    s32 vertexOffset;
    u8 *object;

    func_15004A4C();
    func_150A7BC0(D_800DBF08);
    func_150A7BC0(D_800DBF48);
    count = placedObjectCount;
    index = 0;
    offset = 0;
    if (count > 0) {
        do {
            object = (u8 *)(offset + placedObjects);
            if (*(s32 *)(object + 0x38) == 0 ||
                (s32)func_15116058 == *(s32 *)(object + 0x38) ||
                (s32)func_15116110 == *(s32 *)(object + 0x38)) {
                object[0x4E] = 3;
            }
            if (!(object[0x70] & 1)) {
                func_1511490C(matrix, object);
                vertexOffset = index << 6;
                func_150A7790(matrix, *placedObjectMatrixBuffers[drawBufferIndex] + vertexOffset);
                vertexIndex = drawBufferIndex;
                count = vertexIndex == 0;
                func_10023A10((void *)(*placedObjectMatrixBuffers[vertexIndex] + vertexOffset),
                             (void *)(*placedObjectMatrixBuffers[count] + vertexOffset), 0x40);
            }
            if ((s32)func_151150B0 == *(s32 *)(object + 0x38)) {
                *(s32 *)(object + 0x38) = 0;
            }
            if ((object[0x70] & 1) == 1) {
                vertexIndex = 0;
                func_1511490C(matrix, object);
                vertexOffset = 0;
                if (*(u16 *)(object + 0x16) > 0) {
                    do {
                        matrixTransformPoint(matrix, *(s16 *)(*(u8 **)(object + 0x28) + vertexOffset + 0), *(s16 *)(*(u8 **)(object + 0x28) + vertexOffset + 2), *(s16 *)(*(u8 **)(object + 0x28) + vertexOffset + 4), &x, &y, &z);
                        vertexIndex++;
                        *(s16 *)(*(u8 **)(object + 0x20) + vertexOffset) = (s32)x;
                        *(s16 *)(*(u8 **)(object + 0x20) + vertexOffset + 2) = (s32)y;
                        *(s16 *)(*(u8 **)(object + 0x20) + vertexOffset + 4) = (s32)z;
                        vertexOffset += 0x10;
                    } while (vertexIndex < *(u16 *)(object + 0x16));
                }
                func_10023A10(*(void **)(object + 0x20), *(void **)(object + 0x24),
                             *(u16 *)(object + 0x16) * 0x10);
            }
            collisionSelectSet(2);
            if ((object[0x6F] & 0x80) == 0x80 && (object[0x4F] & 0x60) != 0x20) {
                D_800D37E0 = index;
                func_150A44F0(1, &D_800D37E0, 1);
            }
            count = placedObjectCount;
            index++;
            offset += 0xA0;
        } while (index < count);
        index = 0;
    }
    offset = 0;
    if (count > 0) {
        do {
            object = (u8 *)(offset + placedObjects);
            if (object[0x6E] == 1) {
            } else if ((object[0x6F] & 0x20) == 0x20) {
                func_1510E7A4((s32)&hit, 0, (s32)&height, 0, (s32)&flags, 0,
                             *(s16 *)(object + 0x10), (f32)*(s16 *)(object + 0x12), *(s16 *)(object + 0x14),
                             (f32)*(s16 *)(object + 0x12), (u16)(index + 1), 0, D_800959D0, D_800959D4);
                *(s32 *)(object + 0x80) = hit;
                *(f32 *)(object + 0x84) = height;
                count = placedObjectCount;
            }
            vertexIndex = index + 1;
            index = vertexIndex;
            offset += 0xA0;
        } while (vertexIndex < count);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150045C4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_30E90/func_150045C4.s")

void func_150049A4(s8 *displayList, s32 vertexOffset, s32 matrixOffset) {
    s32 i;

    for (i = 0; displayList[i << 3] != -0x21; i++) {
        switch (displayList[i << 3]) {
        case 0xDE:
            ((Gfx *)&displayList[i << 3])->words.w1 += vertexOffset;
            break;
        case 1:
            ((Gfx *)&displayList[i << 3])->words.w1 += vertexOffset;
            break;
        case -0x24:
            if ((u8)displayList[(i << 3) + 3] == 0xE) {
                ((Gfx *)&displayList[i << 3])->words.w1 += matrixOffset;
            }
            break;
        }
    }
}
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;

/* Semantic role: placed_object_reset_vertex_cache_slots.
 * Clear per-object cache-pointer/countdown slots without freeing payloads.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_15004A4C(void) {
    s32 objectIndex;
    s32 cacheSlotOffset;

    objectIndex = 0;
    cacheSlotOffset = 0;
    if (placedObjectCount > 0) {
        do {
            *(s32 *)(D_800DBEF8 + cacheSlotOffset) = 0;
            cacheSlotOffset += 4;
            *(u8 *)(D_800DBEFC + objectIndex) = 0;
            objectIndex += 1;
        } while (objectIndex < placedObjectCount);
    }
}
extern u16 D_800BE2A0;
extern u16 D_800BE2A2;
extern u16 D_800BE2A4;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15004AAC(void *object, s32 unused) {
    f32 scaleZ;
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 z;
    s32 maxDistSq = 0;
    s32 offset;
    s32 end;
    s32 distSq;
    s32 newRadius;
    Vtx *vertex;
    u16 vertexCount;
    u16 oldRadius;
    u16 count;

    count = *(u16 *)((u8 *)object + 0x16);
    vertexCount = count; // FAKE: redundant alias of count: without it offset/end/vertex/distSq take v1/a3/a2/a1 instead of a2/t0/a3/v1
    if (vertexCount > 0) {
        if (object && object && object) {} // FAKE: guard on object keeps count in a1 (lhu a1 at 0x10d0); removal or a one- or two-term guard gives v1
        offset = 0;
        vertex = *(Vtx **)((u8 *)object + 0x28);
        scaleZ = *(f32 *)((u8 *)object + 0x34);
        z = vertex->v.ob[2] * scaleZ; // FAKE: dead pre-loop product recomputed in the loop: without it scaleX/scaleY take f2/f14 (target f12/f16) and the z product f16 (f2)
        scaleX = *(f32 *)((u8 *)object + 0x2C);
        x = vertex->v.ob[0] * scaleX; // FAKE: dead pre-loop product recomputed in the loop: without it scaleY takes f14 (target f16) and the x product f16 (f14)
        scaleY = *(f32 *)((u8 *)object + 0x30);
        end = vertexCount * sizeof(Vtx);
        do {
            offset += sizeof(Vtx);
            z = vertex->v.ob[2] * scaleZ;
            x = vertex->v.ob[0] * scaleX;
            y = vertex->v.ob[1] * scaleY;
            distSq = z * z + (x * x + y * y);
            if (maxDistSq < distSq) {
                maxDistSq = distSq;
            }
            vertex++;
        } while (offset < end);
    }
    if (maxDistSq != 0) {
        oldRadius = *(u16 *)((u8 *)object + 0x50);
        newRadius = sqrtf(maxDistSq);
        if (!oldRadius) {
            *(u16 *)((u8 *)object + 0x50) = newRadius;
            *(u16 *)((u8 *)object + 0x52) = newRadius;
            D_800BE2A2++;
            return;
        }
        if (oldRadius < newRadius || *(u16 *)((u8 *)object + 0x52) < newRadius) {
            D_800BE2A0++;
            return;
        }
        D_800BE2A4++;
    }
}
extern u8 D_800DBF00;

/* Semantic role: placed_object_choose_id.
 * Exhaustion returns 255 in ascending mode or the starting ID in descending
 * mode; uniqueness is not guaranteed. arg0 is reused as start/fallback.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 func_15004BF0(s32 arg0) {
    typedef struct { u8 before[0x72]; u8 objectId; u8 after[0x2D]; } Entry;
    s32 objectIndex;
    s32 candidateObjectId;

    if (arg0 == 0) {
        candidateObjectId = 1;
        for (objectIndex = (arg0 = D_800DBF00); objectIndex < placedObjectCount; objectIndex++) {
            if (candidateObjectId == ((Entry *)placedObjects)[objectIndex].objectId) {
                candidateObjectId++;
                objectIndex = arg0 - 1;
            }
            if (candidateObjectId >= 0x100) {
                candidateObjectId = 0xFF;
                break;
            }
        }
    } else {
        arg0 = 0xFF - D_800DBF00;
        candidateObjectId = arg0;
        for (objectIndex = 0; objectIndex < placedObjectCount; objectIndex++) {
            if (candidateObjectId == ((Entry *)placedObjects)[objectIndex].objectId) {
                candidateObjectId--;
                objectIndex = -1;
            }
            if (candidateObjectId <= 0) {
                candidateObjectId = arg0;
                break;
            }
        }
    }
    return candidateObjectId;
}
void func_15004CE0(s8 *displayList, s32 matrixOffset) {
    s32 i;
    s8 *command;

    for (i = 0; displayList[i << 3] != -0x21; i++) {
        command = &displayList[i << 3];
        if (command[0] == -0x24 && (u8)command[3] == 0xE) {
            if (((Gfx *)command)->words.w1 < 0x80000000U) {
                ((Gfx *)command)->words.w1 += matrixOffset;
            }
        }
    }
}

#include "types.h"

/*
 * Reviewed source unit: src/game/game_DAFA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_exception_entry_family.md
 *
 * func_150ADAF0 and func_150AE280 are hand-written (handwritten_asm.json).
 * TODO: Implement these source-unit functions:
 * - func_150AE2A0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAFA0/func_150ADAF0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_DAFA0/func_150AE280.s")

extern f32 frameDelta;
extern f32 D_8009F750;
extern f32 D_8009F754;
extern f32 D_8009F758;
extern f32 D_8009F75C;
f32 wrapAngle(f32);
f32 func_15047D60(f32);

typedef struct GameDAFA0Spin {
    u8 pad0[0x20];
    f32 field_20;
    u8 pad24[4];
    f32 field_28;
    u8 pad2C[0x144];
    f32 angles[4];
} GameDAFA0Spin;

s32 func_150AE2A0(GameDAFA0Spin *arg0) {
    f32 *angles;

    arg0->angles[2] += D_8009F750 * frameDelta;
    arg0->angles[3] += D_8009F754 * frameDelta;
    angles = arg0->angles;
    angles[2] = wrapAngle(angles[2]);
    angles[3] = wrapAngle(angles[3]);
    arg0->field_20 = func_15047D60(angles[2]) * D_8009F758;
    arg0->field_28 = func_15047D60(angles[3]) * D_8009F75C;
    return 1;
}

s32 func_150AE35C(s32 arg0) {
    return 1;
}
typedef struct {
    s16 position[3];
    u16 flag;
    s16 s, t;
    u8 color[4];
} GameAE36CVertex;

void *func_10022EC0(void *, const void *, u32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrixBuildScaledRotation(void *, f32, f32, f32, f32, f32, f32, f32, f32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
extern f32 cameraAngleSine[], cameraAngleCosine[];

void *func_150AE36C(u8 *arg0, s16 arg1) {
    GameAE36CVertex *vertices;
    void *result;
    f32 dx;
    f32 dz;
    f32 z;
    f32 y;
    f32 x;
    f32 unused;
    s32 offset;
    f32 transform[4][4];
    u8 created;

    doubleBufferAcquire(arg0 + 0x100, arg1, 0x40, (void **)&vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            func_10022EC0(((void **)(arg0 + 0x100))[arg1], arg0 + 0xC0, 0x40);
            func_10022EC0(((u8 **)(arg0 + 0x100))[arg1] + 0x40, arg0 + 0xC0, 0x40);
        }
        offset = arg1 * 4;
    } else {
        return 0;
    }
    matrixBuildScaledRotation(transform, (*(f32 **)(arg0 + 0x160))[6], (*(f32 **)(arg0 + 0x160))[7], (*(f32 **)(arg0 + 0x160))[8],
        (*(f32 **)(arg0 + 0x160))[9], (*(f32 **)(arg0 + 0x160))[10], (*(f32 **)(arg0 + 0x160))[14], (*(f32 **)(arg0 + 0x160))[15], (*(f32 **)(arg0 + 0x160))[16]);
    matrixTransformPoint(transform, *(f32 *)(arg0 + 0x34),
        *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x3C), &x, &y, &z);
    dx = (*(f32 *)(arg0 + 0x2C)) * *(f32 *)((u8 *)cameraAngleCosine + offset);
    dz = (*(f32 *)(arg0 + 0x2C)) * *(f32 *)((u8 *)cameraAngleSine + offset);
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].position[0] = vertices[3].position[0] = (s32)(x + dx);
    vertices[0].position[1] = vertices[1].position[1] = (s32)y;
    vertices[0].position[2] = vertices[3].position[2] = (s32)(z - dz);
    vertices[1].position[0] = vertices[2].position[0] = (s32)(x - dx);
    vertices[2].position[1] = vertices[3].position[1] = (s32)(*(f32 *)(arg0 + 0x30) + y);
    vertices[1].position[2] = vertices[2].position[2] = (s32)(z + dz);
    return result;
}

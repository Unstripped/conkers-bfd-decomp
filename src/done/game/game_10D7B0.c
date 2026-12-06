#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10D7B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void *func_1513BAE8(void);
extern u8 D_80088980;

void func_150E0300(void) {
    if (D_80088980 == 0) {
        lightSetDisabledById(6, 0);
        func_1513BAE8();
        D_80088980 = 1;
    }
}
extern f32 D_800A0FB4;
extern f32 D_800A0FB8;
extern s32 D_800A5480[];

void func_150E0348(void *arg0, u8 arg1, s32 arg2) {
    typedef struct { s32 words[3]; } Copy3;
    struct {
        s32 sp18;
        s32 sp1C;
        u8 sp20;
        u8 pad21[3];
        void *sp24;
        s8 sp28;
        u8 pad29[3];
        Copy3 sp2C;
        f32 sp38;
        f32 sp3C;
        s16 sp40;
        s8 sp42;
        s8 sp43;
        s8 sp44;
        s8 sp45;
    } packet;

    packet.sp18 = 0;
    packet.sp1C = 0;
    packet.sp20 = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.sp28 = 0;
    packet.sp24 = arg0;
    packet.sp2C = *(Copy3 *)D_800A5480;
    packet.sp40 = 0x12C;
    packet.sp42 = 0x1B;
    packet.sp43 = 0xB;
    packet.sp44 = -1;
    packet.sp45 = 0;
    packet.sp38 = D_800A0FB4;
    packet.sp3C = D_800A0FB8;
    bloodDripCreate(&packet, 0, arg1, arg2);
}
/* Call context: randomU32: unique active declaration in the allowed source */
/* Call context: randomUnitFloat: unique active declaration in the allowed source */
/* Call context: yawPitchRadiusToVector: matched US definition in src/game/game_16EE20.c */
/* Call context: func_151A26EC: unique active project prototype */
f32 randomUnitFloat(void);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_151A26EC(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

extern f32 frameDeltaInverse;

void func_150E03F8(f32 x, f32 y, f32 z, f32 velocityX, f32 velocityY, f32 velocityZ, void *arg6) {
    f32 position[3];
    f32 direction[3];
    f32 acceleration[3];
    f32 scale;
    f32 sizeRandom;
    u32 randomB;
    u32 randomA;
    f32 alphaRandom;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    randomA = randomU32();
    randomB = randomU32();
    alphaRandom = randomUnitFloat();
    yawPitchRadiusToVector((s16) (randomA & 0xFF), (s16) ((randomB % 65U) - 0x20), alphaRandom * 5.87f, &direction[0]);
    scale = (randomUnitFloat() * 0.16900001f) + 0.186f;
    acceleration[0] = 0.0f;
    acceleration[1] = 0.0f;
    acceleration[2] = 0.0f;
    direction[0] += -velocityX * frameDeltaInverse * scale;
    direction[1] += -velocityY * frameDeltaInverse * scale;
    direction[2] += -velocityZ * frameDeltaInverse * scale;
    alphaRandom = randomUnitFloat();
    sizeRandom = randomUnitFloat();
    randomA = randomU32();
    randomB = randomU32();
    func_151A26EC(&position[0], &acceleration[0], &direction[0], 0.986891f, (alphaRandom * 0.23f) + -0.337f, (sizeRandom * 200.0f) + 150.0f, (randomA % 26U) + 0x28, (randomB % 201U) + 0x37, 0x1E, 0x14, 0, -1, 0x34, 0x35, 0x34, (s32) *((u8 *)arg6 + 0xC), (s32) *((u8 *)arg6 + 1));
}
extern f32 fadeEndDistance;
extern void *cameras;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_150E05F8(void *arg0) {
    f32 dx;
    f32 dy;
    f32 distance;
    f32 dz;
    s32 fade;
    dz = *(f32 *)((u8 *)cameras + 0x300) - (f32) *(s16 *)((u8 *)arg0 + 0x14);
    dx = *(f32 *)((u8 *)cameras + 0x2F8) - (f32) *(s16 *)((u8 *)arg0 + 0x10);
    dy = *(f32 *)((u8 *)cameras + 0x2FC) - (f32) *(s16 *)((u8 *)arg0 + 0x12);
    distance = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
    if (distance <= 2570.0f) {
        fade = 0xFF;
    } else if (distance >= fadeEndDistance) {
        fade = 0;
    } else {
        fade = 255 - (distance - 2570.0f) * (1 / (fadeEndDistance - 2570.0f)) * 255.0f;
    }
    *(s8 *)((u8 *)arg0 + 0x8A) = fade;
}
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
extern u8 D_80088988;
extern Vec3f D_800A0F70[];
extern Vec3f D_800A0F88[];

void func_150E06D8(void *arg0, u8 tableIndex, u8 arg2, s32 arg3) {
    f32 position[3];
    f32 dimensions[3];
    f32 *source;
    f32 *target;

    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return;
    }
    source = &D_800A0F70[*(u8 *)&tableIndex].x; // FAKE: address-taken read keeps arg1 in its home, so the index is recomputed from lbu sp+0x77 after the calls instead of CSEd and spilled
    target = position;
    matrixTransformOffsets(&source, &target,
                  *(s32 *)((u8 *)arg0 + 0x1D4) + (D_80088988 << 6), 1);
    dimensions[1] = (randomUnitFloat() * 1) + 2.0f;
    dimensions[0] = (randomUnitFloat() * 14.0f) + 28.0f;
    func_15102B38(arg0, D_80088988, &D_800A0F70[tableIndex], &D_800A0F88[tableIndex],
                   dimensions, (randomU32() % 3U) + 4,
                   (randomU32() % 156U) + 0x64,
                   (randomUnitFloat() * 300.0f) + 400.0f,
                   (s32)position, 0xFF, 0, -1, arg2, arg3);
}

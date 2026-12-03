#include "types.h"

/*
 * Reviewed source unit: src/game/game_15B5F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512E140
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D8AFCamTarget {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68];
    u16 f84;
    u8 pad86[0x27];
    u8 fAD;
    u8 padAE[0x54];
    u8 f102;
    u8 pad103[0x34];
    u8 f137;
    u8 pad138[0x44];
    f32 f17C;
    f32 f180;
} D8AFCamTarget;

typedef struct D8AFCamTargetInfo {
    u8 pad0[0x95];
    u8 f95;
    u8 pad96[6];
    s32 f9C;
} D8AFCamTargetInfo;

typedef struct D8AFCamera {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x54];
    s32 f84;
    u8 pad88[0x1B4];
    u8 f23C;
    u8 pad23D[0x1F];
    f32 f25C;
    u8 pad260[0x9C];
    f32 f2FC;
    u8 pad300[0x44];
    f32 f344;
    f32 f348;
    u8 pad34C[8];
    f32 f354;
    u8 pad358[8];
    f32 f360;
    u8 pad364[8];
    u16 *f36C;
    u8 pad370[0x44];
    f32 f3B4;
    f32 f3B8;
    u8 pad3BC[0x14];
    D8AFCamTarget *f3D0;
    D8AFCamTargetInfo *f3D4;
    u8 pad3D8[0x218];
    s32 f5F0;
    u8 pad5F4[0xFC];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x44];
    s16 f73C;
    u8 pad73E[0x76];
    f32 f7B4;
    u8 pad7B8[0x3C];
    u16 f7F4;
    u8 pad7F6[0x12A];
    u16 f920;
    u8 pad922[0xA];
    u8 f92C;
} D8AFCamera;

#define D8AF_CAMERA ((D8AFCamera *)arg0)

void springApproach(f32 *, f32, f32 *, f32, f32, f32);
extern u8 D_800C3671;
extern f32 D_800A3720;
extern f32 D_800DC004;

void func_1512E140(void *arg0) {
    f32 speed;
    f32 delta;
    s32 limited;
    f32 limit;
    s32 flags;

    if (D_800C3671 != 0) {
        return;
    }
    if (!(D8AF_CAMERA->f2C & 0x100) && D8AF_CAMERA->f92C != 0 && !(D8AF_CAMERA->f920 & 8)) {
        return;
    }
    delta = D8AF_CAMERA->f2FC - D8AF_CAMERA->f354;
    flags = D8AF_CAMERA->f5F0;
    if ((flags & 0x10) && (*D8AF_CAMERA->f36C & 0x10)) {
        speed = 95.0f;
    } else {
        speed = D8AF_CAMERA->f348;
    }
    if (flags & 0x400) {
        speed *= 1.5f;
    }
    if (!(D8AF_CAMERA->f84 & 0x10) && D8AF_CAMERA->f3D0->f180 < D8AF_CAMERA->f3D0->f17C) {
        limit = D8AF_CAMERA->f3D0->f17C - 40.0f;
        if (limit < D8AF_CAMERA->f354 + speed && D8AF_CAMERA->f354 < D8AF_CAMERA->f3D0->f17C - 40.0f) {
            speed = limit - D8AF_CAMERA->f354;
            limited = 1;
        } else {
            limited = 0;
        }
    }
    if (D8AF_CAMERA->f6F0 != 0.0f && D8AF_CAMERA->f6F4 != 0.0f) {
        speed = (speed < D8AF_CAMERA->f6F0) ? D8AF_CAMERA->f6F0 : (D8AF_CAMERA->f6F4 < speed) ? D8AF_CAMERA->f6F4 : speed;
    }
    if (D8AF_CAMERA->f7F4 != 0) {
        speed = D_800DC004;
    }
    if (D8AF_CAMERA->f23C != 0) {
        D8AF_CAMERA->f25C = 0;
        delta = speed;
    } else {
        if (((flags & 0x40) && D8AF_CAMERA->f2C != 0x100) || (D8AF_CAMERA->f2C & 0x1000000)) {
            speed = 0;
        } else if (D8AF_CAMERA->f3D0->f18 - D8AF_CAMERA->f3D0->f180 > 600.0f && !(flags & 0x400) && D8AF_CAMERA->f3D0->fAD == 0 &&
                   D8AF_CAMERA->f3D0->f102 == 0 && D8AF_CAMERA->f3D4->f9C == 0 && D8AF_CAMERA->f3D4->f95 == 0 &&
                   D8AF_CAMERA->f3D0->f137 == 0 && D8AF_CAMERA->f3D0->f84 != 0x194 && !(flags & 0x80)) {
            return;
        }
        if ((D8AF_CAMERA->f2C & 0x100) || limited != 0) {
            springApproach(&delta, speed, &D8AF_CAMERA->f25C, 5.0f, 9.0f, D8AF_CAMERA->f7B4);
        } else {
            springApproach(&delta, speed, &D8AF_CAMERA->f25C, D8AF_CAMERA->f3B4, D8AF_CAMERA->f3B8, D8AF_CAMERA->f7B4);
        }
    }
    D8AF_CAMERA->f2FC = D8AF_CAMERA->f354 + delta;
    D8AF_CAMERA->f344 = D8AF_CAMERA->f2FC - D8AF_CAMERA->f354;
    if (D8AF_CAMERA->f3D0->fAD == 1 && D8AF_CAMERA->f73C != 0 && D_800A3720 != D8AF_CAMERA->f360 &&
        D8AF_CAMERA->f2FC < D8AF_CAMERA->f360 + 5.0f) {
        D8AF_CAMERA->f2FC = D8AF_CAMERA->f360 + 5.0f;
        D8AF_CAMERA->f344 = 5.0f;
    }
}

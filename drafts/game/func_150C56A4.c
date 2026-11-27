// func_150C56A4 (src/game/game_F2820.c): stage 3: full=222 text=222 reloc=0 shape=53 (341 vs 340 lines); frame 0xB0 matches; uopt: ours cuts the 20-load block between the six delta/toCamera defs and normal.x, the target cuts after normal.y (delta.z/toCam.z live only in the first block -> f0/f2, delta.x/y,toCam.x/y cross -> homes 0x94/0x98/0x88/0x8C; prev.y f14 prev.z f12 prev.x temploc 0x58). Tried: obj=arg1 for all 62 subsets of the six defs (only cut-before-normal.x or no cut at all), pad stores, constants for single defs/normals, f32[3] arrays in a pointer-indexed loop (not unrolled, frame 0xB8): the cut never lands after normal.y
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct T2DDrawObj {
    u8 pad00[0x10];
    s32 flags;
    u8 pad14[4];
    Vec3f pos;
    Vec3f prev;
    u8 pad30[4];
    f32 scale;
    u8 pad38[8];
    Vtx_t vtx[2][4];
    f32 length;
} T2DDrawObj;

Gfx *func_15142B7C(Gfx *, s32, s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090DE8[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;
extern u8 D_800D9B68[][3], D_800D9B78[][3];
extern u8 drawBufferIndex;
extern f32 D_800A0400;

Gfx *func_150C56A4(Gfx *arg0, T2DDrawObj *arg1, s16 arg2) {
    s32 texV;
    u8 flag;
    Vtx_t *vtx;
    Vec3f *camera;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s32 pad0;

    if (arg1->flags & 1) {
        flag = 1;
        vtx = &arg1->vtx[drawBufferIndex][0];
        camera = (Vec3f *)&cameras[arg2].x_position;
        arg0 = func_15142B7C(arg0, 1, 0x600);
        arg0 = (Gfx *)func_15142E24((s32)arg0, (s32)D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        if (cameras[arg2].unk5F0 & 1) {
            arg0 = func_15142C10(arg0, D_800D9B78[arg2][0], D_800D9B78[arg2][1], D_800D9B78[arg2][2], 0xFF, &flag);
            arg0 = func_15142CF0(arg0, 0xF2, 0, D_800D9B68[arg2][0], D_800D9B68[arg2][1], D_800D9B68[arg2][2], 0xFF, &flag);
            arg0 = func_1513F4E4(arg0, 0x1E, &flag);
        } else {
            arg0 = func_15142C10(arg0, 0, 0, 0, 0, &flag);
            arg0 = func_15142CF0(arg0, 0, 0, 0, 0, 0, 0, &flag);
            arg0 = func_1513F4E4(arg0, 0x13, &flag);
        }
        arg0 = func_15142FBC(arg0, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
        delta.x = arg1->prev.x - arg1->pos.x;
        toCamera.x = arg1->prev.x - camera->x;
        delta.y = arg1->prev.y - arg1->pos.y;
        toCamera.y = arg1->prev.y - camera->y;
        delta.z = arg1->prev.z - arg1->pos.z;
        toCamera.z = arg1->prev.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared == 0.0f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        } else {
            scale = D_800A0400 / sqrtf(lengthSquared);
            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        }
        texV = (s32)(arg1->length * arg1->scale * 64.0f);
        vtx->ob[0] = arg1->prev.x + normal.x;
        vtx->ob[1] = arg1->prev.y + normal.y;
        vtx->ob[2] = arg1->prev.z + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = arg1->prev.x - normal.x;
        vtx->ob[1] = arg1->prev.y - normal.y;
        vtx->ob[2] = arg1->prev.z - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = arg1->pos.x - normal.x;
        vtx->ob[1] = arg1->pos.y - normal.y;
        vtx->ob[2] = arg1->pos.z - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = texV;
        vtx++;
        vtx->ob[0] = arg1->pos.x + normal.x;
        vtx->ob[1] = arg1->pos.y + normal.y;
        vtx->ob[2] = arg1->pos.z + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = texV;
        vtx++;
        gSPVertex(arg0++, vtx - 4, 4, 0);
        gSP1Triangle(arg0++, 0, 1, 2, 0);
        gSP1Triangle(arg0++, 0, 2, 3, 0);
    }
    return arg0;
}

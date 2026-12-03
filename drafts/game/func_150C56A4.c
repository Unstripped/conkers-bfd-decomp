// func_150C56A4 (src/game/game_F2820.c): stage 3: full=224 text=224 reloc=0 shape=53; D8BM (341 vs 340, frame 0xB0; draft C unchanged). Derived (uoptinput.c/uoptmain.c): Ucup ends a uopt block and varrefs resets per block; a var lod counts unless forwarded (first reuse of a value whose tree has an ilod still counts). Counting the cfe ucode after the effectGfxSetOtherMode cup: v0 1 + delta/toCamera 12 = 13 after toCamera.z, 17 after normal.x, 21 after normal.y, so the varreflimit (20) model predicts exactly the TARGET's cut (after normal.y). Our trace still puts delta/toCamera defs in bb13 and all uses in bb14 (cut before normal.x), so our extra cut has another cause (not varrefs); next: dump uopt's node boundaries to find what ends bb13 after line 123.
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct D8BJDrawNode {
    u8 pad00[0x18];
    Vec3f pos;
    Vec3f prev;
    u8 pad30[4];
    f32 scale;
    u8 pad38[8];
    Vtx_t vtx[2][4];
    f32 length;
} D8BJDrawNode;

extern struct108 *cameras;
extern u8 drawBufferIndex;
extern u8 D_80090DE8[];
extern u8 viewEnvColor[][3], viewPrimColor[][3];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern f32 D_800A0400;
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Gfx *func_150C56A4(Gfx *arg0, D8BJDrawNode *arg1, s16 arg2) {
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

    if (*(s32 *)((u8 *)arg1 + 0x10) & 1) {
        flag = 1;
        vtx = &arg1->vtx[drawBufferIndex][0];
        camera = (Vec3f *)&cameras[arg2].x_position;
        arg0 = effectGfxSetGeometryMode(arg0, 1, 0x600);
        arg0 = (Gfx *)effectGfxSetTexture((s32)arg0, (s32)D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        if (cameras[arg2].unk5F0 & 1) {
            arg0 = effectGfxSetEnvColor(arg0, viewEnvColor[arg2][0], viewEnvColor[arg2][1], viewEnvColor[arg2][2], 0xFF, &flag);
            arg0 = effectGfxSetPrimColor(arg0, 0xF2, 0, viewPrimColor[arg2][0], viewPrimColor[arg2][1], viewPrimColor[arg2][2], 0xFF, &flag);
            arg0 = effectGfxSetCombine(arg0, 0x1E, &flag);
        } else {
            arg0 = effectGfxSetEnvColor(arg0, 0, 0, 0, 0, &flag);
            arg0 = effectGfxSetPrimColor(arg0, 0, 0, 0, 0, 0, 0, &flag);
            arg0 = effectGfxSetCombine(arg0, 0x13, &flag);
        }
        arg0 = effectGfxSetOtherMode(arg0, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[1][0] | renderModePresets[1][1], &flag);
        delta.x = arg1->prev.x - arg1->pos.x;
        delta.y = arg1->prev.y - arg1->pos.y;
        delta.z = arg1->prev.z - arg1->pos.z;
        toCamera.x = arg1->prev.x - camera->x;
        toCamera.y = arg1->prev.y - camera->y;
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

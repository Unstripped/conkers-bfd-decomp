// func_151B32C8 (src/game/effects/holtenrope.c): stage 6: full=0 text=0 reloc=0 shape=0; MATCHED (fdiff TEXT OK) in .scratch/D9X/holtenrope.c: delta before toCamera, separate loop scale variable, callback outs in a scope closing after SetOtherMode, i+pad[2] in a second scope
/* Needs HoltenRopeEffect's pad2E[6] split into: u8 drawCallback (0x2E); u8 pad2F; f32 width (0x30). */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern struct108 *cameras;
extern u8 D_80090DE8[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern s32 (*D_8008FB10[])(HoltenRopeEffect *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u8 *, u8 *);

Gfx *func_151B32C8(Gfx *commands, HoltenRopeEffect *effect, s16 viewIndex) {
    HoltenRopePoint *points = effect->points;
    Vtx_t *vtx;
    Vec3f cur;
    Vec3f next;
    f32 segmentScale;
    f32 *camera;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s32 texCoord;
    u8 flag;

    if (effect->flags & 4) {
        return commands;
    }
    if (effect->flags & 8) {
        return commands;
    }
    if (effect->flags & 2) {
        return commands;
    }
    doubleBufferAcquire(effect->resetState, viewIndex, 0x190, (void **)&vtx, NULL);
    if (vtx != NULL) {
        camera = &cameras[viewIndex].x_position;
        flag = 1;
        {
            u32 geometrySet;
            u32 geometryClear;
            u32 primRed;
            u32 primGreen;
            u32 primBlue;
            u32 primAlpha;
            u32 envRed;
            u32 envGreen;
            u32 envBlue;
            u32 envAlpha;
            u32 otherMode;
            u8 renderMode;
            u8 combine;

            if (D_8008FB10[effect->drawCallback](effect, &geometrySet, &geometryClear, &primRed, &primGreen, &primBlue,
                                                 &primAlpha, &envRed, &envGreen, &envBlue, &envAlpha, &otherMode,
                                                 &renderMode, &combine) == 0) {
                return commands;
            }
            commands = effectGfxSetGeometryMode(commands, geometrySet, geometryClear);
            commands = effectGfxSetEnvColor(commands, envRed, envGreen, envBlue, envAlpha, &flag);
            commands = effectGfxSetPrimColor(commands, 0, 0, primRed, primGreen, primBlue, primAlpha, &flag);
            commands = effectGfxSetCombine(commands, combine, &flag);
            commands = (Gfx *)effectGfxSetTexture((s32)commands, (s32)D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
            commands = effectGfxSetOtherMode(commands, otherMode | 0x80000 | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                             renderModePresets[renderMode][0] | renderModePresets[renderMode][1], &flag);
        }
        {
            s32 i;
            s32 pad3[2];

            cur = points[0].position;
            next = points[1].position;
            delta.x = next.x - cur.x;
            delta.y = next.y - cur.y;
            delta.z = next.z - cur.z;
            toCamera.x = cur.x - camera[0];
            toCamera.y = cur.y - camera[1];
            toCamera.z = cur.z - camera[2];
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = effect->width / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0x64;
            vtx->cn[2] = 0x64;
            vtx->cn[3] = 0xFF;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = 0x3C0;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0x64;
            vtx->cn[2] = 0x64;
            vtx->cn[3] = 0xFF;
            vtx++;
            texCoord = effect->scaledRadius;
            for (i = 1; i < 10; i++) {
                cur = points[i - 1].position;
                next = points[i].position;
                delta.x = next.x - cur.x;
                delta.y = next.y - cur.y;
                delta.z = next.z - cur.z;
                toCamera.x = next.x - camera[0];
                toCamera.y = next.y - camera[1];
                toCamera.z = next.z - camera[2];
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    segmentScale = effect->width / sqrtf(lengthSquared);
                    normal.x *= segmentScale;
                    normal.y *= segmentScale;
                    normal.z *= segmentScale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = 0;
                vtx->tc[1] = texCoord;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0x64;
                vtx->cn[2] = 0x64;
                vtx->cn[3] = 0xFF;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = 0x3C0;
                vtx->tc[1] = texCoord;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0x64;
                vtx->cn[2] = 0x64;
                vtx->cn[3] = 0xFF;
                vtx++;
                texCoord += effect->scaledRadius;
                gSPVertex(commands++, vtx - 4, 4, 0);
                gSP1Triangle(commands++, 0, 1, 2, 0);
                gSP1Triangle(commands++, 1, 3, 2, 0);
            }
        }
    }
    return commands;
}

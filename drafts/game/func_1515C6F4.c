// func_1515C6F4 (src/game/game_1897A0.c): stage 6: full=18 text=18 reloc=0 shape=0; frame 0x140, s0-s7/fp, 554 insns match with 1 FAKE ghost 'if (1) {}' before 'texCoord = texStep' (extra uopt CFG nodes raise s-reg first-use cost so camera splits into t4 with home 0x110 spills; without it camera takes s2, stage 3 full=63). Statement order settings/flag/camera/points fixes the as1 sll/lbu order. Left: FP tie delta.y/normal.x vs scale (f2<->f12): normal.x expr bit 167 and scale bit 197 both adjsave 22.0, target colours scale first. Tried: ghost sweep over 118 positions, block scopes, early returns, loop forms, step/segment placements, delta/toCamera order.
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct D9AMRibbonSettings {
    f32 width;
    u8 pad4[0x10];
    u8 flags;
    u8 primMode;
    u8 envMode;
    u8 color0[4];
    u8 color1[4];
    u8 intensity;
    u8 preset;
    u8 combine;
    u8 pad22[2];
    s32 geometrySet;
    s32 geometryClear;
} D9AMRibbonSettings;

typedef struct D9AMRibbonPoint {
    Vec3f position;
    f32 width;
} D9AMRibbonPoint;

typedef struct D9AMRibbon {
    u8 pad0[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x55];
    void *buffer;
    u8 pad88[0xC];
    D9AMRibbonPoint *points;
    D9AMRibbonSettings *settings;
} D9AMRibbon;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern struct108 *cameras;
extern u8 D_80090E78[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_1515C6F4(D9AMRibbon *ribbon, Gfx *gdl, s16 viewIndex) {
    Vtx_t *vtx;
    D9AMRibbonSettings *settings;
    u8 flag;
    Vec3f next;
    Vec3f previous;
    D9AMRibbonPoint *points;
    s32 pad;
    f32 *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s16 primR, primG, primB, primA;
    s16 envR, envG, envB, envA;
    s32 index;
    s32 last;
    s32 mode;
    s32 texCoord;
    s32 texStep;
    s32 alpha;
    s32 alphaAccum;
    s32 alphaStep;

    if (ribbon->count >= 2) {
        doubleBufferAcquire(&ribbon->buffer, viewIndex, (ribbon->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx,
                            NULL);
        if (vtx != NULL) {
            settings = ribbon->settings;
            flag = 1;
            camera = &cameras[viewIndex].x_position;
            points = ribbon->points;
            effectResolvePrimColor(&primR, &primG, &primB, &primA, settings->color1[0], settings->color1[1],
                                   settings->color1[2], settings->color1[3], settings->color0[0], settings->color0[1],
                                   settings->color0[2], settings->color0[3], settings->intensity, settings->primMode);
            effectResolveEnvColor(&envR, &envG, &envB, &envA, settings->color1[0], settings->color1[1],
                                  settings->color1[2], settings->color1[3], settings->color0[0], settings->color0[1],
                                  settings->color0[2], settings->color0[3], settings->intensity, settings->envMode);
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80090E78, 0, 0, 0, 0, 0x42, 0, 0, &flag, 0x3E);
            gdl = effectGfxSetCombine(gdl, settings->combine, &flag);
            gdl = effectGfxSetGeometryMode(gdl, settings->geometrySet, settings->geometryClear);
            gdl = effectGfxSetPrimColor(gdl, 0, 0, primR, primG, primB, primA, &flag);
            gdl = effectGfxSetEnvColor(gdl, envR, envG, envB, envA, &flag);
            if (settings->flags & 1) {
                mode = 0x100000;
            } else {
                mode = 0;
            }
            gdl = effectGfxSetOtherMode(gdl, mode | 0x80000 | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                        renderModePresets[settings->preset][0] | renderModePresets[settings->preset][1],
                                        &flag);
            last = ribbon->tail - 1;
            if (last < 0) {
                last = ribbon->capacity - 1;
            }
            index = last - 1;
            if (index < 0) {
                index = ribbon->capacity - 1;
            }
            previous = points[last].position;
            next = points[index].position;
            texStep = 0x800 / (ribbon->count - 1);
            alphaStep = 0xFF / (ribbon->count - 1);
            delta.x = previous.x - next.x;
            delta.y = previous.y - next.y;
            delta.z = previous.z - next.z;
            toCamera.x = previous.x - camera[0];
            toCamera.y = previous.y - camera[1];
            toCamera.z = previous.z - camera[2];
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = settings->width / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = previous.x + normal.x;
            vtx->ob[1] = previous.y + normal.y;
            vtx->ob[2] = previous.z + normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0x3FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = previous.x - normal.x;
            vtx->ob[1] = previous.y - normal.y;
            vtx->ob[2] = previous.z - normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            if (1) {} // FAKE: adds uopt CFG nodes (callee-saved first-use cost) so camera splits into t4 like the target
            texCoord = texStep;
            alphaAccum = alphaStep;
            do {
                toCamera.x = next.x - camera[0];
                toCamera.y = next.y - camera[1];
                toCamera.z = next.z - camera[2];
                delta.x = previous.x - next.x;
                delta.y = previous.y - next.y;
                delta.z = previous.z - next.z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = settings->width / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                alpha = (settings->color0[3] * alphaAccum) >> 8;
                alphaAccum += alphaStep;
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = texCoord;
                vtx->tc[1] = 0x3FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = texCoord;
                texCoord += texStep;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                last = index;
                index--;
                if (index < 0) {
                    index = ribbon->capacity - 1;
                }
                previous = next;
                next = points[index].position;
            } while (last != ribbon->head);
        }
    }
    return gdl;
}

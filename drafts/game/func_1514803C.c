// func_1514803C (src/game/game_175250.c): stage 6: full=48 text=48 reloc=0 shape=6 (D10E; registers only). Needs struct levers: Game175250Render words[7] -> named s32 fields otherMode, geometrySet, geometryClear, preset, combine, otherMode14, otherMode18 (an array element in the OR chain gets reassociated, w6 first; func_15148F1C renamed accordingly); Collision tail u8 kind; u8 pad1E[2]; Trail pad80[4]/buffers[2]/pad8C[8]. Levers in C: block-scoped f32 scale beside texture, deltas before toCam, nextIndex-- late, 0x2000 | 0xC00, presets [0] | [1]. Remaining: scale vs cross-product colour order (target scale f2 first), 0x4000 must outrank the gSP words (t1) and points t5.
/* D10E: needs file-local struct edits: Game175250Collision tail `u8 kind; u8 pad1E[2];` (0x20 bytes); Game175250Trail `u8 pad80[4]; void *buffers[2]; u8 pad8C[8];` after collision (offsets unchanged). */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxResolveTexture(s32, s32, s32, u8);
Gfx *spriteEmitTextureLoad(Gfx *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 drawBufferIndex;
extern s32 effectCachedTexture;
extern s32 D_80091564[];
extern s32 D_800915A4;
extern s32 textureLutMode;
extern s32 renderModePresets[][2];

Gfx *func_1514803C(Game175250Trail *trail, Gfx *gfx, s16 viewIndex) {
    Game175250Motion *motion;
    Vtx *vtx;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 nextIndex;
    Vec3f *camera;
    Game175250Point *points;
    f32 toCamX;
    f32 toCamY;
    f32 toCamZ;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 length;
    s16 primR;
    s16 primG;
    s16 primB;
    s16 primA;
    s16 envR;
    s16 envG;
    s16 envB;
    s16 envA;

    motion = trail->motion;
    if (trail->count >= 2) {
        doubleBufferAcquire(trail->buffers, viewIndex, (trail->capacity * 2 - 2) * sizeof(Vtx), (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gfx;
        }
        if (vtx != NULL) {
            s32 texture;
            f32 scale;

            if (drawBufferIndex != 0) {
                vtx += trail->capacity * 2 - 2;
            }
            flag = 1;
            camera = (Vec3f *)cameraGetPosition(viewIndex);
            points = trail->points;
            texture = effectGfxResolveTexture(0, motion->type, 0, 2);
            if (texture != effectCachedTexture) {
                D_800915A4 = D_80091564[motion->type];
                gfx = spriteEmitTextureLoad(gfx, &D_800915A4, 0, 0, 0, 0, 2, 0x100, 0x100,
                                            (motion->flags & 0x80) ? 0x3E : 3);
                effectCachedTexture = texture;
            }
            effectResolvePrimColor(&primR, &primG, &primB, &primA, 0, 0, 0, 0, 0, 0, 0, motion->color1,
                                   motion->color0, motion->render.primColorMode);
            effectResolveEnvColor(&envR, &envG, &envB, &envA, 0, 0, 0, 0, 0, 0, 0, motion->color1,
                                  motion->color0, motion->render.envColorMode);
            gfx = effectGfxSetGeometryMode(gfx, motion->render.geometrySet, motion->render.geometryClear);
            gfx = effectGfxSetEnvColor(gfx, envR, envG, envB, envA, &flag);
            gfx = effectGfxSetPrimColor(gfx, 0, 0, primR, primG, primB, primA, &flag);
            gfx = effectGfxSetCombine(gfx, motion->render.combine, &flag);
            gfx = effectGfxSetOtherMode(gfx,
                                        motion->render.otherMode | 0x80000 | textureLutMode | 0x2000 | 0xC00 | motion->render.otherMode14 | motion->render.otherMode18,
                                        renderModePresets[motion->render.preset][0] | renderModePresets[motion->render.preset][1],
                                        &flag);
            index = trail->end - 1;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            nextIndex = index - 1;
            if (nextIndex < 0) {
                nextIndex = trail->capacity - 1;
            }
            cur = points[index].position;
            next = points[nextIndex].position;
            deltaX = cur.x - next.x;
            deltaY = cur.y - next.y;
            deltaZ = cur.z - next.z;
            toCamX = cur.x - camera->x;
            toCamY = cur.y - camera->y;
            toCamZ = cur.z - camera->z;
            normalX = deltaY * toCamZ - toCamY * deltaZ;
            normalY = deltaZ * toCamX - toCamZ * deltaX;
            normalZ = deltaX * toCamY - toCamX * deltaY;
            length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
            if (length == 0.0f) {
                normalX = 0.0f;
                normalY = 0.0f;
                normalZ = 0.0f;
            } else {
                scale = motion->field0 / length;
                normalX *= scale;
                normalY *= scale;
                normalZ *= scale;
            }
            vtx->v.ob[0] = cur.x + normalX;
            vtx->v.ob[1] = cur.y + normalY;
            vtx->v.ob[2] = cur.z + normalZ;
            vtx->v.tc[1] = points[index].phase + 0x4000;
            vtx->v.tc[0] = 0x43C0;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = 0xFF;
            vtx->v.flag = 0;
            vtx++;
            vtx->v.ob[0] = cur.x - normalX;
            vtx->v.ob[1] = cur.y - normalY;
            vtx->v.ob[2] = cur.z - normalZ;
            vtx->v.tc[1] = points[index].phase + 0x4000;
            vtx->v.tc[0] = 0x4000;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = 0xFF;
            vtx->v.flag = 0;
            vtx++;
            do {
                index = nextIndex;
                deltaX = cur.x - next.x;
                deltaY = cur.y - next.y;
                deltaZ = cur.z - next.z;
                toCamX = next.x - camera->x;
                toCamY = next.y - camera->y;
                toCamZ = next.z - camera->z;
                normalX = deltaY * toCamZ - toCamY * deltaZ;
                normalY = deltaZ * toCamX - toCamZ * deltaX;
                normalZ = deltaX * toCamY - toCamX * deltaY;
                length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
                if (length == 0.0f) {
                    normalX = 0.0f;
                    normalY = 0.0f;
                    normalZ = 0.0f;
                } else {
                    scale = motion->field0 / length;
                    normalX *= scale;
                    normalY *= scale;
                    normalZ *= scale;
                }
                vtx->v.ob[0] = next.x + normalX;
                vtx->v.ob[1] = next.y + normalY;
                vtx->v.ob[2] = next.z + normalZ;
                vtx->v.tc[1] = points[nextIndex].phase + 0x4000;
                vtx->v.tc[0] = 0x43C0;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                vtx->v.flag = 0;
                vtx++;
                vtx->v.ob[0] = next.x - normalX;
                vtx->v.ob[1] = next.y - normalY;
                vtx->v.ob[2] = next.z - normalZ;
                vtx->v.tc[1] = points[nextIndex].phase + 0x4000;
                vtx->v.tc[0] = 0x4000;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                vtx->v.flag = 0;
                vtx++;
                gSPVertex(gfx++, vtx - 4, 4, 0);
                gSP1Triangle(gfx++, 0, 1, 2, 0);
                gSP1Triangle(gfx++, 1, 3, 2, 0);
                nextIndex--;
                if (nextIndex < 0) {
                    nextIndex = trail->capacity - 1;
                }
                cur = points[index].position;
                next = points[nextIndex].position;
            } while (index != trail->start);
        }
    }
    return gfx;
}

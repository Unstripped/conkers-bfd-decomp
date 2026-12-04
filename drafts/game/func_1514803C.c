// func_1514803C (src/game/game_175250.c): stage 3: full=370 text=365 reloc=0 shape=35; 549 vs 546 insns, frame 0x120 and local offsets match (texture block-scoped, normal reused for scaled offset, no nextPoint var) but saves f20-f30 vs f20-f28; FP loop colours toCam/delta swapped vs target, int constants shifted (0x4000 in ra vs t1, points t4 vs t5); OtherMode arg OR chain reassociated (w40 first) and presets [0]/[1] load order; target's late 'addiu a2,-20' after gSP cmds suggests an explicit nextPoint-- (block-scoped nextPoint lost s3 for viewIndex, 510).
/* D9AK: needs file-local struct edits: Game175250Collision tail `u8 kind; u8 pad1E[2];` (0x20 bytes) and Game175250Trail `u8 pad80[4]; void *buffers[2]; u8 pad8C[8];` before points (offsets unchanged). */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
Vec3f *cameraGetPosition(s32);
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

            if (drawBufferIndex != 0) {
                vtx += trail->capacity * 2 - 2;
            }
            flag = 1;
            camera = cameraGetPosition(viewIndex);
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
            gfx = effectGfxSetGeometryMode(gfx, motion->render.words[1], motion->render.words[2]);
            gfx = effectGfxSetEnvColor(gfx, envR, envG, envB, envA, &flag);
            gfx = effectGfxSetPrimColor(gfx, 0, 0, primR, primG, primB, primA, &flag);
            gfx = effectGfxSetCombine(gfx, motion->render.words[4], &flag);
            gfx = effectGfxSetOtherMode(gfx,
                                        motion->render.words[0] | 0x80000 | textureLutMode | 0x2C00 |
                                            motion->render.words[5] | motion->render.words[6],
                                        renderModePresets[motion->render.words[3]][1] |
                                            renderModePresets[motion->render.words[3]][0],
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
            toCamX = cur.x - camera->x;
            toCamY = cur.y - camera->y;
            toCamZ = cur.z - camera->z;
            deltaX = cur.x - next.x;
            deltaY = cur.y - next.y;
            deltaZ = cur.z - next.z;
            normalX = deltaY * toCamZ - toCamY * deltaZ;
            normalY = deltaZ * toCamX - toCamZ * deltaX;
            normalZ = deltaX * toCamY - toCamX * deltaY;
            length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
            if (length == 0.0f) {
                normalX = 0.0f;
                normalY = 0.0f;
                normalZ = 0.0f;
            } else {
                length = motion->field0 / length;
                normalX *= length;
                normalY *= length;
                normalZ *= length;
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
                toCamX = next.x - camera->x;
                toCamY = next.y - camera->y;
                toCamZ = next.z - camera->z;
                index = nextIndex;
                nextIndex--;
                deltaX = cur.x - next.x;
                deltaY = cur.y - next.y;
                deltaZ = cur.z - next.z;
                normalX = deltaY * toCamZ - toCamY * deltaZ;
                normalY = deltaZ * toCamX - toCamZ * deltaX;
                normalZ = deltaX * toCamY - toCamX * deltaY;
                length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
                if (length == 0.0f) {
                    normalX = 0.0f;
                    normalY = 0.0f;
                    normalZ = 0.0f;
                } else {
                    length = motion->field0 / length;
                    normalX *= length;
                    normalY *= length;
                    normalZ *= length;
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

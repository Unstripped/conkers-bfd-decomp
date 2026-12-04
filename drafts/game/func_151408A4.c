// func_151408A4 (src/game/game_16DC80.c): stage 3: full=576 text=567 reloc=0 shape=247; frame 0x118 and s0-only match, 575/577 insns; named homes all placed (toCamera 0x100, direction Vec3f 0xF4 z-home, center Vec3f 0xE8, dir Vec3f 0x78, z s16 0x5E); remaining: callback field reload (target lb twice), fabs/sqrt toCamera.z reload, visible-arm -1 stores (beqzl li t5,-1), vertex block CSE/spill temps (a/b/c/d/e temps 0x30/0x4C/0x3C/0x38/0x44, t->0x28, toCamera.x->0x2C, invDistance->0x48)
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"

typedef struct D9ARGlowInner {
    f32 sizeNearX;      /* 0x00 */
    f32 sizeNearY;      /* 0x04 */
    f32 sizeFarX;       /* 0x08 */
    f32 sizeFarY;       /* 0x0C */
    f32 distanceNear;   /* 0x10 */
    f32 distanceFar;    /* 0x14 */
    f32 alphaNear;      /* 0x18 */
    f32 alphaFar;       /* 0x1C */
    f32 fadeRate;       /* 0x20 */
    s32 x[4];           /* 0x24 */
    s32 y[4];           /* 0x34 */
    u8 *link;           /* 0x44 */
    f32 scale;          /* 0x48 */
    u16 depth[4];       /* 0x4C */
    u8 alpha[4];        /* 0x54 */
    u8 pad58;
    s8 callback;        /* 0x59 */
} D9ARGlowInner;

typedef struct D9ARGlow {
    u8 pad0[0x2B];
    u8 alphaScale;      /* 0x2B */
    u8 pad2C[0x8];
    Vec3f position;     /* 0x34 */
    Vec3f target;       /* 0x40 */
    u8 pad4C[0xC];
    s32 flags;          /* 0x58 */
    u8 alpha;           /* 0x5C */
    u8 pad5D[0x63];
    u8 vertexTemplate[0x40]; /* 0xC0 */
    u8 *buffers[4];     /* 0x100 */
    D9ARGlowInner inner; /* 0x110 */
} D9ARGlow;

typedef struct D9ARVertex {
    s16 x, y, z, flag;
    u8 other[8];
} D9ARVertex;

typedef struct D9ARDepthDecode {
    s32 shift;
    s32 base;
} D9ARDepthDecode;

extern s32 (*D_80089F90[])(D9ARGlow *, s32);
extern D9ARDepthDecode D_80089630[];
extern f32 D_800A51F8;
extern f32 D_800A51FC;
extern u8 drawBufferIndex;
s32 func_15144CEC(f32 *, f32 *, f32 *, f32 *, f32 *, u8);
s32 cameraGetPosition(s32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_151408A4(D9ARGlow *effect, s16 view) {
    D9ARVertex *vertices;
    D9ARVertex *result;
    s32 pad;
    Vec3f toCamera;
    Vec3f direction;
    Vec3f center;
    Vec3f *camera;
    f32 t;
    f32 distance;
    f32 sizeX;
    f32 sizeY;
    s32 pad1;
    f32 fade;
    f32 invDistance;
    D9ARGlowInner *inner;
    f32 horizontal;
    f32 invHorizontal;
    f32 scaleU;
    f32 lengthSq;
    f32 scale;
    s32 raw;
    s32 zbuffer;
    s32 visibleNow;
    f32 scaleX;
    f32 screen[2];
    f32 extra;
    f32 depth;
    f32 invDepth;
    s32 visible;
    u8 fresh;
    Vec3f dir;
    D9ARDepthDecode *decode;
    s32 pad3;
    s32 pad2[4];
    s16 z;

    inner = &effect->inner;
    if ((inner->callback != -1) && (D_80089F90[effect->inner.callback](effect, view) == 0)) {
        return 0;
    }
    inner->y[view] = -1;
    inner->x[view] = -1;
    if (effect->flags & 2) {
        visible = func_15144CEC(&effect->position.x, screen, &extra, &depth, &invDepth, view);
        if ((visible == 0) || (screen[0] < renderViews[view].left) || (renderViews[view].right < screen[0]) ||
            (screen[1] < renderViews[view].top) || (renderViews[view].bottom < screen[1])) {
            return 0;
        }
        camera = (Vec3f *)cameraGetPosition(view);
        doubleBufferAcquire(effect->buffers, view, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != NULL) {
            if (fresh) {
                func_10022EC0(effect->buffers[view], effect->vertexTemplate, 0x40);
                func_10022EC0(effect->buffers[view] + 0x40, effect->vertexTemplate, 0x40);
            }
        } else {
            return 0;
        }
        if (!(effect->flags & 4)) {
            dir.x = effect->target.x - effect->position.x;
            dir.y = effect->target.y - effect->position.y;
            dir.z = effect->target.z - effect->position.z;
            lengthSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
            if (lengthSq == 0.0f) {
                effect->target.z = effect->position.z + 500.0f;
            } else {
                scale = 500.0f / sqrtf(lengthSq);
                effect->target.x = effect->position.x + dir.x * scale;
                effect->target.y = effect->position.y + dir.y * scale;
                effect->target.z = effect->position.z + dir.z * scale;
            }
            effect->flags |= 4;
        }
        toCamera.x = camera->x - effect->position.x;
        toCamera.y = camera->y - effect->position.y;
        toCamera.z = camera->z - effect->position.z;
        direction.x = effect->target.x - effect->position.x;
        direction.y = effect->target.y - effect->position.y;
        direction.z = effect->target.z - effect->position.z;
        t = direction.x * toCamera.x + direction.y * toCamera.y + direction.z * toCamera.z;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if ((t == 0.0f) && !(effect->flags & 0x10000)) {
            return 0;
        }
        if ((D_800A51F8 < fabsf(toCamera.x)) || (D_800A51F8 < fabsf(toCamera.z))) {
            distance = sqrtf(toCamera.x * toCamera.x + toCamera.y * toCamera.y + toCamera.z * toCamera.z);
            fade = 1.0f - inner->fadeRate * distance;
            if (fade > 0.0f) {
                raw = inner->depth[view];
                visibleNow = 1;
                decode = &D_80089630[raw >> 13];
                zbuffer = (u32)(decode->base + (((raw >> 2) & 0x7FF) << decode->shift)) >> 3;
                if (effect->flags & 0x10) {
                    if (visible) {
                        inner->x[view] = screen[0];
                        inner->y[view] = screen[1];
                        z = ((f32)renderViews[view].viewports[drawBufferIndex].vp.vtrans[2] +
                             extra * invDepth * (f32)renderViews[view].viewports[drawBufferIndex].vp.vscale[2]) *
                            32.0f;
                    } else {
                        inner->x[view] = -1;
                        inner->y[view] = -1;
                        visibleNow = 0;
                    }
                    if (z - zbuffer >= 31) {
                        visibleNow = 0;
                    }
                    if (visibleNow) {
                        inner->alpha[view] += (0xFF - inner->alpha[view]) >> 3;
                    } else {
                        inner->alpha[view] -= inner->alpha[view] >> 3;
                    }
                } else {
                    inner->alpha[view] = 0xFF;
                }
                invDistance = 1.0f / distance;
                horizontal = sqrtf(toCamera.x * toCamera.x + toCamera.z * toCamera.z);
                t *= fade * invDistance * D_800A51FC;
                scale = inner->distanceFar + (inner->distanceNear - inner->distanceFar) * t;
                center.x = effect->position.x + scale * toCamera.x;
                center.y = effect->position.y + scale * toCamera.y;
                center.z = effect->position.z + scale * toCamera.z;
                sizeX = (inner->sizeFarX + (inner->sizeNearX - inner->sizeFarX) * t) * inner->scale;
                sizeY = (inner->sizeFarY + (inner->sizeNearY - inner->sizeFarY) * t) * inner->scale;
                invHorizontal = 1.0f / horizontal;
                scaleX = sizeX * invHorizontal;
                scaleU = sizeY * (invHorizontal * invDistance);
                vertices->x = -toCamera.x * toCamera.y * scaleU + -toCamera.z * scaleX + center.x;
                vertices->y = sizeY * horizontal * invDistance + center.y;
                vertices->z = -toCamera.z * toCamera.y * scaleU - -toCamera.x * scaleX + center.z;
                vertices->flag = 0;
                vertices++;
                vertices->x = -toCamera.x * toCamera.y * scaleU - -toCamera.z * scaleX + center.x;
                vertices->y = sizeY * horizontal * invDistance + center.y;
                vertices->z = -toCamera.z * toCamera.y * scaleU + -toCamera.x * scaleX + center.z;
                vertices->flag = 0;
                vertices++;
                vertices->x = -(-toCamera.x * toCamera.y * scaleU) - -toCamera.z * scaleX + center.x;
                vertices->y = center.y - sizeY * horizontal * invDistance;
                vertices->z = -(-toCamera.z * toCamera.y * scaleU) + -toCamera.x * scaleX + center.z;
                vertices->flag = 0;
                vertices++;
                vertices->x = -(-toCamera.x * toCamera.y * scaleU) + -toCamera.z * scaleX + center.x;
                vertices->y = center.y - sizeY * horizontal * invDistance;
                vertices->z = -(-toCamera.z * toCamera.y * scaleU) - -toCamera.x * scaleX + center.z;
                vertices->flag = 0;
                effect->alpha = (inner->alpha[view] * (s16)((inner->alphaFar + (inner->alphaNear - inner->alphaFar) * t) * 255.0f)) >> 8;
                if (inner->link != NULL) {
                    inner->link[0x30] = (effect->alpha * effect->alphaScale) >> 8;
                }
                return (s32)result;
            }
        }
    }
    return 0;
}

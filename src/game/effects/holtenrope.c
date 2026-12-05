#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/holtenrope.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151B32C8
 * - func_151B3FDC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct HoltenRopePoint {
    Vec3f position;
    Vec3f velocity;
} HoltenRopePoint;

typedef struct HoltenRopePair {
    struct127 *primary;
    u8 primaryIndex;
    u8 primaryOffset;
    u8 pad6[2];
    f32 primaryVector[3];
    struct127 *secondary;
    u8 secondaryIndex;
    u8 secondaryOffset;
    u8 pad1A[2];
    f32 secondaryVector[3];
} HoltenRopePair;

typedef struct HoltenRopeEffect {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s16 timer;
    Vec3f primaryState;
    Vec3f secondaryState;
    s8 primaryCallback;
    s8 secondaryCallback;
    u8 drawCallback;
    u8 pad2F;
    f32 width;
    s8 updateCallback;
    u8 pad35[3];
    f32 radius;
    f32 gain;
    f32 stiffness;
    u8 kind;
    u8 pad45[3];
    HoltenRopePoint points[10];
    f32 doubledRadiusSquared;
    s32 scaledRadius;
    u8 resetState[0x10];
    HoltenRopePair pair;
} HoltenRopeEffect;

typedef s32 (*HoltenRopeStateCallback)(HoltenRopeEffect *, void *, s32);
typedef s32 (*HoltenRopeUpdateCallback)(HoltenRopeEffect *);

void func_100226F0(void *, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800AA390;
extern s32 frameTicks;
extern HoltenRopeStateCallback D_8008FAF0[];
extern HoltenRopeUpdateCallback D_8008FAF8[];

HoltenRopeEffect *func_151B30B0(void *descriptor, f32 radiusScale, s32 payloadSize, u8 arg3, s32 arg4) {
    HoltenRopeEffect *result;
    f32 radius;

    result = func_15167A68(0x33, arg4, payloadSize + 0x150, 1, arg3, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0(&result->flags, descriptor, 0x38);
    radius = result->radius;
    result->flags |= 0xE;
    result->doubledRadiusSquared = 2.0f * ((radius * radius) / D_800AA390);
    result->scaledRadius = (s32)(radius * radiusScale * 4096.0f);
    func_100226F0(result->resetState, 0x10);
    return result;
}

void func_151B3184(HoltenRopeEffect *effect) {
    s32 callback;
    u8 finished = 0;

    if (effect->flags & 1) {
        effect->timer -= frameTicks;
        if (effect->timer < 0) {
            finished = 1;
        }
    }
    if (finished == 0) {
        callback = effect->primaryCallback;
        if (callback != -1) {
            if (D_8008FAF0[callback](effect, &effect->primaryState, 1) == 0) {
                finished = 1;
            }
        }
        callback = effect->secondaryCallback;
        if (callback != -1) {
            if (D_8008FAF0[callback](effect, &effect->secondaryState, 0) == 0) {
                finished = 1;
            }
        }
        if ((effect->flags & 4) || (effect->flags & 8)) {
            effect->flags |= 2;
        } else {
            callback = effect->updateCallback;
            if (callback != -1) {
                if (D_8008FAF8[callback](effect) == 0) {
                    finished = 1;
                }
            }
        }
    }
    if (finished != 0) {
        effectNodeDestroy(effect);
    }
}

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

extern void (*D_8008FB68[])(HoltenRopeEffect *, s32, u8);

void func_151B3A34(HoltenRopeEffect *effect, s32 arg1, u8 arg2) {
    void (*hook)(HoltenRopeEffect *, s32, u8);

    hook = D_8008FB68[effect->kind];
    if (hook != 0) {
        hook(effect, arg1, arg2);
    }
}

s32 func_151B3A7C(HoltenRopeEffect *effect) {
    s32 pad;
    Vec3f delta;
    Vec3f pos;
    Vec3f *start = &effect->primaryState;
    Vec3f *end = &effect->secondaryState;
    s32 i;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    pos = *start;
    for (i = 0; i < 10; i++) {
        HoltenRopePoint *point = &effect->points[i];

        point->position = pos;
        point->velocity.x = 0.0f;
        point->velocity.y = 0.0f;
        point->velocity.z = 0.0f;
        pos.x += delta.x * 0.11111111f;
        pos.y += delta.y * 0.11111111f;
        pos.z += delta.z * 0.11111111f;
    }
    effect->flags &= ~2;
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
/* Call context: func_150484A0: unique active project prototype */
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
f32 func_15047C00(f32);                             /* extern */
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_151B3CF0(HoltenRopeEffect *effect) {
    Vec3f delta;
    Vec3f mid;
    Vec3f a;
    Vec3f b;
    f32 inv;
    f32 nx;
    f32 nz;
    f32 px;
    f32 py;
    f32 heading;
    f32 angle;
    f32 r;
    s32 i;

    delta.x = effect->secondaryState.x - effect->primaryState.x;
    delta.y = effect->secondaryState.y - effect->primaryState.y;
    delta.z = effect->secondaryState.z - effect->primaryState.z;
    if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
        mid.x = effect->primaryState.x + (delta.x * 0.5f);
        mid.y = effect->primaryState.y + (delta.y * 0.5f);
        mid.z = effect->primaryState.z + (delta.z * 0.5f);
        a.x = effect->primaryState.x - mid.x;
        a.y = effect->primaryState.y - mid.y;
        a.z = effect->primaryState.z - mid.z;
        b.x = effect->secondaryState.x - mid.x;
        b.y = effect->secondaryState.y - mid.y;
        b.z = effect->secondaryState.z - mid.z;
        inv = 1.0f / sqrtf((delta.x * delta.x) + (delta.z * delta.z));
        nx = delta.z * inv;
        nz = delta.x * inv;
        px = ((b.z * nx) + (b.x * nz)) - ((a.z * nx) + (a.x * nz));
        py = b.y - a.y;
        heading = func_150484A0(py, px);
        r = sqrtf((px * px) + (py * py)) * 0.5f;
        angle = heading - 3.1415927f;
        for (i = 0; i < 10; i++, angle += 0.34906587f) {
            HoltenRopePoint *point = &effect->points[i];
            f32 s = func_15047D60(angle);
            f32 c = func_15047C00(angle);

            point->position.x = (r * c * nz) + mid.x;
            point->position.y = (r * s) + mid.y;
            point->position.z = (r * c * nx) + mid.z;
        }
    }
    return 1;
}
extern f32 D_800AA3AC;

s32 func_151B3F28(HoltenRopeEffect *effect, f32 *endpoint, u8 isPrimary) {
    s32 result;

    result = 1;
    if (isPrimary != 0) {
        HoltenRopePair *pair;

        pair = &effect->pair;
        if (pair->primary->interaction_state != 0 && pair->primary->unique_id == pair->primaryIndex) {
            endpoint[0] = pair->primary->x_position;
            endpoint[1] = pair->primary->y_position;
            endpoint[2] = pair->primary->z_position;
            effect->flags &= ~4;
        } else {
            result = 0;
            effect->flags |= 0xC;
        }
    } else {
        endpoint[0] = 0.0f;
        endpoint[1] = D_800AA3AC;
        endpoint[2] = 0.0f;
        effect->flags &= ~8;
    }
    return result;
}
s32 func_151B3FDC(HoltenRopeEffect *effect) {
    {
        Vec3f delta;

        delta.x = effect->secondaryState.x - effect->primaryState.x;
        delta.y = effect->secondaryState.y - effect->primaryState.y;
        delta.z = effect->secondaryState.z - effect->primaryState.z;
        if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
            Vec3f mid;
            Vec3f a;
            Vec3f b;
            f32 halfX;
            f32 halfY;
            f32 halfZ;
            f32 distance;
            f32 inv;
            f32 px;
            f32 nx;
            f32 nz;
            f32 farSide;
            f32 nearSide;
            f32 ux;
            f32 uy;
            f32 py;
            f32 length;
            f32 r;
            f32 invLength;
            f32 lengthSquared;
            f32 halfSquared;

            halfX = delta.x * 0.5f;
            halfY = delta.y * 0.5f;
            halfZ = delta.z * 0.5f;
            mid.x = effect->primaryState.x + halfX;
            mid.y = effect->primaryState.y + halfY;
            mid.z = effect->primaryState.z + halfZ;
            a.x = effect->primaryState.x - mid.x;
            a.y = effect->primaryState.y - mid.y;
            a.z = effect->primaryState.z - mid.z;
            b.x = effect->secondaryState.x - mid.x;
            b.y = effect->secondaryState.y - mid.y;
            b.z = effect->secondaryState.z - mid.z;
            distance = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
            inv = 1.0f / distance;
            nx = delta.z * inv;
            nz = delta.x * inv;
            farSide = (b.z * nx) + (b.x * nz);
            nearSide = (a.z * nx) + (a.x * nz);
            px = farSide - nearSide;
            py = b.y - a.y;
            lengthSquared = (px * px) + (py * py);
            length = sqrtf(lengthSquared);
            invLength = 1.0f / length;
            r = length * 0.5f;
            ux = px * invLength;
            uy = py * invLength;
            halfSquared = lengthSquared * 0.25f;
            if (effect->doubledRadiusSquared < halfSquared) {
                return func_151B3A7C(effect);
            } else {
                f32 angle;
                f32 h;
                s32 i;

                h = sqrtf(effect->doubledRadiusSquared - halfSquared);
                for (i = 0, angle = 0.0f; i < 10; i++, angle += 0.34906587f) {
                    HoltenRopePoint *point;
                    f32 s;
                    f32 c;
                    f32 v;
                    f32 t;
                    f32 w;
                    f32 lift;
                    f32 offsetX;
                    f32 offsetZ;

                    point = &effect->points[i];
                    s = func_15047D60(angle);
                    c = func_15047C00(angle);
                    v = r * c;
                    t = h * s;
                    w = (v * ux) - (t * uy);
                    offsetX = w * nz;
                    lift = (v * uy) - (t * ux);
                    offsetZ = w * nx;
                    point->position.x = offsetX + mid.x;
                    point->position.y = lift + mid.y;
                    point->position.z = offsetZ + mid.z;
                }
            }
        }
    }
    return 1;
}
extern f32 frameDelta;
extern s32 D_800DBFF4;
extern Vec3f D_800A5480;

s32 func_151B42A4(HoltenRopeEffect *effect) {
    u8 result;

    result = 1;
    {
        Vec3f delta;

        delta.x = effect->secondaryState.x - effect->primaryState.x;
        delta.y = effect->secondaryState.y - effect->primaryState.y;
        delta.z = effect->secondaryState.z - effect->primaryState.z;
        if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
            Vec3f mid;
            Vec3f a;
            Vec3f b;
            f32 halfX;
            f32 halfY;
            f32 halfZ;
            f32 distance;
            f32 inv;
            f32 farSide;
            f32 nearSide;
            f32 nx;
            f32 nz;
            f32 px;
            f32 ux;
            f32 uy;
            f32 py;
            f32 lengthSquared;
            f32 r;
            f32 length;
            f32 invLength;
            f32 halfSquared;

            halfX = delta.x * 0.5f;
            halfY = delta.y * 0.5f;
            halfZ = delta.z * 0.5f;
            mid.x = effect->primaryState.x + halfX;
            mid.y = effect->primaryState.y + halfY;
            mid.z = effect->primaryState.z + halfZ;
            a.x = effect->primaryState.x - mid.x;
            a.y = effect->primaryState.y - mid.y;
            a.z = effect->primaryState.z - mid.z;
            b.x = effect->secondaryState.x - mid.x;
            b.y = effect->secondaryState.y - mid.y;
            b.z = effect->secondaryState.z - mid.z;
            distance = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
            inv = 1.0f / distance;
            nx = delta.z * inv;
            nz = delta.x * inv;
            farSide = (b.z * nx) + (b.x * nz);
            nearSide = (a.z * nx) + (a.x * nz);
            px = farSide - nearSide;
            py = b.y - a.y;
            lengthSquared = (px * px) + (py * py);
            length = sqrtf(lengthSquared);
            invLength = 1.0f / length;
            r = length * 0.5f;
            ux = px * invLength;
            uy = py * invLength;
            halfSquared = lengthSquared * 0.25f;
            if (effect->doubledRadiusSquared < halfSquared) {
                result = func_151B3A7C(effect);
            } else {
                f32 angle;
                f32 h;
                f32 dampAngle;
                s32 i;
                HoltenRopePoint *point;
                f32 s;
                f32 c;
                f32 damp;
                f32 v;
                f32 t;
                f32 w;
                Vec3f prev;
                Vec3f pos;
                f32 lift;
                f32 offsetX;
                f32 offsetZ;

                h = sqrtf(effect->doubledRadiusSquared - halfSquared);
                for (i = 0, angle = 0.0f, dampAngle = 0.0f; i < 10; i++) {
                    point = &effect->points[i];
                    prev = point->position;
                    s = func_15047D60(angle);
                    c = func_15047C00(angle);
                    damp = func_15047D60(dampAngle);
                    v = r * c;
                    t = h * s;
                    w = (v * ux) - (t * uy);
                    offsetX = w * nz;
                    lift = (v * uy) - (t * ux);
                    offsetZ = w * nx;
                    pos.x = offsetX + mid.x;
                    pos.y = lift + mid.y;
                    pos.z = offsetZ + mid.z;
                    if (effect->flags & 2) {
                        point->position = pos;
                        point->velocity.x = 0.0f;
                        point->velocity.y = 0.0f;
                        point->velocity.z = 0.0f;
                    } else if (D_800DBFF4 != 0) {
                        point->position = pos;
                        point->velocity = D_800A5480;
                    } else {
                        f32 diffX;
                        f32 diffY;
                        f32 diffZ;
                        f32 dx;
                        f32 dy;
                        f32 dz;
                        f32 ax;
                        f32 ay;
                        f32 az;

                        diffX = prev.x - pos.x;
                        dx = diffX * damp;
                        dx *= effect->stiffness;
                        diffY = prev.y - pos.y;
                        dy = diffY * damp;
                        dy *= effect->stiffness;
                        diffZ = prev.z - pos.z;
                        dz = diffZ * damp;
                        dz *= effect->stiffness;
                        point->position.x = pos.x + dx;
                        point->position.y = pos.y + dy;
                        point->position.z = pos.z + dz;
                        ax = effect->gain * dx;
                        ay = effect->gain * dy;
                        az = effect->gain * dz;
                        point->position.x += (point->velocity.x * frameDelta) + (0.5f * ax * frameDelta * frameDelta);
                        point->position.y += (point->velocity.y * frameDelta) + (0.5f * ay * frameDelta * frameDelta);
                        point->position.z += (point->velocity.z * frameDelta) + (0.5f * az * frameDelta * frameDelta);
                        point->velocity.x += ax * frameDelta;
                        point->velocity.y += ay * frameDelta;
                        point->velocity.z += az * frameDelta;
                    }
                    angle += 0.34906587f;
                    dampAngle += 0.34906587f;
                }
            }
        }
    }
    effect->flags &= ~2;
    return result;
}

void matrixTransformOffset(f32 *, f32 *, s32);

s32 func_151B47D8(HoltenRopeEffect *effect, HoltenRopePair *pair, f32 *endpoint, u8 isPrimary) {
    f32 *input;
    struct127 *primary;
    struct127 *secondary;

    primary = pair->primary;
    secondary = pair->secondary;
    if (primary->matrices == 0 || secondary->matrices == 0) {
        effect->flags |= 0xC;
        return 1;
    }
    if (primary->interaction_state == 0 || primary->unique_id != pair->primaryIndex ||
        secondary->interaction_state == 0 || secondary->unique_id != pair->secondaryIndex) {
        return 0;
    }
    effect->flags &= ~(isPrimary ? 4 : 8);
    if (isPrimary != 0) {
        input = pair->primaryVector;
    } else {
        input = pair->secondaryVector;
    }
    matrixTransformOffset(input, endpoint,
                  isPrimary ? (s32)primary->matrices + (pair->primaryOffset << 6)
                       : (s32)secondary->matrices + (pair->secondaryOffset << 6));
    return 1;
}

s32 func_151B48DC(HoltenRopeEffect *effect) {
    f32 start;
    f32 end;
    f32 step;
    f32 x;
    s32 i;

    start = effect->primaryState.x;
    end = effect->secondaryState.x;
    step = -(start - end) * 0.1f; // ORIG: the target negates start - end (sub.s at 0x151B48EC, neg.s at 0x151B4900, mul.s by 0.1f at 0x151B4908)
    x = start;
    for (i = 0; i < 10; i++, x += step) {
        HoltenRopePoint *point = &effect->points[i];

        point->position.x = x;
        point->position.y = 0.0f;
        point->position.z = 0.0f;
    }
    effect->flags &= ~2;
    return 1;
}
s32 func_151B498C(HoltenRopeEffect *unused, u32 *arg1, u32 *arg2, u32 *arg3, u32 *arg4, u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8, u32 *arg9, u32 *arg10, u32 *arg11, s8 *arg12, s8 *arg13) {
    *arg1 = 0x220005;
    *arg2 = 0x40600;
    *arg3 = 0xFF;
    *arg4 = 0xFF;
    *arg5 = 0xFF;
    *arg6 = 0xFF;
    *arg7 = 0xFF;
    *arg8 = 0xFF;
    *arg9 = 0xFF;
    *arg10 = 0xFF;
    *arg11 = 0;
    *arg12 = 5;
    *arg13 = 0x2B;
    return 1;
}
void func_1502EC34(u8 *, s32 *, s32 *, s32 *, s32 *);

u8 func_151B4A14(HoltenRopeEffect *effect, u32 *geometrySet, u32 *geometryClear, u32 *primRed,
                 u32 *primGreen, u32 *primBlue, u32 *primAlpha, u32 *envRed,
                 u32 *envGreen, u32 *envBlue, u32 *envAlpha, u32 *otherMode,
                 s8 *renderMode, s8 *combine) {
    u8 result;
    s32 pad[2];
    u8 *data;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;

    data = (u8 *)effect->pair.primary;
    result = 1;
    func_1502EC34(data, &red, &green, &blue, &alpha);
    if (data[0xA4] & 1) {
        *geometrySet = 0x200005;
        *geometryClear = 0x60600;
        *primRed = red;
        *primGreen = green;
        *primBlue = blue;
        *primAlpha = 0xFF;
        *envRed = *envGreen = *envBlue = alpha;
        *envAlpha = 0xFF;
        *otherMode = 0x100000;
        *renderMode = 5;
        *combine = 0x2F;
    } else {
        result = func_151B498C(effect, geometrySet, geometryClear, primRed, primGreen,
                              primBlue, primAlpha, envRed, envGreen, envBlue, envAlpha,
                              otherMode, renderMode, combine);
    }
    return result;
}

s32 func_151B4B78(HoltenRopeEffect *effect) {
    f32 x;
    s32 i;

    x = -1000.0f;
    for (i = 0; i < 10; i++, x += 222.22223f) {
        HoltenRopePoint *point = &effect->points[i];

        point->position.x = x;
        point->position.y = 0.0f;
        point->position.z = 0.0f;
    }
    effect->flags &= ~2;
    return 1;
}

void effectAttachmentViewBuffersRelease(void *, void *);
extern void (*D_8008FB70[])(HoltenRopeEffect *);

void func_151B4C1C(HoltenRopeEffect *effect) {
    void (*hook)(HoltenRopeEffect *);

    effectAttachmentViewBuffersRelease(effect->resetState, effect);
    hook = D_8008FB70[effect->kind];
    if (hook != 0) {
        hook(effect);
    }
}

void func_151B4C6C(HoltenRopeEffect *effect) {
    func_151B4C1C(effect);
    effectNodeFree(effect);
}
void func_151B4C98(HoltenRopeEffect *effect) {
    func_151B4C1C(effect);
    effectNodeFree(effect);
}

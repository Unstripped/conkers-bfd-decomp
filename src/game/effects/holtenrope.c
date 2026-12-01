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
    u8 pad2E[6];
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
#pragma GLOBAL_ASM("asm/nonmatchings/effects/holtenrope/func_151B32C8.s")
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
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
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
extern f32 D_800AA3B0;
extern f32 D_800AA3B4;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151B3FDC CURRENT (8437) */
s32 func_151B3FDC(u8 *arg0) {
    volatile f32 sp110;
    volatile f32 sp108;
    volatile f32 sp104;
    volatile f32 sp100;
    volatile f32 spFC;
    volatile f32 spF8;
    volatile f32 spF4;
    volatile f32 spF0;
    volatile f32 spEC;
    volatile f32 spE8;
    volatile f32 spD0;
    volatile f32 spAC;
    volatile f32 spA4;
    volatile f32 sp98;
    volatile f32 sp6C;
    volatile f32 sp68;
    volatile f32 sp64;
    volatile f32 sp5C;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fa1;
    f32 temp_fa1_2;
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_fs1_2;
    f32 temp_fs2;
    f32 temp_fs3;
    f32 temp_fs3_2;
    f32 temp_fs4;
    f32 temp_fs4_2;
    f32 temp_fs5;
    f32 temp_fs5_2;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft3;
    f32 temp_ft3_2;
    f32 temp_ft4;
    f32 temp_ft4_2;
    f32 temp_ft4_3;
    f32 temp_ft5;
    f32 temp_ft5_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 var_fs0;
    s32 var_s1;
    u8 *var_s2;
    u8 *node;
    f32 threshold;

    threshold = D_800AA3B0;
    temp_fs4 = *(f32 *)((u8 *)arg0 + 0x20);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x14);
    temp_fs5 = *(f32 *)((u8 *)arg0 + 0x24);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x18);
    temp_fs0 = temp_fs4 - temp_fv1;
    temp_fv0 = fabsf(temp_fs0);
    sp110 = temp_fs5 - temp_fa0;
    temp_ft4 = *(f32 *)((u8 *)arg0 + 0x28);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x1C);
    sp5C = temp_ft4;
    temp_fs3 = temp_ft4 - temp_fa1;
    if ((threshold < temp_fv0) || (threshold < fabsf(temp_fs3))) {
        temp_ft4_2 = temp_fv1 + (temp_fs0 * 0.5f);
        sp100 = temp_ft4_2;
        temp_ft5 = temp_fa0 + (sp110 * 0.5f);
        spF4 = temp_fv1 - temp_ft4_2;
        temp_fs1 = temp_fa1 + (temp_fs3 * 0.5f);
        sp104 = temp_ft5;
        sp108 = temp_fs1;
        spE8 = temp_fs4 - temp_ft4_2;
        spEC = temp_fs5 - temp_ft5;
        spF8 = temp_fa0 - temp_ft5;
        spFC = temp_fa1 - temp_fs1;
        temp_ft3 = sp5C - temp_fs1;
        temp_fv0_2 = sqrtf((temp_fs0 * temp_fs0) + (temp_fs3 * temp_fs3));
        spF0 = temp_ft3;
        temp_fv1_2 = 1.0f / temp_fv0_2;
        temp_fs4_2 = temp_fs3 * temp_fv1_2;
        temp_fs5_2 = temp_fs0 * temp_fv1_2;
        temp_ft4_3 = ((temp_ft3 * temp_fs4_2) + (spE8 * temp_fs5_2)) - ((spFC * temp_fs4_2) + (spF4 * temp_fs5_2));
        temp_ft5_2 = spEC - spF8;
        spD0 = temp_ft4_3;
        temp_ft0 = (temp_ft4_3 * temp_ft4_3) + (temp_ft5_2 * temp_ft5_2);
        temp_fv0_3 = sqrtf(temp_ft0);
        sp64 = temp_ft0;
        spA4 = temp_ft0;
        temp_fv1_3 = 1.0f / temp_fv0_3;
        spAC = temp_fv0_3 * 0.5f;
        temp_ft3_2 = *(f32 *)((u8 *)arg0 + 0x138);
        sp68 = temp_ft3_2;
        temp_fs1_2 = spD0 * temp_fv1_3;
        temp_fs2 = temp_ft5_2 * temp_fv1_3;
        temp_ft1 = temp_ft0 * 0.25f;
        sp6C = temp_ft1;
        if (sp68 < sp6C) {
            return func_151B3A7C(arg0);
        }
        var_fs0 = 0.0f;
        var_s1 = 0;
        var_s2 = (void *)(arg0 + 0x48);
        sp98 = sqrtf(sp68 - sp6C);
        do {
            node = var_s2;
            temp_fs3_2 = func_15047D60(var_fs0);
            var_s1 += 0x18;
            temp_fv1_4 = spAC * func_15047C00(var_fs0);
            var_s2 += 0x18;
            temp_fa0_2 = sp98 * temp_fs3_2;
            temp_fa1_2 = (temp_fv1_4 * temp_fs1_2) - (temp_fa0_2 * temp_fs2);
            *(f32 *)((u8 *)node + 0) = (f32) ((temp_fa1_2 * temp_fs5_2) + sp100);
            *(f32 *)((u8 *)node + 4) = (f32) (((temp_fv1_4 * temp_fs2) - (temp_fa0_2 * temp_fs1_2)) + sp104);
            *(f32 *)((u8 *)node + 8) = (f32) ((temp_fa1_2 * temp_fs4_2) + sp108);
            var_fs0 += D_800AA3B4;
        } while (var_s1 != 0xF0);
        goto block_6;
    }
block_6:
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151B3FDC */
#pragma GLOBAL_ASM("asm/nonmatchings/effects/holtenrope/func_151B3FDC.s")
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
    step = -(start - end) * 0.1f; // FAKE: negated (start - end) instead of (end - start) steers the operand order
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

u8 func_151B4A14(void *arg0, u32 *arg1, u32 *arg2, u32 *arg3,
                 u32 *arg4, u32 *arg5, u32 *arg6, u32 *arg7,
                 u32 *arg8, u32 *arg9, u32 *arg10, u32 *arg11,
                 s8 *arg12, s8 *arg13) {
    u8 result;
    HoltenRopeEffect *effect = (HoltenRopeEffect *)arg0; // FAKE: effect/base alias locals steer register allocation
    u8 *base;
    u8 *data;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;

    base = (u8 *)effect + 0x150;
    data = *(u8 **)base;
    result = 1;
    func_1502EC34(data, &red, &green, &blue, &alpha);
    if (data[0xA4] & 1) {
        *arg1 = 0x200005;
        *arg2 = 0x60600;
        *arg3 = red;
        *arg4 = green;
        *arg5 = blue;
        *arg6 = 0xFF;
        *arg7 = *arg8 = *arg9 = alpha;
        *arg10 = 0xFF;
        *arg11 = 0x100000;
        *arg12 = 5;
        *arg13 = 0x2F;
    } else {
        result = func_151B498C(effect, arg1, arg2, arg3, arg4,
                              arg5, arg6, arg7, arg8, arg9, arg10,
                              arg11, arg12, arg13);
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

void func_151D5E30(void *, void *);
extern void (*D_8008FB70[])(HoltenRopeEffect *);

void func_151B4C1C(HoltenRopeEffect *effect) {
    void (*hook)(HoltenRopeEffect *);

    func_151D5E30(effect->resetState, effect);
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

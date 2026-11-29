#include "types.h"

/*
 * Reviewed source unit: src/game/game_AE1D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15080D20
 * - func_1508114C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameAE1D0Actor {
    u8 pad0[4];
    u8 model;
    u8 pad5[0xF];
    f32 x, y, z;
    u8 pad20[0x20];
    f32 yaw;
    u8 pad44[0x74];
    f32 pitch;
    u8 padBC[0x69];
    u8 suppressEffect;
    u8 pad126[0x26];
    f32 scale;
    f32 heightScale;
    u8 pad154[0x80];
    s32 transform;
} GameAE1D0Actor;

typedef struct GameAE1D0Bounds {
    u8 pad0[0xE];
    u16 radius;
    s16 height;
} GameAE1D0Bounds;

typedef struct GameAE1D0Sphere {
    u8 joint;
    u8 pad1;
    u16 radius;
    s16 x, y, z;
} GameAE1D0Sphere;

f32 func_15047C00(f32);
f32 func_15047D60(f32);
void matrixTransformOffset(f32 *, f32 *, s32);
void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);
extern GameAE1D0Sphere *D_80086C60[];
extern u8 D_8009CBCC[];
extern f32 D_8009CBD8;
extern f32 D_8009CBDC;
extern GameAE1D0Bounds *modelInfoTable[];
extern u8 actors;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15080D20 CURRENT (2025) */
s32 func_15080D20(s32 arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 radius;
    f32 sourceScale;
    f32 savedX;
    f32 position[3];
    GameAE1D0Actor *source;
    GameAE1D0Actor *target;
    GameAE1D0Bounds *bounds;
    s32 index;
    f32 local[3];
    f32 world[3];
    s32 count;
    s32 transform;
    GameAE1D0Sphere *sphere;
    u32 modelIndex;
    f32 convertedRadius;

    source = (GameAE1D0Actor *)arg0;
    target = arg1;
    sourceScale = source->scale;
    arg3 *= sourceScale;
    arg4 *= sourceScale;
    angle = source->pitch * D_8009CBD8;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    position[0] = 0.0f;
    position[1] = -arg3 * sine;
    position[2] = arg3 * cosine;
    angle = source->yaw * D_8009CBDC;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    savedX = position[0];
    position[0] = position[2] * sine + savedX * cosine;
    position[2] = position[2] * cosine + -savedX * sine;
    position[0] += source->x;
    position[1] += source->y;
    position[2] += source->z;
    index = 0;
    modelIndex = target->model;
    bounds = modelInfoTable[modelIndex];
    convertedRadius = (f32)(u32)bounds->radius;
    angle = convertedRadius * target->scale;
    dx = position[0] - target->x;
    dy = position[1] - (target->y + (f32)bounds->height * target->heightScale);
    dz = position[2] - target->z;
    if (angle * angle < dx * dx + dy * dy + dz * dz) {
        return 0;
    }
    count = D_8009CBCC[arg2];
    sphere = D_80086C60[arg2];
    transform = target->transform;
    if (count > 0) {
        arg2 = (s32)sphere;
        do {
            local[0] = ((GameAE1D0Sphere *)arg2)->x;
            local[1] = ((GameAE1D0Sphere *)arg2)->y;
            local[2] = ((GameAE1D0Sphere *)arg2)->z;
            matrixTransformOffset(local, world, transform + (((GameAE1D0Sphere *)arg2)->joint << 6));
            dx = position[0] - world[0];
            dy = position[1] - world[1];
            dz = position[2] - world[2];
            index++;
            convertedRadius = (f32)(u32)((GameAE1D0Sphere *)arg2)->radius;
            radius = convertedRadius * target->scale + arg4;
            if (!(radius * radius < dx * dx + dy * dy + dz * dz)) {
                if (target->suppressEffect == 0) {
                    func_1505D1C4(target->x, target->y, target->z, arg5,
                        (arg0 - (s32)&actors) / 0x32C, 0, 0, 0);
                }
                return ((GameAE1D0Sphere *)arg2)->joint + 1;
            }
            arg2 += sizeof(GameAE1D0Sphere);
        } while (index != count);
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15080D20 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_AE1D0/func_15080D20.s")
extern u16 D_8009BD30[];

s32 func_1508108C(void *arg0) {
    s32 index;

    for (index = 0; index < 0x17; index++) {
        if (*(u8 *)((u8 *)arg0 + 4) == D_8009BD30[index * 2]) {
            return index;
        }
    }
    return -1;
}
typedef struct T1CVec3 {
    f32 x, y, z;
} T1CVec3;

typedef struct T1CActor {
    u8 pad0[4];
    u8 model;
    u8 pad5[0xF];
    f32 x, y, z;
    u8 pad20[0x7C];
    u32 jointMask;
    u8 padA0[0xAC];
    f32 radiusScale;
    f32 heightScale;
    u8 pad154[0x80];
    s32 transform;
} T1CActor;

typedef struct T1CSphere {
    u8 joint;
    u8 priority;
    u16 radius;
    s16 x, y, z;
} T1CSphere;

s32 func_1508108C(void *);
extern u8 D_8009BD32[];
s32 func_151452C4(void *, void *, T1CVec3 *, f32, T1CVec3 *, T1CVec3 *, f32 *, f32 *);

s32 func_1508114C(T1CActor *arg0, void *arg1, void *arg2, T1CVec3 *arg3, T1CVec3 *arg4,
                  T1CVec3 *arg5, f32 *arg6, s32 *arg7, s32 *arg8, s32 *arg9, s16 *arg10) {
    T1CSphere *sphere;
    T1CSphere *spheres;
    s32 count;
    s32 i;
    s32 bestIndex;
    f32 dist;
    f32 nearDist;
    s32 bestPriority;
    T1CVec3 center;
    T1CVec3 bestCenter;
    T1CVec3 hit;
    T1CVec3 normal;
    T1CVec3 localPos;
    T1CVec3 bestHit;
    T1CVec3 bestNormal;
    s32 sel;
    s32 type;
    f32 radius;
    s32 transform;

    if (arg0->transform == 0) {
        if (arg6 && arg6) {}  // FAKE: deadsweep dead read: lowers arg6 uopt priority so s5/s6 go to &hit/&normal
        return -1;
    }
    sel = func_1508108C(arg0);
    if (sel == -1) {
        return -1;
    }
    type = D_8009BD32[sel * 4];
    spheres = (T1CSphere *)D_80086C60[type];
    count = D_8009CBCC[type];
    *arg6 = -1.0f;
    center.x = arg0->x;
    center.y = (f32)modelInfoTable[arg0->model]->height * arg0->heightScale + arg0->y;
    center.z = arg0->z;
    radius = (f32)modelInfoTable[arg0->model]->radius * arg0->heightScale;
    if (func_151452C4(arg1, arg2, &center, radius, &hit, &normal, &dist, &nearDist) == 0) {
        return 0;
    }
    bestPriority = -1;
    i = 0;
    if (count > 0) {
        sphere = spheres;
        do {
            if (!((1 << sphere->joint) & arg0->jointMask)) {
                transform = arg0->transform;
                localPos.x = sphere->x;
                localPos.y = sphere->y;
                localPos.z = sphere->z;
                matrixTransformOffset(&localPos.x, &center.x, (s32)((u8 *)transform + (sphere->joint << 6)));
                if (func_151452C4(arg1, arg2, &center, (f32)sphere->radius * arg0->radiusScale,
                                  &hit, &normal, &dist, &nearDist) != 0
                    && (*arg6 == -1.0f || (dist < *arg6 && sphere->priority >= bestPriority))) {
                    *arg6 = dist;
                    bestHit = hit;
                    bestNormal = normal;
                    bestCenter = center;
                    bestIndex = i;
                    bestPriority = sphere->priority;
                }
            }
            i++;
            sphere++;
        } while (i != count);
    }
    if (*arg6 == -1.0f) {
        return 0;
    }
    *arg6 = dist;
    *arg7 = bestIndex;
    *arg9 = spheres[bestIndex].priority;
    *arg8 = spheres[bestIndex].joint;
    arg10[0] = spheres[bestIndex].x;
    arg10[1] = spheres[bestIndex].y;
    arg10[2] = spheres[bestIndex].z;
    *arg3 = bestHit;
    if (D_80086C60) {}  // FAKE: deadsweep dead read: as1 schedule/int temp ring after the copies
    *arg4 = bestNormal;
    if (arg5 != 0) {
        *arg5 = bestCenter;
    }
    return 1;
}

s32 func_15080D20(s32, void *, s32, f32, f32, s32);

s32 func_15081574(s32 arg0, f32 arg1, f32 arg2, void **arg3, s32 arg4, s32 arg5) {
    u8 *var_s0;
    s32 i;
    s32 temp_v0;
    s32 temp_v0_2;

    *arg3 = 0;
    for (i = 0; i < 25; i++) {
        var_s0 = &actors + i * 0x32C;
        if ((*(s32 *)(var_s0 + 0) == 0) || (*(s32 *)(var_s0 + 0x1D4) == 0) || (arg5 != var_s0[4])) continue;
        temp_v0_2 = func_1508108C(var_s0);
        if (temp_v0_2 != -1) {
            temp_v0 = func_15080D20(arg0, var_s0, *((u8 *)&D_8009BD30 + (temp_v0_2 * 4) + 2), arg1, arg2, arg4);
            if (temp_v0 != 0) {
                *arg3 = var_s0;
                return temp_v0;
            }
        }
    }
    return 0;
}

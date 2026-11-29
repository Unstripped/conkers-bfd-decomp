#include "types.h"

/*
 * Reviewed source unit: src/game/game_119370.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150EBEC0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} R4DVec;

typedef struct {
    u8 type;
    s8 mode;
    s16 duration;
    u8 flags;
} Game119370Light;

void matrixTransformOffsets(f32 **, f32 **, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
u32 func_150ADA20();
f32 func_150ADA68();
void yawRadiusToXZOffset(s16, f32, f32 *, f32 *);
s32 func_151C229C(R4DVec *, R4DVec *, s32, s32, u8, s32, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
s32 lightEffectCreate(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15102B38(void *, u8, R4DVec *, R4DVec *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern f32 D_800A1500[];
extern f32 D_800A150C[];
extern R4DVec D_800A1518[];
extern R4DVec D_800A1530[];
extern u8 D_800A1548[];
extern f32 D_800A154C;
extern f32 D_800A1550;
extern f32 D_800A1554;
extern f32 D_800A1558;
extern f32 D_800A155C;
extern f32 D_800A1560;
extern f32 D_800A1564;

s32 func_150EBEC0(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    s32 result;
    R4DVec start;
    R4DVec dir;
    R4DVec muzzle;
    R4DVec *aim;
    R4DVec delta;
    f32 *sources[2];
    f32 *targets[2];

    if (arg0 == 0) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return 0;
    }
    sources[0] = D_800A1500;
    sources[1] = D_800A150C;
    targets[0] = &start.x;
    targets[1] = &dir.x;
    matrixTransformOffsets(sources, targets, *(s32 *)((u8 *)arg0 + 0x1D4) + 0x80, 2);
    dir.x -= start.x;
    dir.y -= start.y;
    dir.z -= start.z;
    {
        f32 *source;
        f32 *target;
        R4DVec hit;

        source = (f32 *)(s32)&D_800A1518[arg1]; // FAKE: int round trip keeps arg1 * 12 out of CSE with the later &D_800A1518[arg1]
        target = &muzzle.x;
        matrixTransformOffsets(&source, &target, *(s32 *)((u8 *)arg0 + 0x1D4) + (D_800A1548[arg1] << 6), 1);
        if (func_150AC9C0(start.x, start.y, start.z, dir.x, dir.y, dir.z, 0, 0, &hit.x, &hit.y, &hit.z, 0, 0, 0, 0.0f) != 0) {
            f32 dz;
            f32 dx;

            yawRadiusToXZOffset(func_150ADA20() & 0xFF, func_150ADA68() * 80.0f, &dx, &dz);
            hit.x += dx;
            hit.z += dz;
            aim = &delta;
            delta.x = hit.x - muzzle.x;
            delta.y = hit.y - muzzle.y;
            delta.z = hit.z - muzzle.z;
        } else {
            aim = &dir;
        }
        result = func_151C229C(&muzzle, aim, 0, 0, 0, 0, 130.0f, D_800A154C, (func_150ADA68() * 18.0f) + 29.0f,
                               (func_150ADA68() * 400.0f) + 262.0f, 100.0f, (func_150ADA20() % 1U) + 0xFF, arg0, 1, 1, 0, 0, 0, 1, 3, 0x1A, 0.0f,
                               0xFF, -1, 0, arg2, arg3);
    }
    {
        Game119370Light light;
        s32 lightPos[3];
        f32 size[2];

        light.type = 3;
        light.mode = -1;
        light.duration = (func_150ADA20() % 3U) + 3;
        light.flags = 0;
        lightPos[0] = muzzle.x;
        lightPos[1] = muzzle.y;
        lightPos[2] = muzzle.z;
        lightEffectCreate(&light.type, lightPos, (func_150ADA20() % 13U) + 0x5A, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg2, arg3);
        size[1] = ((func_150ADA68() * D_800A1550) + D_800A1554) * D_800A1558;
        size[0] = ((func_150ADA68() * D_800A155C) + 968.0f) * D_800A1560;
        func_15102B38(arg0, D_800A1548[arg1], &D_800A1518[arg1], &D_800A1530[arg1], size, (func_150ADA20() % 6U) + 6,
                      (func_150ADA20() % 52U) + 0xC1, (func_150ADA68() * D_800A1564) + 4000.0f, (s32)&muzzle, 0xFF, 0, -1, arg2, arg3);
    }
    return result;
}
s32 func_150EC3D4(void *arg0, void *arg1) {
    s32 temp_v0;

    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 0) {
        return 0;
    }
    temp_v0 = *(u8 *)((u8 *)arg0 + 4);
    if (temp_v0 == 0xFF) {
        return 0;
    }
    if ((temp_v0 == 0) || (temp_v0 == 1) || (temp_v0 == 2) || (temp_v0 == 3) ||
        (temp_v0 == 4) || (temp_v0 == 0x28) || (temp_v0 == 0x77)) {
        return 1;
    }
    return 0;
}
void func_151C3B0C(void *, f32, f32, f32, f32, s32, s32, s32);

void func_150EC45C(void *arg0) {
    func_151C3B0C(arg0, 1.0f, 1.0f, 1.0f, 0.0f, 0xFF, 0xFF, 0xFF);
}

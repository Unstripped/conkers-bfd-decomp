#include "types.h"

/*
 * Reviewed source unit: src/game/game_112F90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150E5AE0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game112F90Camera {
    u8 pad00[0x2F8];
    f32 x, y, z;
} Game112F90Camera;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void surfaceEffectsUpdate(s32);
s32 func_151EF610(void);
void ribbonEffectCreate(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
                  s16, u16, s8, s16, s16, s32, u8, u8, s32, u8, u8,
                  f32, f32, f32, f32, f32, f32);
extern s32 D_80088A04;
extern f32 D_800A1170, D_800A1174, D_800A1178, D_800A117C, D_800A1180, D_800A1184;
extern s32 frameTicks, D_800D9A04, D_800D9A08, D_800D9A0C, D_800D9A10, D_800D9A14;
extern Game112F90Camera *cameras;

void func_150E5AE0(void) {
    f32 height1;
    f32 height2;
    f32 radians1;
    f32 radians2;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 z2;
    f32 x;
    f32 y;
    f32 z;
    s32 angleInt1;
    s32 angleInt2;
    s32 count;
    s32 chance;
    s32 i;

    if (D_80088A04 == 1) {
        D_800D9A10 += frameTicks;
        if (D_800D9A10 > 130) {
            D_800D9A10 = -(func_151EF610() % 30);
        }
        if (D_800D9A10 > 30) {
            if (D_800D9A14 < D_800D9A0C) {
                D_800D9A14 += frameTicks * 2;
            }
        } else if (frameTicks < D_800D9A14) {
            D_800D9A14 -= frameTicks;
        } else {
            D_80088A04 = 0;
            D_800D9A14 = 0;
        }
        count = (D_800D9A14 + 10) / 10;
        chance = D_800D9A14 + 1;
        surfaceEffectsUpdate(D_800D9A14);
        for (i = 0; i < count; i++) {
            if (chance >= 10 || func_151EF610() % 11 - chance == 0) { // FAKE: `- chance == 0` keeps the roll on the left of bnel (0x150E5C48) and burns the ugen ring temp the target has (Q0185)
                angleInt1 = (func_151EF610() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                angleInt2 = (func_151EF610() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                height2 = (f32) (func_151EF610() % 200);
                height1 = (f32) (func_151EF610() % 200) + height2 - 100.0f;
                if (angleInt2 - 5.0f < angleInt1 && angleInt1 < angleInt2 + 5.0f) {
                    height1 += 150;
                    height2 += 150.0f;
                }
                if (func_151EF610() % 2) {
                    angleInt1 += 180.0f;
                } else {
                    angleInt2 += 180.0f;
                }
                radians1 = angleInt1 * D_800A1170;
                x1 = func_15047D60(radians1) * D_800A1174;
                z1 = func_15047C00(radians1) * D_800A1178;
                radians2 = angleInt2 * D_800A117C;
                x2 = func_15047D60(radians2) * D_800A1180;
                z2 = func_15047C00(radians2);
                x = cameras->x;
                y = cameras->y;
                z = cameras->z;
                x1 += x;
                height1 += y;
                z1 += z;
                z2 = z2 * D_800A1184 + z;
                x2 += x;
                height2 += y;
                ribbonEffectCreate(0, x1, height1, z1, x2, height2, z2,
                              160.0f, 10.0f, 4.0f, 360.0f, 15, 0x43, 0, 0, 0, 0, 0, 0, -1, 0, 0,
                              0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            chance -= 10;
        }
    }
}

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

void func_15145EA4(s32 *, s32 *, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
u32 func_150ADA20();
f32 func_150ADA68();
void func_15143874(s16, f32, f32 *, f32 *);
s32 func_151C229C(f32 *, f32 *, s32, s32, u8, s32, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern s32 D_800A1500;
extern s32 D_800A150C;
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
    struct {
        f32 sp90;
        f32 sp94;
        s32 sp98;
        s32 sp9C;
        s32 spA0;
        s8 spA4;
        s8 spA5;
        s16 spA6;
        s8 spA8;
        f32 spAC;
        f32 spB0;
        f32 spB4;
        f32 spB8;
        f32 spBC;
        f32 *spC0;
        s32 spC4;
        s32 *spC8;
        s32 *spCC;
        s32 *spD0;
        s32 *spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        f32 *spE4;
        f32 spE8;
        f32 spEC;
        f32 spF0;
        f32 spF4;
        f32 spF8;
        f32 spFC;
        f32 sp100;
        f32 sp104;
        f32 sp108;
        s32 sp10C;
    } l;

    if (arg0 == 0) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return 0;
    }
    l.spD0 = &D_800A1500;
    l.spD4 = &D_800A150C;
    l.spC8 = (s32 *)&l.sp100;
    l.spCC = (s32 *)&l.spF4;
    func_15145EA4((s32 *)&l.spD0, (s32 *)&l.spC8, *(s32 *)((u8 *)arg0 + 0x1D4) + 0x80, 2);
    l.spF4 -= l.sp100;
    l.spF8 -= l.sp104;
    l.spFC -= l.sp108;
    {
        typedef s32 R5A_Barrier; // FAKE: as1 block barrier before the first reload/spill block
        l.spC4 = (s32)&D_800A1518[arg1];
        l.spC0 = &l.spE8;
        func_15145EA4(&l.spC4, (s32 *)&l.spC0, *(s32 *)((u8 *)arg0 + 0x1D4) + (D_800A1548[arg1] << 6), 1);
        if (func_150AC9C0(l.sp100, l.sp104, l.sp108, l.spF4, l.spF8, l.spFC, 0, 0, &l.spB4, &l.spB8, &l.spBC, 0, 0, 0, 0.0f) != 0) {
            typedef s32 R5A_Barrier; // FAKE: as1 block barrier (deferred spB4/spBC stores)
            func_15143874((s16)(func_150ADA20() & 0xFF), func_150ADA68() * 80.0f, &l.spAC, &l.spB0);
            l.spB4 += l.spAC;
            l.spBC += l.spB0;
            l.spE4 = &l.spD8;
            l.spD8 = l.spB4 - l.spE8;
            l.spDC = l.spB8 - l.spEC;
            l.spE0 = l.spBC - l.spF0;
        } else {
            l.spE4 = &l.spF4;
        }
        l.sp10C = func_151C229C(&l.spE8, l.spE4, 0, 0, 0, 0, 130.0f, D_800A154C, (func_150ADA68() * 18.0f) + 29.0f,
                                (func_150ADA68() * 400.0f) + 262.0f, 100.0f, (func_150ADA20(), 0xFF) /* rand() result unused in the original */, arg0, 1, 1, 0, 0, 0, 1, 3, 0x1A, 0.0f,
                                0xFF, -1, 0, arg2, arg3);
    }
    l.spA4 = 3;
    l.spA5 = -1;
    l.spA6 = (func_150ADA20() % 3U) + 3;
    l.spA8 = 0;
    l.sp98 = (s32)l.spE8;
    l.sp9C = (s32)l.spEC;
    l.spA0 = (s32)l.spF0;
    func_151602C0((u8 *)&l.spA4, &l.sp98, (func_150ADA20() % 13U) + 0x5A, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg2, arg3);
    l.sp94 = ((func_150ADA68() * D_800A1550) + D_800A1554) * D_800A1558;
    l.sp90 = ((func_150ADA68() * D_800A155C) + 968.0f) * D_800A1560;
    func_15102B38((s32)arg0, D_800A1548[arg1], (u32)arg1 * 12 + (s32)D_800A1518, (u32)arg1 * 12 + (s32)D_800A1530, &l.sp90, (func_150ADA20() % 6U) + 6,
                  (func_150ADA20() % 52U) + 0xC1, (func_150ADA68() * D_800A1564) + 4000.0f, (s32)&l.spE8, 0xFF, 0, -1, arg2, arg3);
    return l.sp10C;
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

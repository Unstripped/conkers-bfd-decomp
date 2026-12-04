#include "types.h"

/*
 * Reviewed source unit: src/main/init_1420.c
 * Boundary evidence: docs/evidence/boundaries/main/main_bootstrap_source_units.md
 */

#if PROFILE_US
#define clear_bootstrap_region func_80001420
#define bootstrap_region D_80043B40
#else
#define clear_bootstrap_region func_800014B0
#define bootstrap_region D_80043ED0
#endif

extern s32 bootstrap_region[];
void func_80001420(void);
void func_80004074(s32);
void func_80005B04(s32);
void func_80005BE0(void);
void func_800061F8(s32, s32);
void func_80022C90(void *, s32);
s32 func_80022DC0(void);
void func_80022DE0(s32);
void func_80022E00(void *);
extern u8 D_1002AAD0;
extern u8 gameThread;
extern s32 D_8003BE70;
extern s32 D_8003BE74;

void clear_bootstrap_region(void) {
    s32 a = 0; // FAKE: zero-valued local coloured v0 ahead of p, so p lands in a1
    s32 b = 0; // FAKE: zero-valued local coloured v1 ahead of p, so p lands in a1
    s32 size = 4064; // FAKE: constant local coloured a0 ahead of p, so p lands in a1
    s32 occ;
    s32 occ2;
    s32 *p = bootstrap_region;
    if (1) { // FAKE: splits the entry block so occ and occ2, not a/b/size, overlap the end address, which then lands in a0
        occ = 0; // FAKE: zero-valued local coloured v0 beside the end address
        occ2 = 0; // FAKE: zero-valued local coloured v1 beside the end address
        do {
            *p++ = 0;
        } while ((u32)p < (u32)bootstrap_region + size + a + b + occ + occ2); // FAKE: adds the zero-valued locals to the end address p + 4064
    }
}

void func_80001444(void) {
    s32 saved_mask;

    saved_mask = func_80022DC0();
    func_800061F8(2, 0x1F);
    func_80001420();
    func_80005BE0();
    func_80022C90(&D_1002AAD0, 0x80400000 - (s32)&D_1002AAD0);
    func_80022DE0(saved_mask);
}

void func_800014A0(void) {
    func_80022E00(&gameThread);
}

void func_800014C4(s32 arg0) {
    s32 saved_mask;

    saved_mask = func_80022DC0();
    func_800061F8(2, 0x1F);
    if (D_8003BE74 != 0) {
        func_80004074(D_8003BE74 | 0x80000000);
    }
    if (D_8003BE70 != 0) {
        func_80004074(D_8003BE70 | 0x80000000);
    }
    func_80005B04(arg0);
    func_80001420();
    func_80005BE0();
    func_80022DE0(saved_mask);
}

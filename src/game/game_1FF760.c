#include "types.h"

/*
 * Reviewed source unit: src/game/game_1FF760.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct D8ACVec {
    f32 x;
    f32 y;
    f32 z;
} D8ACVec;

typedef struct D8ACHit {
    u8 data[0x24];
} D8ACHit;

typedef struct D8ACDescriptor {
    s32 f00;
    s32 f04;
    D8ACVec position;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s16 f2C;
    s16 f2E;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 f40;
} D8ACDescriptor;

typedef struct D8ACParams {
    s32 f00;
    s32 f04;
    D8ACVec position;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s16 f2C;
    s16 f2E;
    f32 f30;
    f32 f34;
    f32 f38;
} D8ACParams;

typedef struct D8ACBurst {
    D8ACVec position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 field7C, field7D, pad7E[2];
    s16 field80, field82;
    s32 field84;
} D8ACBurst;

typedef struct D8ACObject {
    u8 pad0[0x14C];
    f32 f14C;
    f32 f150;
} D8ACObject;

void func_10010154(s32, void *, s32, s32, s32);
void func_10010A3C(void *);
void func_1515C244(void *, void *, f32 *, f32 *);
void collisionHitFromState(void *, void *);
void func_1515080C(void *, s32 *, f32 *, s32, void *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
void func_15151A38(D8ACBurst *, u8, s32);
extern s32 D_800AB0B0[];
extern f32 D_800AB0E0[];
extern s32 D_800AB110;
extern f32 D_800AB114;
extern f32 D_800AB118;
extern f32 D_800AB11C;
extern f32 D_800AB120;
extern f32 D_800AB124;
extern f32 D_800AB128;
extern f32 D_800AB12C;
extern f32 D_800AB130;
extern f32 D_800AB134;
extern f32 D_800AB138;
extern f32 D_800AB13C;

void func_151D22B0(void *arg0, u8 arg1, s32 arg2) {
    D8ACVec position;
    f32 outA;
    f32 outB;
    f32 middle;
    D8ACHit hit;

    if (arg0 == NULL) {
        return;
    }
    func_10010154(0xAA, arg0, 0x7FFF, 0x3E8, 0xBB8);
    func_10010A3C(arg0);
    middle = (((D8ACObject *)arg0)->f14C + ((D8ACObject *)arg0)->f150) * 0.5f;
    func_1515C244(arg0, &position, &outA, &outB);
    collisionHitFromState(&hit, arg0);
    {
        D8ACDescriptor descriptor;
        descriptor.f00 = 5;
        descriptor.f04 = 5;
        descriptor.position = position;
        descriptor.f14 = 0;
        descriptor.f16 = 0xFF;
        descriptor.f18 = -0x3C;
        descriptor.f1A = 0x34;
        descriptor.f1C = 15.0f;
        descriptor.f20 = 20.0f;
        descriptor.f24 = D_800AB118;
        descriptor.f28 = D_800AB11C;
        descriptor.f2C = 0x50;
        descriptor.f2E = 0x1E;
        descriptor.f30 = 1 * middle;
        descriptor.f34 = 0 * middle; // ORIG: the target multiplies middle by a materialised 0.0f (mtc1 zero,$f16 at 0x151D2354; mul.s $f18,$f16,$f2 at 0x151D23B0; swc1 at 0x151D2404), as it does 1.0f for f30 at 0x151D23A4
        descriptor.f38 = D_800AB120;
        descriptor.f3C = 1.0f;
        descriptor.f40 = 0xB;
        func_1515080C(&descriptor, D_800AB0B0, D_800AB0E0, 0xC, NULL, 0, 0, 1, -1, &hit, 20.0f, 0, 0, arg1, arg2);
    }
    {
        D8ACParams params;
        params.f00 = 0xF;
        params.f04 = 7;
        params.position = position;
        params.f14 = 0;
        params.f16 = 0xFF;
        params.f18 = -0x1D;
        params.f1A = 0x14;
        params.f1C = 30.0f;
        params.f20 = 10.0f;
        params.f24 = D_800AB124;
        params.f28 = D_800AB128;
        params.f2C = 0x20;
        params.f2E = 0x12;
        params.f30 = D_800AB12C;
        params.f34 = D_800AB130;
        params.f38 = D_800AB134;
        func_15152190(&params, &D_800AB110, &D_800AB114, 1, 0.0f, 0, arg1, arg2);
    }
    {
        D8ACBurst burst;
        burst.position = position;
        burst.sizeBase = 5.0f;
        burst.sizeRange = 10.0f;
        burst.growthBase = D_800AB138;
        burst.growthRange = D_800AB13C;
        burst.speedBase = 20.0f;
        burst.speedRange = 25.0f;
        burst.countBase = 0xA;
        burst.countRange = 7;
        burst.yawBase = 0;
        burst.yawRange = 0xFF;
        burst.pitchBase = -0x32;
        burst.pitchRange = 0x1E;
        burst.fadeBase = 3;
        burst.fadeRange = 3;
        burst.lifeBase = 0x23;
        burst.lifeRange = 0xF;
        burst.green = 0;
        burst.enabled = 1;
        burst.red = 0x48;
        burst.callbacks[0] = 1;
        burst.callbacks[1] = 0;
        burst.callbacks[2] = 0;
        burst.callbacks[3] = 0;
        burst.callbacks[4] = 0;
        burst.callbacks[5] = 0;
        burst.blue = 0;
        burst.alphaBase = 0xC8;
        burst.alphaRange = 0x37;
        burst.field58 = 3;
        burst.field5C = 0xFF;
        burst.flags[0] = 0;
        burst.flags[1] = 0x220005;
        burst.flags[2] = 0x1D0600;
        burst.flags[3] = 3;
        burst.flags[4] = 0x3B;
        burst.flags[5] = 0x80;
        burst.flags[6] = 0x20;
        burst.field7C = 0;
        burst.field7D = 7;
        burst.field80 = 0xC;
        burst.field82 = 0x15;
        // ORIG: reads uninitialized stack at 0xD8 (burst.field84)
        func_15151A38(&burst, arg1, arg2);
    }
}

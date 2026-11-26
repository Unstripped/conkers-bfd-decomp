// func_151D22B0 (src/game/game_1FF760.c): stage 5: full=16 text=16 reloc=0 shape=15; size equal, scheduling only: f32 local 'middle' not coloured (-ve save) so reloaded at first use (f10) vs target reload at block start into f2; nested scope per packet + '1 * middle' int literal fixed the rest; parked NON_MATCHING
typedef struct T4UNIVec {
    f32 x;
    f32 y;
    f32 z;
} T4UNIVec;

typedef struct T4UNIHit {
    u8 data[0x24];
} T4UNIHit;

typedef struct T4UNIDescriptor {
    s32 f00;
    s32 f04;
    T4UNIVec position;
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
} T4UNIDescriptor;

typedef struct T4UNIParams {
    s32 f00;
    s32 f04;
    T4UNIVec position;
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
} T4UNIParams;

typedef struct T4UNIBurst {
    T4UNIVec position;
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
} T4UNIBurst;

typedef struct T4UNIObject {
    u8 pad0[0x14C];
    f32 f14C;
    f32 f150;
} T4UNIObject;

void func_10010154(s32, void *, s32, s32, s32);
void func_10010A3C(void *);
void func_1515C244(void *, void *, f32 *, f32 *);
void func_1504715C(void *, void *);
void func_1515080C(void *, s32 *, f32 *, s32, void *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
void func_15151A38(T4UNIBurst *, u8, s32);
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
    T4UNIVec position;
    f32 outA;
    f32 outB;
    f32 middle;
    T4UNIHit hit;

    if (arg0 == NULL) {
        return;
    }
    func_10010154(0xAA, arg0, 0x7FFF, 0x3E8, 0xBB8);
    func_10010A3C(arg0);
    middle = (((T4UNIObject *)arg0)->f14C + ((T4UNIObject *)arg0)->f150) * 0.5f;
    func_1515C244(arg0, &position, &outA, &outB);
    func_1504715C(&hit, arg0);
    {
        T4UNIDescriptor descriptor;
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
        descriptor.f34 = 0.0f * middle;
        descriptor.f38 = D_800AB120;
        descriptor.f3C = 1.0f;
        descriptor.f40 = 0xB;
        func_1515080C(&descriptor, D_800AB0B0, D_800AB0E0, 0xC, NULL, 0, 0, 1, -1, &hit, 20.0f, 0, 0, arg1, arg2);
    }
    {
        T4UNIParams params;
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
        T4UNIBurst burst;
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

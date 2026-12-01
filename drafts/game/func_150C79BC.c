// func_150C79BC (src/game/game_F4D20.c): stage 4: full=72 text=78 reloc=2 shape=13; D6L: frame 0x60 exact with D6LCamera[] array view (cameras[arg0].x/y/z, no offset var -> arg0*0x9A0 is a spilled CSE), separate dist var fixes x->s0/z->s1, (f32)dist CSE in f2. Left: height must be a1 with 'height-0x9C4'/'height-0x62F' in v1 (a uopt candidate, not a ugen temp: dy vars get propagated), as1 hoist of lui t1,%hi(D_800887F4) into block 1, CSE spill slot 0x40 vs 0x44, arg a1/a2 order follows from height=a1. Tried dy vars, ||/nested/goto structures, permuter 600s x2.
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_15179FE0(u8, s16, s16, s16, s8, u16, u16, u8, u8, u8, s32);
extern s32 D_800887F4;
extern f32 D_800A04D0, D_800A04D4;
extern u8 *cameras;

typedef struct D6LCamera {
    u8 pad0[0x2F8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad304[0x9A0 - 0x304];
} D6LCamera;

void func_150C79BC(s32 arg0) {
    s32 x;
    s32 height;
    s32 z;
    s32 dist;
    s32 pad;
    u8 angle;

    x = (s32)((D6LCamera *)cameras)[arg0].x + 0x972;
    height = ((D6LCamera *)cameras)[arg0].y;
    z = (s32)((D6LCamera *)cameras)[arg0].z - 0x6EF;
    if (height - 0x9C4 >= -0xC7 && x * x + z * z < 0x15F900) {
        if (D_800887F4 == 0) {
            func_1000D96C(0x5F, 0xF, 6);
            func_1000DE1C(0x10, 4);
            D_800887F4 = 1;
            height = ((D6LCamera *)cameras)[arg0].y;
        }
    } else if (D_800887F4 != 0) {
        func_1000D96C(0xF, 0x5F, 4);
        func_1000D96C(0x10, 0, 3);
        D_800887F4 = 0;
        height = ((D6LCamera *)cameras)[arg0].y;
    }
    if (height - 0x62F < 0 && x * x + z * z < 0xC5C10 && (randomU32() & 0xFFFF) < 0x2000) {
        dist = randomU32() % 900;
        angle = randomU32();
        x = func_150489B0(angle) * (f32)dist + D_800A04D0;
        z = func_15048A40(angle) * (f32)dist + D_800A04D4;
        func_15179FE0((s32)((f32)((randomU32() & 0xFFFF) * 2) * (1.0f / 65536.0f)), x, 0x62F, z,
            7, 0x4B0, 0x25, 0xA, 0x1E, 3, 8);
    }
}

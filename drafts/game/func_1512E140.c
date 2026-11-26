// func_1512E140 (src/game/game_15B5F0.c): stage 3: full=61 text=61 reloc=0 shape=15; 223 vs 227 lines: target hoists mtc1 zero,fa0 to the first block for the two 0.0f compares (not CSEd with speed=0/f25C=0 literals; mine CSEs all four); clamp via m2c-style temp tried; frame matches with leading pad local
typedef struct T4UNIObjA {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68];
    u16 f84;
    u8 pad86[0x27];
    u8 fAD;
    u8 padAE[0x54];
    u8 f102;
    u8 pad103[0x34];
    u8 f137;
    u8 pad138[0x44];
    f32 f17C;
    f32 f180;
} T4UNIObjA;

typedef struct T4UNIObjB {
    u8 pad0[0x95];
    u8 f95;
    u8 pad96[6];
    s32 f9C;
} T4UNIObjB;

typedef struct T4UNIActor {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x54];
    s32 f84;
    u8 pad88[0x1B4];
    u8 f23C;
    u8 pad23D[0x1F];
    f32 f25C;
    u8 pad260[0x9C];
    f32 f2FC;
    u8 pad300[0x44];
    f32 f344;
    f32 f348;
    u8 pad34C[8];
    f32 f354;
    u8 pad358[8];
    f32 f360;
    u8 pad364[8];
    u16 *f36C;
    u8 pad370[0x44];
    f32 f3B4;
    f32 f3B8;
    u8 pad3BC[0x14];
    T4UNIObjA *f3D0;
    T4UNIObjB *f3D4;
    u8 pad3D8[0x218];
    s32 f5F0;
    u8 pad5F4[0xFC];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x44];
    s16 f73C;
    u8 pad73E[0x76];
    f32 f7B4;
    u8 pad7B8[0x3C];
    u16 f7F4;
    u8 pad7F6[0x12A];
    u16 f920;
    u8 pad922[0xA];
    u8 f92C;
} T4UNIActor;

#define T4UNIA ((T4UNIActor *)arg0)

f32 func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
extern u8 D_800C3671;
extern f32 D_800A3720;
extern f32 D_800DC004;

void func_1512E140(void *arg0) {
    s32 pad; // FAKE: frame size
    f32 sp48;
    s32 sp44;
    f32 speed;
    f32 limit;
    f32 clamp;
    s32 flags;

    if (D_800C3671 != 0) {
        return;
    }
    if (!(T4UNIA->f2C & 0x100) && T4UNIA->f92C != 0 && !(T4UNIA->f920 & 8)) {
        return;
    }
    sp48 = T4UNIA->f2FC - T4UNIA->f354;
    flags = T4UNIA->f5F0;
    if ((flags & 0x10) && (*T4UNIA->f36C & 0x10)) {
        speed = 95.0f;
    } else {
        speed = T4UNIA->f348;
    }
    if (flags & 0x400) {
        speed *= 1.5f;
    }
    if (!(T4UNIA->f84 & 0x10)) {
        if (T4UNIA->f3D0->f180 < T4UNIA->f3D0->f17C) {
            limit = T4UNIA->f3D0->f17C - 40.0f;
            if (limit < T4UNIA->f354 + speed && T4UNIA->f354 < limit) {
                speed = limit - T4UNIA->f354;
                sp44 = 1;
            } else {
                sp44 = 0;
            }
        }
    }
    clamp = T4UNIA->f6F0;
    if (0.0f != clamp) {
        if (0.0f != T4UNIA->f6F4) {
            if (speed < clamp) {
            } else if (T4UNIA->f6F4 < speed) {
                clamp = T4UNIA->f6F4;
            } else {
                clamp = speed;
            }
            speed = clamp;
        }
    }
    if (T4UNIA->f7F4 != 0) {
        speed = D_800DC004;
    }
    if (T4UNIA->f23C != 0) {
        T4UNIA->f25C = 0.0f;
        sp48 = speed;
    } else {
        if (((flags & 0x40) && T4UNIA->f2C != 0x100) || (T4UNIA->f2C & 0x1000000)) {
            speed = 0.0f;
            goto call;
        }
        if (!(T4UNIA->f3D0->f18 - T4UNIA->f3D0->f180 > 600.0f) || (flags & 0x400) || T4UNIA->f3D0->fAD != 0 || T4UNIA->f3D0->f102 != 0 || T4UNIA->f3D4->f9C != 0 || T4UNIA->f3D4->f95 != 0 || T4UNIA->f3D0->f137 != 0 || T4UNIA->f3D0->f84 == 0x194 || (flags & 0x80)) {
call:
            if ((T4UNIA->f2C & 0x100) || sp44 != 0) {
                func_150495B0(&sp48, speed, &T4UNIA->f25C, 5.0f, 9.0f, T4UNIA->f7B4);
            } else {
                func_150495B0(&sp48, speed, &T4UNIA->f25C, T4UNIA->f3B4, T4UNIA->f3B8, T4UNIA->f7B4);
            }
        } else {
            return;
        }
    }
    T4UNIA->f2FC = T4UNIA->f354 + sp48;
    T4UNIA->f344 = T4UNIA->f2FC - T4UNIA->f354;
    if (T4UNIA->f3D0->fAD == 1 && T4UNIA->f73C != 0) {
        if (D_800A3720 != T4UNIA->f360) {
            if (T4UNIA->f2FC < T4UNIA->f360 + 5.0f) {
                T4UNIA->f2FC = T4UNIA->f360 + 5.0f;
                T4UNIA->f344 = 5.0f;
            }
        }
    }
}

// func_15085430 (src/game/game_B21B0.c): stage 4: full=80 text=76 reloc=0 shape=15; frame 0x80 and stack slots match; only as1 scheduling of float const lui/mtc1 and f14/f2C stores plus FP reg numbering (zero f0 vs f2) and post-loop lw v0,0x31C order differ; tried ABCabc statement permutations, scope barriers (change frame), inner local (worse)
typedef struct T4B21B0Inner {
    u8 pad0[0x23];
    u8 f23;
    u8 pad24[0x78 - 0x24];
    u8 f78;
    u8 pad79[0x114 - 0x79];
    s16 f114;
    s16 f116;
    s16 f118;
    u8 pad11A[0x19B - 0x11A];
    u8 f19B;
} T4B21B0Inner;

typedef struct T4B21B0Actor {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[3];
    u8 f3B;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[0x76 - 0x44];
    s16 s76;
    s16 s78;
    s16 s7A;
    u8 pad7C[7];
    u8 f83;
    u8 pad84[0xB8 - 0x84];
    f32 fB8;
    u8 padBC[0x127 - 0xBC];
    u8 f127;
    u8 pad128[0x164 - 0x128];
    f32 f164;
    f32 f168;
    f32 f16C;
    f32 f170;
    u8 pad174[0x180 - 0x174];
    f32 f180;
    u8 pad184[0x1CC - 0x184];
    f32 f1CC;
    u8 pad1D0[0x22C - 0x1D0];
    u16 s22C;
    u8 pad22E[0x2F8 - 0x22E];
    u16 s2F8;
    u8 pad2FA[0x318 - 0x2FA];
    s32 f318;
    T4B21B0Inner *inner;
} T4B21B0Actor;

typedef struct T4B21B0Desc {
    T4B21B0Actor *actor;
    u8 byte;
} T4B21B0Desc;

void func_15084D70(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);
void func_1506AD30(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1505D6F0(void *, s32);
void func_15005818(s32, void *, void *);
void func_15169040(void *, s32);
extern u8 D_800BE616;
extern u8 D_800C3E78;
extern u8 D_800CC2D0[];
extern void *D_800D154C;
extern u8 D_800D18A8;

void func_15085430(T4B21B0Actor *arg0, s32 arg1, s32 arg2) {
    s16 sp78[3];
    u8 sp6C[12];
    u8 sp6B;
    u8 sp6A;
    s32 sp64;
    s32 sp60;
    void *savedActor;
    s32 savedIndex;
    T4B21B0Desc desc;
    s32 angle;

    func_15084D70(arg0->f127, arg1, D_800D18A8, sp78, sp6C, &sp6B, &sp6A, &sp60, &sp64, arg2, 0);
    savedActor = D_800D154C;
    savedIndex = D_800C3E78;
    D_800D154C = arg0;
    D_800C3E78 = ((u8 *)arg0 - D_800CC2D0) / 0x32C;
    func_1506AD30(arg0, 0x44480000, 1);
    D_800D154C = savedActor;
    D_800C3E78 = savedIndex;
    arg0->f14 = sp78[0];
    arg0->f18 = sp78[1];
    arg0->f1C = sp78[2];
    arg0->f2C = arg0->f14;
    arg0->f30 = arg0->f18;
    arg0->f34 = arg0->f1C;
    angle = sp6A << 8;
    arg0->s7A = angle;
    arg0->s78 = angle;
    arg0->s76 = angle;
    arg0->f40 = (f32)(s16)(angle + 0x4000) * 0.0054931640625f;
    arg0->fB8 = (sp6B * 0x168) >> 8;
    while (arg0->fB8 > 180.0f) {
        arg0->fB8 -= 360.0f;
    }
    arg0->f28 = 0.0f;
    arg0->f180 = arg0->f18;
    if (arg0->inner != 0) {
        func_1507C3E0(arg0, &arg0->inner->f114, &arg0->inner->f116, &arg0->inner->f118);
    }
    arg0->f1CC = arg0->f18;
    arg0->s2F8 &= 0xFFEF;
    arg0->s22C |= 0x200;
    arg0->f164 = 0.0f;
    arg0->f168 = 0.0f;
    arg0->f16C = 0.0f;
    arg0->f170 = 0.0f;
    if (arg0->f127 != 0xFF) {
        arg0->inner->f23 = sp64;
        if (D_800BE616 != 0 && D_800D18A8 != 0) {
            func_1505D6F0(arg0, ((u8 *)arg0 - D_800CC2D0) / 0x32C);
        }
        if (arg0->inner->f78 == 0) {
            if (arg0->inner->f19B != 4 && arg0->inner->f19B != 7) {
                arg0->f83 = 0;
            }
        }
    } else {
        arg0->f83 = 0;
    }
    if (arg0->f318 != 0) {
        func_15005818(arg0->f318, arg0, sp6C);
    }
    desc.actor = arg0;
    desc.byte = arg0->f3B;
    func_15169040(&desc, 4);
}

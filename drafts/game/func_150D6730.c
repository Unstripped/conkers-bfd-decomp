// func_150D6730 (src/game/game_103BE0.c): stage 5: full=12 text=19 reloc=0 shape=12; frame 0x158 + regs match; remaining: prologue schedule of large.object/slot/field08/field10 stores (target sw v0 right after lw v0, lbu before mtc1/lwc1, swc1 D_800A0AD4 in jal delay slot)
typedef struct Game103BE0Descriptor {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 scale, size1, size2;
    Vec3f position, base, velocity;
    f32 field54;
    s32 flags, field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66, pad67[13];
} Game103BE0Descriptor;

typedef struct Game103BE0Small {
    void *object;
    u8 slot;
    f32 value;
} Game103BE0Small;

typedef struct Game103BE0Large {
    void *object;
    u8 slot;
    f32 field08, field0C, field10, field14, field18;
} Game103BE0Large;

f32 func_150ADA68(void);
void func_150D6C98(void *, void *);
void func_15143794(s16, s16, f32, void *);
void *func_10022EC0(void *, const void *, u32);
extern Vec3f D_800A5480;
extern f32 D_800A0ACC;
extern f32 D_800A0AD0;
extern f32 D_800A0AD4;

void func_150D6730(void *arg0, u8 arg1, s32 arg2) {
    Game103BE0Descriptor packet;
    Game103BE0Small small;
    Game103BE0Descriptor burst;
    Game103BE0Large large;
    s32 count;
    u32 random0;
    u32 random1;

    count = func_150ADA20() % 11U + 15;
    small.object = arg0;
    small.slot = *(u8 *)((u8 *)arg0 + 0x3B);
    small.value = D_800A0ACC;
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.colors[4] = 0x14;
    packet.colors[5] = 0x14;
    packet.colors[6] = 0x14;
    packet.colors[3] = 0xFF;
    packet.colors[0] = 0x4B;
    packet.colors[1] = 0x4B;
    packet.colors[2] = 0x4B;
    packet.field1C = 0xFF;
    func_150D6C98(arg0, &packet.position);
    packet.field1E = 0xF;
    packet.field20 = 0x11;
    packet.flags = 0x84DE01;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.field62 = 0x1E;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 8;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.base.x = 0.0f;
    packet.base.y = 0.0f;
    packet.base.z = 0.0f;
    packet.scale = D_800A0AD0;
    do {
        packet.colors[7] = func_150ADA20() % 156U + 0x64;
        packet.field22 = func_150ADA20() % 14U + 8;
        packet.field0A = packet.field22;
        packet.size1 = func_150ADA68() * 207.0f + 238.0f;
        packet.size2 = packet.size1;
        random1 = func_150ADA20();
        random0 = func_150ADA20();
        func_15143794((s16)(random1 & 0xFF), (s16)(random0 % 36U - 0x19),
                      func_150ADA68() * 30.0f + 25.0f, &packet.velocity);
        packet.field54 = func_150ADA68() * 0;
        packet.flags &= ~0xC0;
        random1 = (func_150ADA20() & 1) ? 0x80 : 0;
        random0 = (func_150ADA20() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        random1 = (s32)func_15130280(&packet, 1, NULL, 0xC, arg1, arg2);
        if (random1 != 0) {
            func_10022EC0((u8 *)random1 + 0xA8, &small, 0xC);
        }
        count--;
    } while (count > 0);
    large.object = arg0;
    large.slot = *(u8 *)((u8 *)arg0 + 0x3B);
    large.field08 = 0.0f;
    large.field10 = D_800A0AD4;
    large.field0C = func_150ADA68() * 3.0f + 9.0f;
    large.field14 = func_150ADA68() * 80.0f + 100.0f;
    large.field18 = large.field14 / (large.field0C * large.field0C);
    burst.colors[7] = (u32)large.field14;
    burst.field1D = 0x79;
    burst.field08 = 0x4403;
    burst.field00 = 0x200005;
    burst.field04 = 0;
    burst.field0C = 0;
    burst.field10 = 0;
    burst.colors[4] = 0xFF;
    burst.colors[5] = 0xFF;
    burst.colors[6] = 0xDF;
    burst.colors[3] = 0xFF;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 0xFF;
    burst.colors[2] = 0xFF;
    burst.field1C = 0xFF;
    func_150D6C98(arg0, &burst.position);
    burst.base = D_800A5480;
    burst.field1E = 1;
    burst.field20 = 0xFF;
    burst.field22 = 1;
    burst.scale = 1.0f;
    random1 = (func_150ADA20() & 1) ? 0x40 : 0;
    random0 = (func_150ADA20() & 1) ? 0x80 : 0;
    burst.flags = random0 | 0x4C000 | random1;
    burst.field60 = 6;
    burst.field61 = 6;
    burst.field62 = 0x1F;
    burst.field63 = -1;
    burst.field64 = -1;
    burst.field65 = 9;
    burst.field5C = 0;
    burst.field66 = 0xFF;
    burst.velocity = D_800A5480;
    burst.field0A = 0x12C;
    burst.size1 = 0.0f;
    burst.size2 = 0.0f;
    burst.field54 = 0.0f;
    random1 = (s32)func_15130280(&burst, 1, NULL, 0x1C, arg1, arg2);
    if (random1 != 0) {
        func_10022EC0((u8 *)random1 + 0xA8, &large, 0x1C);
    }
}

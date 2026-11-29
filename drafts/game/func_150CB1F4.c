// func_150CB1F4 (src/game/game_F8590.c): stage 5: full=6 text=6 reloc=0 shape=6 (D3M); chained packet.size0 = packet.size1 = expr fixed f12/f14 + store order + FP ring phase (32->6). Left: as1 order after 3rd u8 conversion join: target ctc1 t6; sb a3,0xF1; andi a0; lw t1,0x134; li at,1 vs ours lw t1; andi a0; ctc1; li at; sb. Still has FAKE arg2 ternary (frame 0x130).
typedef struct D3JSpray {
    u8 field0;
    u8 pad1;
    s16 kind;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[0x10];
} D3JSpray;

typedef struct D3JSprayTail {
    s16 duration;
    f32 scale;
    u8 pad8[4];
} D3JSprayTail;

void func_1512D748(void *, s32, s32);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
s32 func_1518ABD0(void *, s32, u8);
void func_1514C678(f32, f32, s32, f32, s32, s32, s32, s32, s32, f32, s32, s32);
extern s32 D_800BE9E8;
extern s32 cameras;
extern void *D_800D98E0;
extern f32 D_800A05F8;
extern f32 D_800A05FC;
extern f32 D_800A0600;

void func_150CB1F4(void *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    D3JSprayTail tail;
    D3JSpray packet;
    void *result;
    s16 colors[4][5];
    s16 count;
    s16 count2;
    u8 rgb[3];

    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return;
    }
    if (func_150CB0E0(position, arg0, (s32)&ground, (u8)arg1) == 0) {
        return;
    }
    func_1512D748((void *)(D_800BE9E8 * 0x9A0 + cameras), 7, 1);
    func_151D5404(position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
    func_150CCD90(position[2], &red, &green, &blue);
    r = red;
    g = green;
    b = blue;
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xFF;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xFF;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xFF;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xFF;
    colors[3][4] = 0;
    if (arg1 == 1) {
        packet.field0 = 0x4C;
    } else {
        packet.field0 = 0x4B;
    }
    packet.kind = 0x2603;
    packet.duration = 2;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.size0 = packet.size1 = ((func_150ADA68() * 50.0f) + D_800A05F8) * D_800A05FC;
    packet.flags = 0x401C0000;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position[0] = position[0];
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.position[1] = ground + 10.0f;
    packet.position[2] = position[2];
    packet.field44 = (func_150ADA20() % 51U) + 0xA0;
    packet.field45 = 0xFF;
    tail.duration = (func_150ADA20() & 3) + 7;
    tail.scale = ((func_150ADA68() * 30.0f) + 30.0f) * packet.size0 * D_800A0600;
    packet.field46 = 0;
    packet.field47 = 6;
    arg2 = (arg1 == 1) ? -8 : 8; // FAKE: unused param holds the ternary (no cfe temp word; frame 0x130)
    result = func_1513D668(
        (s32)&packet, (s32)colors, 0, 0x17, 0, 0,
        (*(u16 *)((u8 *)arg0 + 0x7A) >> 8) - arg2, 500.0f, 500.0f, 0,
        (s32)buffer, 1, 8, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x128, &tail, 8);
        if (func_1518ABD0(D_800D98E0, (s32)result, 2) == 0) {
            effectNodeDestroy(result);
        }
    }
    count = (func_150ADA20() & 0xF) + 0xA;
    func_1514C678(position[0], position[1], *(s32 *)&position[2],
                  (func_150ADA68() * 59.0f) + 80.0f, 0, 0xFF, count, 0xE, 0, 0.0f, 0, 0xFF);
    count2 = (func_150ADA20() & 0xF) + 5;
    rgb[0] = r;
    rgb[1] = g;
    rgb[2] = b;
    func_1514C678(position[0], position[1], *(s32 *)&position[2],
                  (func_150ADA68() * 59.0f) + 70.0f, 0, 0xFF, count2, 0xF, 0, 0.0f, (s32)rgb, 0xFF);
}

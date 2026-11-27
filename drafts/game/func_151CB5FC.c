// func_151CB5FC (src/game/effects/effects_sight.c): stage 1: score=none; old-harness candidate CURRENT 6057 not compiled this session
typedef struct SightCrosshairPayload {
    u8 *owner;
    f32 unk4;
    f32 unk8;
    u8 mode;
    u8 arg1;
    u8 side;
    u8 padF;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x30];
    s8 unk54;
    u8 pad55[3];
} SightCrosshairPayload;
typedef struct SightCrosshairSpawn {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    u16 flags;
    s16 count;
    s16 color;
    u8 mode;
    u8 arg1;
    u8 arg2;
    u8 arg3;
    u8 time;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[3];
} SightCrosshairSpawn;

extern f32 D_800AAD84[];
extern f32 D_800AADAC[];
extern s32 maxPlayerIndex;
void *func_1515548C(void *, s32, s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);

void func_151CB5FC(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    f32 alpha;
    s32 mode;
    s32 bits;
    s32 index;
    SightCrosshairSpawn spawn;
    void *object;
    SightCrosshairPayload payload;

    alpha = 255.0f;
    payload.unk4 = alpha;
    payload.unk8 = alpha;
    payload.arg1 = arg1;
    payload.owner = (u8 *)arg0;
    if (arg3 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    payload.mode = mode;
    payload.unk54 = arg3;
    payload.unk14 = alpha;
    spawn.angle = 300;
    spawn.width = 49.0f;
    payload.unk10 = 0.0f;
    spawn.height = 18.0f;
    if (arg2) {
        bits = 0x40;
    } else {
        bits = 0;
    }
    spawn.flags = bits | 0x32 | (1 << (((u8 *)arg0)[0x23D] + 11));
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.count = 1;
    spawn.arg2 = 255;
    spawn.arg3 = 255;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.color2 = 255;
    spawn.color = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 7;
    spawn.field34 = 0x22;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 7;
    payload.side = 0;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.unk1C = 0.0f;
    spawn.field44 = ((u8 *)arg0)[0x23D];
    spawn.x = 88.0f;
    spawn.y = 91.0f;
    payload.unk18 = D_800AAD84[maxPlayerIndex == 1];
    payload.unk20 = D_800AADAC[maxPlayerIndex == 1];
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= 0xFFFD;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.side = 1;
    spawn.x = -88.0f;
    spawn.y = 91.0f;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}

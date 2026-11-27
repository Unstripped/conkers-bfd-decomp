// func_151C9F38 (src/game/effects/effects_sight.c): stage 5: full=2 text=2 reloc=0 shape=1 (whole-file fdiff: 1 insn: 2nd call guard emits move v1,v0 + addiu a0,v1,112 (object var coloured v1) vs target beqz v0; addiu a0,v0,112 in delay slot). Keys: frame needs spawn, s32 mode (mode1+flags, |=0x10), payload(0x58), void *object (declaration order); ((SightESAView*)arg0)->player makes (mode|0x10)|shift order; fade first; kind=3 last; PM stores before field24
typedef struct SightESAVec4 {
    f32 v[4];
} SightESAVec4;
extern SightESAVec4 D_800AAC80;
extern SightESAVec4 D_800AAC90[];
extern SightESAVec4 D_800AACE0[];
extern f32 D_800AAD30[];
extern f32 D_800AAD44[];
extern f32 D_800AAD58[];
extern f32 D_800AAD6C[][2];
extern f32 D_800AAD94[][2];
extern f32 D_800AAE88;

typedef struct SightESAView {
    u8 pad[0x23D];
    u8 player;
} SightESAView;

s32 func_151C9F38(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        s16 flags;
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
        u8 pad45[0x13];
    } spawn;
    s32 mode;
    struct {
        s32 owner;
        f32 zero;
        f32 scale;
        u8 mode;
        u8 kind;
        u8 pad0E[10];
        f32 edgeA;
        f32 zero2;
        f32 edgeB;
        u8 pad24[4];
        f32 limit;
        SightESAVec4 colorA;
        SightESAVec4 colorB;
        f32 fade;
        u8 pad50[4];
        s8 sel;
        u8 pad55[3];
    } payload;
    void *object;

    payload.colorA = D_800AAC80;
    payload.colorB = D_800AAC90[arg1];
    payload.fade = D_800AAD44[arg1] - 1.0f;
    payload.zero = 0.0f;
    payload.kind = 0;
    payload.scale = 130.0f;
    payload.owner = arg0;
    if (arg3 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    spawn.angle = 0x12C;
    spawn.count = 1;
    spawn.color = 0xFF;
    spawn.mode = 7;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.color3 = 0xFF;
    spawn.color4 = 0xFF;
    payload.mode = mode;
    payload.sel = arg3;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.field44 = ((SightESAView *)arg0)->player;
    spawn.y = 0.0f;
    spawn.height = D_800AAD44[arg1];
    spawn.x = D_800AAD58[arg1];
    spawn.width = D_800AAD30[arg1];
    spawn.type = 0xFF;
    if (arg2) {
        mode = 0x40;
    } else {
        mode = 0;
    }
    spawn.flags = (mode | 0x10) | (1 << (((SightESAView *)arg0)->player + 0xB));
    spawn.field30 = 8;
    spawn.field34 = 0x54;
    payload.zero2 = 0.0f;
    payload.limit = D_800AAE88;
    payload.edgeA = D_800AAD6C[arg1][maxPlayerIndex == 1];
    payload.edgeB = D_800AAD94[arg1][maxPlayerIndex == 1];
    payload.kind = 3;
    spawn.arg1 = D_800AAC90[arg1].v[0];
    spawn.arg2 = D_800AAC90[arg1].v[1];
    spawn.arg3 = D_800AAC90[arg1].v[2];
    spawn.time = D_800AAC90[arg1].v[3];
    object = func_1515548C(&spawn, 8, 0, 0, 0x58, arg4, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    payload.kind = 0;
    spawn.width = D_800AAD30[arg1] + 2.0f;
    spawn.height = D_800AAD44[arg1] + 2.0f;
    spawn.arg1 = D_800AACE0[arg1].v[0];
    spawn.arg2 = D_800AACE0[arg1].v[1];
    spawn.arg3 = D_800AACE0[arg1].v[2];
    spawn.time = D_800AACE0[arg1].v[3];
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}

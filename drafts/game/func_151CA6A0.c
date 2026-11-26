// func_151CA6A0 (src/game/effects/effects_sight.c): stage 5: full=162 text=158 reloc=0 shape=42 (292 vs 289 lines: the label adds 3 insns); frame 0xF8 + prologue (u8 arg1 param -> needs file proto void func_151CA6A0(u8 *, u8)) + payload 0x5C-byte struct at 0x44 + spawn at 0xA0 (same layout as func_151CAB78) match. as1probe scan (bnext inserts) after 'spawn.arg1 = 0;' / the flags store / color stores drop full 263->85: a block boundary at those points is the missing steer; the C label L1:; after spawn.arg1 = 0 gets 162 but costs 3 insns, so a different boundary spelling (e.g. scoped block { } or split spawn init) is the next step. Rodata: D_800AAE8C/90/94/98 f32 externs only.
/* NOTE: needs the file prototype changed to void func_151CA6A0(u8 *, u8); */
extern f32 D_800AAE8C;
extern f32 D_800AAE90;
extern f32 D_800AAE94;
extern f32 D_800AAE98;

void func_151CA6A0(u8 *arg0, u8 arg1) {
    struct {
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
        u8 pad45[0x13];
    } spawn;
    struct {
        u8 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad0E[0xA];
        f32 field18;
        f32 field1C;
        f32 field20;
        f32 field24;
        f32 field28;
        u8 pad2C[0x30];
    } payload;
    s32 mode;
    s32 i;
    void *object;

    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    spawn.height = 25.0f;
    spawn.width = 25.0f;
    payload.owner = arg0;
    payload.zero = 0.0f;
    payload.scale = 130.0f;
    if (D_80082FA0 > 0) {
        spawn.type = 0x73;
    } else {
        spawn.type = 0x5D;
    }
    spawn.angle = 300;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.count = 1;
    spawn.mode = 7;
    spawn.arg2 = 0xFF;
    spawn.time = 0x82;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.color3 = 0xFF;
    spawn.field30 = 8;
    spawn.color4 = 0xFF;
    spawn.color = 0xFF;
    spawn.arg1 = 0;
L1:; // FAKE: block boundary so as1 schedules the initialiser stores like the target
    spawn.arg3 = 0;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.flags &= ~6;
    spawn.flags |= 6;
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    spawn.field44 = arg0[0x23D];
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags = (spawn.flags & ~6) | 4;
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags = (spawn.flags & ~6) | 2;
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.width = 3.0f;
    spawn.height = 3.0f;
    spawn.type = 0x99;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    payload.field28 = D_800AAE8C;
    if (D_80082FA0 == 1) {
        payload.field18 = -62.0f;
    } else {
        payload.field18 = -50.0f;
    }
    payload.field1C = 0.0f;
    if (D_80082FA0 == 1) {
        payload.field20 = D_800AAE90;
    } else {
        payload.field20 = D_800AAE94;
    }
    i = 0;
    payload.field24 = 0.0f;
    do {
        object = func_1515548C(&spawn, 7, 0, 0, 0x58, 0xFF, 1);
        if (object != NULL) {
            func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
        }
        i++;
        payload.field24 += D_800AAE98;
    } while (i != 12);
}

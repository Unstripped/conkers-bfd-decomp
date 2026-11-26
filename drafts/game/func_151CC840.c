// func_151CC840 (src/game/effects/effects_sight.c): stage 3: full=486 text=457 reloc=0 shape=130 (331 vs 329 lines); same spawn/payload structs as func_151CA6A0 (m2c-ordered first cut). Frame 0xE8 vs 0xE0: payload/spawn each 8 bytes high (two local words too many below payload; only 'object' declared), then flags expression ordering (target ori v0,0x10 ... li 1 sh after) and ring order differ. Untried: restructure ternary arg4?0x40:0 and per-call result temp.
s32 func_151CC840(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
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
        u8 pad0E[0x4E];
    } payload;
    void *object;

    payload.zero = 0.0f;
    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    spawn.angle = 300;
    payload.owner = (u8 *)arg0;
    payload.scale = 130.0f;
    spawn.count = 1;
    spawn.flags = (arg4 ? 0x40 : 0) | 0x10 | (1 << (*(u8 *)(arg0 + 0x23D) + 11));
    spawn.arg1 = arg1;
    spawn.arg2 = arg2;
    spawn.mode = 7;
    spawn.time = 0xB4;
    spawn.color0 = 0xFF;
    spawn.color1 = 0xFF;
    spawn.color2 = 0xFF;
    spawn.arg3 = arg3;
    spawn.color = 0xFF;
    spawn.color3 = 0xFF;
    spawn.color4 = 0xFF;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.type = 100;
    spawn.field44 = *(u8 *)(arg0 + 0x23D);
    spawn.height = 12.0f;
    spawn.width = 12.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.type = 0x9D;
    spawn.flags &= ~6;
    spawn.height = 7.0f;
    spawn.width = 7.0f;
    spawn.x = 55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags = (spawn.flags & ~6) | 2;
    spawn.x = -55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.type = 0x9C;
    spawn.flags = (spawn.flags & ~6) | 4;
    spawn.x = 0.0f;
    spawn.y = 55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.x = 0.0f;
    spawn.y = -55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.type = 0x9E;
    spawn.flags |= 6;
    spawn.height = 6.0f;
    spawn.width = 6.0f;
    spawn.x = 44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags = (spawn.flags & ~6) | 4;
    spawn.x = -44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags &= ~6;
    spawn.x = -44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.flags = (spawn.flags & ~6) | 2;
    spawn.x = 44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}

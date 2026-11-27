// func_151CC524 (src/game/effects/effects_sight.c): stage 5: full=108 text=108 reloc=0 shape=24 (same 163 insns/frame 0xE0); target computes flags (lbu 0x23D, sllv, or, ori 0x390) before the byte-store block, ours schedules it after; target shares one 255 reg for sh 160/sb 170, ours li per store (chains, typed constants, casts, shared local, 540s permuter: no hit)
void *func_1515548C(void *, s32, s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800AAEC4, D_800AAEC8, D_800AAECC, D_800AAED0;

typedef struct SightTwinPayload {
    u8 *owner;
    f32 value_04;
    f32 value_08;
    u8 flags;
    u8 selector;
    u8 reserved_0E[0x4A];
} SightTwinPayload;

typedef struct SightTwinSpawn {
    f32 x, y, z, value_0C;
    u8 kind;
    u8 reserved_11;
    s16 lifetime;
    u16 flags;
    s16 value_16;
    s16 value_18;
    u8 value_1A, red, green, blue;
    u8 value_1E, value_1F, value_20, value_21, value_22, value_23;
    s32 value_24;
    u32 value_28;
    s32 value_2C, value_30, value_34, value_38, value_3C;
    u8 value_40, value_41;
    u8 reserved_42[2];
    u8 value_44;
    u8 reserved_45[3];
    f32 value_48, value_4C, value_50, value_54;
} SightTwinSpawn;

void func_151CC524(s32 arg0, u8 arg1, u8 arg2, u8 arg3,
                   u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    void *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    spawn.value_50 = 0.0f;
    spawn.value_54 = 0.0f;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 300;
    payload.value_08 = 130.0f;
    spawn.flags = ((arg4 != 0) ? 0x40 : 0) | 0x390 | (1 << (((u8 *)arg0)[0x23D] + 11));
    spawn.value_16 = 1;
    spawn.value_18 = 255;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0x82;
    spawn.value_1F = 255;
    spawn.value_20 = 255;
    spawn.value_21 = 255;
    spawn.value_22 = 255;
    spawn.value_23 = 255;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 10;
    spawn.kind = 0x9A;
    spawn.x = 0.0f;
    spawn.value_48 = D_800AAEC4;
    spawn.value_44 = ((u8 *)arg0)[0x23D];
    spawn.value_4C = 1.0f;
    spawn.z = 28.0f;
    spawn.value_0C = D_800AAEC8;
    spawn.y = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
    spawn.kind = 0x9B;
    spawn.y = 0.0f;
    spawn.value_48 = 1.0f;
    spawn.value_4C = D_800AAECC;
    spawn.z = D_800AAED0;
    spawn.value_0C = 28.0f;
    spawn.x = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x70, &payload, 0x58);
    }
}

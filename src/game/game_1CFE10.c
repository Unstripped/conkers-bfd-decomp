#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1CFE10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 * (second TU of the former game_1CE2F0 range: func_151A2C24 passes func_151A26EC's narrow
 * parameters unnarrowed, impossible in the TU of its ANSI f32 definition, Q1837)
 */

extern u8 multiplayerActive;
s32 func_1513170C(u8 *, s32);

extern void (*D_8008F8E0[])(u8 *);

void func_151A2960(u8 *arg0, s32 arg1) {
    struct State {
        s16 threshold;
        s16 multiplier;
        s16 current;
        s8 callback_index;
    } *state;

    state = (struct State *)(arg0 + 0xB0);
    if (*(s16 *)(arg0 + 0x1A) < state->threshold) {
        *(s8 *)(arg0 + 0x2C) = state->multiplier * *(s16 *)(arg0 + 0x1A);
    }
    if (multiplayerActive == 0 && state->current != -1 && state->callback_index != -1 &&
        state->current >= *(s16 *)(arg0 + 0x1A)) {
        D_8008F8E0[state->callback_index](arg0);
        state->current = -1;
    }
    func_1513170C(arg0, arg1);
}
extern void func_151A2C24(s32, s32, s16, s16, f32, f32, f32, s32,
    f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s8, u8, s32, u8);
void func_151A2A14(s32 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6,
    f32 arg7, f32 arg8, f32 arg9, f32 arg10, s16 arg11, s16 arg12, s16 arg13,
    s16 arg14, s16 arg15, s16 arg16, s8 arg17, u8 arg18, s32 arg19) {
    func_151A2C24(arg0, 0, arg1, arg2, arg3, arg4, arg5, arg6,
        arg7, arg8, arg9, arg10, arg11, arg12, arg13,
        arg14, arg15, arg16, arg17, arg18, arg19, 1);
}

void func_151A2AD4(Vec3f *arg0, Vec3f *arg1, f32 arg2, f32 arg3, s32 arg4,
    f32 arg5, f32 arg6, f32 arg7, f32 arg8, s16 arg9, s16 arg10,
    s16 arg11, s16 arg12, s16 arg13, s16 arg14, s8 arg15, u8 arg16,
    s32 arg17) {
    func_151A2C24((s32)arg0, (s32)arg1, 0, 0, 0.0f, arg2, arg3, arg4,
        arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13,
        arg14, arg15, arg16, arg17, 0);
}
void func_151A2B84(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, void *arg5) {
    f32 temp_fv0;

    temp_fv0 = 1.0f - arg4;
    *(f32 *)((u8 *)arg5 + 0) = (f32) (*(f32 *)((u8 *)arg0 + 0) * temp_fv0);
    *(f32 *)((u8 *)arg5 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 4) * temp_fv0);
    *(f32 *)((u8 *)arg5 + 8) = (f32) (*(f32 *)((u8 *)arg0 + 8) * temp_fv0);
}
/* Call context: yawPitchRadiusToVector: unique active project prototype */
void yawPitchRadiusToVector(s16, s16, f32, void *);

void func_151A2BD0(s32 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, void *arg5) {
    yawPitchRadiusToVector(arg1, arg2, (1.0f - arg4) * arg3, arg5);
}
s32 func_151A26EC(Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32, s16, s16, s16, s8, u8,
                  u8, u8, u8, s32);
f32 randomUnitFloat(void);
typedef void (*Game1CFE10TrailFn)(s32, s16, s16, f32, f32, void *);
typedef struct Game1CFE10TrailColors {
    u8 rgb[4][3];
} Game1CFE10TrailColors;
extern Game1CFE10TrailColors D_8008F8E8;
extern f32 D_800A8D2C;

void func_151A2C24(s32 arg0, s32 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7,
                   f32 arg8, f32 arg9, f32 arg10, f32 arg11, s16 arg12, s16 arg13, s16 arg14,
                   s16 arg15, s16 arg16, s16 arg17, s8 arg18, u8 arg19, s32 arg20, u8 arg21) {
    s16 life;
    f32 t;
    f32 step;
    Game1CFE10TrailFn trail;
    Vec3f velocity;
    Vec3f acceleration;
    s32 span;
    Game1CFE10TrailColors colors;

    if (arg21 == 0) {
        trail = (Game1CFE10TrailFn)func_151A2B84;
    } else {
        trail = func_151A2BD0;
    }
    if (arg16 < arg17) {
        life = arg16;
    } else {
        life = arg17;
    }
    step = 1.0f / arg7;
    span = arg13 + 1;
    t = 0.0f;
    for (; arg7 != 0; arg7--) {
        s16 lifetime;
        u32 rx;
        u32 ry;
        s32 shade;
        f32 spread;

        lifetime = randomU32() % span + arg12;
        rx = randomU32();
        ry = randomU32();
        spread = randomUnitFloat();
        yawPitchRadiusToVector((u8)rx, (u8)ry, spread * arg8, &velocity);
        trail(arg1, arg2, arg3, arg4, t, &acceleration);
        colors = D_8008F8E8;
        shade = randomU32() & 3;
        spread = randomUnitFloat();
        rx = randomU32();
        if (randomUnitFloat() < D_800A8D2C) {
            ry = 0x19;
        } else {
            ry = -1;
        }
        func_151A26EC((Vec3f *)arg0, &velocity, &acceleration, arg9, spread * arg11 + arg10,
                      arg6 * t + arg5, lifetime + life, rx % (arg15 + 1) + arg14, arg16, arg17,
                      ry, arg18, colors.rgb[shade][0], colors.rgb[shade][1], colors.rgb[shade][2],
                      arg19, arg20);
        t += step;
    }
}

typedef struct Game1CE2F0EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1CE2F0EmitterParticle;

typedef struct Game1CE2F0EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    f32 field38;
    f32 field3C;
    Vec3f position40;
    Vec3f offset4C;
    u8 pad58[0x10];
    s32 flags68;
} Game1CE2F0EmitterOwner;

void func_15152B38(void *, s32, s32, void *);
extern f32 D_800A8D30;
extern f32 D_800A8D34;
extern f32 D_800A8D38;

void func_151A2F0C(Game1CE2F0EmitterOwner *arg0) {
    Game1CE2F0EmitterParticle descriptor;

    descriptor.field0 = 8;
    descriptor.field4 = 6;
    descriptor.position8 = arg0->position40;
    if (arg0->flags68 & 0x1000) {
        descriptor.position8.x += arg0->offset4C.x;
        descriptor.position8.y += arg0->offset4C.y;
        descriptor.position8.z += arg0->offset4C.z;
    }
    descriptor.field14 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D30;
    descriptor.field18 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D34;
    descriptor.field1C = D_800A8D38;
    descriptor.field20 = 0.0f;
    descriptor.field24 = 8.0f;
    descriptor.field28 = 10.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x56;
    descriptor.field34 = 3;
    descriptor.field38 = 1;
    descriptor.field3C = 0x11;
    descriptor.field3E = 0x12;
    descriptor.field40 = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xC8;
    descriptor.fields42[5] = 0xC8;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0x37;
    descriptor.fields42[9] = 0x37;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 1;
    descriptor.fields42[22] = 0x24;
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 7;
    descriptor.field66 = 0x24;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, (s32) arg0->fieldC, (s32) arg0->field1, arg0);
}

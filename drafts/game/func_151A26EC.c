// func_151A26EC (src/game/game_1CE2F0.c): stage 6 (parked NON_MATCHING in .scratch/T4TWO/game_1CE2F0.c): full=18 text=18 reloc=0 shape=0; returns s32 0, 17 params, descriptor = Game10E510Descriptor layout. Everything matches through both func_150ADA20 calls (statement order fixes div-check placement, second/first decl order fixes the 0x20 spill slot). Remaining: ugen ring names only in the field58 or-chain/field60-65 li/arg16 block (target t8,t2,t1,t4 / t3,t6,t9,t8,t7,t0 / t5; ours t8,t7,t0,t5 / t2,t1,t4,t3,t6,t9 / t8). Tried pre-call tail orders, inline ternaries, permuter 600s (no gain). Next: as1probe keep + ringfifo DP (Q0554/Q0583) for hidden alloc/free events or uopt-coloured t0-t2.
typedef struct T4TWODescriptor {
    s32 flags;
    s32 field4;
    s16 field8;
    s16 lifetime;
    s32 fieldC;
    s32 field10;
    u8 color14[4];
    u8 color18[4];
    u8 alpha;
    s8 kind;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 field54;
    u32 field58;
    s32 field5C;
    s8 field60;
    s8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    u8 pad66[0xA];
} T4TWODescriptor;

typedef struct T4TWOFadeParams {
    f32 value0;
    s16 period;
    s16 step;
    s16 field8;
    s8 fieldA;
} T4TWOFadeParams;

void *func_15130374(void *, u8, s32, u8, s32);

s32 func_151A26EC(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, f32 arg3, f32 arg4, f32 arg5,
                  s16 arg6, u8 arg7, s16 arg8, s16 arg9, s16 arg10, s8 arg11, u8 arg12,
                  u8 arg13, u8 arg14, u8 arg15, s32 arg16) {
    T4TWOFadeParams fade;
    u8 *result;
    T4TWODescriptor descriptor;
    s32 second;
    s32 first;

    if (arg8 <= 0) {
        arg8 = 1;
    }
    if (arg9 <= 0) {
        arg9 = 1;
    }
    fade.value0 = arg3;
    fade.period = arg9;
    fade.step = 0xFF / arg9;
    descriptor.field1E = arg8;
    descriptor.field20 = 0xFF / arg8;
    fade.field8 = arg10;
    fade.fieldA = arg11;
    descriptor.kind = 0x27;
    descriptor.field8 = 0x5203;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.lifetime = arg6;
    descriptor.color14[0] = arg12;
    descriptor.color14[1] = arg13;
    descriptor.color14[2] = arg14;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[0] = 0xFF;
    descriptor.color18[1] = 0xFF;
    descriptor.color18[2] = 0xFF;
    descriptor.color18[3] = arg7;
    descriptor.alpha = 0xFF;
    descriptor.field2C = arg5;
    descriptor.field28 = arg5;
    descriptor.position = *arg0;
    descriptor.velocity = *arg1;
    descriptor.acceleration = *arg2;
    descriptor.field22 = 1;
    descriptor.field54 = arg4;
    descriptor.field24 = 1.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    second = (func_150ADA20() & 1) ? 0x80 : 0;
    descriptor.field58 = second | 7 | first | 0xD200 | 0x800000;
    descriptor.field60 = 7;
    descriptor.field61 = 2;
    descriptor.field62 = 0x11;
    descriptor.field63 = -1;
    descriptor.field64 = -1;
    descriptor.field65 = 2;
    result = func_15130374(&descriptor, 1, 0x10, arg15, arg16);
    if (result != NULL) {
        func_10022EC0(result + 0xA8, &fade, 8);
        func_10022EC0(result + 0xB0, &fade.period, 8);
    }
    return 0;
}

// func_1516295C (src/game/effects/light.c): stage 6: full=5 text=5 reloc=0 shape=2; operand swap d = v4 + K plus dead 'if (v4==0){}' after d and 'if (v4&&v4){}' after e raise c priority; left: e shares $f2 with a (target f16) since a/e do not interfere in uopt and the dead-compare 0.0 const candidate takes f16; hill-climb over dead stmts/v2 position saturates
void *func_1516295C(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4,
                   s8 arg5, s8 arg6, s8 arg7, s8 arg8, s8 arg9,
                   s32 arg10, u8 arg11, s32 arg12) {
    void *result;
    GameLightDescriptor descriptor;
    Light6295CPayload payload;
    f32 d;
    f32 e;

    if (arg1 >= 5) {
        return 0;
    }
    payload.color[0] = arg6;
    payload.color[1] = arg7;
    payload.color[2] = arg8;
    payload.color[3] = arg9;
    payload.values[0] = D_800A6880[arg1];
    payload.values[1] = D_800A6894[arg1];
    payload.values[2] = payload.values[0] - payload.values[1];
    payload.values[3] = D_800A68A8[arg1];
    payload.values[4] = D_800A68BC[arg1];
    d = payload.values[4] + D_800A68D0[arg1]; // FAKE: operand order
    if (payload.values[4] == 0) {} // FAKE: dead use raises the c candidate priority (uopt)
    e = D_800A68E4[arg1] + d;
    if (payload.values[4] && payload.values[4]) {} // FAKE: dead use raises the c candidate priority (uopt)
    payload.values[5] = d;
    payload.values[6] = e;
    payload.values[7] = D_800A68D0[arg1] + e;
    d = 0.0f; // FAKE: dead redefinition stops d/e being copy-propagated into the phase compares
    e = 0.0f; // FAKE: same
    if (payload.values[3] < payload.values[4]) {
        payload.phase = 0;
    } else if (payload.values[3] < payload.values[5]) {
        payload.phase = 1;
    } else if (payload.values[3] < payload.values[6]) {
        payload.phase = 2;
    } else if (payload.values[3] < payload.values[7]) {
        payload.phase = 3;
    } else {
        payload.phase = 4;
    }
    descriptor.field0 = arg3;
    descriptor.field1 = arg5;
    descriptor.field2 = arg4;
    descriptor.field4 = arg2;
    payload.values[8] = 1.0f / D_800A68D0[arg1];
    result = func_1516037C(&descriptor, arg0, arg10 + 0x30, arg11, arg12);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &payload, 0x30);
    }
    return result;
}

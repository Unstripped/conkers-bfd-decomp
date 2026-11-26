// func_15037698 (src/game/game_64120.c): stage 3: full=91 text=91 reloc=0 shape=36; frame 0x60 vs 0x68: target keeps arg1/arg2 in a1/a2 and home-spills only a0 (copy in a3), ours home-spills a1/a2 (arg1/arg2 candidates get no register: forbidden set full, live in the call block). Separate obj local removed s0. D_800CC4A4 = D_800CC2D0+0x1D4 (record->output), 0x40-byte matrices.
s32 func_15037698(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, f32 *arg6, f32 arg7, s32 arg8, s32 arg9) {
    f32 delta[3];
    f32 basis[3];
    f32 *second;
    f32 angle;
    f32 elevation;
    f32 deltaZ;
    f32 deltaY;
    f32 *first;
    s32 obj;

    if (arg8 != 0) {
        arg6[0] = arg3;
        arg6[1] = arg4;
        arg6[2] = arg5;
        return 1;
    }
    obj = *(s32 *)((u8 *)&D_800CC4A4 + (arg0 * 0x32C));
    first = (f32 *)(obj + (arg1 << 6));
    if (obj == 0) {
        return 0;
    }
    second = (f32 *)(obj + (arg2 << 6));
    second[11] = 0.0f;
    second[7] = 0.0f;
    second[3] = 0.0f;
    first[3] = 0.0f;
    first[7] = 0.0f;
    first[11] = 0.0f;
    second[15] = 1.0f;
    first[15] = 1.0f;
    basis[0] = first[4];
    basis[1] = first[5];
    basis[2] = first[6];
    delta[0] = arg3 - first[12];
    deltaY = arg4 - first[13];
    delta[1] = deltaY;
    deltaZ = arg5 - first[14];
    delta[2] = deltaZ;
    func_15038468(&angle, &elevation,
                  (second[2] * deltaZ) + ((delta[0] * second[0]) + (deltaY * second[1])),
                  (second[6] * deltaZ) + ((delta[0] * second[4]) + (deltaY * second[5])),
                  (second[10] * deltaZ) + ((delta[0] * second[8]) + (deltaY * second[9])),
                  arg9);
    if ((angle < arg7) && (-arg7 < angle)) {
        arg6[0] = arg3;
        arg6[1] = arg4;
        arg6[2] = arg5;
        return 1;
    }
    return 0;
}

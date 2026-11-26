// func_15020388 (src/game/game_49D30.c): stage 3: full=301 text=292 reloc=6 shape=188 (329 lines expected, got 355; frame 0x160 ok). Catmull-Rom arc-length table: args (idx,set) s32; sample-loop t=0.01f literals (E0/E4/E8 are 3 separate 0.01 pool entries: loop init, inverted entry test, step) -> needs 3 new literal pools in game_49D30 at 0x800969E0/E4/E8; separate coef arrays d,c,b,a declared in that order give 4 separate pointer IVs like target. Remaining: target keeps -2.5/-1.5/1.5/-0.5/0.5 consts hoisted only to the coef-loop preheader (inside if(interp==0)), mine hoists them to the outer loop preheader; len is memory-resident (sp D8) in spline arm; locals at 0x158/0x15C/0x10C/0xBC..0xD4 unknown
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15020388(s32 arg0, s32 arg1) {
    f32 acc;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 pos[2][3];
    f32 points[4][3];
    f32 len;
    f32 t;
    f32 *p;
    s32 i;
    s32 k;
    s32 interp;
    u8 j;

    if (((u16 *)D_800C35C8[arg1])[arg0] >= 2) {
        *((u8 *)D_800C3A50[arg1] + (arg0 << 6) + 0x3C) = 0xFF;
        len = 0.0f;
        j = 0;
        for (i = 0; i < ((u16 *)D_800C35C8[arg1])[arg0] - 1; i++) {
            interp = *(u16 *)(*(u8 **)(D_800C3868 + arg1 * 0x78 + arg0 * 4) + i * 8 + 6);
            func_1501FFE8(points, *(void **)(D_800C3868 + arg1 * 0x78 + arg0 * 4), i,
                          ((u16 *)D_800C35C8[arg1])[arg0]);
            (*(f32 **)((u8 *)D_800C3A50[arg1] + (arg0 << 6) + 4))[i] = len;
            if (interp == 0) {
                acc = len;
                t = 0.01f;
                p = &points[0][0];
                for (k = 0; k < 3; k++) {
                    c[k] = -0.5f * p[k] + 0.5f * p[k + 6];
                    d[k] = p[k + 3];
                    b[k] = p[k] + -2.5f * p[k + 3] + 2.0f * p[k + 6] + -0.5f * p[k + 9];
                    a[k] = -0.5f * p[k] + 1.5f * p[k + 3] + -1.5f * p[k + 6] + 0.5f * p[k + 9];
                }
                for (k = 0; k < 3; k++) {
                    pos[j == 0][k] = d[k];
                }
                for (; t <= 1.0f; t += 0.01f) {
                    pos[j][0] = d[0] + ((a[0] * t + b[0]) * t + c[0]) * t;
                    pos[j][1] = d[1] + ((a[1] * t + b[1]) * t + c[1]) * t;
                    pos[j][2] = d[2] + ((a[2] * t + b[2]) * t + c[2]) * t;
                    {
                        f32 dx = pos[j][0] - pos[j == 0][0];
                        f32 dy = pos[j][1] - pos[j == 0][1];
                        f32 dz = pos[j][2] - pos[j == 0][2];
                        f32 d2 = dx * dx + (dy * dy + dz * dz);
                        if (d2 != 0.0f) {
                            acc += sqrtf(d2);
                        }
                    }
                    j ^= 1;
                }
                len = acc;
            } else {
                f32 dx = points[2][0] - points[1][0];
                f32 dy = points[2][1] - points[1][1];
                f32 dz = points[2][2] - points[1][2];
                len += sqrtf(dz * dz + (dx * dx + dy * dy));
            }
        }
        (*(f32 **)((u8 *)D_800C3A50[arg1] + (arg0 << 6) + 4))[i] = len;
        *(f32 *)((u8 *)D_800C3A50[arg1] + (arg0 << 6)) = len;
        *((u8 *)D_800C3A50[arg1] + (arg0 << 6) + 0x3C) = 0xFF;
    }
}

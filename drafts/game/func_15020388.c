// func_15020388 (src/game/game_49D30.c): stage 3: full=301 text=292 reloc=6 shape=188 (355 vs 329 lines; frame 0x160 ok). D4N: typed rewrite (trackSplines/D_800C35C8/D_800C3868) of the stored draft, same score. Diagnosis (uopt -l5): the 5 coefficient-loop FP constants (-2.5/-1.5/1.5/-0.5/0.5) get a live range over the WHOLE outer i-loop (nodes 3..21 minus the t-loop, split there and reloaded after it), so they take f20-f28 and len falls to f30; target colours them only from the spline-arm start (fs0 shared by len and 0.5 -> len dead in the arm, acc memory at 0xD8). Target frame: 0x15C/0x158 two words, points[4][3] 0x128, pos[2][3] 0x110, 0x10C word, d/c/b/a 0x100/0xF4/0xE8/0xDC, acc 0xD8, 7 words 0xD4..0xBC (fits 3+4 block-scoped dx/dy/dz(/d2) of the two arms), spills 0xB8..0x9C. Coefficient loop target: per k loads p0..p3 once, stores d=p1, a=0.5p3+((-0.5p0+1.5p1)+-1.5p2), c=0.5p2+(-0.5p0) (CSE of -0.5p0), b=-0.5p3+((p0+-2.5p1)+(p2+p2)). Next: find what stops the constants' range extending around the outer back edge; then frame order. Literals 0.01f x3 at 0x800969E0/E4/E8 (t init, entry test, step).
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15020388(s32 track, s32 set) {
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

    if (D_800C35C8[set][track] >= 2) {
        trackSplines[set][track].cachedKey = 0xFF;
        len = 0.0f;
        j = 0;
        for (i = 0; i < D_800C35C8[set][track] - 1; i++) {
            interp = D_800C3868[set][track][i].flags;
            func_1501FFE8(points, D_800C3868[set][track], i, D_800C35C8[set][track]);
            trackSplines[set][track].keyTimes[i] = len;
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
        trackSplines[set][track].keyTimes[i] = len;
        trackSplines[set][track].duration = len;
        trackSplines[set][track].cachedKey = 0xFF;
    }
}

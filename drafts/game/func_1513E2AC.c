// func_1513E2AC (src/game/game_169510.c): stage 3: full=289 text=281 reloc=0 shape=146; previous draft with the param fixed to the file prototype (s32 arg8, was u8: cfe redeclaration error). Not reworked this round. Sibling finding from func_1513D6FC: zero literals form one colored web; target E2AC has TWO zero webs (fs4 for compares, fs3 for assignments) -> try distinct zero spellings (0.0f in compares, 0 or 0.0 in assignments, Q0473/Q0658).
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
s32 func_15144E80(void *, void *, void *, void *);
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_1513E2AC(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8) {
    Vtx *vtx;
    f32 s;
    f32 c;
    Vec3f right;
    Vec3f forward;
    f32 slopeX;
    f32 slopeZ;
    f32 corners[4][2];
    f32 xy;
    f32 xs;
    f32 zy;
    f32 zs;
    f32 zz;
    f32 za;
    s16 i;
    Vtx *quad;
    f32 ax, ay, az;
    f32 bx, by, bz;

    vtx = (Vtx *)((u8 *)arg0 + 0x40);
    quad = vtx;
    s = func_151423D8(arg8 - 0x40);
    c = func_151423D8(arg8);
    if (arg2 != 0) {
        if (func_15144E80((void *)arg2, &right, &forward, NULL) == 0) {
            return 0;
        }
        func_15145128(&right, &right, NULL, NULL);
        func_15145128(&forward, &forward, NULL, NULL);
        ax = arg6 * c * right.x + arg6 * s * forward.x;
        ay = arg6 * c * right.y + arg6 * s * forward.y;
        az = arg6 * c * right.z + arg6 * s * forward.z;
        bx = -arg7 * s * right.x + arg7 * c * forward.x;
        by = -arg7 * s * right.y + arg7 * c * forward.y;
        bz = -arg7 * s * right.z + arg7 * c * forward.z;
        quad[0].v.ob[0] = arg3 - ax + bx;
        quad[0].v.ob[1] = arg4 - ay + by;
        quad[0].v.ob[2] = arg5 - az + bz;
        quad[1].v.ob[0] = arg3 + ax + bx;
        quad[1].v.ob[1] = arg4 + ay + by;
        quad[1].v.ob[2] = arg5 + az + bz;
        quad[2].v.ob[0] = arg3 + ax - bx;
        quad[2].v.ob[1] = arg4 + ay - by;
        quad[2].v.ob[2] = arg5 + az - bz;
        quad[3].v.ob[0] = arg3 - ax - bx;
        quad[3].v.ob[1] = arg4 - ay - by;
        quad[3].v.ob[2] = arg5 - az - bz;
        return 1;
    }
    if (func_1510E388((s16 **)arg1, (s16 (*)[3])arg2, &slopeX, &slopeZ) == 0) {
        return 0;
    }
    corners[0][0] = arg6 * c - arg7 * s;
    corners[0][1] = arg7 * c + arg6 * s;
    corners[1][0] = -(arg6 * c) - arg7 * s;
    corners[1][1] = arg7 * c - arg6 * s;
    corners[2][0] = -(arg6 * c) + arg7 * s;
    corners[2][1] = -(arg7 * c) - arg6 * s;
    corners[3][0] = arg6 * c + arg7 * s;
    corners[3][1] = -(arg7 * c) + arg6 * s;
    for (i = 0; i < 4; i++) {
        zy = corners[i][1] * slopeZ;
        zz = corners[i][1] * corners[i][1];
        za = fabsf(corners[i][1]);
        if (corners[i][0] != 0.0f) {
            xy = corners[i][0] * slopeX;
            xs = fabsf(corners[i][0]) / sqrtf(corners[i][0] * corners[i][0] + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (corners[i][1] != 0.0f) {
            zs = za / sqrtf(zz + zy * zy);
        } else {
            zy = 0.0f;
            zs = 0.0f;
        }
        vtx[i].v.ob[0] = corners[i][0] * xs + arg3;
        vtx[i].v.ob[1] = xs * xy + arg4 + zs * zy + 0.5f;
        vtx[i].v.ob[2] = corners[i][1] * zs + arg5;
    }
    return 1;
}

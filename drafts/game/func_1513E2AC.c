// func_1513E2AC (src/game/game_169510.c): stage 4: full=193 text=193 reloc=0 shape=58 (D8AJ; was 197). NEEDS the file prototype at game_169510.c:190 with u8 last param (applied in D8AJ copy; callers C650/C73C/C804 unchanged). Loop now has the target shape: 'for (i = 0; i < 4;) { f32 *corner = corners[i++]; ... }' puts i++ (addiu/sll/sra) in the first loop block, abs.s in the bc1t delay slot and bnezl+sll at the bottom; the block-scoped pointer costs one frame word, so pad2[5]->pad2[4] keeps 0x110 and the arg0+0x40 spill at 0x70. Remaining = FP colouring: uopt -l5 shows arg6 (P 24) as ONE candidate over the triangle block and the loop corner block (2 bbs, prio 0.5 < c 0.56) -> c gets f20 first, s f28, arg6 f30. Target colours f20 first with arg6-in-loop / bz, then c f22, ax/ay/az f24-f28, s f30 and loads arg6 into a scratch reg in the triangle branch: the target's arg6 has separate per-branch live ranges (triangle use not a candidate). Next: find the C that splits arg6's live range (e.g. a local copy in one branch).
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
s32 triangleGetBasis(void *, void *, void *, void *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

s32 func_1513E2AC(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, u8 arg8) {
    Vtx *vtx;
    f32 s;
    f32 c;
    f32 ax, ay, az;
    f32 bx, by, bz;
    Vec3f right;
    Vec3f forward;
    f32 xy;
    f32 xs;
    f32 zy;
    f32 zs;
    f32 slopeX;
    f32 slopeZ;
    f32 pad;
    f32 corners[4][2];
    f32 pad2[4];
    f32 zz;
    f32 za;
    s16 i;

    vtx = (Vtx *)((u8 *)arg0 + 0x40);
    s = byteAngleSin(arg8 - 0x40);
    c = byteAngleSin(arg8);
    if (arg2 != 0) {
        if (triangleGetBasis((void *)arg2, &right, &forward, NULL) == 0) {
            return 0;
        }
        vec3Normalize(&right.x, &right.x, NULL, NULL);
        vec3Normalize(&forward.x, &forward.x, NULL, NULL);
        ax = arg6 * c * right.x + arg6 * s * forward.x;
        ay = arg6 * c * right.y + arg6 * s * forward.y;
        az = arg6 * c * right.z + arg6 * s * forward.z;
        bx = -arg7 * s * right.x + arg7 * c * forward.x;
        by = -arg7 * s * right.y + arg7 * c * forward.y;
        bz = -arg7 * s * right.z + arg7 * c * forward.z;
        vtx[0].v.ob[0] = arg3 - ax + bx;
        vtx[0].v.ob[1] = arg4 - ay + by;
        vtx[0].v.ob[2] = arg5 - az + bz;
        vtx[1].v.ob[0] = arg3 + ax + bx;
        vtx[1].v.ob[1] = arg4 + ay + by;
        vtx[1].v.ob[2] = arg5 + az + bz;
        vtx[2].v.ob[0] = arg3 + ax - bx;
        vtx[2].v.ob[1] = arg4 + ay - by;
        vtx[2].v.ob[2] = arg5 + az - bz;
        vtx[3].v.ob[0] = arg3 - ax - bx;
        vtx[3].v.ob[1] = arg4 - ay - by;
        vtx[3].v.ob[2] = arg5 - az - bz;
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
    for (i = 0; i < 4;) {
        f32 *corner = corners[i++];

        zy = corner[1] * slopeZ;
        zz = corner[1] * corner[1];
        za = fabsf(corner[1]);
        if (corner[0] != 0.0f) {
            xy = corner[0] * slopeX;
            xs = fabsf(corner[0]) / sqrtf(corner[0] * corner[0] + xy * xy);
        } else {
            xy = 0;
            xs = 0;
        }
        if (corner[1] != 0.0f) {
            zs = za / sqrtf(zz + zy * zy);
        } else {
            zy = 0;
            zs = 0;
        }
        vtx->v.ob[0] = corner[0] * xs + arg3;
        vtx->v.ob[1] = xs * xy + arg4 + zs * zy + 0.5f;
        vtx->v.ob[2] = corner[1] * zs + arg5;
        vtx++;
    }
    return 1;
}

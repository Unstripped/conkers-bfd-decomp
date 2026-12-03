// func_1513D6FC (src/game/game_169510.c): stage 3: full=165 text=165 reloc=0 shape=203 (D8AE: code unchanged, callees renamed to byteAngleSin/triangleGetBasis/vec3Normalize); frame 0xB0 vs 0xC0. D8AE tried: if/else + trailing return (no change), out[0],out[1],out[2] store order (237, shape 95 better), x/z rename with function-scope zabs/zlen (268), in-arm fabsf/sqrtf (266), zero spellings 0/0.0f/if(x) (252-304), pad[3] before xy (225, homes move but 0x2C/0x28/0x24 spill temps still not produced), register storage on block locals (no change). Target spills fabsf(z)/sqrtf(z*z+zy*zy) (and zy in part 2) to temps 0x2C/0x28/0x24 below the named locals; ours keeps them as named block-local homes. Next: get the z-part as isop temps (expression form, not named locals) while keeping the sqrt above the x-branch.
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
s32 triangleGetBasis(void *, void *, void *, void *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

s32 func_1513D6FC(void *arg0, s16 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 slopeX;
    f32 slopeZ;
    f32 sinA;
    f32 ax;
    f32 az;
    f32 cosA;
    f32 x;
    f32 z;
    f32 xy;
    f32 xs;
    f32 zs;
    f32 zy2;
    f32 s;
    f32 c;
    Vec3f right;
    Vec3f forward;
    Vec3f up;
    f32 length;
    f32 inverse;
    f32 *out = arg0;

    if ((u8)arg6 != 0) {
        sinA = byteAngleSin(arg1 - 0x40);
        cosA = byteAngleSin(arg1);
        ax = arg2 * cosA;
        az = arg3 * cosA;
        if (func_1510E388((s16 **)arg4, (s16 (*)[3])arg5, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        z = az;
        {
        f32 zy;
        f32 zabs;
        f32 zlen;
        zy = z * slopeZ;
        zabs = fabsf(z);
        zlen = sqrtf(z * z + zy * zy);
        x = arg3 * sinA;
        if (x != 0.0f) {
            xy = x * slopeX;
            xs = fabsf(x) / sqrtf(x * x + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z != 0.0f) {
            zy2 = zy;
            zs = zabs / zlen;
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[0] = xs * x;
        out[2] = zs * z;
        out[1] = xs * xy + zs * zy2 + 0.5f;
        }
        z = -(arg2 * sinA);
        {
        f32 zy;
        f32 zabs;
        f32 zlen;
        zy = z * slopeZ;
        zabs = fabsf(z);
        zlen = sqrtf(z * z + zy * zy);
        x = ax;
        if (x != 0.0f) {
            xy = x * slopeX;
            xs = fabsf(x) / sqrtf(x * x + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z != 0.0f) {
            zy2 = zy;
            zs = zabs / zlen;
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[3] = xs * x;
        out[5] = zs * z;
        out[4] = xs * xy + zs * zy2 + 0.5f;
        }
        return 1;
    }
    s = byteAngleSin(arg1 - 0x40);
    c = byteAngleSin(arg1);
    if (triangleGetBasis((void *)arg5, &right, &forward, &up) == 0) {
        return 0;
    }
    if (vec3Normalize(&right.x, &right.x, &length, &inverse) == 0) {
        return 0;
    }
    if (vec3Normalize(&forward.x, &forward.x, &length, &inverse) == 0) {
        return 0;
    }
    out[0] = arg2 * c * right.x + arg2 * s * forward.x;
    out[1] = arg2 * c * right.y + arg2 * s * forward.y;
    out[2] = arg2 * c * right.z + arg2 * s * forward.z;
    out[3] = -arg3 * s * right.x + arg3 * c * forward.x;
    out[4] = -arg3 * s * right.y + arg3 * c * forward.y;
    out[5] = -arg3 * s * right.z + arg3 * c * forward.z;
    return 1;
}

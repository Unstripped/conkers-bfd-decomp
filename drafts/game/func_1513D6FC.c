// func_1513D6FC (src/game/game_169510.c): stage 3: full=165 text=165 reloc=0 shape=203 (code unchanged from previous draft); frame 0xB0 vs 0xC0, 254 vs 265 insns. Target hoists z-part (z*slopeZ, fabsf(z), sqrtf(z*z+zy*zy)) above the x-branch into SPILL TEMPS 0x2C/0x28/0x24 (isops; lowest local 0x30, so 36 local words). Round-3 findings: (1) named zabs=fabsf(z)/zlen=sqrtf() locals are never copy-propagated because cfe routes intrinsic results through the f0 return-register var (ustr{f0}{uabs}; zabs:=f0), so they keep homes; (2) zy=z*slopeZ used both in the pre-branch sqrt and in the z-arm becomes an isop temp like the target (variant 'zs = fabsf(z)/sqrtf(...)' pre-branch, then if(z!=0){zy2=zy;zs2=zs}: full=258, but the division stays pre-branch); (3) a single-use pre-branch def (zy only used in the z-arm) is sunk into the arm (Q1144); (4) target materialises every 0.0 with its own mtc1 and compares var-first, while all 0.0f/int-0 spellings here form one coloured zero web (c.eq.s zero-first) -> try distinct zero spellings (Q0473). x-arm inline 'fabsf(x)/sqrtf(x*x+xy*xy)' reproduces the target's abs.s fv1 / sqrt fv0 / div form.
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
s32 func_15144E80(void *, void *, void *, void *);
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);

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
        sinA = func_151423D8(arg1 - 0x40);
        cosA = func_151423D8(arg1);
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
    s = func_151423D8(arg1 - 0x40);
    c = func_151423D8(arg1);
    if (func_15144E80((void *)arg5, &right, &forward, &up) == 0) {
        return 0;
    }
    if (func_15145128(&right, &right, &length, &inverse) == 0) {
        return 0;
    }
    if (func_15145128(&forward, &forward, &length, &inverse) == 0) {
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

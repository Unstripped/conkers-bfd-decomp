// func_1513D6FC (src/game/game_169510.c): stage 6: full=2 text=2 reloc=0 shape=2 (D9C, base 4f79cba1; whole-file fdiff agrees: only part 2's zlen spill slot 0x20 vs target 0x24). Derived rules: (1) the z-part |z|/sqrt live in uopt PRE temps (slot reuse across parts proves it), not named or block locals: cfe lowers fabsf/sqrtf through R $f0, so a named zabs=fabsf(z) is never copy-propagated (R redefined by the next intrinsic) and block locals never are (blockno != curblk); a DEAD early zabs=fabsf(z); zlen=sqrtf(...) keeps the R-stores as available occurrences, so the z-arm's recomputed fabsf(z)/sqrtf(...) becomes PRE temps computed before the x-branch. (2) float tests if (x)/if (z) give the target's fresh mtc1 zero per test (!= 0.0f merges one coloured 0.0). (3) Frame 0xC0 = 29 function-scope words (pad80 unreferenced) + then-arm block local out + else-arm block {out, 3 product locals}: the then-arm block's .endb keeps 'b; li v0,1' (copy-and-retarget from the trailing return 1), the else-arm out local stops uopt hoisting v0=1 into the then-arm, and widthCos/widthSin/heightSin locals + inline arg3*c give s/c f16/f18 and products f0/f2/f12/f14; then-arm has no return (falls to trailing return 1), else-arm returns 1. Remaining: part 1's x = arg3*sinA is copy-propagated (PRE item 71 whose region reaches node 13 with part 2's sqrt, so sqrt gets a new slot 0x20); the target keeps x a variable (also explains c.eq.s operand order: if (x) gives c.eq.s zero,x; the draft uses 0.0f != x to flip it). Tried: sinA*arg3, x before/after z statements, if ((x = arg3*sinA)) forms: x still propagated. Next: a C form that makes part 1's x a non-propagated variable (find_replacements refusals: has_ilod, is_incr, block scope, treekilled).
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
    f32 cosA;
    f32 ax;
    f32 x;
    f32 az;
    f32 z;
    f32 zy;
    f32 zabs;
    f32 zlen;
    f32 zs;
    f32 xy;
    f32 xs;
    f32 zy2;
    f32 pad80;
    f32 s;
    f32 c;
    Vec3f right;
    Vec3f forward;
    Vec3f up;
    f32 length;
    f32 inverse;

    if ((u8)arg6 != 0) {
        f32 *out = arg0;

        sinA = byteAngleSin(arg1 - 0x40);
        cosA = byteAngleSin(arg1);
        ax = arg2 * cosA;
        az = arg3 * cosA;
        if (func_1510E388((s16 **)arg4, (s16 (*)[3])arg5, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        z = az;
        zy = z * slopeZ;
        zabs = fabsf(z);
        zlen = sqrtf(z * z + zy * zy);
        x = arg3 * sinA;
        if (0.0f != x) {
            xy = x * slopeX;
            xs = fabsf(x) / sqrtf(x * x + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z) {
            zy2 = zy;
            zs = fabsf(z) / sqrtf(z * z + zy * zy);
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[0] = xs * x;
        out[1] = xs * xy + zs * zy2 + 0.5f;
        out[2] = zs * z;
        z = -(arg2 * sinA);
        zy = z * slopeZ;
        zabs = fabsf(z);
        zlen = sqrtf(z * z + zy * zy);
        x = ax;
        if (x) {
            xy = x * slopeX;
            xs = fabsf(x) / sqrtf(x * x + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z) {
            zy2 = zy;
            zs = fabsf(z) / sqrtf(z * z + zy * zy);
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[3] = xs * x;
        out[4] = xs * xy + zs * zy2 + 0.5f;
        out[5] = zs * z;
    } else {
        f32 *out = arg0;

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
        {
            f32 widthCos = arg2 * c;
            f32 widthSin = arg2 * s;
            f32 heightSin = -arg3 * s;

            out[0] = widthCos * right.x + widthSin * forward.x;
            out[1] = widthCos * right.y + widthSin * forward.y;
            out[2] = widthCos * right.z + widthSin * forward.z;
            out[3] = heightSin * right.x + arg3 * c * forward.x;
            out[4] = heightSin * right.y + arg3 * c * forward.y;
            out[5] = heightSin * right.z + arg3 * c * forward.z;
        }
        return 1;
    }
    return 1;
}

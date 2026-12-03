// func_151725FC (src/game/game_19F150.c): stage 3: full=159 text=159 reloc=0 shape=49 (D8AK; was 220); frame 0xB0 vs 0xA8, 342 vs 346 insns. Fixed: v[2] is the OLD t (target 'mov.s ft4,ft5' copy z, v[5] = new t; the old draft stored the new t), y scalar for '-y - y' (local array elements are never forwarded, Q1434/Q0907: every target register use of a v[] value is a scalar in source, every target reload is a v[k] read), 7 named words above v (pad[5] + z + y; v at sp+0x74 like the target). Left: (1) target keeps 'sp64 * 0.0' as a mul.s with the v[0]=0 register but folds the 0*0 of len0; ours folds sp64*0 whether 0 is a literal or a constant-assigned local (no sp64 load before the prod test); (2) d is spilled to its home in ours, fa0 in the target; (3) 3 uopt temp words vs the target's 2 (removing one pad word gives 0xA8 but shifts every named offset by 4, full 154); (4) tail loop: target LFTR keeps an arg0 Vtx-offset counter (stride 16, slti 64) with tbl strength-reduced separately ('move v0,a1'); tbl[i*2] gives a stride-4 counter, a walking 'tbl += 2' gives stride 16 but loses the copy (full 165); a Vtx struct view for arg0 changes nothing; (5) second tail statement loads tbl[2i] before tbl[2i+1] (target the reverse). Variants in .scratch/D8AK/f25/.
s32 func_1510E388(s32, s32, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A7144;
extern f32 D_800A7148;
extern f32 D_800A714C;
extern f32 D_800A7150;
extern s16 D_800A6FD0[];
extern s16 D_800A6FE0[];
extern s16 D_800A6FF0[];

s32 func_151725FC(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7) {
    s32 pad[5];
    f32 z;
    f32 y;
    f32 v[6];
    f32 len0;
    f32 len1;
    f32 sp68;
    f32 sp64;
    f32 c1;
    f32 c2;
    f32 sp58;
    f32 cosv;
    f32 t;
    f32 prod;
    s32 scale;
    f32 d;
    f32 sp40;
    s16 *tbl;
    s32 i;

    scale = arg6 / 16;
    if (scale == 0) {
        scale = 1;
    }
    if (func_1510E388(arg1, 0, &sp64, &sp68) == 0) {
        return 0;
    }
    t = (f32)-scale;
    z = t;
    v[0] = 0.0f;
    d = -t - t;
    y = (t * sp68) + (sp64 * 0.0f);
    v[1] = y;
    prod = (2.0f * d) + (2.0f * sp68 * (-y - y));
    if (prod == 0.0f) {
        prod = D_800A7144;
    }
    v[3] = t;
    v[4] = (d * (2.0f * (sp64 * v[3]))) / prod;
    if (sp68 == 0.0f) {
        t = 0.0f;
    } else {
        t = (v[4] - (sp64 * v[3])) / sp68;
    }
    v[2] = z;
    len0 = (z * z) + ((0.0f * 0.0f) + (v[1] * v[1]));
    if (D_800A7148 < len0) {
        len0 = D_800A7148;
    }
    prod = (f32)(scale * scale);
    if (len0 < prod) {
        len0 = prod;
    }
    len0 = sqrtf(len0);
    v[5] = t;
    len1 = (t * t) + ((v[3] * v[3]) + (v[4] * v[4]));
    if (D_800A714C < len1) {
        len1 = D_800A714C;
    }
    if (len1 < prod) {
        len1 = prod;
    }
    len1 = sqrtf(len1);
    prod = (f32)arg6;
    for (i = 0; i < 3; i++) {
        v[i] = (v[i] * prod) / len0;
        v[i + 3] = (v[i + 3] * prod) / len1;
        ((s16 *)arg0)[i] = (s32)v[i];
        ((s16 *)arg0)[i + 8] = (s32)v[i + 3];
        ((s16 *)arg0)[i + 16] = (s32)-v[i];
        ((s16 *)arg0)[i + 24] = (s32)-v[i + 3];
    }
    sp40 = (arg5 - 225.0f) * D_800A7150;
    sp58 = func_15047C00(sp40);
    cosv = func_15047D60(sp40);
    if ((u8)arg7 == 0x10) {
        c1 = c2 = 256.0f;
        tbl = D_800A6FF0;
    } else if ((u8)arg7 == 0x20) {
        c1 = c2 = 512.0f;
        tbl = D_800A6FE0;
    } else {
        c1 = c2 = 1024.0f;
        tbl = D_800A6FD0;
    }
    for (i = 0; i < 4; i++) {
        ((s16 *)arg0)[i * 8 + 4] = (s32)(((((f32)tbl[i * 2] - c1) * sp58) - (((f32)tbl[i * 2 + 1] - c2) * cosv)) + c1 + 8192.0f);
        ((s16 *)arg0)[i * 8 + 5] = (s32)(((((f32)tbl[i * 2 + 1] - c2) * sp58) + (((f32)tbl[i * 2] - c1) * cosv)) + c2 + 8192.0f);
    }
    for (i = 0; i < 4; i++) {
        ((s16 *)arg0)[i * 8 + 0] = (s32)((f32)((s16 *)arg0)[i * 8 + 0] + arg2);
        ((s16 *)arg0)[i * 8 + 1] = (s32)((f32)((s16 *)arg0)[i * 8 + 1] + arg3);
        ((s16 *)arg0)[i * 8 + 2] = (s32)((f32)((s16 *)arg0)[i * 8 + 2] + arg4);
    }
    return 1;
}

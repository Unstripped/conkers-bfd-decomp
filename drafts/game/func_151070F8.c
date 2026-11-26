// func_151070F8 (src/game/game_133190.c): stage 6 (parked NON_MATCHING in .scratch/T4TWO/game_133190.c): full=4 text=4 reloc=0 shape=4; ABI (s32,s16,s16,f32) + real recursion (uopt tail-recursion loop). Only diff: the curve=arg0+0x28 def sits in the loop head (bnez delay slot + bottom copy) instead of the body top after L1498 (target bnezl/lw ra). Def in the body gets same-block substituted by uoptinput (lw 0x34(s2)); a split after the def (empty if / do-while(0) / if(1){def}) gives the exact instruction stream but params lose priority (lo/mid32 above arg0/arg2); a label after the def keeps the def unsubstituted but stops the head duplication. Block scope, u32/ptr/member spellings, arg0=arg0, local actor copy all still fold. Caller func_15106F98 needs *(f32 *)&arg4 + prototype (s32,s16,s16,f32), verified unchanged.
typedef struct T4TWOCurve {
    u8 pad0[0xC];
    Vec3f *points;
} T4TWOCurve;

f32 func_150ADA68(void);
void func_151070F8(s32, s16, s16, f32);

void func_151070F8(s32 arg0, s16 arg1, s16 arg2, f32 arg3) {
    T4TWOCurve *curve;
    s16 mid;
    Vec3f *lo;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 t;

    curve = (T4TWOCurve *)(arg0 + 0x28);
    if (arg2 - arg1 < 2) {
        return;
    }
    mid = arg1 + ((arg2 - arg1) >> 1);
    lo = &curve->points[arg1];
    dx = curve->points[arg2].x - curve->points[arg1].x;
    dy = curve->points[arg2].y - curve->points[arg1].y;
    dz = curve->points[arg2].z - curve->points[arg1].z;
    t = func_150ADA68() * (arg3 + arg3) + (0.5f - arg3);
    curve->points[mid].x = lo->x + dx * t;
    curve->points[mid].y = lo->y + dy * t;
    curve->points[mid].z = lo->z + dz * t;
    func_151070F8(arg0, arg1, mid, arg3);
    func_151070F8(arg0, mid, arg2, arg3);
}

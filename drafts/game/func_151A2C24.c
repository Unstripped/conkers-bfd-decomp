// func_151A2C24 (src/game/game_1CFE10.c): stage 6 (lever-blocked): full=0 text=0 reloc=0 shape=0 in a TU2 simulation copy (.scratch/D3V/t/g1ce_tu2b.c: func_151A26EC GLOBAL_ASM + header prototype (...,s32,s32,s16,s16,s16,s8,u8,u8,u8,u8,s32), 2A14/2AD4 removed). Needs carve: game_1CE2F0.c TU split between func_151A2AD4 and func_151A2C24 (call passes 26EC params 6/7 unnarrowed; 2C24's own params read lh/lbu while 2A14/2AD4 declare it all-s32). Key C: arg7 is the loop counter, spread/rx/ry(kind) reused vars, loop-body locals block-scoped (.endb keeps add.s out of the bnez delay slot).
/* Matches (fdiff CURRENT 0) only in a translation unit that does not contain func_151A26EC's
 * definition: the call passes params 6/7 unnarrowed, so the caller saw this header prototype
 * (game_1CE2F0.c TU split between func_151A2AD4 and func_151A2C24). */
s32 func_151A26EC(Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32, s16, s16, s16, s8, u8,
                  u8, u8, u8, s32);
void func_15143794(s16, s16, f32, void *);
void func_151A2B84(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, void *arg5);
void func_151A2BD0(s32 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, void *arg5);
typedef void (*D3VTrailFn)(s32, s16, s16, f32, f32, void *);
typedef struct D3VTrailColors {
    u8 rgb[4][3];
} D3VTrailColors;
extern D3VTrailColors D_8008F8E8;
extern f32 D_800A8D2C;

void func_151A2C24(s32 arg0, s32 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7,
                   f32 arg8, f32 arg9, f32 arg10, f32 arg11, s16 arg12, s16 arg13, s16 arg14,
                   s16 arg15, s16 arg16, s16 arg17, s8 arg18, u8 arg19, s32 arg20, u8 arg21) {
    s16 life;
    f32 t;
    f32 step;
    D3VTrailFn trail;
    Vec3f velocity;
    Vec3f acceleration;
    s32 span;
    D3VTrailColors colors;

    if (arg21 == 0) {
        trail = (D3VTrailFn)func_151A2B84;
    } else {
        trail = func_151A2BD0;
    }
    if (arg16 < arg17) {
        life = arg16;
    } else {
        life = arg17;
    }
    step = 1.0f / arg7;
    span = arg13 + 1;
    t = 0.0f;
    for (; arg7 != 0; arg7--) {
        s16 lifetime;
        u32 rx;
        u32 ry;
        s32 shade;
        f32 spread;

        lifetime = func_150ADA20() % span + arg12;
        rx = func_150ADA20();
        ry = func_150ADA20();
        spread = func_150ADA68();
        func_15143794((u8)rx, (u8)ry, spread * arg8, &velocity);
        trail(arg1, arg2, arg3, arg4, t, &acceleration);
        colors = D_8008F8E8;
        shade = func_150ADA20() & 3;
        spread = func_150ADA68();
        rx = func_150ADA20();
        if (func_150ADA68() < D_800A8D2C) {
            ry = 0x19;
        } else {
            ry = -1;
        }
        func_151A26EC((Vec3f *)arg0, &velocity, &acceleration, arg9, spread * arg11 + arg10,
                      arg6 * t + arg5, lifetime + life, rx % (arg15 + 1) + arg14, arg16, arg17,
                      ry, arg18, colors.rgb[shade][0], colors.rgb[shade][1], colors.rgb[shade][2],
                      arg19, arg20);
        t += step;
    }
}

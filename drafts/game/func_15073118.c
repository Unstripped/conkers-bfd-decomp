// func_15073118 (src/game/game_981E0.c): stage 5-6: full=33 text=32 reloc=2 shape=10 (198/198 insns) WITH the prototype lever s32 func_15083568(s32,s32,f32,s32) + 1.0f (file declares void(void*,s32,s32,s32); the other caller func_15072DD8 must then pass 1.0f): gives mfc1 a2,$f0. 0xFFU in 'actor[0x3B] = 0xFFU - ...' makes the two 255 constants one coloured v1 candidate (Q1243). Remaining: ring phase one behind from 'lui t1,%hi(actors)' on (ours t0; li 33/2/5 land t4/t5/t9 vs target t5/t6/t0), as1 order of li v1,255 / addiu t1, and 'addu t8,s3,t7' (base first) vs ours 'addu t9,t8,s3' for the post-loop actor[i*4+0x300] read. (s32)func_1515D480(1) cast needed (returns void *).
/* lever: func_15083568 must be s32 func_15083568(s32, s32, f32, s32) (as in game_5D2C0.c); file declares void (void *, s32, s32, s32) */
u8 *func_1505ED34(void);
void func_151EFEB8(void *, s32);
void *func_1515D480(s32);
u8 *func_15158BD0(void *, u8, s32);
extern f32 D_8009A098;
extern u8 D_800C3E90;
s32 func_15083568(s32, s32, f32, s32);

u8 *func_15073118(u8 *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                  f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, s32 arg10) {
    u8 *actor;
    f32 matrix[4][4];
    u8 *transform;
    f32 x, y, z;
    s32 i;
    u32 angle;

    actor = func_1505ED34();
    *(f32 *)(actor + 0x24) = arg9;
    *(f32 *)(actor + 0x20) = arg8;
    *(f32 *)(actor + 0x3C) = arg7;
    actor[0x83] = arg10;
    if (*(u8 **)(arg0 + 0x1D4) != NULL && arg1 != -1) {
        transform = *(u8 **)(arg0 + 0x1D4) + (arg1 << 6);
        if (D_800C3E90 != 0) {
            func_151EFEB8(matrix, (s32)transform);
            transform = (u8 *)matrix;
        }
        func_150A7960(transform, arg3, arg4, arg5, &x, &y, &z);
    } else {
        x = *(f32 *)(arg0 + 0x14);
        y = *(f32 *)(arg0 + 0x18);
        z = *(f32 *)(arg0 + 0x1C);
    }
    *(f32 *)(actor + 0x14) = x;
    *(f32 *)(actor + 0x18) = y;
    *(f32 *)(actor + 0x1C) = z;
    angle = (u32)((f32)(u32)*(u16 *)(arg0 + 0x7A) + arg6 * D_8009A098);
    *(s16 *)(actor + 0x7A) = angle;
    *(s16 *)(actor + 0x76) = angle;
    *(s32 *)actor = 0x21;
    actor[0x125] = 0xFFU;
    *(s32 *)(actor + 0xF8) = 2;
    if (arg2 != 0x42) *(s32 *)(actor + 0xF8) = 0x100E;
    actor[0x66] = arg0[0x66] & 0xC;
    *(s16 *)(actor + 0xE4) = 10;
    *(s16 *)(actor + 0xE6) = 10;
    *(f32 *)(actor + 0xEC) = 1.0f;
    *(f32 *)(actor + 0xF0) = 1.0f;
    *(f32 *)(actor + 0xDC) = 1.0f;
    *(f32 *)(actor + 0xE0) = 1.0f;
    *(f32 *)(actor + 0x14C) = 0.5f;
    *(f32 *)(actor + 0x150) = 0.5f;
    if (arg2 == 0x1F) *(f32 *)(actor + 0xC8) = 10.0f;
    *(s16 *)(actor + 0x278) = arg2;
    actor[5] = 5;
    actor[0x3B] = 0xFFU - ((s32)(actor - (u8 *)&actors) / 812);
    func_15083568((s32)actor, arg2, 1.0f, 0);
    for (i = 0; i <= maxPlayerIndex; i++) {
        *(s32 *)(actor + 0x304 + i * 4) = (s32)func_1515D480(1);
    }
    if (*(s32 *)(actor + i * 4 + 0x300) != 0) actor[0x301] = 1;
    *(void **)(actor + 0x314) = func_1515D440();
    func_1514EC1C(func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
    return actor;
}

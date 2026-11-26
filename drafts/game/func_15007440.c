// func_15007440 (src/game/game_33990.c): stage 3: full=9 text=5 reloc=4 shape=9; +2 insns: target reuses the loop-end register a0 (D_800E0BE0+0x1C) as func_151DD9E4's first arg, ours re-materialises it; also one 'li a0,2' order and 'sb a1,16(a2)' placement. Checksum must stay a non-unrolled do-while; pointer '!=' loops or new locals unroll it. D_800E0BE0 as s8[] (as game_20AE20.c), D_800BE358 as u8[]. Tried call arg D_800E0BE0+0x1C, &D_800E0BE0[0x1C], &D_800E0BFC, &D_800E0BE0[i], pointer loops.
extern u8 D_800BE358[];
extern s8 D_800E0BE0[];
extern s8 D_8008FE30;
extern u8 D_800BE900[];
void func_151DD3A0(u8 *, s32, s16 *, s32);
void func_151DD9E4(s8 *, s8, s8 *);
void func_151E7EF8(void);

void func_15007440(void) {
    s32 i;
    u16 sum;
    s8 saved;

    func_151DD3A0(D_800BE900, 0, (s16 *)D_800BE358, 0x20);
    sum = 0xCC;
    i = 2;
    do {
        sum += D_800BE358[i] << (i & 3);
        i++;
    } while (i < 0x1E);
    saved = D_800E0BE0[0x10];
    if (sum != *(u16 *)D_800BE358) {
        for (i = 0; i < 0x1C; i++) D_800E0BE0[i] = -1;
    } else {
        for (i = 0; i < 0x1C; i++) D_800E0BE0[i] = D_800BE358[i + 2];
    }
    D_800E0BE0[0x10] = saved;
    func_151DD9E4(D_800E0BE0 + 0x1C, saved, D_800E0BE0);
    func_151E7EF8();
    D_8008FE30 = 1;
}

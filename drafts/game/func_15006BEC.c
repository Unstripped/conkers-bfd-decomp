// func_15006BEC (src/game/game_33990.c): stage 6 (parked NON_MATCHING): reduced-TU full=34 text=31 reloc=3 shape=3; frame 0x60, callee-saved set, blocks, instruction count and schedule match; only the -ring numbering in the header/copy block from 0x880 to the func_150859AC call differs (target sra t3/t5/t8, ours t2/t3/t4; target excludes t4/t6/t7 from the ugen ring). New this pass: one-line checksum for fixed its schedule; p = out zero loop; D_800BE358 retyped u8[] in the file. uopt -l 6 trace: .scratch/decomp-lead/r2/trace6.txt. Next: ringfifo sim vs target to find which web uopt colours into t2 (ours) vs t4/t6/t7 (target); permuter needs the u8[] retype in src first.
extern u8 D_8002AC5C;
extern u8 D_800BE358[];
extern u8 D_800BE900[];
extern s8 D_800BE3DF;
extern s32 D_800BE3E8;
extern s32 D_800C3A60;
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
typedef struct Game33990Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 bank;
    u8 padF;
} Game33990Record;
extern u8 D_800BE3F8[];
extern u8 *D_800BE3F0;
extern u8 *D_800D2E4C;
extern u8 D_800D2E60[];
extern u8 D_800BE35A;
extern u8 D_800BE3E0;
extern u32 D_800BE3E4;
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
s32 func_151DCEF0(u8 *, u8, u8 *, s32);

void func_15006BEC(s32 bank) {
    u64 flag;
    Game33990Record *record;
    u8 *p;
    volatile s32 result;
    s32 index;
    s32 slot;
    s32 i;
    s32 j;
    u8 *out;
    u8 bits;
    u8 bit;
    u16 sum;

    record = &((Game33990Record *)D_800BE3F8)[bank];
    index = (record->index + 1) & 0x7FFFFFFF;
    j = -1;
    for (i = 0; i < 3; i++) {
        if (((Game33990Record *)D_800BE3F8)[i].index >= 0) {
            j &= ~(1 << ((Game33990Record *)D_800BE3F8)[i].bank);
        }
    }
    slot = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & j) {
            slot = i;
        }
    }
    record->bank = slot;
    record->index = index;
    if (D_8002AC5C == 0) {
        for (i = 0; i < 8; i++) D_800BE358[i] = 0xFE;
        func_10024F10();
        func_151DD4E0(D_800BE900, (slot << 4) + 0x13, D_800BE358);
    }
    if (D_800BE3F0 == NULL) {
        D_800BE3F0 = (u8 *)func_1502B5C8(NULL, 1, 7) + 8;
    }
    out = (u8 *)(u32)&D_800BE35A;
    *out++ = bank;
    *out++ = index >> 24;
    *out++ = index >> 16;
    *out++ = index >> 8;
    *out++ = index;
    for (i = 0; i < 0x1B; i++) {
        *out++ = D_800D2E4C[i];
    }
    for (i = 0; i < 9; i++) {
        *out++ = D_800D2E60[i];
    }
    *out++ = D_800BE3DF;
    *out++ = D_800BE3E0;
    D_800BE3E4 = func_150859AC(0, 6);
    *out++ = D_800BE3E4 >> 8;
    *out++ = D_800BE3E4;
    *out++ = (u32)D_800BE3E8 >> 24;
    *out++ = (u32)D_800BE3E8 >> 16;
    *out++ = (u32)D_800BE3E8 >> 8;
    *out++ = D_800BE3E8;
    p = out;
    for (i = 0; i < 0x45; i++) *p++ = 0;
    bits = 0;
    bit = 0x80;
    for (i = 0; i < 0x45; i++) {
        flag = (u64)1 << (D_800BE3F0[i] - 1);
        for (j = 0; j < D_800BE3F0[i]; j++) {
            if (((u64 *)&D_800C3A60)[i] & flag) {
                bits |= bit;
            }
            if (bit == 1) {
                *out++ = bits;
                bits = 0;
                bit = 0x80;
            } else {
                bit >>= 1;
            }
            flag >>= 1;
        }
    }
    sum = 0xCC;
    for (i = 2; i < 0x80; i++) sum += D_800BE358[i] << (i & 3);
    *(u16 *)D_800BE358 = sum;
    func_10024F10();
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(D_800BE900, (slot << 4) + 4, D_800BE358, 0x80);
    }
}

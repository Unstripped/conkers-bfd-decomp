// func_15006BEC (src/game/game_33990.c): stage 6: full=39 text=36 reloc=3 shape=8 (deadsweep reduced TU; whole-file fdiff same size, CURRENT 1200 incl. reloc lines). Frame 0x60, callee-saved set, blocks and schedule match; only $t-ring numbering differs in the header/copy block (target sra t3/t5/t8, got t2/t3/t4; rest of that block shifted by 4). Keys found: native u64 shifts (needs __ll_lshift/__ull_rshift in us-sdk.ld), volatile s32 result (FAKE: unused func_151DCEF0 result store at 0x4C, same pattern matches func_15007360 exactly with decl order s32 i; volatile s32 result; u16 sum;), decl order flag/record/<word>/result/index/slot, mask shares j, D_800BE358 as u8[], one-line fill/zero loops, out = (u8 *)(u32)&D_800BE35A gives addiu s4,v0,5, func_151DCEF0 prototyped (s32,u8,s32,s32). Next: ringfifo/uopt_trace on the header (target has t4/t6/t7 out of the ring), permuter on this base.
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
extern u8 D_800BE358[]; /* retype: the file's `extern u16 D_800BE358;` must become this (no active C uses it) */
extern s8 D_800BE3DF;
extern s32 D_800BE3E8;
extern s32 D_800C3A60;
extern u8 D_8002AC5C;
extern u8 D_800BE900[];
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
extern u8 *D_800BE3F0;
extern u8 *D_800D2E4C;
extern u8 D_800D2E60[];
extern u8 D_800BE35A;
extern u8 D_800BE3E0;
extern u32 D_800BE3E4;
u64 func_100268A4(u64, u64);
u64 func_10026800(u64, u64);
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
s32 func_151DCEF0(s32, u8, s32, s32);

void func_15006BEC(s32 bank) {
    u64 flag;
    Game33990Record *record;
    s32 unused_it;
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
    for (i = 0; i < 0x45; i++) out[i] = 0;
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
    for (i = 2; i < 0x80; i++) {
        sum += D_800BE358[i] << (i & 3);
    }
    *(u16 *)D_800BE358 = sum;
    func_10024F10();
    if (D_8002AC5C == 0) {
        result = func_151DCEF0((s32)D_800BE900, (slot << 4) + 4, (s32)D_800BE358, 0x80);
    }
}

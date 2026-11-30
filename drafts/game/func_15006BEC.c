// func_15006BEC (src/game/game_33990.c): stage 6 TEXT-IDENTICAL, reloc only (parked): full=3 text=0 reloc=3 shape=3. Instruction stream equals the target except %lo addends of labels spelled sym+off (D_800BE428, D_800BE360, D_800D2E69, D_800BE35A/5B/5C) and the helper calls __ll_lshift/__ull_rshift (asm: func_100268A4/func_10026800, bound by config/game/us-sdk.ld) that fdiff cannot resolve, so unparked it prints FAILED: the integrated/ROM gate decides. D4M fix: every byte extraction written with & 0xFF ((index >> 24) & 0xFF ... index & 0xFF, (D_800BE3E4 >> 8) & 0xFF, ... D_800BE3E8 & 0xFF): each as1-deleted mask burns one ugen ring temp (Q0374/Q1839), giving sra t3/t5/t8 and the later lw t9/t1, srl t2/t5/t7 ring. Remaining FAKEs: volatile result (Q1643), (u8 *)(u32)&D_800BE35A (Q1644; &D_800BE358[2] gives +3 insns).
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
extern u8 D_8002AC5C;
extern u8 D_800BE358[];
extern u8 D_800BE900[];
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
extern u8 *gameFlags;
extern u8 D_800D2E60[];
extern u8 D_800BE35A;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern u32 D_800BE3E4;
extern s32 D_800BE3E8;
extern s32 D_800C3A60;
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
s32 func_151DCEF0(u8 *, u8, u8 *, s32);

void func_15006BEC(s32 bank) {
    u64 flag;
    Game33990Record *record;
    u8 *p;
    volatile s32 result; // FAKE: keeps the unused func_151DCEF0 result store at 0x4C(sp) (Q1643)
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
    out = (u8 *)(u32)&D_800BE35A; // FAKE: integer cast keeps the pointer IV init at base+5 (addiu s4,v0,5; Q1644)
    *out++ = bank;
    *out++ = (index >> 24) & 0xFF;
    *out++ = (index >> 16) & 0xFF;
    *out++ = (index >> 8) & 0xFF;
    *out++ = index & 0xFF;
    for (i = 0; i < 0x1B; i++) {
        *out++ = gameFlags[i];
    }
    for (i = 0; i < 9; i++) {
        *out++ = D_800D2E60[i];
    }
    *out++ = D_800BE3DF;
    *out++ = D_800BE3E0;
    D_800BE3E4 = func_150859AC(0, 6);
    *out++ = (D_800BE3E4 >> 8) & 0xFF;
    *out++ = D_800BE3E4 & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 24) & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 16) & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 8) & 0xFF;
    *out++ = D_800BE3E8 & 0xFF;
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

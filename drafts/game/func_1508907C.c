// func_1508907C (src/game/game_B4080.c): stage 5: full=112 text=112 reloc=0 shape=0 (objdump diff lines); 96=96 insns, frame 8 equal; entry[9+i]!=0xFF raw compare, no neighbor local; remaining: D in v0 vs target t0 (target lui t0 hoisted before slt), arg0 copied to t0 (target keeps a0, reuses for n/i), loop regs
extern s16 D_80087290; extern u8 *D_800D2350;
u8 func_1508907C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 *entry;
    u8 candidate;
    u8 fallback;
    s32 i;

    fallback = 0xFF;
    if (arg0 >= D_80087290) {
        return 0xFF;
    }
    entry = D_800D2350 + arg0 * 0x10;
    for (i = 0; i < 5; i++) {
        candidate = entry[9 + i];
        if (entry[9 + i] != 0xFF && arg2 != candidate) {
            if (arg1 == (D_800D2350 + candidate * 0x10)[0xE] || arg1 == 0xFF) {
                fallback = candidate;
                if (arg3 == (D_800D2350 + candidate * 0x10)[0xF]) {
                    return candidate;
                }
            }
        }
    }
    return fallback;
}

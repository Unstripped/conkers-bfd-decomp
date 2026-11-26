// func_1508907C (src/game/game_B4080.c): stage 4: full=100 text=98 reloc=0 shape=20; natural 5-trip loop matches shape; ours saves s0,s1 (255->s0, 5->s1) and copies arg0 to t0, target keeps 255 in t5 and 5 in s0 (frame 8 vs 16)
u8 func_1508907C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 *entry;
    u8 *neighbor;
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
        if (candidate != 0xFF && arg2 != candidate) {
            neighbor = D_800D2350 + candidate * 0x10;
            if (arg1 == neighbor[0xE] || arg1 == 0xFF) {
                fallback = candidate;
                if (arg3 == neighbor[0xF]) {
                    return candidate;
                }
            }
        }
    }
    return fallback;
}

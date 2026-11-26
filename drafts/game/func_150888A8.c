// func_150888A8 (src/game/game_B4080.c): stage 6: full=61 text=61 reloc=0 shape=10; natural 5-trip loop (unrolled by IDO like target), u8 n gives arg0 in s0 as target; remaining: best/want/D/row/n register order (target best=v1,want=a0,D=a1,row=a2,n=t0,255=v0,5=t5; ours best=t0,want=v1,D=a0), const 5 not a register candidate
s32 func_150888A8(u8 arg0, u8 arg1, s8 arg2) {
    u8 best;
    u8 alt;
    s32 want;
    s32 i;
    u8 *entry;
    u8 *row;
    u8 n;

    best = 0xFF;
    alt = 0xFF;
    if (arg2 != 0) {
        want = 1;
    } else {
        want = 2;
    }
    row = D_800D2350 + arg1 * 0x10;
    for (i = 0; i < 5; i++) {
        n = row[9 + i];
        if (n != 0xFF && n != arg0) {
            entry = D_800D2350 + n * 0x10;
            if (entry[0xE] == 0) {
                if (want != entry[0xF]) {
                    if (best == 0xFF || entry[0xF] != 0) {
                        best = n;
                    }
                } else {
                    alt = n;
                }
            }
        }
    }
    if (best == 0xFF) {
        best = alt;
    }
    return best;
}

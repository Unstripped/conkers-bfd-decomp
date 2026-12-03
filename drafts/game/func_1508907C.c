// func_1508907C (src/game/game_B4080.c): stage 5: full=37 text=37 reloc=0 shape=4 (D8BG, base 2b0d9c5c; unchanged, also parked NON_MATCHING in src). Derived rule (uopt -l5): same unroll mechanism as func_150888A8: copy B keeps the source variable 'candidate' (bit 22, numbered at copy A's dead store) and colours it before the walker pointer uadd(i,entry) (bit 24) -> walker t2 (target t1), copy-B candidate t1 (target t2), copy-A load t3/neighbour t1 (target t2/v0); the peeled ghost ucvt(load) (bit 113) takes t1 before the peeled neighbour pointer (bit 115, target t1). Index-first entry spellings (pathNodes + arg0*16, (arg0<<4)+pathNodes, &pathNodes[arg0*16], (s32) cast) give the target's addu order but bring back the ucvt(arg0) copy (move v0,a0) and score 77; arg0[(u8 (*)[16])pathNodes] = 37; block-scoped candidate = 37. Remaining as1 diff: peeled 'if (arg3 == F) return' gets bnel+li a0,1 vs target bne+nop.
u8 func_1508907C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 *entry;
    u8 candidate;
    u8 fallback;
    s32 i;

    fallback = 0xFF;
    if (arg0 >= pathNodeCount) {
        return 0xFF;
    }
    entry = ((u8 (*)[16])pathNodes)[arg0];
    for (i = 0; i < 5; i++) {
        candidate = entry[9 + i];
        if (candidate != 0xFF && candidate != arg2) {
            if (arg1 == (pathNodes + candidate * 0x10)[0xE] || arg1 == 0xFF) {
                fallback = candidate;
                if (arg3 == (pathNodes + candidate * 0x10)[0xF]) {
                    return candidate;
                }
            }
        }
    }
    return fallback;
}

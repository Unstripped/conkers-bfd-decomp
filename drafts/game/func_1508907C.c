// func_1508907C (src/game/game_B4080.c): stage 5: full=37 text=37 reloc=0 shape=4 (deadsweep; was 109); D4A: (1) Q1806 lever: entry = ((u8 (*)[16])pathNodes)[arg0] multiplies the u8 param itself, the ucvt(arg0) copy (move t0,a0) disappears and arg0/candidate/i share a0 like the target; (2) natural candidate != 0xFF && candidate != arg2 (no raw entry[9+i] re-read) drops the extra ilod/ucvt candidates so the pathNodes load D becomes unconstrained: D=t0, entry=v0, ucvt(arg1)=t4 as in the target. Remaining: entry addu base-first (row index) vs target index-first; peeled neighbour ptr/walker t2 vs t1, unrolled copies' n/neighbour regs rotate (ugen ucvt copies move $2,$11), peeled 'if (arg3 == F) return' gets bnel+li a0,1 vs target bne+nop. Tried: struct/&p[i]/arg0<<4 entry spellings, 24 decl orders, fallback-init position, raw/var compare operand orders, candidate row index (worse).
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

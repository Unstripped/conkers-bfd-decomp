// func_1511A410 (src/game/game_1478C0.c): stage 6: full=3 text=3 reloc=0 shape=2; frame 0x18 + regs match (i<<3 index blocks strength reduction; s32 *p first local gives sp+0xC slots and a1 address; one-line body = LAYOUT for sw before count++). Remaining: target recomputes addiu t1,sp,12 in the store block and adds index-first (addu a1,t9,t1); our lda is a coloured hoisted constant (uopt cand, adjsave 5) and adds base-first. Tried &slots[count]/slots+count/(s32) int sums/2D/struct views/volatile/goto/while/do-while/deadsweep(--extra p count i)/permuter 600s: no change. Base b28171d3.
s32 func_1511A410(s8 *arg0, s32 *arg1) {
    s32 *p;
    s32 slots[2];
    s32 count;
    s32 i;

    slots[0] = 0;
    slots[1] = 0;
    count = 0;
    for (i = 0; arg0[i << 3] != -0x21 && count < 2; i++) { if (arg0[i << 3] == -3) { p = &slots[count]; count++; *p = i; } } // LAYOUT: one source line keeps the sw before count++
    *arg1 = slots[1];
    return slots[0];
}

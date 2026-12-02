// func_1511A410 (src/game/game_1478C0.c): stage 6: full=2 text=2 reloc=0 shape=2 (D7D, base 7ce2a6a9); frame 0x18/regs match. D7D: 'p = slots; p = &p[count];' (one-line body, sw before count++) gives the target's index-first addu a1,t9,t1 (Q0813 copy-then-index), full 3->2. Left: target materializes addiu t1,sp,12 in the store block; ours colours the lda (t1) and hoists its reload to the preheader. Rule (uoptreg1 func_0045E5C4/ldainreg, uoptreg2 active dataflow/compute_save/canmoverlod): every lda not folded into a load/store (optype 4, no caller passes it) gets a live unit; active = backward-live AND forward-appeared, so the back edge closes its range over the loop {bb3 reload, bb4 use, reaching 5-6}; the loop-first reload is movable (canmoverlod) so it costs 0 -> adjsave 10/2=5 -> coloured. The target needs savings <= 0: a loop-head reload that is not movable (outside predecessor ending ijp/xjp) or a range not reaching the loop head. Tried: for/while/goto loops, (s32)slots+count*4, count[slots], p=slots;p+=count / p[count] / p[count++] forms, deadsweep sweep --extra p count i (no gain), permuter 600s -j2 (base 60, no gain). Notes .scratch/D7D/notes.txt
s32 func_1511A410(s8 *arg0, s32 *arg1) {
    s32 *p;
    s32 slots[2];
    s32 count;
    s32 i;

    slots[0] = 0;
    slots[1] = 0;
    count = 0;
    for (i = 0; arg0[i << 3] != -0x21 && count < 2; i++) { if (arg0[i << 3] == -3) { p = slots; p = &p[count]; count++; *p = i; } }
    *arg1 = slots[1];
    return slots[0];
}

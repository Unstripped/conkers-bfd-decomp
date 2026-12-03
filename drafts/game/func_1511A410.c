// func_1511A410 (src/game/game_1478C0.c): stage 6: full=2 text=2 reloc=0 shape=2 (D8AZ, base dfa30278; D7D form kept). Only diff: target materializes addiu t1,sp,12 in the store block; ours colours the lda and reloads it in the preheader. Derived rule (uoptreg1 func_0045E5C4 islda case, uoptreg2 active/compute_save/canmoverlod): an islda reference is ALWAYS a load (load_count++, never store_count/locdef, unlike isop/isilda which become local defs at count>1), so active flows back from the store block through the loop and the forward-appear set (union over preds, cut only at call-tail preds by ppin) closes it over the back edge; the loop-first reload is movable -> no penalty -> coloured. Uncoloured (ring t1 at use, as in the target) needs the use unit itself to pay movcost (range not reaching the loop head: only a call-tail latch or an ijp/xjp outside pred cuts it). Tried this pass (all = same preheader hoist): second lda reference in the store block (count=(p-slots)+1, p+1-slots: extra code, still hoisted), struct wrapper slots.v, &slots[0], (s32 *)&slots, two scalar locals hi/lo (&lo indexing: frame/stores change). Earlier: for/while/goto loops, (s32) sums, count[slots], p copies, deadsweep, permuter (D7D). Variants .scratch/D8AZ/a410/.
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

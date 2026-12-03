// func_1508BF14 (src/game/game_B4080.c): stage 4: full=52 text=52 reloc=0 shape=3 (D8AG; was 75). Fixed by derived rules: (1) counters[16] home 0x7C needs one s32 local declared above it (slot moved before counters; any of bestIndex/flag/slot/owners works, Q0361 frame-word order); (2) unconstrained colouring is ascending candidate bit and a store destination is interned before its RHS, so 'slot = D->slot; count = D->count;' as the FIRST statements give slot bit < uilod(D) bit -> slot v0, D v1 like the target (Q0474/guide ido-uopt-coloring-rules); (3) one-line 'for (...) counters[i] = 0;' drops the .loc between the first and later unrolled copies so as1 fills the bne slot with the last store (Q1423/Q0166). Remaining (regalloc only): k-loop: target k a0 / k*4 v0 / neighbors[k] v1 means k (constrained, adjsave 17333 = 52000/3, nlive 8) must fall below k*4 (16000) and neighbors[k] (15500): one fewer k ref in the innermost loop or nlive >= 10; i-loop: target types[i] v0, const 2 v1 (re-li after the j-loop), flag a0; ours flag (bit 59) v0, types[i] (bit 64) v1, const 2 a0 (unconstrained ascending bit: flag interned before types[i] by 'flag = 0;').
s32 func_1508BF14(void) {
    s32 count;
    s32 current;
    s32 pass;
    s32 i;
    s32 j;
    s32 k;
    s32 cost;
    s32 best;
    s32 slot;
    s8 counters[16];
    s32 bestIndex;
    s32 flag;
    s32 *owners;
    s32 *types;
    s32 *active;
    s32 *minCost;
    s32 *pick;
    s32 *neighbors;
    s32 *costs;

    slot = *(s32 *)((u8 *)D_800D23B0 + 4);
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    types = (s32 *)((u8 *)D_800D23B0 + 0x15C);
    active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    owners = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    minCost = (s32 *)((u8 *)D_800D23B0 + 0x45C);
    pick = (s32 *)((u8 *)D_800D23B0 + 0x49C);
    current = owners[slot];
    neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    costs = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    for (i = 0; i < count; i++) counters[i] = 0;
    pass = 0;
    do {
        for (i = 0; i < count; i++) {
            flag = 0;
            if (types[i] == 2 || types[i] == 3) {
                flag = 1;
            }
            if ((flag != 0 && pass == 0) || (flag == 0 && pass != 0)) {
                bestIndex = -1;
                best = 10000000;
                if (current == owners[i]) {
                    for (j = 0; j < count; j++) {
                        if (active[j] > 0) {
                            cost = -1;
                            if (current != owners[j]) {
                                k = j * 16;
                                while (k < j * 16 + 16 && neighbors[k] != -1) {
                                    if (i == neighbors[k]) {
                                        cost = costs[k];
                                        k = j * 16 + 16;
                                    } else {
                                        k++;
                                    }
                                }
                                if (cost != -1) {
                                    cost = cost << counters[j];
                                    if (cost < best) {
                                        best = cost;
                                        bestIndex = j;
                                    }
                                }
                            }
                        }
                    }
                    counters[bestIndex]++;
                    minCost[i] = best;
                    pick[i] = bestIndex;
                }
            }
        }
        pass++;
    } while (pass != 2);
    return 0;
}

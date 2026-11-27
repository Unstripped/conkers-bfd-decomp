// func_1508BF14 (src/game/game_B4080.c): stage 4: full=75 text=75 reloc=0 shape=25 (162 vs 160 lines, frame 0xB0 matches); structured C (no gotos); remaining: D_800D23B0 value lands in v0 (target v1; slot idx v0), counters at sp+0x80 vs 0x7C (slot local costs a frame word), flag/pass-limit regs v0/a0 vs a0/v1, delay-slot order of the unrolled clear loop; declaration order set from home offsets (pass=3rd word, counters words 10-13, pointers types/active/minCost/pick at words 17-20); permuter run -j4 900s found nothing usable
s32 func_1508BF14(void) {
    s32 count;
    s32 current;
    s32 pass;
    s32 i;
    s32 j;
    s32 k;
    s32 cost;
    s32 best;
    s8 counters[16];
    s32 bestIndex;
    s32 flag;
    s32 slot;
    s32 *owners;
    s32 *types;
    s32 *active;
    s32 *minCost;
    s32 *pick;
    s32 *neighbors;
    s32 *costs;

    types = (s32 *)((u8 *)D_800D23B0 + 0x15C);
    active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    owners = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    minCost = (s32 *)((u8 *)D_800D23B0 + 0x45C);
    pick = (s32 *)((u8 *)D_800D23B0 + 0x49C);
    slot = *(s32 *)((u8 *)D_800D23B0 + 4);
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    current = owners[slot];
    neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    costs = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    for (i = 0; i < count; i++) {
        counters[i] = 0;
    }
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

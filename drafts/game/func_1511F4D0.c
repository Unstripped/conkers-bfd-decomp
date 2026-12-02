// func_1511F4D0 (src/game/game_14C3F0.c): stage 6: full=60 text=60 reloc=0 shape=16; D7H first pass. Frame/homes match (s32 base[2] array at sp+4 = the memory-resident sw/lw pair, untagged s32 pad keeps 7 words above it). Registers match after: no flags var (CSE'd arg0[0x73]), low reused for flags&4 (puts andi in a1), extent loaded then 'extent *= f' (load into v1, conversion-first FP temps), low/high read straight from arg0+0x84 (no packed var; uopt colours unconstrained candidates in first-appearance order). Remaining: int ring temps only, first divergence at the home==0 block (target lh t2 for arg0+0x12 where FIFO model gives t1; join sll t6 vs t4): one extra ring allocation between the 0x10 andi and the 0x12 load in the target. Tried (u16)/& 0xFFFF variants of the pack (c1-c5; c4 '& 0xFFFF << 16' burns a temp but evaluates 0x12 first, full=57). Next: find the code-free narrowing that burns exactly one ring temp after the 0x10 mask (ringfifo.py sim on .scratch/D7H/probe_f4d0).
void func_1511F4D0(u8 *arg0) {
    s32 mode;
    s32 low;
    s32 high;
    s32 extent;
    s32 next;
    s32 offset;
    s32 pad;
    s32 base[2];

    mode = arg0[0x73] & 3;
    low = arg0[0x73] & 4;
    if (low == 4) {
        if (mode == 2) {
            mode = 0;
        } else if (mode == 1) {
            mode = 3;
        }
    }
    extent = *(s32 *)(arg0 + 0x3C);
    extent *= *(f32 *)(arg0 + 0x30);
    low = *(s32 *)(arg0 + 0x84) & 0xFFFF;
    high = (*(s32 *)(arg0 + 0x84) >> 16) & 0xFFFF;
    if (*(s32 *)(arg0 + 0x7C) == 0) {
        *(s32 *)(arg0 + 0x7C) = (*(s16 *)(arg0 + 0x12) << 16) | (*(s16 *)(arg0 + 0x10) & 0xFFFF);
        if (mode == 3) {
            low = 13;
            high = 13;
        } else {
            high = 0;
            low = 0;
        }
    }
    base[0] = (s16)*(s32 *)(arg0 + 0x7C);
    base[1] = (s16)((*(s32 *)(arg0 + 0x7C) >> 16) & 0xFFFF);
    if (mode == 2) {
        next = low + frameTicks;
        low = (next < 13) ? next : 13;
        if (low >= 9) {
            next = high + frameTicks;
            if (next < 13) {
                high = next;
            } else {
                high = 13;
                mode = 3;
            }
        }
    } else if (mode == 1) {
        next = high - frameTicks;
        high = (next > 0) ? next : 0;
        if (high < 4) {
            next = low - frameTicks;
            if (next > 0) {
                low = next;
            } else {
                low = 0;
                mode = 0;
            }
        }
    }
    *(s16 *)(arg0 + 0x12) = base[1] + (low * extent) / 13;
    *(s16 *)(arg0 + 0xB2) = base[1] - ((extent + 1) * low) / 13;
    offset = (high * extent) / 13;
    *(s16 *)(arg0 + 0x150) = base[0] - offset;
    arg0[0x73] &= ~3;
    *(s16 *)(arg0 + 0x1F0) = base[0] + offset;
    *(s32 *)(arg0 + 0x84) = (low & 0xFFFF) | ((high & 0xFFFF) << 16);
    arg0[0x73] |= mode;
}

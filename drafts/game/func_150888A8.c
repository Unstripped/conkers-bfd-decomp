// func_150888A8 (src/game/game_B4080.c): stage 6: full=14 text=14 reloc=0 shape=6 (D10N, base 663c2514; LEVER kept: file prototype 'u32 func_150888A8(u8, u8, s8);' at game_B4080.c:196). Improved from D8BG's 20 by naming the node address FIRST (node = pathNodes + row[9+i]*0x10; then tests/stores read row[9+i], no n var): numbering ghost/entry before the link value makes the 2nd unrolled copy's value a late new-instance load (t3, target) and copy A matches. Remaining: (1) copy B keeps the node VARIABLE (2nd-copy kept-variable rule, Q2224/Q2195) so its sll/addu sit at the top of copy B in a2 (target: in the arm, t2; F a2); (2) peel entry/F t2/t1 vs t1/t2: the peel ghost ucvt{L} reaches the entry block because umpy reads ucvt. A typed index-first sum 'row[9+i] + (T *)pathNodes' reads the raw load (Q2344, ushl), fixing the peel exactly but then copy A's entry loses the ghost's interference (t2 vs t3) and ucvt(best) moves t4->t3 (full=30). Rule derived: in this peel+2x unroll, copy A (=|0 instances) substitutes the variable, copy B (new |1 instances) keeps it; a variable first named after the trees (node-first) moves the copy-B value after them. Also: block-scoped n makes its dead stores survive in the peel and copy A (n then coloured t1, full=150 fdiff). Tried (no gain): n assigned after the 0xFF test (adds andi; but copies A/B then colour exactly as the target), node in arm (X2a), continue/nested forms (same 14), typed sums, pointer IV walks (W1-W3), s32/u32/u16 n; permuter -j2 600s from this form: best = the old no-var form.
u32 func_150888A8(u8 arg0, u8 arg1, s8 arg2) {
    u8 best;
    u8 alt;
    s32 want;
    s32 i;
    u8 *row;
    u8 *node;

    best = 0xFF;
    alt = 0xFF;
    if (arg2 != 0) {
        want = 1;
    } else {
        want = 2;
    }
    row = pathNodes + arg1 * 0x10;
    for (i = 0; i < 5; i++) {
        node = pathNodes + row[9 + i] * 0x10;
        if (row[9 + i] != 0xFF && row[9 + i] != arg0) {
            if (node[0xE] == 0) {
                if (want != node[0xF]) {
                    if (best == 0xFF || node[0xF] != 0) {
                        best = row[9 + i];
                    }
                } else {
                    alt = row[9 + i];
                }
            }
        }
    }
    if (best == 0xFF) {
        best = alt;
    }
    return best;
}

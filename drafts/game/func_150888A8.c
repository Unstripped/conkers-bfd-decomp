// func_150888A8 (src/game/game_B4080.c): stage 6: full=20 text=20 reloc=0 shape=0 (D8BG, base 2b0d9c5c; LEVER: file prototype 'u32 func_150888A8(u8, u8, s8);' at game_B4080.c:196, whole-file fdiff stays OK). Derived rule (uopt -l5): the 5-trip loop is peeled + unrolled 2x; the peeled copy and copy A (offset 9) use copy-propagated load trees, copy B (offset 10) keeps the source variable n, whose candidate bit (26) is taken at copy A's dead 'n = row[..]' store (Q1426: store destination numbered before its RHS), so n is coloured first among copy B's unconstrained candidates (a2) and its ucvt ghost/entry/F follow (t2,t3,t2); the target colours copy B ghost(a2) -> entry t2 -> F a2 -> n t3, i.e. its copy-B value candidate is numbered AFTER its own trees, and the peeled ghost ucvt (bit 121, t1) is absent/later than the peeled entry (target entry t1, F t2). No C form found that numbers the variable after its trees. Tried (no gain): no n var (20), n s32/u32 (85-102), n first/last decl, i last, (n = ...) inside the condition (15-24, adds andi), n assigned inside the arms (111), continue form (27), i=9..13 (26), row+9 pointer (22), nested ifs/compare operand swaps/if-else swap (20-75), do-while (20), pointer walk (75-81), node pointer local (32); permuter -j2 600 s from this draft: nothing below base 110.
u32 func_150888A8(u8 arg0, u8 arg1, s8 arg2) {
    u8 best;
    u8 alt;
    s32 want;
    s32 i;
    u8 *row;
    u8 n;

    best = 0xFF;
    alt = 0xFF;
    if (arg2 != 0) {
        want = 1;
    } else {
        want = 2;
    }
    row = pathNodes + arg1 * 0x10;
    for (i = 0; i < 5; i++) {
        n = row[9 + i];
        if (row[9 + i] != 0xFF && n != arg0) {
            if ((pathNodes + n * 0x10)[0xE] == 0) {
                if (want != (pathNodes + n * 0x10)[0xF]) {
                    if (best == 0xFF || (pathNodes + n * 0x10)[0xF] != 0) {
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

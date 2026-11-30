// func_150888A8 (src/game/game_B4080.c): stage 6: full=20 text=20 reloc=0 shape=0 (unchanged; D4A; needs the u32 decl lever at game_B4080.c:196). Tried this unit: Q1806 u8 row index ((u8 (*)[16])pathNodes)[arg1]/[n] (21-22), natural n != 0xFF compare (24-27), arg0 != n operand order (22). Same family as func_1508907C (where the row index + natural compare gave 109 -> 37): retry those two levers together with a fix for the peeled ghost ucvt(n). Draft names are pre-rename (D_800D2350=pathNodes). | stage 6: full=20 text=20 reloc=0 shape=0 (LevB40, u32 return lever applied; callers stay OK in whole-file fdiff); uopt colour-order diffs only: (1) peeled iter: ghost ucvt cand of peeled n (bit 121) takes t1 before entry cand (123) => entry t2/F t1 vs target t1/t2 (target has no t1 ghost); (2) loop B: raw n2/entry2/F2 = a2/t3/t2 vs target t3/t2/a2 (target B group is rotated vs A group [a2,t2,t3,t2]). Tried 25+ spellings this round (block-scoped n, n assigned after 0xFF test, n<<4, i!=5, entry local inside, n typed u32/u16/s16/s32, base ptr local, p=row): none beats 20
extern u8 *D_800D2350;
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
    row = D_800D2350 + arg1 * 0x10;
    for (i = 0; i < 5; i++) {
        n = row[9 + i];
        if (row[9 + i] != 0xFF && n != arg0) {
            if ((D_800D2350 + n * 0x10)[0xE] == 0) {
                if (want != (D_800D2350 + n * 0x10)[0xF]) {
                    if (best == 0xFF || (D_800D2350 + n * 0x10)[0xF] != 0) {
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

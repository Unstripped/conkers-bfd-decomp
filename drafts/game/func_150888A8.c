// func_150888A8 (src/game/game_B4080.c): stage 6: full=38 text=38 reloc=0 shape=0 (objdump diff lines); 91 insns equal, best=v1/want=a0/D=a1/row=a2/255=v0/5=t5/copy=t4 match; NEEDS u32 return (src prototypes lines 197/318 must be u32 func_150888A8(u8,u8,s8)): raw best live across loop => constrained => v1; row[9+i]!=0xFF compare, no entry local; remaining: peeled entry/[F] regs swapped (ours t2/t1, target t1/t2), loop-B n2/entry2 swapped (ours a2/t3, target t3/t2): ghost ucvt of peeled n takes t1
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

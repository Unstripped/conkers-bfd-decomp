// func_1510D404 (src/game/game_139FC0.c): stage 3: full=65 text=61 reloc=3 shape=28, 155 = 155 insns (frame 0x40 vs 0x60). D8BD: the instruction count is fixed by testing textureResourceLastUsed itself in the entry condition and copying it after the D_800DBDBA decrement, start first: 'start = textureResourceFirstUsed; end = textureResourceLastUsed;' -> lw v0 (CSE'd load compared with -1), 'move s5,v0' (target's 'or s5,v0,zero', which as1 puts in the beqz delay slot), the 0x1E53 check reads v0 as in the target, start s1 / end s5 as in the target (with 'end = ...' first both tie at 1.33 and end's lower bit takes s1 -> 78). The old top-level 'end = LastUsed' form (64) is one insn short. Remaining derived rule (uopt -l5/-l6): the -1 constant web (entry compare, LastUsed=-1, D_800DBDBC=-1, addresses[index]=-1 in the loop) spans ~30 blocks (denominator 9) and stays below the LFTR bound end+1 (1.83 = 11/6, preheader+loop), so end+1 takes s6 instead of spilling to 0x40; the target needs -1 above end+1 AND end+1 below &D_8003809C/-0x41 (1.67 = 10/6). With FAKE 'if (index == -1) {}' after the state load (this form): full=46, 152 insns: -1 s6 as in the target, but end+1 s7 and -0x41 loses fp (andi 0xffbf), so the FAKE fixes only the first half. Also left: the D_800DBDBA value is copied 'move a0,v1' (target keeps it in v1 with &D_800DBDBA in a0), and 'old_allocation + *(s32 *)(addresses[index] + 4)' gives addu a0,t1,s1 (target addu a0,s1,v0). Next: what lowers end+1 by one weighted reference (its def) relative to the loop-invariant constants.
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern s32 textureResourceAddresses[];
extern s8 textureResourceStates[];
extern s32 textureResourceFirstUsed, textureResourceLastUsed;
extern u8 textureResourceAgeOnlyAfterLoad, D_800DBDBA;
extern s32 D_8003809C, activityCode, D_800DBDBC;

void func_1510D404(void) {
    s32 end;
    s32 start;
    s32 index;
    s8 state;
    s32 old_allocation;

    if (textureResourceLastUsed != -1 && (D_800DBDBA != 0 || textureResourceAgeOnlyAfterLoad == 0)) {
        if (D_800DBDBA != 0) {
            D_800DBDBA--;
        }
        start = textureResourceFirstUsed;
        end = textureResourceLastUsed;
        textureResourceFirstUsed = 0xFFFF;
        textureResourceLastUsed = -1;
        if (start < 0 || end >= 0x1E53) {
            activityCode = 0x0C000046;
            func_150AD770();
        }
        D_800DBDBC = -1;
        for (index = start; index <= end; index++) {
            state = textureResourceStates[index];
            if (state != 0) {
                if (state < 4) {
                    textureResourceStates[index] = state - 1;
                    if (textureResourceStates[index] == 0) {
                        D_800DBDBC = index;
                        func_10004074(textureResourceAddresses[index]);
                        textureResourceAddresses[index] = -1;
                    } else {
                        if (index < textureResourceFirstUsed) {
                            textureResourceFirstUsed = index;
                        }
                        if (textureResourceLastUsed < index) {
                            textureResourceLastUsed = index;
                        }
                    }
                } else if (state & 0x40) {
                    old_allocation = *(s32 *)textureResourceAddresses[index];
                    func_10006240(old_allocation + *(s32 *)(textureResourceAddresses[index] + 4),
                                  (void *)textureResourceAddresses[index], D_8003809C);
                    func_10004074(old_allocation);
                    textureResourceStates[index] &= ~0x40;
                    if (index < textureResourceFirstUsed) {
                        textureResourceFirstUsed = index;
                    }
                    if (textureResourceLastUsed < index) {
                        textureResourceLastUsed = index;
                    }
                }
            }
        }
        D_800DBDBC = -2;
    }
}

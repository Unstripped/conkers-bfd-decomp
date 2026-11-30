// func_1510D404 (src/game/game_139FC0.c): stage 3: full=64 text=61 reloc=3 shape=27 (frame 0x40 vs 0x60, 154 vs 155 insns); real cause of the frame: the target's 0x40 slot is a spill temp of the LFTR loop bound end+1 (no 'stop' local needed): 7 locals + 'for (index = start; index <= end; index++)' with D_800BC448[index] array indexing (uopt still builds the s2 cursor). The bound only spills when -1 (s6), &D_8003809C (s7) and the -0x41 mask constant (fp) all beat it: ours end+1 adjsave 1.83 > &D_8003809C 1.67 > -0x41 (-1.67) and -1 is two uncoloured webs (-2.7/-3.7). A dead 'if (index == -1) {}' in the loop (FAKE) colours -1 into s6 (full=46 text=42) but end+1 then takes s7 and -0x41 stays an andi 0xffbf; and-mask spellings (&= -0x41, (s8)~0x40, = x & ~0x40, 0xFFFFFFBF) all fold to andi 0xffbf. Early returns / end assigned later / do-while forms: no gain.
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern s32 D_8003809C, activityCode;
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_800DBDBC;
extern u8 D_800D9F60, D_800DBDBA;

void func_1510D404(void) {
    s32 end;
    s32 start;
    s32 index;
    s8 state;
    s32 old_allocation;

    end = D_800D9F5C;
    if (end != -1 && (D_800DBDBA != 0 || D_800D9F60 == 0)) {
        if (D_800DBDBA != 0) {
            D_800DBDBA--;
        }
        start = D_800D9F58;
        D_800D9F58 = 0xFFFF;
        D_800D9F5C = -1;
        if (start < 0 || end >= 0x1E53) {
            activityCode = 0x0C000046;
            func_150AD770();
        }
        D_800DBDBC = -1;
        for (index = start; index <= end; index++) {
            state = D_800BC448[index];
            if (state != 0) {
                if (state < 4) {
                    D_800BC448[index] = state - 1;
                    if (D_800BC448[index] == 0) {
                        D_800DBDBC = index;
                        func_10004074(D_800B0E58[index]);
                        D_800B0E58[index] = -1;
                    } else {
                        if (index < D_800D9F58) {
                            D_800D9F58 = index;
                        }
                        if (D_800D9F5C < index) {
                            D_800D9F5C = index;
                        }
                    }
                } else if (state & 0x40) {
                    old_allocation = *(s32 *)D_800B0E58[index];
                    func_10006240(old_allocation + *(s32 *)(D_800B0E58[index] + 4),
                                   (void *)D_800B0E58[index], D_8003809C);
                    func_10004074(old_allocation);
                    D_800BC448[index] &= ~0x40;
                    if (index < D_800D9F58) {
                        D_800D9F58 = index;
                    }
                    if (D_800D9F5C < index) {
                        D_800D9F5C = index;
                    }
                }
            }
        }
        D_800DBDBC = -2;
    }
}

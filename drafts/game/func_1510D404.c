// func_1510D404 (src/game/game_139FC0.c): stage 3: full=74 text=100 reloc=5 shape=46 (frame 0x40 vs 0x60); same instruction count; target colours the -1 constant web in s6 (beql s6,v0 / three sw s6) and spills the loop bound end+1 to 0x40(sp) (lowest of 8 local words), ours leaves -1 uncoloured (two webs, adjsave -2.7/-3.7, Q1764 cost) and puts end+1 in s6; a dead 'if (i == -1) {}' in the loop (FAKE) colours -1 into s6 (text 53) but the frame stays 0x40; also first range-update arm loads D_800D9F5C before the conditional D_800D9F58 store (hoisted into v0) while the 0x40 arm reloads after; end is loaded into v0 and copied to s5 late (CSE of the == -1 test). Tried for/while loop forms, early returns, decrement spellings, end assigned after the checks.
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern s32 D_8003809C, activityCode;
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_800DBDBC;
extern u8 D_800D9F60, D_800DBDBA;

void func_1510D404(void) {
    s32 stop;
    s32 end;
    s32 start;
    s32 index;
    s8 *cursor;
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
        index = start;
        if (end >= start) {
            cursor = &D_800BC448[start];
            stop = end + 1;
            do {
                state = *cursor;
                if (state != 0) {
                    if (state < 4) {
                        *cursor = state - 1;
                        if (*cursor == 0) {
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
                        *cursor &= ~0x40;
                        if (index < D_800D9F58) {
                            D_800D9F58 = index;
                        }
                        if (D_800D9F5C < index) {
                            D_800D9F5C = index;
                        }
                    }
                }
                index++;
                cursor++;
            } while (stop != index);
        }
        D_800DBDBC = -2;
    }
}

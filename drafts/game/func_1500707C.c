// func_1500707C (src/game/game_33990.c): stage 3: full=5 text=5 reloc=0 shape=1 (70 vs 71 insns); only the target's dead `move s1,v0` (first func_151DD4E0 result) is missing, and result/flags take s2/s1 instead of s1/s2. Diagnosis (D4M): ugen emits the move; as1 deletes it as dead because the second jal's .livereg (0x0E00000E) omits the register: as1probe `try --insert 88:live=0x0E00200E` (or 81:live=0x2E00300E) keeps it -> shape 0. ugen drops every fjp to the next label (also &&/|| compounds, > / & / ==-1 conditions) before computing .livereg, so no dead test marks it live; uopt colours by adjsave (unused 10.0 < flags 10.33). Tried (no move): dead if on result after the 2nd call (plain, <0, ==-1, >5, &1, r&&r, r&&arg0, arg0&&r, r||arg0), block-scoped result, `unused = unused`, `|= 0`, `f()+f()`/`f()|f()` statements, result reused as i, phantom 2nd parameter; use after the loop/end spills result to a stack word (sw v0,56(sp), frame 0x48). Dead if kept here (FAKE) for the 8-register save set.
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
extern u8 D_8002AC5C;
extern u8 D_800BE358[];
extern u8 D_800BE3D8[];
extern u8 D_800BE900[];

void func_1500707C(s32 arg0) {
    s32 i;
    s32 index;
    s32 next_index;
    s32 unused;
    u8 *flags;
    u32 buffer;

    buffer = (u32)D_800BE358;
    for (index = 0; index < 8; index++) {
        ((u8 *)buffer)[index] = 0xFF;
    }
    func_10024F10();
    flags = D_800BE3D8;
    index = 0;
    if (D_8002AC5C == 0) {
        do {
            i = (index * 0x10) + 4;
            if (arg0 == *(s8 *)flags) {
                next_index = i + 1;
                unused = func_151DD4E0(D_800BE900, i, (u8 *)buffer);
                func_151DD4E0(D_800BE900, next_index, (u8 *)buffer);
                if (unused) { // FAKE: dead read keeps unused in a callee-saved register (8-register save set)
                }
            }
            index++;
            flags++;
        } while (index != 4);
    }
}

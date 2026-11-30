// func_151E50C8 (src/game/game_20AE20.c): stage 6: ready to paste: with the TU .bss defined and placed (merged src/game/game_20AE20.c, D4H 2026-11-29b) tools/fdiff.sh --reloc-ok gives RELOC-EQUIV OK for the whole object | stage 6 text-identical, needs TU .bss object: full=9 text=1 reloc=8 shape=9 (all relocation addends: D_8008FE54+n/modeOptions+n vs split labels); s8 modeOptions[23] defined in the TU fixes the shared-lui remainder (extern: 145 with separate luis); do/while (or one-line for) fixes the 0,1,2,3 load order (multi-line for: 1,2,3,0); struct copy gives lwl/lwr (5250)
/* Text-identical (relocation addends only: D_8008FE54+n / modeOptions+n vs the split splat
 * labels D_8008FE55..57, D_8008FE6B, D_800E0BE1..BE3) only when this TU defines modeOptions
 * (game .bss 0x800E0BE0, 23 bytes): the remainder stores share one `lui at` (Q0184).
 * The copy loop must not have its body on its own line under a `for` header: a multi-line
 * `for` gives load order 1,2,3,0 in the unrolled body (as1 line scheduling); while/do-while
 * or a one-line `for` give the target 0,1,2,3. */
extern s8 modeOptions[]; /* defined by the TU (src/game/game_20AE20.c .bss) */
extern s8 D_8008FE54[23];
extern u8 D_800AB570[];
extern u8 D_800E0AF0[];
extern u8 D_800E0B95;
extern void *D_8008FDD4;
extern s32 menuStateTimer;
extern u8 menuState;
extern s8 D_800D2E40;
void func_15017790(void);
void func_151E6BFC(void);
void func_151E5034(void);
void func_1501C730(s32, s32, s32, s32, s32);

void func_151E50C8(void) {
    s32 i;

    i = 0;
    do {
        modeOptions[i] = D_8008FE54[i];
        i++;
    } while (i < 23);
    menuStateTimer = 0;
    func_151E6BFC();
    if (D_8008FDD4 == 0) {
        D_8008FDD4 = D_800E0AF0;
        func_151E5034();
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 1) {
            *(s8 *)((u8 *)D_8008FDD4 + 0x2C) = D_800AB570[*(s8 *)((u8 *)D_8008FDD4 + 0x2C)];
        }
    }
    func_15017790();
    menuState = 0xB;
    D_800D2E40 = 0;
    func_1501C730(6, 0x25, 0, 0, 1);
    D_800E0B95 = menuState;
}

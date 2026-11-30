// func_151E81EC (src/game/game_20AE20.c): stage 6: ready to paste: with the TU .bss defined and placed (merged src/game/game_20AE20.c, D4H 2026-11-29b) tools/fdiff.sh --reloc-ok gives RELOC-EQUIV OK for the whole object | stage 6 text-identical, needs TU .bss object: full=5 text=0 reloc=6 shape=5 (reloc = D_800E0BA0+4/8/C vs split labels); defining u8 *D_800E0BA0[4] in game_20F9A0.c gives the shared lui; fdiff cannot pass until the lead places game_20F9A0.o(.bss) at 0x800E0BA0 (objdiff text_matches cannot pair own-.bss relocs with expected's absolute symbols)
/* Text-identical only when this TU defines the slot array (game .bss 0x800E0BA0, 16 bytes):
 * one `lui at` shared by the BA4/BA0 and BA8/BAC store pairs (Q0184/Q0458); the unrolled
 * constant-trip loop gives the BA4, BA0, BA8, BAC store order. Needs a .bss placement. */
extern u8 *D_800E0BA0[]; /* defined by the TU (src/game/game_20AE20.c .bss) */
extern s8 D_8008FD84;

void func_151E81EC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800E0BA0[i] = 0;
    }
    D_8008FD84 = 0;
}

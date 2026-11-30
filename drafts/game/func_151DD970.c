// func_151DD970 (src/game/game_20AE20.c): stage 6: full=9 text=1 reloc=11 shape=9; text-identical once the TU defines its .bss (D4H 2026-11-29b): pasted with the func_151E50C8 and func_151E81EC drafts into the merged src/game/game_20AE20.c, tools/fdiff.sh --reloc-ok gives RELOC-EQUIV OK for the whole object; the remainder is relocation addends (modeOptions+n, D_8008FE54+n vs the split labels)
/* Relocation-equivalent in the merged TU, which defines modeOptions in its .bss (one `lui at`
 * for the first three stores, Q0184). The multi-line `for` gives the unrolled body's 1,2,3,0
 * load order (func_151E50C8's do/while gives 0,1,2,3). */
extern s8 D_8008FE54[23];
extern s8 modeOptions[];

void func_151DD970(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        modeOptions[i] = D_8008FE54[i];
    }
}

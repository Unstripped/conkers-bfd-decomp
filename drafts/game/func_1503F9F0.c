// func_1503F9F0 (src/game/game_6CEA0.c): stage 6 text-identical (LEVER): full=6 text=0 reloc=6 shape=6 only with D_80084484 as a function-local 'static s16 D_80084484 = 5;' (ROM 0x0005 at 0x80084484; Q0761 native S var: lui/%lo per access, --timer in v1, reset 5 in v1). Needs .data carve of game_6CEA0 (16 bytes built vs 0 expected). With the extern every spelling hoists the lda into a3 (3 uses, adjsave 1.0; Q0332): pointer local, stmt order, value-var reuse all fail. Clamp = if/else into s32 clamped (s16 adds sll/sra; ternary into the store duplicates sh).
extern s8 **D_800BE728;

/* LEVER: D_80084484 is this function's own `static s16` (ROM value 0x0005 at 0x80084484);
 * as a function-local static uopt keeps it a native S variable (Q0761), which gives the
 * target's lui/%lo pair per access and the in-register decrement/reset. Needs a .data carve
 * of game_6CEA0 (the file's extern D_80084484 declaration goes away). */
void func_1503F9F0(s16 arg0, s16 *arg1, s16 *arg2) {
    static s16 D_80084484 = 5;
    s8 *entry;
    s16 value;
    s32 clamped;
    s8 first;
    s8 second;

    entry = D_800BE728[arg0];
    if (--D_80084484 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    D_80084484 = 5;
    first = entry[2];
    if ((first < -0x14) || (first >= 0x15)) {
        *arg1 = first;
    } else {
        *arg1 = 0;
    }
    second = entry[3];
    if ((second < -0x14) || (second >= 0x15)) {
        *arg2 = second;
    } else {
        *arg2 = 0;
    }
    entry[2] = 0;
    entry[3] = 0;

    value = *arg1;
    if (value < -1) {
        *arg1 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg1 = clamped;
    }
    value = *arg2;
    if (value < -1) {
        *arg2 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg2 = clamped;
    }
}

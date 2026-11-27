// func_151EEFF0 (src/game/game_215960.c): stage 6: full=0 text=0 reloc=0 shape=0; text-identical, TU-size only: the 4 instructions match, but the target object's .text ends with 16 nops (0x1EF000-0x1EF040) before libultra piread.o at 0x1EF040; as C the object is 0x40 short (whole-file fdiff: 27472 vs 27536 bytes) and every later object shifts. The padding needs a boundary/padding split at 0x1EF000 in config/game/us.yaml (lead), not C. Old candidate CURRENT 1300 = this padding.
extern s32 D_800E9D00;

void func_151EEFF0(void) {
    D_800E9D00 = 0;
}

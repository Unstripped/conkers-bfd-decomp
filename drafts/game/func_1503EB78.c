// func_1503EB78 (src/game/game_6B320.c): stage 6 (parked NON_MATCHING in the copy): full=5 text=5 reloc=0 shape=0; frame 0x60, array at 0x50 (s32 i declared first), signed cvt.s.w via (s32) casts on randomU32 sums, 2.0f/0.03125f literals (lui/mtc1, no rodata), definition typed Game6B320Particle * (file prototypes retyped). Only FP colouring differs: target k=D_80098920 in f2, arg1*k in f0 with arg1 in f12, arg2 scaled in place in f14; ours k f0, arg1 scaled in place f12. A scaleX variable gives scaleX f0/k f2 but arg2 (reassigned, adjsave 1.5) then beats arg1 (0.5) for f12 (Q1417 formula). Permuter 600s on this base: no improvement. Variants in .scratch/D6H/eb78/
extern f32 D_80098920;
extern f32 D_80098924;

void func_1503EB78(Game6B320Particle *particle, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    f32 spread[3];
    s32 mask;
    s32 base;

    if (arg3 != 0) {
        mask = 0x80;
        base = 0x7F;
    } else {
        mask = 0xFF;
        base = 0;
    }
    arg1 *= D_80098920;
    arg2 *= D_80098920;
    spread[0] = arg1;
    spread[2] = arg1;
    spread[1] = arg2;
    for (i = 0; i < 3; i++) {
        (&particle->velocityX)[i] *= (f32)(s32)((randomU32() & mask) + base) * spread[i] + 2.0f;
    }
    for (i = 0; i < 3; i++) {
        (&particle->spinX)[i] = (f32)((s32)(randomU32() & 0xFF) - 0x80) * 0.03125f;
    }
    particle->gravity = D_80098924;
}

// func_150721A4 (src/game/game_981E0.c): stage 6: full=6 text=6 reloc=0 shape=0 (18/18 insns); only regs/ring: target keeps commandArg in v1 (lui v0 hi, lw v1,lo(v0): an lda-hi candidate coloured v0) and the two shifts in ring t6/t7 with andi straight into a1/a3; ours has commandArg in v0 and the shifts coloured v1,t0. Tried: s32/u8 locals (u8 locals + blue local give 18/18 insns, only reg diff v0/v1 t0/t1 + andi a1/a3 order), inline masks (shifts coloured to arg regs a1/a3 + move), (u8) casts, *(&commandArg), s32 *p=&commandArg, narrow func_1506160C prototype (worse). Lever not confirmed: func_1506160C real def is (u8*,u8,u8,u8,u8); file has (u8*,s32,s32,s32,u8).
extern void func_1506160C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);

void func_150721A4(void) {
    s32 green;
    s32 red;

    green = commandArg >> 8;
    red = commandArg >> 16;
    func_1506160C(currentActor, red & 0xFF, commandArg & 0xFF, green & 0xFF, 0U);
}

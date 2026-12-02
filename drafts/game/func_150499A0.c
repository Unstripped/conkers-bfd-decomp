// func_150499A0 (src/game/game_76E50.c): stage 6: full=251 text=251 reloc=0 shape=34; D7H first pass. Frame 0x30, homes (spill temps 0x1C/0x10/0xC/0x8/0x0), coloured FP set (recip f0, a f2, e f12, i f14, b f16, f f18) all match: no named matrix locals (loads are CSE'd isop candidates; vars colour before isops so reciprocal takes f0), det accumulated with =,+=,-= statements into reciprocal then reciprocal = 1.0f / reciprocal, first product written input[2][2] * (input[1][1] * input[0][0]) because cfe evaluates a subscripted right operand first (Q1051), cofactors in textbook order (m12*m20 - m10*m22 ...; cfe swaps the right product). Remaining: ugen FP temp ring is rotated by one (target first temp f4, ours f10; f4/f6/f8 consumed before the first mul, likely by the coloured-isop loads of a/e/i); ring does not persist across functions (probe tested). Params typed f32 (*)[4] (caller game_6B320 declares void *, void *).
void func_150499A0(f32 (*input)[4], f32 (*output)[4]) {
    f32 reciprocal;

    reciprocal = input[2][2] * (input[1][1] * input[0][0]);
    reciprocal += input[0][1] * input[1][2] * input[2][0];
    reciprocal += input[0][2] * input[1][0] * input[2][1];
    reciprocal -= input[0][2] * input[1][1] * input[2][0];
    reciprocal -= input[0][1] * input[1][0] * input[2][2];
    reciprocal -= input[0][0] * input[1][2] * input[2][1];
    reciprocal = 1.0f / reciprocal;
    output[0][0] = (input[1][1] * input[2][2] - input[1][2] * input[2][1]) * reciprocal;
    output[1][0] = (input[1][2] * input[2][0] - input[1][0] * input[2][2]) * reciprocal;
    output[2][0] = (input[1][0] * input[2][1] - input[1][1] * input[2][0]) * reciprocal;
    output[0][1] = (input[0][2] * input[2][1] - input[0][1] * input[2][2]) * reciprocal;
    output[1][1] = (input[0][0] * input[2][2] - input[0][2] * input[2][0]) * reciprocal;
    output[2][1] = (input[0][1] * input[2][0] - input[0][0] * input[2][1]) * reciprocal;
    output[0][2] = (input[0][1] * input[1][2] - input[0][2] * input[1][1]) * reciprocal;
    output[1][2] = (input[0][2] * input[1][0] - input[0][0] * input[1][2]) * reciprocal;
    output[2][2] = (input[0][0] * input[1][1] - input[0][1] * input[1][0]) * reciprocal;
    output[3][0] = -(output[2][0] * input[3][2] + (input[3][0] * output[0][0] + input[3][1] * output[1][0]));
    output[3][1] = -(output[2][1] * input[3][2] + (input[3][0] * output[0][1] + input[3][1] * output[1][1]));
    output[3][3] = 1.0f;
    output[0][3] = 0.0f;
    output[1][3] = 0.0f;
    output[2][3] = 0.0f;
    output[3][2] = -(output[2][2] * input[3][2] + (input[3][0] * output[0][2] + input[3][1] * output[1][2]));
}

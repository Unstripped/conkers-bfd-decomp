// func_151897A4 (src/game/game_1B5CC0.c): stage 3: full=19 text=19 reloc=0 shape=10; frame 0x58 vs 0x68 (4 function-scope words short above saved@0x44); registers mostly right (i s0, phase s1, scale v0, multu dbi,scale, saved@0x44). Remaining: total a3 + 'move s5,a3' copy, 'mflo a1; move s2,a1' stride copy, step a0/actor v1. An s32 copy 'count = total;' as loop bound with u8 total reproduces 'lbu a3; bnezl a3; move s5,a3; blezl a3' (v7.py) but adds a frame word; bare 'if (!total)' keeps the test on the var.
extern u8 drawBufferIndex;
s32 func_151137D4(s32, void *, s32, s32, s32, s32);

s32 func_151897A4(s32 arg0, u8 *arg1, s16 arg2) {
    s32 i;
    s32 phase;
    s32 stride;
    s32 frame;
    s32 saved;
    u8 total;
    u8 scale;
    u8 step;

    total = arg1[2];
    if (!total) {
        return arg0;
    }
    scale = arg1[1];
    step = arg1[3];
    stride = drawBufferIndex * scale;
    saved = (*(u8 **)(arg1 + 0x10))[0x8A];
    for (i = 0, phase = step * 0x60, frame = stride; i < total; i++) {
        (*(u8 **)(arg1 + 0x10))[0x8A] = phase >> 8;
        arg0 = func_151137D4(arg0, *(void **)(arg1 + 0x10),
                             *(s32 *)(arg1 + 8) + (frame << 6), arg2, 0, 0);
        phase += step << 5;
        frame++;
    }
    (*(u8 **)(arg1 + 0x10))[0x8A] = saved;
    return arg0;
}

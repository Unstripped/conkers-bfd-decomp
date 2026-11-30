// func_151895F4 (src/game/game_1B5CC0.c): stage 3: old CONKER candidate unchanged: full=94 text=85 reloc=2 shape=41, frame 0x88 vs 0x90, callee-saved assignment differs (target arg1 s4, arg0 s6, actor_index s7, rate s8, total v1 spilled at 0x84, arg2 re-read lh 0x9A(sp)); mine introduces a total copy s3. Apply the func_151897A4 lessons (stride/IV forms, bare tests) next.
extern u8 drawBufferIndex;
s32 func_1502C974(s32, s32, s32, s32, s32);
s32 func_1503DA9C(void *, s32, s32, s32);
u8 func_150849CC(u8 *, s32 *);
extern u8 actors;
extern s32 D_800DF7C0;
extern s8 D_800DF7C4;

s32 func_151895F4(s32 arg0, u8 *arg1, s16 arg2) {
    s32 output;
    s32 previous;
    s32 actor_index;
    s32 rate;
    s32 stride;
    s32 offset;
    s32 phase;
    s32 count;
    s32 channel;
    u8 total;
    u8 scale;
    u8 step;
    u8 *actor;

    if (arg1[2] == 0) {
        return arg0;
    }
    func_1503DA9C(*(u8 **)(arg1 + 0x10),
                   func_150849CC(*(u8 **)(arg1 + 0x10), &output), output, 1);
    scale = arg1[1];
    step = arg1[3];
    rate = func_1502DB20((*(u8 **)(arg1 + 0x10))[4]);
    actor = *(u8 **)(arg1 + 0x10);
    stride = drawBufferIndex * rate * scale;
    actor_index = (actor - &actors) / 0x32C;
    total = arg1[2];
    if ((actor_index < 0) || (actor_index >= 0x19)) {
        return arg0;
    }
    previous = *(s32 *)(actor + 0x94);
    count = 0;
    *(s32 *)(actor + 0x94) = *(s32 *)(arg1 + 0x14);
    if (total > 0) {
        phase = step * 0x60;
        channel = stride;
        do {
            D_800DF7C0 = *(s32 *)(arg1 + 8) + (channel << 6);
            D_800DF7C4 = phase >> 8;
            arg0 = func_1502C974(arg0, actor_index, arg2, 4, 1);
            count += 1;
            phase += step << 5;
            channel += rate;
        } while (count != total);
    }
    *(s32 *)(*(u8 **)(arg1 + 0x10) + 0x94) = previous;
    return arg0;
}

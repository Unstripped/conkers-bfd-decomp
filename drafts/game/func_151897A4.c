// func_151897A4 (src/game/game_1B5CC0.c): stage 5: full=2 text=2 reloc=0 shape=2; frame 0x68, saved set and every register match. Levers: step declared s32 (u8 step tied model's CSE at adjsave 2.0 and won v1 on bit order); no frame var: (stride + i) lets uopt build the s2 IV with the target's 'mflo a1; move s2,a1'; both increments in the for header as 'phase += step << 5, i++' (latch order); copy-propagated temps frame/value/offset/texture give the 8 words above saved@0x44. Only diff: 'move s5,a3' (ucvt(total) loop-bound copy, for line) is scheduled after 'sll s1,s1,5; move s0,zero' instead of between 'subu s1' and 'sll s1,s1,5'. as1probe scan (records 50-92): no single edit; tried for-init orders, (step*3)<<5 forms, count copy (15), total==0/(s32)total/u16 total, u8 saved
extern u8 drawBufferIndex;
s32 func_151137D4(s32, void *, s32, s32, s32, s32);

s32 func_151897A4(s32 arg0, u8 *arg1, s16 arg2) {
    s32 i;
    s32 phase;
    s32 stride;
    s32 frame;
    s32 value;
    s32 offset;
    s32 texture;
    s32 step;
    s32 saved;
    u8 total;
    u8 scale;

    total = arg1[2];
    if (!total) {
        return arg0;
    }
    scale = arg1[1];
    step = arg1[3];
    stride = drawBufferIndex * scale;
    saved = (*(u8 **)(arg1 + 0x10))[0x8A];
    for (i = 0, phase = step * 0x60; i < total; phase += step << 5, i++) {
        value = phase >> 8;
        (*(u8 **)(arg1 + 0x10))[0x8A] = value;
        frame = stride + i;
        offset = frame << 6;
        texture = *(s32 *)(arg1 + 8) + offset;
        arg0 = func_151137D4(arg0, *(void **)(arg1 + 0x10), texture, arg2, 0, 0);
    }
    (*(u8 **)(arg1 + 0x10))[0x8A] = saved;
    return arg0;
}

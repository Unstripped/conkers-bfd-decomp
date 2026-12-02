// func_151CD4C0 (src/game/game_1FA770.c): stage 5: full=19 text=19 reloc=0 shape=13; frame 0xB8/s0 match (arg0 reused for the result, vertical read before kind); statement order from an as1-only .loc-group hill climb (.scratch/D8C/locsearch.py); remaining: 0.125 product scheduled late (target computes it first, in f12), arg1 shade lbu too early and the v1/v0 store order; as1 renames FP regs, so uopt colouring alone does not decide them; permuter (r2, 600s) best in .scratch/D8C/perm_d4c0r2
s32 func_151CD4C0(void *arg0, u8 arg1, s32 arg2, u8 arg3,
                   s32 arg4) {
    Game1CD4C0Source *source;
    Game1CD4C0Locals locals;
    f32 vertical;

    source = arg0;
    vertical = (f32)source->vertical;
    locals.kind = 0x23;
    locals.position[0] = (f32)source->x;
    locals.position[1] = (f32)(source->y + source->delta);
    locals.position[2] = (f32)source->z;
    locals.duration = 0x12C;
    locals.count = 0x34;
    locals.mode = 0xB;
    locals.values[17] = (f32)source->y;
    locals.values[9] = vertical * 0.875f;
    locals.values[4] = D_800AAFB4;
    locals.values[5] = D_800AAFB8;
    locals.values[2] = 0.0f;
    locals.values[3] = 0.0f;
    locals.values[0] = vertical * 0.125f;
    locals.shade = arg1;
    locals.values[6] = locals.position[0];
    locals.values[7] = locals.position[2];
    locals.values[13] = locals.values[9];
    locals.values[10] = vertical * 0.0625f;
    locals.values[11] = 0.0f;
    locals.values[12] = D_800AAFBC;
    locals.values[16] = 0.0f;
    locals.id = arg2;
    locals.values[14] = -16384.0f;
    locals.values[15] = -16384.0f;
    locals.values[8] = 0.0f;
    locals.zero = 0;
    locals.values[1] = vertical * 0.125f;
    locals.layer = 7;
    arg0 = func_15147A80(locals.position, (void *)0x50, 0x1C,
                           9, 9, 9, 0, 0, 0, arg3, arg4);
    if (arg0 != 0) {
        func_10022EC0(*(void **)((u8 *)arg0 + 0x98), locals.values, 0x50);
    }
    return (s32)arg0;
}

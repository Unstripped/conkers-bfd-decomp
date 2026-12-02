// func_15176DF0 (src/game/game_1A20A0.c): stage 3 (one insn short): full=67 text=66 reloc=0 shape=16 (D8J re-pass, base 23821116; D8F draft unchanged, type renamed D8J176DF0Actor). DIAGNOSIS (uopt -l5): color[0..2] are scalarised M candidates (136/139/145) live only in the join block with 1 def, 0 uses, needregsave -> adjsave 0, not coloured; the target's t0 is a uopt-coloured register (ugen ring skips t0 from the function start) holding a copy of brightness from the join to the jal delay-slot store of color[2] (0x50), i.e. color[2]'s pre-call piece got a register, which needs a positive-savings use before the call. Tried without the copy: color[2] = color[1]/color[0] copies, re-store, chained forms, three scalars r/g/b (copy-propagated: 198 insns), color[2] as a scalar (brightness spilled directly), brightness used for blue after the call (color[2] dropped: 127/87), for-loop fill (204 insns). Untested: a C construct that gives color[2] a real use in the join block that copy propagation cannot remove.
typedef struct D8J176DF0Actor {
    u8 pad0[0x10];
    u8 mtx[2][0x40];
    u8 pad90[4];
    u8 *model;
    f32 x, y, z;
    u8 padA4[4];
    f32 pitch, yaw, roll;
    u8 padB4[0xC];
    f32 scale;
    u8 padC4[0x24];
    u32 surfaceFlags;
    u8 brightness;
    u8 slot;
    u8 padEE[2];
    u8 opacity;
} D8J176DF0Actor;

void *func_15176DF0(u32 *gdl, u8 *state, s16 arg2) {
    s32 model;
    f32 second[4][4];
    f32 first[4][4];
    s32 color[3];
    f32 zero;
    s32 brightness;

    model = state[0xED];
    if (*(s32 *)(D_800DDE80 + model * 0x14) == 0 || effectDisplayLists[model] == 0) {
        return gdl;
    }
    zero = 0.0f;
    func_150A8050(first, zero, *(f32 *)(state + 0xAC), zero);
    func_150A8050(second, *(f32 *)(state + 0xA8), 0, *(f32 *)(state + 0xB0));
    func_150A7A48(second, first, first);
    first[3][0] = *(f32 *)(state + 0x98);
    first[3][1] = *(f32 *)(state + 0x9C);
    first[3][2] = *(f32 *)(state + 0xA0);
    first[0][0] *= *(f32 *)(state + 0xC0);
    first[0][1] *= *(f32 *)(state + 0xC0);
    first[0][2] *= *(f32 *)(state + 0xC0);
    first[1][0] *= *(f32 *)(state + 0xC0);
    first[1][1] *= *(f32 *)(state + 0xC0);
    first[1][2] *= *(f32 *)(state + 0xC0);
    first[2][0] *= *(f32 *)(state + 0xC0);
    first[2][1] *= *(f32 *)(state + 0xC0);
    first[2][2] *= *(f32 *)(state + 0xC0);
    func_150A7790(first, (s32)((state + 0x10) + (drawBufferIndex << 6)));
    { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)((state + 0x10) + (drawBufferIndex << 6)); }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = *(u32 *)(state + 0x94); }
    { u32 *g = gdl; gdl += 2; g[0] = 0xE7000000; g[1] = 0; }
    {
        u8 loaded;
        s32 target;

        brightness = state[0xEC];
        target = D_800A7170[(*(u32 *)(state + 0xE8) >> 5) & 3];
        if (brightness != target) {
            if (brightness < target) {
                brightness += frameTicks * 4;
                if (target < brightness) {
                    brightness = target;
                }
            } else {
                brightness -= frameTicks * 4;
                if (brightness < 0) {
                    brightness = 0;
                }
            }
            state[0xEC] = brightness;
        }
        color[1] = brightness;
        color[0] = brightness;
        loaded = 0;
        color[2] = brightness;
        gdl = effectGfxSetOtherMode(gdl, 0x82CA0, 0x504A50, &loaded);
    }
    { u32 *g = gdl; gdl += 2; g[0] = 0xFB000000; g[1] = ((color[0] & 0xFF) << 24) | ((color[1] & 0xFF) << 16) | ((color[2] & 0xFF) << 8) | ((D8J176DF0Actor *)state)->opacity; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = D_800DDE8C[state[0xED] * 5]; }
    return gdl;
}

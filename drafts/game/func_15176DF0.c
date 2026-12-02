// func_15176DF0 (src/game/game_1A20A0.c): stage 3 (one insn short): full=67 text=66 reloc=0 shape=16; frame 0xD8 exact. color as s32 color[3] array (memory-resident, Q1659) gives the target's three sw / post-call lw; opacity read through a struct view (D8F176DF0Actor) gives the target's ((b|r)|g)|a or-chain (Q1815: raw byte reads are rotated inward). Remaining: target copies brightness 'move t0,v0' at the L_7028 join and stores color[2] from t0 in the jal delay slot (t0 uopt-allocated, so every ugen ring temp after it shifts by one); ours stores v0. Tried: chained color assignments, store orders, color[2] = state[0xEC] (gives lbu reload instead of the copy), _SHIFTL-expanded expression.
typedef struct D8F176DF0Actor {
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
} D8F176DF0Actor;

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
    { u32 *g = gdl; gdl += 2; g[0] = 0xFB000000; g[1] = ((color[0] & 0xFF) << 24) | ((color[1] & 0xFF) << 16) | ((color[2] & 0xFF) << 8) | ((D8F176DF0Actor *)state)->opacity; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = D_800DDE8C[state[0xED] * 5]; }
    return gdl;
}

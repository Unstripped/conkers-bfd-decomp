// func_1508B2A8 (src/game/game_B4080.c): stage 6: full=3 text=3 reloc=0 shape=0; only remaining diff: masked neighbor index (andi/sra/andi after lbu a0,9(s1)) is v0 in ours, v1 in target; tried drop/retype neighborIndex, mark local, casts, u8/s32 neighbor, variants scan, deadsweep, permuter 500s: none
void func_1508B2A8(u8 arg0, u8 *state) {
    u8 *entry;
    s32 i;
    s32 neighborIndex;
    u8 neighbor;
    u8 *mark;
    f32 dx;
    f32 dz;

    mark = (u8 *)state + (arg0 >> 3);
    mark[0x36] |= 1 << (arg0 & 3);
    entry = D_800D2350 + arg0 * 0x10;
    dx = (f32)*(s16 *)entry - *(f32 *)state;
    dz = (f32)*(s16 *)(entry + 4) - *(f32 *)(state + 4);
    dz = dx * dx + dz * dz;
    if (*(f32 *)(state + 8) < dz) {
        if (*(s16 *)(state + 0x2C) < 8) {
            state[0x2E + *(s16 *)(state + 0x2C)] = arg0;
            *(f32 *)(state + 0xC + *(s16 *)(state + 0x2C) * 4) = dz;
            *(s16 *)(state + 0x2C) += 1;
        }
    } else {
        for (i = 0; i < 5; i++) {
            neighbor = entry[9 + i];
            neighborIndex = neighbor & 0xFF;
            if (neighbor != 0xFF &&
                !(((u8 *)state + (neighborIndex >> 3))[0x36] & (1 << (neighborIndex & 3)))) {
                func_1508B2A8(neighbor, state);
            }
        }
    }
}

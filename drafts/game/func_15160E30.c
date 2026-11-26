// func_15160E30 (src/game/effects/light.c): stage 6: full=14 text=14 reloc=0 shape=3; frame/offsets exact; diff = addiu a0 hoist after jal, cfc1 web t0 vs t2 (ring shift), lwc1 f6/f8 order; 3 no-code labels fix li v0/nop slots (permuter: only mul operand order helped)
void func_15145EA4(void *, void *, s32, s32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

s32 func_15160E30(void *arg0) {
    u8 *state;
    u8 *actor;
    f32 value;
    f32 hitPos[3];
    f32 delta[3];
    u32 hit[25];
    f32 *src[2];
    f32 *dst[2];
    f32 unused[2];
    f32 *vec;
    f32 *pos;

    actor = *(u8 **)((u8 *)arg0 + 0x18);
    state = (u8 *)arg0 + 0x18;
    if (*(s32 *)actor == 0) {
        return 0;
    }
    if (state[4] != actor[0x3B]) {
        return 0;
    }
    if (*(s32 *)(actor + 0x1D4) != 0 && (state[0x24] & 1) && (actor[0x74] & 0xF) != 0xF) {
        src[0] = (f32 *)(state + 8);
        src[1] = (f32 *)(state + 0x14);
        pos = hitPos;
        vec = delta;
        dst[0] = pos;
        dst[1] = vec;
        func_15145EA4(src, dst, (state[5] << 6) + *(s32 *)(actor + 0x1D4), 2);
        vec[0] -= pos[0];
        vec[1] -= pos[1];
        vec[2] -= pos[2];
        if (func_15145128(vec, vec, &unused[1], &unused[0]) == 0) {
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
            (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
            (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
            return 1;
        }
        func_15081690(actor, pos[0], pos[1], pos[2], vec[0], vec[1], vec[2], hit, 0.0f, 0, 0, 1, -1, 0, 0);
        if (((u8 *)hit)[0x59] == 0) {
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
            (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
            (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
            return 1;
        }
        if ((state[0x24] & 2) && ((u8 *)hit)[0x59] >= 2 && (*(u8 **)hit)[4] == 0x9E) {
            *(s32 *)(*(u8 **)hit + 0x2E4) = 1;
        }
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = ((f32 *)hit)[2];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = ((f32 *)hit)[3];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = ((f32 *)hit)[4];
        value = *(f32 *)(state + 0x20) * ((f32 *)hit)[1];
        if (value > 255.0f) {
            value = 255.0f;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = value;
    labelA:;
        (*(u8 **)((u8 *)arg0 + 0x14))[9] = 0;
    labelB:;
        return 1;
    }
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
    (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
    (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
labelC:;
    return 1;
}

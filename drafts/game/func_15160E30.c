// func_15160E30 (src/game/effects/light.c): stage 6: full=5 text=5 reloc=0 shape=5; ring/FCSR regs now match via block-local obj = *(u8 **)hit assigned inside if (state[0x24] & 2), replacing a pad pointer local, mul operands swapped; left 2 as1 order diffs: addiu a0,sp,0xDC should be first after jal, lwc1 f6,32(v1) before f8,124(sp)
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
    u8 *obj;
    f32 *vec;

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
        vec = delta;
        dst[0] = hitPos;
        dst[1] = vec;
        func_15145EA4(src, dst, (state[5] << 6) + *(s32 *)(actor + 0x1D4), 2);
        vec[0] -= hitPos[0];
        vec[1] -= hitPos[1];
        vec[2] -= hitPos[2];
        if (func_15145128(vec, vec, &unused[1], &unused[0]) == 0) {
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
            (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
            (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
            return 1;
        }
        func_15081690(actor, hitPos[0], hitPos[1], hitPos[2], vec[0], vec[1], vec[2], hit, 0.0f, 0, 0, 1, -1, 0, 0);
        if (((u8 *)hit)[0x59] == 0) {
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
            *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
            (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
            (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
            return 1;
        }
        if (state[0x24] & 2) {
            obj = *(u8 **)hit;
            if (((u8 *)hit)[0x59] >= 2 && obj[4] == 0x9E) {
                *(s32 *)(obj + 0x2E4) = 1;
            }
        }
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = ((f32 *)hit)[2];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = ((f32 *)hit)[3];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = ((f32 *)hit)[4];
        value = ((f32 *)hit)[1] * *(f32 *)(state + 0x20);
        if (value > 255.0f) {
            value = 255.0f;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = value;
    labelA:; // FAKE: no-code label = as1 block boundary after the u8 store (keeps the ctc1 hazard nop)
        (*(u8 **)((u8 *)arg0 + 0x14))[9] = 0;
    labelB:; // FAKE: no-code label keeps `li v0,1` out of the nop slots (delay slot of the b)
        return 1;
    }
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = *(f32 *)(actor + 0x14);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = *(f32 *)(actor + 0x18);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = *(f32 *)(actor + 0x1C);
    (*(u8 **)((u8 *)arg0 + 0x14))[0x2F] = 0;
    (*(u8 **)((u8 *)arg0 + 0x14))[9] = 1;
labelC:; // FAKE: same for the fall-through return
    return 1;
}

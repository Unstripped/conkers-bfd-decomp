// func_150C88D0 (src/game/game_F5D80.c): stage 5: full=61 text=61 reloc=0 shape=22; frame/size/callee-saved exact, index++ after the second store. Remaining: target keeps the constant 5 in s1 from right after the first call (li s1,5 before bnez, multu v1,s1 twice) where every tried form (five local before/after the call, index=5 / arg3=5 reuse, u8/s16/u32 five, 5 in the size expression) propagates it into a0 after func_10022EC0; with 5 in a0 the effect+0x24 CSE loses a0 (v0) and 0.0f/angle merge into f20 instead of f0 + mov.s f20,f0; arg1/effect + count*8 addu operand order reversed. Permuter hint (.scratch/D7G/perm_C88D0/output-1715-1, 3696->1715): an int temp for the 0x58 term (t = count*five*0x10; 0x58 = effect + count*8 + t + 0x3B8) and the 0x44 zero store moved after the 0x4C store; untried as readable C. D7G 2026-12-01
void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A0528;

void *func_150C88D0(u8 *arg0, s32 arg1, u8 arg2, s32 arg3) {
    f32 angle;
    f32 zero;
    u8 *effect;
    s32 count;
    s32 index;
    s32 offset;
    s32 five;

    count = *(s32 *)(arg0 + 0x14);
    effect = func_15167A68(0x31, arg3, arg1 + (count * 8) + (count * 0xA0) + 0x408,
                           1, arg2, 1);
    five = 5;
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect + 0x10, arg0, 0x30);
    *(u8 **)(effect + 0x360) = effect + 0x368;
    *(u8 **)(effect + 0x54) = effect + (*(s32 *)(arg0 + 0x14) * 8) + 0x368;
    zero = 0.0f;
    *(u8 **)(effect + 0x58) = effect + (*(s32 *)(arg0 + 0x14) * 8) + ((*(s32 *)(arg0 + 0x14) * five) * 0x10) + 0x3B8;
    *(f32 *)(effect + 0x40) = zero;
    *(f32 *)(effect + 0x44) = zero;
    *(u8 **)(effect + 0x364) = effect + (*(s32 *)(arg0 + 0x14) * 8) + ((*(s32 *)(arg0 + 0x14) * five) * 0x20) + 0x408;
    *(f32 *)(effect + 0x50) = zero;
    *(s16 *)(effect + 0x4C) = *(s16 *)(effect + 0x28);
    *(f32 *)(effect + 0x48) = D_800A0528 / (f32)*(s32 *)(effect + 0x24);
    angle = zero;
    index = 0;
    offset = 0;
    if (*(s32 *)(effect + 0x24) > 0) {
        do {
            *(f32 *)(*(u8 **)(effect + 0x360) + offset) = func_15047D60(angle);
            *(f32 *)(*(u8 **)(effect + 0x360) + offset + 4) = func_15047C00(angle);
            index++;
            offset += 8;
            angle += *(f32 *)(effect + 0x48);
        } while (index < *(s32 *)(effect + 0x24));
    }
    return effect;
}

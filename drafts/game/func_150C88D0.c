// func_150C88D0 (src/game/game_F5D80.c): stage 5: full=40 text=40 reloc=0 shape=22 (D7N, base db0ba63f; was 61). (1) u32 count: arg1 + count*8 then evaluates arg1 first (cfe converts the s32 operand), addu t7,s2,t6 exact. (2) five = 5 before the count load and the size term written ((count * five) << 5): input-time substitution keeps count*5 unfolded in node 0 (written * 0x20 it folds to count*160), fixing the whole node-0 t-ring. DERIVED RULE (uoptcopy.c find_replacements): a constant assignment is ALWAYS copy-propagated (the has_ilod/is_incr/no_nested_ops/countvars refusals only apply to isop-valued assignments), and the propagated constant is a fresh candidate live only in its use node (a0 after the memcpy). The target's li s1,5 before bnez is either a non-propagated variable (an isop def built from a variable of an earlier node, e.g. four = 4; ... five = four + 1 after the call: no_nested_ops refuses it inside count*five, value folds to li s1,5 - reproduced s1/multu, t_d1 full=72) or a constant candidate whose range spans node 0 to node 4 and is split at the call (as func_1514BE20's 100.0f) - in t_k5 the node-0 and node-4 constants stay separate candidates. Remaining: 5 in a0 (target s1 from the call-result node), n=effect->0x24 late in v0 (target a0 at node-4 start: varreflimit cut), 0.0f in f20 (target f0 + mov.s f20,f0), effect + count*8 reassociated as count*8 + effect in node 4.
void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A0528;

void *func_150C88D0(u8 *arg0, s32 arg1, u8 arg2, s32 arg3) {
    f32 angle;
    f32 zero;
    u8 *effect;
    u32 count;
    s32 index;
    s32 offset;
    s32 five;

    five = 5;
    count = *(s32 *)(arg0 + 0x14);
    effect = func_15167A68(0x31, arg3, arg1 + (count * 8) + ((count * five) << 5) + 0x408,
                           1, arg2, 1);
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

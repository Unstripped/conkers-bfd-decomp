// func_150C88D0 (src/game/game_F5D80.c): stage 5: full=36 text=36 reloc=0 shape=20 (D8A, base fe06c7c9; was 40). DERIVED (uopt candidate identity): a constant's ichain includes its data type, so the u32 count*5 in node 0 and s32 *(s32*)(arg0+0x14)*5 in node 4 were two separate candidates; writing literal 5U in every product (no five variable, shifts << 4/<< 5 so uopt does not fold) makes ONE constant candidate spanning node 0..4: split at the first call, the node-0 piece stays a literal (sll/addu strength reduction) and the post-call piece gets its reglod in the bnez node -> target's li s1,5 + multu v1,s1 exact. Remaining: (a) effect + n*8 operand order in node 4 (ours addu t5,t4,s2, target addu t5,s2,t4) and the 0x58/0x364 sums reassociated ((n*5<<4)+effect)+n*8 vs target (effect+n*8)+(n*5<<4) (pair-array &((Pair*)(effect+0x368))[n] and &effect[n*8] forms unchanged); (b) as1 folds ugen's li.s f0,0.0 ... mov.s f20,f0 into mtc1 zero,f20 (no block boundary between the zero stores and angle = 0; target keeps mov.s in the blez slot) - needs a real block boundary before angle's def; then t-ring follows. Tried: u32 reads everywhere (47), literal zeros, angle = 0.0f.
void *func_150C88D0(u8 *arg0, s32 arg1, u8 arg2, s32 arg3) {
    f32 angle;
    f32 zero;
    u8 *effect;
    u32 count;
    s32 index;
    s32 offset;

    count = *(s32 *)(arg0 + 0x14);
    effect = func_15167A68(0x31, arg3, arg1 + (count * 8) + ((count * 5) << 5) + 0x408,
                           1, arg2, 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect + 0x10, arg0, 0x30);
    *(u8 **)(effect + 0x360) = effect + 0x368;
    *(u8 **)(effect + 0x54) = effect + (*(s32 *)(arg0 + 0x14) * 8) + 0x368;
    zero = 0.0f;
    *(u8 **)(effect + 0x58) = effect + (*(s32 *)(arg0 + 0x14) * 8) + ((*(s32 *)(arg0 + 0x14) * 5U) << 4) + 0x3B8;
    *(f32 *)(effect + 0x40) = zero;
    *(f32 *)(effect + 0x44) = zero;
    *(u8 **)(effect + 0x364) = effect + (*(s32 *)(arg0 + 0x14) * 8) + ((*(s32 *)(arg0 + 0x14) * 5U) << 5) + 0x408;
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

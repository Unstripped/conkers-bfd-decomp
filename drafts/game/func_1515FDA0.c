// func_1515FDA0 (src/game/effects/colourframebuffer.c): stage 3: full=108 text=81 reloc=23 shape=68 (D8BM; 123 vs 143 insns, frame 0x50 vs 0x40). u8 enabled gives the target's 'li s1,1' (a u32 1 store constant, separate from the coloured s32 1 of the D_800C35EA compare). Derived (uoptreg2.c compute_save/globalcolor, node frequency = 10^(loopdepth-1)): &effectTraversalDepth web = (2 inner refs x100 + 4 outer refs x10)/bucket 7 = 34.3, &effectTraversalNext = 210/7 = 30, each one-use inner constant/address (-5, -1, 1, &D_800C35EA, &D_8008B0D8) and arg0 = 100/7 = 14.29, group (u8, outer only) ~41/7 < 14.29. globalcolor takes candidates strictly by adjsave, so the target (arg0 s2, five 14.29 webs s3-s7, group fp, both traversal addresses rebuilt every use) needs the traversal webs below group: impossible while either web has any inner-loop reference (one inner ref alone is 14.29). So in the target's ucode the inner-loop depth reload / &next[depth] rebuild are NOT on the lda(effectTraversalDepth)/lda(effectTraversalNext) webs (isearchloop merges lda by symbol block + offset only, Q0255). Tried: canonical 'effectTraversalNext[effectTraversalDepth]' indexing (as in game_1104D0/game_DC6B0: full=106 but reloads depth instead of the target's sll/sra forwarding), the CONKER goto candidate (110), extern volatile s8 depth (no change: lda web stays). Next: find a declaration/view whose inner accesses use a different (symbol, offset) per site or a native non-lda access (Q0761 function-local static behaviour) while keeping the effectTraversalDepth relocations.
void func_1515FDA0(s32 arg0) {
    ColourFramebufferEffect *effect;
    ColourFramebufferEffect **slot;
    u8 enabled;
    u8 flags;
    u8 group;
    s8 depth;

    for (group = 0; group < 2; group++) {
        effect = D_800DCF20[group].head;
        depth = effectTraversalDepth + 1;
        effectTraversalDepth = depth;
        if (effect != NULL) {
            slot = &effectTraversalNext[depth];
            do {
                *slot = effect->next;
                flags = effect->payload[0];
                if (flags & 4) {
                    effect->payload[0] = flags & ~4;
                    slot = &effectTraversalNext[effectTraversalDepth];
                } else if ((s8)effect->payload[2] != -1) {
                    enabled = 1;
                    if ((flags & 2) && D_800C35EA == 1) {
                        enabled = 0;
                    }
                    if ((flags & 8) && (func_15181CC8(0) == 0 || screenFadeAlpha(0) != 0)) {
                        enabled = 0;
                    }
                    if (enabled) {
                        D_8008B0D8[(s8)effect->payload[2]](effect, arg0);
                    }
                    slot = &effectTraversalNext[effectTraversalDepth];
                }
                effect = *slot;
            } while (effect != NULL);
        }
        effectTraversalDepth--;
    }
}

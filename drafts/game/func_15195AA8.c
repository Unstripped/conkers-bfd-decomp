// func_15195AA8 (src/game/effects/characterflamethrower.c): stage 5: full=11 text=11 reloc=0 shape=2 (FxCfSmall2 rework); same frame 0x60/saved set/159 insns as before. Left: first-list slot in a2 (reused dead 'position' local) not v0, and occurrence++ before the 2nd lw count. Findings: (a) 8 separate locals (dims,pos,index,count,occ,S1,S2,panel) = frame 0x68; tail 'if (arg1==D_800E08F0) D_800E08F0--' costs one spilltemps word (removing it or writing D_800E08F0 = arg1-1 gives 0x60 with 8 locals, but then the tail differs); block-scoped locals do not share a word (disjoint blocks still 1 word each); register keyword does not drop the word. (b) one shared slot var for both lists gets s0 (adjsave 125.7, forbidden v0/a0-a3: live range runs through call blocks) and spills arg0; two separate vars get v0 (forbidden empty). (c) dropping dimensions (inline expr) gives frame 0x60 but arg2 then takes s8. Untried: find the 7th-local merge that keeps S1/S2 separate v0 webs AND position a2 (all pairwise merges tried: pos+S1 -> a2, S1+S2 -> s0).
s32 func_15195AA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 dimensions;
    s32 position;
    s32 index;
    s32 count;
    s32 occurrence;
    s32 slot;
    CharacterFlamethrowerPanel *panel;

    occurrence = arg3;
    panel = 0;
    if (arg0 == 0) {
        return 0;
    }
    if (arg3 == -1) {
        occurrence = 0;
    }
    do {
        index = func_15195868(arg0, arg1, occurrence, &count);
        if (arg4 != 0) {
        } // FAKE: empty read of arg4 so uopt gives it a register with entry lw / exit sw of its home
        if (index == -1) {
            arg3 = 0;
        } else {
            if (arg1 == 0) {
                arg1 = D_800E08F0;
            }
            dimensions = ((Gfx *)arg0)[index].words.w1;
            position = ((Gfx *)arg0)[index].words.w0;
            panel = (CharacterFlamethrowerPanel *)D_800E08E8;
            while (panel != 0 && panel->identity != 0) {
                panel = (CharacterFlamethrowerPanel *)panel->links.previous;
            }
            if (panel == 0) {
                panel = func_15195984(arg1, dimensions, position, arg2);
                if (panel != 0) {
                    arg4 = 0;
                    panel->control12 = arg6;
                    panel->control13 = arg7;
                } else {
                    return 0;
                }
            } else {
                index = func_15195A84((s16)index, (s32)panel, dimensions, arg2);
                arg4 = 0;
            }
            occurrence++;
            if (panel->active < count) {
                panel->active = count;
            }
            if (arg5 == 0) {
                position = 0; // FAKE: dead local `position` reused as first-list slot (8th local grows the frame to 0x68)
                while (position < 5 && panel->first[position] != -1) {
                    position++;
                }
                if (position < 5) {
                    panel->first[position] = index;
                    panel->pad30[position] = count;
                }
            } else {
                slot = 0;
                while (slot < 5 && panel->second[slot] != -1) {
                    slot++;
                }
                if (slot < 5) {
                    panel->second[slot] = index;
                    panel->pad30[slot + 5] = count;
                }
            }
        }
    } while (arg3 == -1);
    if (arg1 == D_800E08F0) {
        D_800E08F0--;
    }
    return (s32)panel;
}

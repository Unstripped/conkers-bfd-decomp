// func_15195AA8 (src/game/effects/characterflamethrower.c): stage 5: full=11 text=11 reloc=0 shape=2; parked NON_MATCHING. Same frame/saved set/159 insns. Left: first-list slot in a2 not v0 (single slot var for both lists takes s0 and spills arg0; 8th local grows frame), occurrence++ vs lw count order. Needed: structured do-while, dims/position loaded before panel, (s16)index, arg4=0 after A84, empty arg4 read for lw/sw home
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
        }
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
                position = 0;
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

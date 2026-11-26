// func_15195FF0 (src/game/effects/characterflamethrower.c): stage 3: full=106 text=109 reloc=0 shape=20; old-harness candidate unchanged. Frame 136 vs 128 (array 0x64 vs 0x5C), arg0/arg1 not in s0/s1 (target keeps more values live), 205 vs 208 insns
extern s32 frameTicks;
void func_15195FF0(u8 *arg0, u8 *arg1) {
    s32 index;
    u32 commands[8];
    CharacterFlamethrowerPanel *panel;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 tileX;
    s32 tileY;
    s32 count;
    s32 slot;
    s32 offset;
    u32 *destination;
    CharacterFlamethrowerBinding *binding;
    CharacterFlamethrowerBinding *next;

    panel = (CharacterFlamethrowerPanel *)D_800E08E8;
    if (panel != 0) {
        do {
            x = panel->position[0];
            y = panel->position[1];
            width = panel->width;
            height = panel->height;
            tileX = x / 8 + 2;
            tileY = y / 8 + 2;
            if (tileX >= width) {
                tileX -= width;
            }
            if (tileY >= height) {
                tileY -= height;
            }
            for (count = 0; count < 8 && count < panel->active;) {
                commands[count++] = ((tileX & 0xFFF) << 12) | 0xF2000000 | (tileY & 0xFFF);
                tileX /= 2;
                tileY /= 2;
            }
            width *= 8;
            height *= 8;
            if (D_800BEAC0 == 0) {
                x += (s8)panel->control12 * frameTicks;
                y += (s8)panel->control13 * frameTicks;
            }
            if (x < 0) x += width;
            else if (x >= width) x -= width;
            if (y < 0) y += height;
            else if (y >= height) y -= height;
            panel->position[0] = x;
            panel->position[1] = y;
            for (slot = 0; slot < 5 && panel->first[slot] != -1; slot++) {
                index = panel->first[slot];
                count = 0;
                if (panel->pad30[slot] > 0) {
                    destination = (u32 *)(arg0 + index * 8);
                    do {
                        *destination = commands[count];
                        count++;
                        destination += 4;
                    } while (count < panel->pad30[slot]);
                }
            }
            for (slot = 0; slot < 5 && panel->second[slot] != -1; slot++) {
                index = panel->second[slot];
                count = 0;
                if (panel->pad30[slot + 5] > 0) {
                    destination = (u32 *)(arg1 + index * 8);
                    do {
                        *destination = commands[count];
                        count++;
                        destination += 4;
                    } while (count < panel->pad30[slot + 5]);
                }
            }
            binding = panel->bindings;
            if (binding != 0) {
                do {
                    index = binding->kind;
                    offset = index * 8;
                    for (count = 0; count < binding->flags; count++) {
                        *(u32 *)(binding->identity + offset) = commands[count];
                        offset += 16;
                    }
                    next = binding->next;
                    binding = 0;
                    if (next != 0) binding = next;
                } while (binding != 0);
            }
            panel = (CharacterFlamethrowerPanel *)panel->links.previous;
        } while (panel != 0);
    }
}

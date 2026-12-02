// func_151739B0 (src/game/game_1A0E60.c): stage 5: full=80 text=79 reloc=0 shape=14 (D7I, base 0144d7ad; draft holds one FAKE). Frame 0x40/limit home 0x30 = 3 named words (count, flags, start) declared above limit; index*3 must be struct indexing &((Game1A0E60Color *)vertexColorBuffers[0])[index] (u32 web, multu with coloured 3 in t5) with u8 *vertexColorBuffers[4]/u8 ***groupColorTable (game_3FC60 types); group path = groupColorTable[arg0][groupIndex] + i * 3 (SR gives t3 IV, keeps target init order); combined early return if (!(flags & 4) && ((arg1 == 0 && !(flags & 1)) || (arg1 == 1 && !(flags & 2)))) return; lowers arg1's bucket so arg1 beats &levelSettings (fp/ra fixed). RULE: every multiply by 3 in the inner loop (explicit s32, 3U, (s32) cast, struct-index u32) becomes a constant candidate (25/use, whole-loop range) that is coloured before arg1 and steals an s-register; target expands vertexColorOffset[arg4]*3 as sll/subu so that multiply has no LDC 3 in uopt. Only (x << 2) - x (FAKE) reproduces it, but its CSE'd u16 load then takes v0 (target t7 ring temp) and shifts the t-ring in the loop. Natural form without FAKE: stage 3 (+4 insns, full=89). Next: find a C spelling of the offset scale uopt does not see as mpy-by-constant (array-of-3 typed buffer, offset table pre-scaled), then the bnez delay slot (lw s7) at 0xB0.
/* File-level declaration changes this draft needs (game_1A0E60.c top block):
 *   extern u8 *vertexColorBuffers[4];   (was Game1A0E60Color *vertexColorBuffers;) -- game_3FC60 type
 *   extern u8 ***groupColorTable;       (was Game1A0E60Color ***groupColorTable;)  -- game_3FC60 type
 */
void func_151739B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 count;
    s32 flags;
    s32 start;
    s32 limit;
    s32 groupIndex;
    s32 i;
    s32 index;
    s32 red;
    Game1A0E60Color *color;
    u16 *indices;
    Game1A0E60Color *colors;
    Game1A0E60Group *group;
    Game1A0E60Vertex *vertices;
    Game1A0E60Vertex *vertex;

    count = D_800B0E34[arg0];
    if (count != 0) {
        flags = levelSettings->flags;
        if (!(flags & 4) && ((arg1 == 0 && !(flags & 1)) || (arg1 == 1 && !(flags & 2)))) return;
        start = 0;
        if (arg3 == 0xFF) {
            limit = count;
        } else {
            start = arg3;
            if (arg3 >= count) return;
            limit = arg3 + 1;
        }
        if (arg1 == 0) {
            vertices = D_800B0E10;
        } else {
            vertices = *(Game1A0E60Vertex **)(placedObjects + arg4 * 0xA0 + drawBufferIndex * 4 + 0x20);
        }
        group = &D_800B0E30[arg0][start];
        for (groupIndex = start; groupIndex < limit; groupIndex++, group++) {
            indices = group->indices;
            colors = group->colors;
            for (i = 0; i < group->count; i++) {
                index = indices[i];
                if (!(levelSettings->flags & 4)) {
                    if (arg1 == 0) {
                        color = &((Game1A0E60Color *)vertexColorBuffers[0])[index];
                    } else {
                        color = &((Game1A0E60Color *)(vertexColorBuffers[0] + ((vertexColorOffset[arg4] << 2) - vertexColorOffset[arg4])))[index]; // FAKE: shifts keep the offset multiply out of the coloured constant-3 web
                    }
                } else {
                    color = (Game1A0E60Color *)(groupColorTable[arg0][groupIndex] + i * 3);
                }
                red = color->red;
                vertex = &vertices[index];
                vertex->color.red = (((colors[i].red - red) * arg2) >> 8) + red;
                vertex->color.green = (((colors[i].green - color->green) * arg2) >> 8) + color->green;
                vertex->color.blue = (((colors[i].blue - color->blue) * arg2) >> 8) + color->blue;
            }
        }
    }
}

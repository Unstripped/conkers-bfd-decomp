// func_151739B0 (src/game/game_1A0E60.c): stage 5: full=80 text=79 reloc=0 shape=14 with one FAKE ((x<<2)-x offset scale); natural '* 3' form stage 3 (full=89, +2 insns). D8E lever pass (names updated to vertexBlendGroupCounts/levelAssetVertices/vertexBlendGroups; deferred #if 0 block stripped from the file). RULE refined (uopt_trace -l 5/6 of the natural form): the target's coloured 3 (t5) has exactly 2 uses (index*3 in the arg1==0 and arg1!=0 arms: 2x100/len4 = 50, ties &vertexColorBuffers const 50 and loses on bit order -> t4=&buffers, t5=3, as in the target). In the natural form uopt hashes cvt(vertexColorOffset[arg4])*3 onto the SAME {3|0} constant node (3 uses, adjsave 75, coloured t4) so the offset multiply becomes multu; the target's off*3 must reference a different, uncoloured constant (ugen then expands sll/subu). Tested spellings that all worsen to +5 insns (full 121-132): (u8 (*)[3]) pointer-to-array scale, (*(u8 (*)[][3]))[off] array-object ixa, nested struct-index &((Color*)&((Color*)buf)[off])[index]. Next: a constant of a different ucode type/size for the offset multiply whose priority falls below arg1 (e.g. a 3 also used outside the loop to lengthen its range), then the bnez delay slot (lw s7) at 0xB0.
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

    count = vertexBlendGroupCounts[arg0];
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
            vertices = levelAssetVertices;
        } else {
            vertices = *(Game1A0E60Vertex **)(placedObjects + arg4 * 0xA0 + drawBufferIndex * 4 + 0x20);
        }
        group = &vertexBlendGroups[arg0][start];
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

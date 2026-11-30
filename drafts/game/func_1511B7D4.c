// func_1511B7D4 (src/game/game_1483E0.c): stage 4: full=62 text=60 reloc=2 shape=28; unchanged by D4B. D4B: reordering the update block to 'previous[0]=..; previous[1]=..; updates=2;' fixes the li 2/neighbors[1] load order (full=57) but adds one loop instruction (n=159, stage 3) so it is not kept. Target loop regs: offset a2, source ptr a0, int y v1 (also rotated_y), int x v0 (also rotated_x), z a1, output ptr ring t2, count-- copy a0, updates load v0; ours offset v1, cfe count copy v0, y a0, rotated_y a2 (uopt_trace bits 81/87/100/40). Adding source/output/x locals (any statement order, 10 variants) grows the frame to 0xA0 (only 3 words exist below neighbors[]): full 79-84. Next: fit source/output/x into the existing 10 words between pairs and neighbors (replace angle/scale/offset-style locals) with ord1.
void func_1511B7D4(Game1483E0RotateMesh *mesh) {
    u8 *pairs;
    s32 count;
    s32 dx;
    s32 dy;
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 scale;
    s32 y;
    s32 offset;
    s32 rotated_y;
    Game1483E0RotateMesh *neighbors[2];
    s16 z;

    count = 0;
    if (mesh->flags == 0) {
        pairs = D_800A2F71;
        count = D_800A2F70;
        neighbors[0] = (Game1483E0RotateMesh *)((u8 *)mesh - 0xA0);
        neighbors[1] = (Game1483E0RotateMesh *)((u8 *)mesh - 0x140);
    }
    if (mesh->previous[0] != neighbors[0]->angle || mesh->previous[1] != neighbors[1]->angle) {
        mesh->previous[0] = neighbors[0]->angle;
        mesh->updates = 2;
        mesh->previous[1] = neighbors[1]->angle;
    }
    if (mesh->updates != 0) {
        mesh->updates--;
        if (count--) {
            scale = D_800A31CC;
            do {
                dx = neighbors[pairs[1]]->x - mesh->x;
                angle = -neighbors[pairs[1]]->angle * scale;
                dy = neighbors[pairs[1]]->y - mesh->y;
                sine = func_15047D60(angle);
                cosine = func_15047C00(angle);
                offset = pairs[0] * 0x10;
                y = ((Game1483E0RotateVertex *)((u8 *)mesh->source + offset))->y - dy;
                z = ((Game1483E0RotateVertex *)((u8 *)mesh->source + offset))->z + mesh->z;
                rotated_y = (s32)(y * cosine - (((Game1483E0RotateVertex *)((u8 *)mesh->source + offset))->x - dx) * sine) + dy + mesh->y;
                ((Game1483E0RotateVertex *)((u8 *)mesh->buffers[drawBufferIndex] + offset))->x = (s32)(y * sine + (((Game1483E0RotateVertex *)((u8 *)mesh->source + offset))->x - dx) * cosine) + dx + mesh->x;
                pairs += 2;
                mesh->buffers[drawBufferIndex][pairs[-2]].y = rotated_y;
                mesh->buffers[drawBufferIndex][pairs[-2]].z = z;
            } while (count--);
        }
    }
}

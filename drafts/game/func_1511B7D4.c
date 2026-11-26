// func_1511B7D4 (src/game/game_1483E0.c): stage 4: full=62 text=60 reloc=2 shape=28; frame/callee-saved match (0x90, s0-s6, fs0-fs2). Keys: pairs is the FIRST local and assigned only inside 'if (flags == 0)' (uninit on the other path => uopt splits it: la s4 hoisted, sw s4,0x8C, lw s4 after join); exactly 10 words between pairs and neighbors[2] (neighbors at 0x5C); count-- post-decrement cfe temps give the 'or a0,s5,zero' copies; scale must be a named f32 (D_800A31CC not hoisted otherwise). Remaining: loop tail regalloc/order (target offset a2, source a0, y/x ints v1/v0, z a1, output ptr in ring t2 computed early; tmp in a0 and updates CSE in v0).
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
                ((Game1483E0RotateVertex *)((u8 *)mesh->buffers[D_800BE9C0] + offset))->x = (s32)(y * sine + (((Game1483E0RotateVertex *)((u8 *)mesh->source + offset))->x - dx) * cosine) + dx + mesh->x;
                pairs += 2;
                mesh->buffers[D_800BE9C0][pairs[-2]].y = rotated_y;
                mesh->buffers[D_800BE9C0][pairs[-2]].z = z;
            } while (count--);
        }
    }
}

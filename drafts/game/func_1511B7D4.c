// func_1511B7D4 (src/game/game_1483E0.c): stage 4: full=62 text=60 reloc=2 shape=28 (D4B draft, unchanged by D8AS). Frame facts from the target: pairs is the first local (home 0x8C, stored in the flags==0 arm and reloaded at the join), exactly 10 named words between pairs and neighbors[2] (0x5C), 3 words below. Loop diff: offset/src pointer/count-- copy registers (target a2/a0/a0 copy, ours v1/v0/v0) and the out-pointer chain order. Deferred CONKER block stripped from the copy (content = CURRENT 3548 candidate in git ff8414cb). Not re-attempted this pass beyond scoring (budget went to the three closer functions).
typedef struct Game1483E0RotateVertex {
    s16 x, y, z;
    u8 pad06[0xA];
} Game1483E0RotateVertex;

typedef struct Game1483E0RotateMesh {
    u8 pad00[8];
    f32 angle;
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0xA];
    Game1483E0RotateVertex *buffers[2];
    Game1483E0RotateVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    s32 updates;
    f32 previous[2];
} Game1483E0RotateMesh;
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

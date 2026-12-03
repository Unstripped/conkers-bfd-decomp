// func_1511B7D4 (src/game/game_1483E0.c): stage 4: full=60 text=58 reloc=2 shape=27 (D8BE, base ffea265c; was 62). Loop rewritten as y = src->y; x = src->x; y -= dy; x -= dx; (split statements give the target's 'lh v1,2(a0); subu v1,v1,s2' load-into-candidate shape; z/rotated_y/out as before). uopt_trace -l5: x, src (mesh->source + pairs[0]*16) and y are all single-block candidates with adjsave 40 and colour in candidate-index order (x v0, src v1, y a0); the target needs x v0, y v1, src a0, z a1, offset a2, then the count-- cfe temp (M -60) a0 / updates load v0 - i.e. y must outrank src (higher savings or lower index). Nested/comma assignments and statement permutations (24 orders) do not reorder them. Deferred CONKER block stripped from the copy (content = git ffea265c).
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u8 D_800A2F70;
extern u8 D_800A2F71[];
extern f32 D_800A31CC;
extern u8 drawBufferIndex;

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
    s32 x;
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
                x = ((Game1483E0RotateVertex *)((u8 *)mesh->source + pairs[0] * 0x10))->x;
                z = ((Game1483E0RotateVertex *)((u8 *)mesh->source + pairs[0] * 0x10))->z + mesh->z;
                y = ((Game1483E0RotateVertex *)((u8 *)mesh->source + pairs[0] * 0x10))->y;
                x -= dx;
                y -= dy;
                rotated_y = (s32)(y * cosine - x * sine) + dy + mesh->y;
                ((Game1483E0RotateVertex *)((u8 *)mesh->buffers[drawBufferIndex] + pairs[0] * 0x10))->x = (s32)(y * sine + x * cosine) + dx + mesh->x;
                pairs += 2;
                mesh->buffers[drawBufferIndex][pairs[-2]].y = rotated_y;
                mesh->buffers[drawBufferIndex][pairs[-2]].z = z;
            } while (count--);
        }
    }
}

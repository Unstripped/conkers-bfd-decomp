// func_1511B7D4 (src/game/game_1483E0.c): stage 6: full=2 text=0 reloc=2 shape=2; TEXT MATCH (D10H, base 95d309d3), only reloc = owned literal 0.017453292f (D_800A31CC, needs rodata placement). Inputs reused as rotated outputs (x = (s32)(y*sin + x*cos); y = rotated; x += dx; y += dy; x += mesh->x; ...) raise x/y above the src CSE (Q0556 cut); s32 z; in-loop literal hoisted with the loop line (as1 order lui/addiu la before lwc1); one unused pad word.
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u8 D_800A2F70;
extern u8 D_800A2F71[];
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
    s32 pad;
    s32 y;
    s32 x;
    s32 rotated_y;
    Game1483E0RotateMesh *neighbors[2];
    s32 z;

    count = 0;
    if (mesh->flags == 0) {
        pairs = D_800A2F71;
        count = D_800A2F70;
        neighbors[0] = (Game1483E0RotateMesh *)((u8 *)mesh - 0xA0);
        neighbors[1] = (Game1483E0RotateMesh *)((u8 *)mesh - 0x140);
    }
    if (mesh->previous[0] != neighbors[0]->angle || mesh->previous[1] != neighbors[1]->angle) {
        mesh->previous[0] = neighbors[0]->angle;
        mesh->previous[1] = neighbors[1]->angle;
        mesh->updates = 2;
    }
    if (mesh->updates != 0) {
        mesh->updates--;
        while (count--) {
            dx = neighbors[pairs[1]]->x - mesh->x;
            angle = -neighbors[pairs[1]]->angle * 0.017453292f;
            dy = neighbors[pairs[1]]->y - mesh->y;
            sine = func_15047D60(angle);
            cosine = func_15047C00(angle);
            x = mesh->source[pairs[0]].x;
            y = mesh->source[pairs[0]].y;
            z = mesh->source[pairs[0]].z;
            x -= dx;
            y -= dy;
            rotated_y = (s32)(y * cosine - x * sine);
            x = (s32)(y * sine + x * cosine);
            y = rotated_y;
            x += dx;
            y += dy;
            x += mesh->x;
            y += mesh->y;
            z += mesh->z;
            mesh->buffers[drawBufferIndex][pairs[0]].x = x;
            mesh->buffers[drawBufferIndex][pairs[0]].y = y;
            mesh->buffers[drawBufferIndex][pairs[0]].z = z;
            pairs += 2;
        }
    }
}

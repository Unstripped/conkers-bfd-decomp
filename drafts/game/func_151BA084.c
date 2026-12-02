// func_151BA084 (src/game/game_1E73B0.c): stage 5: full=87 text=85 reloc=2 shape=17 (reloc = literal 2.002f = D_800AA7B8 kept in fs0 across loop calls). Frame 0x150 matches. Remaining: ugen ring one-off from the start (target burns t8 between lw arg0 and lw 0x50(arg0): an un-CSEd second arg0 load), as1: camera[3..15] stores before the matrixTransformPoint arg setup, view.x/y stores sunk to loop entry, loop-end sh not in bne delay slot (as1probe scan: label at records 176/230). Else branch needs pointer locals to D_800CC5E8/EC (=actors[0]+0x318/0x31C, Q2041) to keep ugen-cached t7/t9; f32 x,y,z locals for vertex coords (fv0/fv1/fa0).
typedef struct D8TBillboardVertex {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 color[4];
} D8TBillboardVertex;

typedef struct D8TBillboardSlot {
    u8 *owner;
    u8 id;
} D8TBillboardSlot;

typedef struct D8TBillboard {
    u8 pad00[0x50];
    s32 slotOffset;
    u8 pad54[4];
    D8TBillboardVertex *vertices[2][4];
    u8 matrices[2][0x40];
} D8TBillboard;

s32 func_151BA084(D8TBillboard *arg0, s16 arg1) {
    D8TBillboardSlot *slot;
    u8 *owner;
    u8 *matrices;
    f32 matrix[16];
    s32 i;
    f32 camera[16];
    f32 offsetX;
    f32 offsetY;
    Vec3f view;
    Vec3f world;
    f32 x;
    f32 y;
    f32 z;
    D8TBillboardVertex *vertex;
    Vec3f pointWorld;
    Vec3f pointView;

    slot = (D8TBillboardSlot *)((u8 *)arg0 + arg0->slotOffset + 0xF8);
    owner = slot->owner;
    if (*(s32 *)owner == 0 || slot->id != owner[0x3B]) {
        effectNodeDestroy(arg0);
    }
    matrices = *(u8 **)(owner + 0x1D4);
    if (matrices == NULL) {
        return 0;
    }
    if ((owner[0x74] & 0xF) == 0xF) {
        return 0;
    }
    if (multiplayerActive) {
        if (*(u8 **)(owner + 0x318) != NULL && *(u8 **)(owner + 0x31C) != NULL &&
            (*(u8 **)(owner + 0x31C))[0x197] != 0 && arg1 == (*(u8 **)(owner + 0x318))[0x23D]) {
            return 0;
        }
    } else {
        u8 **view = (u8 **)&D_800CC5E8;
        u8 **player = (u8 **)&D_800CC5EC;

        if (*view != NULL && *player != NULL && (*player)[0x197] != 0 && arg1 == (*view)[0x23D]) {
            return 0;
        }
    }
    if (matricesAreFixedPoint) {
        func_151EFEB8(matrix, (s32)(matrices + 0x40));
    } else {
        func_10022EC0(matrix, matrices + 0x40, 0x40);
    }
    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = 0.0f;
    matrix[15] = 1.0f;
    func_150A7790(matrix, (s32)arg0->matrices[drawBufferIndex]);
    func_10022EC0(camera, &viewProjectionMatrix[arg1 << 6], 0x40);
    camera[3] = 0.0f;
    camera[7] = 0.0f;
    camera[11] = 0.0f;
    camera[15] = 1.0f;
    matrixTransformPoint(matrix, 0.0f, 67.0f, 159.0f, &world.x, &world.y, &world.z);
    matrixTransformPoint(camera, world.x, world.y, world.z, &view.x, &view.y, &view.z);
    view.x *= 2.002f;
    view.y *= 2.002f;
    offsetX = (s32)(view.x * 0.0009765625f) * 1024.0f;
    offsetY = (s32)(view.y * 0.0009765625f) * 1024.0f;
    for (i = 0; i < 20; i++) {
        vertex = &arg0->vertices[drawBufferIndex][arg1][i];
        x = vertex->x;
        y = vertex->y;
        z = vertex->z;
        matrixTransformPoint(matrix, x, y, z, &pointWorld.x, &pointWorld.y, &pointWorld.z);
        matrixTransformPoint(camera, pointWorld.x, pointWorld.y, pointWorld.z, &pointView.x, &pointView.y, &pointView.z);
        pointView.x *= 2.002f;
        pointView.y *= 2.002f;
        vertex->s = pointView.x - offsetX;
        vertex->t = pointView.y - offsetY;
    }
    return 1;
}

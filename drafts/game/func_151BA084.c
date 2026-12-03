// func_151BA084 (src/game/game_1E73B0.c): stage 5 (D8W, base 86c885f0): this draft full=4 text=2 reloc=2 shape=3 (reduced TU) but holds FAKE 'volatile arg0' (+1 insn: as1 keeps the volatile reload) and three storage-less block-extern scopes (LAYOUT: as1 barriers); without volatile full=75 (ring off by one). Literal 2.002f = D_800AA7B8. Derived rules: (1) the target's burned t8 before 'lw t9,0x50(t7)' is a second ugen 'lw t8,0x150(sp)' of arg0 that as1 deleted: uopt emits both 'lod arg0' but marks arg0 'vreg' (uncoloured candidate), and ugen reuses the first load for vreg variables within a block; volatile drops the vreg (ring then matches everywhere) but as1 keeps volatile loads. Not fixed by: dead &arg0 escapes, *(T**)&arg0, K&R, initialiser declarations, typedef scope before the statement, operand orders. Need: C that makes arg0 a non-candidate without volatile. (2) as1 barriers matching the target: a scope around the first matrixTransformPoint call (camera stores stay before the arg setup), a scope enclosing the whole for loop (.bgnb before i=0 keeps the sunk view.x/y stores at the preheader end), and a storage-less declaration at the top of the loop body (.endb before i++ keeps the last sh out of the bne delay slot). Block locals would move frame words to the bottom, so the scopes declare only 'extern void matrixTransformPoint(...)'.
typedef struct D8WBillboardVertex {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 color[4];
} D8WBillboardVertex;

typedef struct D8WBillboardSlot {
    u8 *owner;
    u8 id;
} D8WBillboardSlot;

typedef struct D8WBillboard {
    u8 pad00[0x50];
    s32 slotOffset;
    u8 pad54[4];
    D8WBillboardVertex *vertices[2][4];
    u8 matrices[2][0x40];
} D8WBillboard;

s32 func_151BA084(D8WBillboard *volatile arg0, s16 arg1) {
    D8WBillboardSlot *slot;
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
    D8WBillboardVertex *vertex;
    Vec3f pointWorld;
    Vec3f pointView;

    slot = (D8WBillboardSlot *)((u8 *)arg0 + arg0->slotOffset + 0xF8);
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
    {
        extern void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

        matrixTransformPoint(matrix, 0.0f, 67.0f, 159.0f, &world.x, &world.y, &world.z);
    }
    matrixTransformPoint(camera, world.x, world.y, world.z, &view.x, &view.y, &view.z);
    view.x *= 2.002f;
    view.y *= 2.002f;
    offsetX = (s32)(view.x * 0.0009765625f) * 1024.0f;
    offsetY = (s32)(view.y * 0.0009765625f) * 1024.0f;
    {
        extern void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

        for (i = 0; i < 20; i++) {
            extern void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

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
    }
    return 1;
}

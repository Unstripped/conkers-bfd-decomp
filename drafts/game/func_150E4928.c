// func_150E4928 (src/game/game_111670.c): stage 2: full=125 text=123 reloc=2 shape=56 (Conker candidate: full=172); frame 0x130 vs 0x120, extra s8; inner loop shape matched with 'while (hits--) { record = &groundHits[hits*0x10]; ... }' (counter a1 vs a3); still missing the loop-exit home stores sw s2,0x100/s6,0xFC/s7,0xF4, x/z 'addu t2,s6,t1' operand order (both source orders give rem*2 first), material kept in memory 0xEC in target (ours s4), groundHits vs D_800D3300 reloc name (same address). Notes .scratch/D6O/notes.md
typedef struct GameE4928State {
    u8 pad00[0x10];
    s16 x;
    u8 pad12[2];
    s16 z;
    u8 pad16[0xA];
    u8 *buffers[2];
    u8 pad28[0x18];
    s32 material;
    s32 *materials;
    u8 pad48[8];
    u16 radius;
    u8 pad52[6];
    u16 firstSurface;
} GameE4928State;

typedef struct GameE4928Vertex {
    s16 x, y, z;
    u8 other[10];
} GameE4928Vertex;

s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1510F800(s32);
s32 func_151EF610(void);
void func_1511490C(void *, void *);
extern f32 D_800A1128;
extern u8 drawBufferIndex;
extern u8 groundHits[];
extern s32 placedObjectCount, placedObjects;

void func_150E4928(GameE4928State *arg0) {
    s16 selectedIndex;
    s32 attempts;
    volatile s32 queryState;
    s32 bestHeight;
    GameE4928Vertex *vertices[3];
    u32 *selected;
    s32 x;
    s32 hits;
    s32 z;
    s32 previous;
    s32 material;
    u8 *record;
    GameE4928Vertex transformed[3];
    f32 outX;
    f32 outY;
    f32 outZ;
    f32 matrix[16];
    GameE4928Vertex **vertex;
    GameE4928Vertex *output;
    f32 height;

    height = D_800A1128;
    hits = (s32)((u32)arg0 - (u32)placedObjects) / 160;
    attempts = 5;
    if (hits < placedObjectCount && hits >= 0) {
        selectedIndex = hits;
        queryState = 0;
        func_1510F800(2);
        func_150A44F0(1, &selectedIndex, 0);
        do {
            x = arg0->x;
            z = arg0->z;
            if (arg0->radius != 0) {
                x = x + (func_151EF610() % arg0->radius) * 2 - arg0->radius;
                z = z + (func_151EF610() % arg0->radius) * 2 - arg0->radius;
            }
            hits = func_150A43E0(x, z, 1, &selectedIndex);
            if (hits != 0) {
                bestHeight = -0x800000;
                attempts = 0;
                while (hits--) {
                    record = &groundHits[hits * 0x10];
                    if (bestHeight < *(s32 *)record) {
                        bestHeight = *(s32 *)record;
                        selected = *(u32 **)(record + 4);
                        height = bestHeight * 0.00390625f;
                    }
                }
                hits = 1;
            } else {
                attempts--;
            }
        } while (attempts != 0);
        if (hits != 0) {
            if (arg0->materials != NULL) {
                material = *(arg0->materials + ((s32)((u32)selected - (u32)D_800DBE3C) / 12) - arg0->firstSurface);
            } else {
                material = arg0->material;
            }
            func_1511490C(matrix, arg0);
            if (selected != NULL) {
                vertex = vertices;
                output = transformed;
                vertices[0] = (GameE4928Vertex *)(selected[0] + (u32)arg0->buffers[drawBufferIndex]);
                vertices[1] = (GameE4928Vertex *)(selected[1] + (u32)arg0->buffers[drawBufferIndex]);
                vertices[2] = (GameE4928Vertex *)(selected[2] + (u32)arg0->buffers[drawBufferIndex]);
                do {
                    matrixTransformPoint(matrix, (*vertex)->x, (*vertex)->y, (*vertex)->z, &outX, &outY, &outZ);
                    vertex++;
                    output->x = outX;
                    output->y = outY;
                    vertex[-1] = output;
                    output++;
                    output[-1].z = outZ;
                } while (output != &transformed[3]);
                selected = (u32 *)vertices;
            }
            func_150E4550(x, height, z, 1, func_1510F8CC(material), (s32)selected, 0);
        }
    }
}

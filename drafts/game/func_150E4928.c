// func_150E4928 (src/game/game_111670.c): stage 3: full=98 text=96 reloc=2 shape=38 (frame 0x128 vs 0x120, no s8; 247 vs 250 lines). D8BV (base c1ad25a8): derived (uopt_trace -l5/-l6): the transform-loop stack-address constants (outX/outY/outZ/end) are 2-block ranges {loop top, latch} with 10 savings -> 5.0; material = 3 refs over 10 blocks (compute_save length 4) -> 5.25; x/z = 30 blocks (length 9) -> 5.125, so material/x/z take fresh s4-s6 first and the constants overflow to s7/s8 (frame 0x130). Four no-code labels before func_1511490C (n=14, length 5) drop material below 5.0 but it then takes fresh s8 (112): the target's material must fail the colour cost check (adjsave*len <= best) or be memory-only. 'volatile s32 material' (FAKE, this draft) reproduces the memory home 0xEC and removes s8 (123->98). Remaining: target colours &selectedIndex (s5) and 0xFF800000 (s4) BEFORE x/z (s6/s7) although their adjsave is 2.0 here, and x/z/selected are split (sw s2/s6/s7 at the attempts-loop exit = split-piece exits); hits a3 vs a1; frame +8 (locals previous/pad/i words). Material arm: '(materials + idx)[-first]' gives negu+addu (target: sll then negu, then addu); plain '- first' gives subu. Variants: .scratch/D8BV/v/e*.c, m*.c
void collisionSelectSet(s32);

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
    volatile s32 material; // FAKE: target keeps material in memory (0xEC); a plain local takes a fresh s-register before the transform-loop address constants
    u8 *record;
    GameE4928Vertex transformed[3];
    f32 outX;
    f32 outY;
    f32 outZ;
    f32 matrix[16];
    s32 i;
    s32 pad;
    f32 height;

    height = D_800A1128;
    hits = (s32)((u32)arg0 - (u32)placedObjects) / 160;
    attempts = 5;
    if (hits < placedObjectCount && hits >= 0) {
        selectedIndex = hits;
        queryState = 0;
        collisionSelectSet(2);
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
                material = (arg0->materials + ((s32)((u32)selected - (u32)collisionTriangles) / 12))[-arg0->firstSurface];
            } else {
                material = arg0->material;
            }
            func_1511490C(matrix, arg0);
            if (selected != NULL) {
                vertices[0] = (GameE4928Vertex *)(selected[0] + (u32)arg0->buffers[drawBufferIndex]);
                vertices[1] = (GameE4928Vertex *)(selected[1] + (u32)arg0->buffers[drawBufferIndex]);
                vertices[2] = (GameE4928Vertex *)(selected[2] + (u32)arg0->buffers[drawBufferIndex]);
                for (i = 0; i < 3; i++) {
                    matrixTransformPoint(matrix, vertices[i]->x, vertices[i]->y, vertices[i]->z, &outX, &outY, &outZ);
                    transformed[i].x = outX;
                    transformed[i].y = outY;
                    transformed[i].z = outZ;
                    vertices[i] = &transformed[i];
                }
                selected = (u32 *)vertices;
            }
            func_150E4550(x, height, z, 1, func_1510F8CC(material), (s32)selected, 0);
        }
    }
}

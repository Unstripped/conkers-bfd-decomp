#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_128790.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150FB324
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */


s32 func_150FB2E0(void *arg0) {
    func_150FB240((u8 *) arg0 + 0x2E, *(s16 *)((u8 *) arg0 + 0x22), *(s16 *)((u8 *) arg0 + 0x70), *(s16 *)((u8 *) arg0 + 0x26), *(s16 *)((u8 *) arg0 + 0x28));
    return 1;
}

void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void func_151D4408(Vec3f *, Vec3f *, s32, void *, f32, u8, s32);
extern Vec3f D_800A1D30;
extern Vec3f D_800A1D3C;
extern Vec3f D_800A1D48;
extern Vec3f D_800A1D54;

void func_150FB324(u8 *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    Vec3f origin;
    Vec3f delta;
    s32 matrix;
    s32 pad;
    Vec3f sourceA;
    Vec3f sourceB;
    Vec3f sourceC;
    Vec3f sourceD;
    f32 *sources[3];
    f32 *destinations[3];

    sourceA = D_800A1D30;
    sourceB = D_800A1D3C;
    sourceC = D_800A1D48;
    sourceD = D_800A1D54;
    if (*(s32 *)(arg0 + 0x1D4) == 0) {
        return;
    }
    sources[0] = &sourceA.x;
    sources[1] = &sourceC.x;
    sources[2] = &sourceD.x;
    destinations[0] = &position.x;
    destinations[1] = &origin.x;
    destinations[2] = &delta.x;
    matrix = *(s32 *)(arg0 + 0x1D4) + 0x380;
    matrixTransformOffsets(sources, destinations, matrix, 3);
    delta.x -= origin.x;
    delta.y -= origin.y;
    delta.z -= origin.z;
    {
        void func_150FEC28(void *, s32, void *, void *, void *, s32, s32);

        func_150FEC28(arg0, 0xE, &sourceA, &sourceB, &position, arg1, arg2);
    }
    func_151D4408(&origin, &delta, matrix, arg0, 1.0f, arg1, arg2);
}

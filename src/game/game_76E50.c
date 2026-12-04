#include "types.h"

/*
 * Reviewed source unit: src/game/game_76E50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - matrixInverseAffine
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D8BJMtx {
    f32 xx, xy, xz, xw;
    f32 yx, yy, yz, yw;
    f32 zx, zy, zz, zw;
    f32 wx, wy, wz, ww;
} D8BJMtx;

void matrixInverseAffine(D8BJMtx *input, D8BJMtx *output) {
    f32 reciprocal;

    reciprocal = input->xx * input->yy * input->zz;
    reciprocal += input->xy * input->yz * input->zx;
    reciprocal += input->xz * input->yx * input->zy;
    reciprocal -= input->xz * input->yy * input->zx;
    reciprocal -= input->xy * input->yx * input->zz;
    reciprocal -= input->xx * input->yz * input->zy;
    reciprocal = 1.0f / reciprocal;
    output->xx = (input->yy * input->zz - input->zy * input->yz) * reciprocal;
    output->yx = (input->yz * input->zx - input->zz * input->yx) * reciprocal;
    output->zx = (input->yx * input->zy - input->zx * input->yy) * reciprocal;
    output->xy = (input->xz * input->zy - input->zz * input->xy) * reciprocal;
    output->yy = (input->xx * input->zz - input->zx * input->xz) * reciprocal;
    output->zy = (input->xy * input->zx - input->zy * input->xx) * reciprocal;
    output->xz = (input->xy * input->yz - input->yy * input->xz) * reciprocal;
    output->yz = (input->xz * input->yx - input->yz * input->xx) * reciprocal;
    output->zz = (input->xx * input->yy - input->yx * input->xy) * reciprocal;
    output->wx = -(output->zx * input->wz + (input->wx * output->xx + input->wy * output->yx));
    output->wy = -(output->zy * input->wz + (input->wx * output->xy + input->wy * output->yy));
    output->wz = -(output->zz * input->wz + (input->wx * output->xz + input->wy * output->yz));
    output->ww = 1.0f;
    output->xw = 0.0f;
    output->yw = 0.0f;
    output->zw = 0.0f;
}

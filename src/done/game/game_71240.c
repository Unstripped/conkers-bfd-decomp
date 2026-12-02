#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_71240.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* Call context: func_150A7790: unique active declaration in the allowed source */
/* Call context: func_150A8050: unique active declaration in the allowed source */
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

void func_15043D90(s32 dest, f32 angleX, f32 angleY, f32 angleZ, f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    func_150A8050(mf, angleX, angleY, angleZ);
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
    mf[0][0] *= scaleX;
    mf[0][1] *= scaleX;
    mf[0][2] *= scaleX;
    mf[1][0] *= scaleY;
    mf[1][1] *= scaleY;
    mf[1][2] *= scaleY;
    mf[2][0] *= scaleZ;
    mf[2][1] *= scaleZ;
    mf[2][2] *= scaleZ;
    func_150A7790(mf, dest);
}

void func_15043E68(s32 dest, f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    func_150A8050(mf, angleX, angleY, angleZ);
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
    func_150A7790(mf, dest);
}

void func_15043EC8(f32 mf[4][4], f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
    mf[0][0] *= scaleX;
    mf[0][1] *= scaleX;
    mf[0][2] *= scaleX;
    mf[1][0] *= scaleY;
    mf[1][1] *= scaleY;
    mf[1][2] *= scaleY;
    mf[2][0] *= scaleZ;
    mf[2][1] *= scaleZ;
    mf[2][2] *= scaleZ;
}
void func_150A9B0C(void *, f32, f32, f32, f32, f32, f32);

void func_15043F6C(f32 mf[4][4], f32 arg1, f32 arg2, f32 arg3,
                   f32 arg4, f32 arg5, f32 arg6, f32 x, f32 y, f32 z) {
    func_150A9B0C(mf, arg1, arg2, arg3, arg4, arg5, arg6);
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
}

typedef struct Game71240TransformSource {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1[0x1A];
    s16 dx;
    s16 dy;
    s16 dz;
} Game71240TransformSource;

void func_15043FF0(Vec3f *out, Game71240TransformSource *src) {
    out->x = (f32)src->x;
    out->y = (f32)src->y;
    out->z = (f32)src->z;
    out->x = out->x + ((f32)src->dx * 0.000015258789f);
    out->y = out->y + ((f32)src->dy * 0.000015258789f);
    out->z = out->z + ((f32)src->dz * 0.000015258789f);
}
f32 func_10026530(f32);

void func_150440A0(f32 mf[4][4], f32 eyeX, f32 eyeY, f32 eyeZ,
                   f32 atX, f32 atY, f32 atZ, f32 upX, f32 upY, f32 upZ) {
    f32 x;
    f32 y;
    f32 z;
    f32 side_x;
    f32 side_y;
    f32 side_z;
    f32 inv_len;

    x = atX - eyeX;
    y = atY - eyeY;
    z = atZ - eyeZ;
    inv_len = -1.0f / func_10026530((x * x) + (y * y) + (z * z));
    x *= inv_len;
    y *= inv_len;
    z *= inv_len;
    side_x = (upY * z) - (upZ * y);
    side_y = (upZ * x) - (upX * z);
    side_z = (upX * y) - (upY * x);
    inv_len = 1.0f / func_10026530((side_x * side_x) +
                                   (side_y * side_y) +
                                   (side_z * side_z));
    side_x *= inv_len;
    side_y *= inv_len;
    side_z *= inv_len;
    upX = (y * side_z) - (z * side_y);
    upY = (z * side_x) - (x * side_z);
    upZ = (x * side_y) - (y * side_x);
    inv_len = 1.0f / func_10026530((upX * upX) + (upY * upY) + (upZ * upZ));
    upX *= inv_len;
    upY *= inv_len;
    upZ *= inv_len;
    mf[0][0] = side_x;
    mf[1][0] = upX;
    mf[2][0] = x;
    mf[3][0] = eyeX;
    mf[0][1] = side_y;
    mf[1][1] = upY;
    mf[2][1] = y;
    mf[3][1] = eyeY;
    mf[0][2] = side_z;
    mf[1][2] = upZ;
    mf[2][2] = z;
    mf[3][2] = eyeZ;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
}

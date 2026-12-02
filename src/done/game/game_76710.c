#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_76710.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

typedef struct Game76710CallArgs {
    Vec3f vertices[3];
} Game76710CallArgs;

s32 func_150AAD98(Game76710CallArgs);

s32 func_15049260(Game76710CallArgs arg0) {
    return func_150AAD98(arg0);
}
extern f32 D_80099080;







extern f32 D_800CC220;
extern f32 D_800CC224;
extern f32 D_800CC228;
extern f32 D_800CC22C;
extern f32 D_800CC230;
extern f32 D_800CC234;
extern f32 D_800CC238;
extern f32 D_800CC23C;
void func_150492CC(f32 arg0, f32 arg1, f32 arg2) {
    D_800CC220 = arg0;
    D_800CC224 = arg1;
    D_800CC228 = arg2;
    D_800CC22C = arg0 / (1.0f + 1.0f);
    D_800CC230 = arg1 / (1.0f + 1.0f);
    D_800CC234 = arg2 / (1.0f + 1.0f);
    if (arg0 == 0.0f) {
        arg0 = D_80099080;
    }
    D_800CC238 = arg1 / arg0;
    D_800CC23C = arg2 / arg0;
}
extern f32 trianglePlaneNormalX;
extern f32 trianglePlaneNormalY;
extern f32 trianglePlaneNormalZ;
extern f32 trianglePlaneOffset;

void func_15049350(Game76710CallArgs triangle) {
    f32 dx1;
    f32 dy1;
    f32 dz1;
    f32 dx2;
    f32 dy2;
    f32 dz2;
    f32 nx;
    f32 ny;
    f32 nz;

    dx1 = triangle.vertices[0].x - triangle.vertices[1].x;
    dy1 = triangle.vertices[0].y - triangle.vertices[1].y;
    dz1 = triangle.vertices[0].z - triangle.vertices[1].z;
    dx2 = triangle.vertices[0].x - triangle.vertices[2].x;
    dy2 = triangle.vertices[0].y - triangle.vertices[2].y;
    dz2 = triangle.vertices[0].z - triangle.vertices[2].z;
    nx = (dy1 * dz2) - (dz1 * dy2);
    ny = (-dx1 * dz2) + (dz1 * dx2);
    nz = (dx1 * dy2) - (dy1 * dx2);
    trianglePlaneNormalX = nx;
    trianglePlaneNormalY = ny;
    trianglePlaneNormalZ = nz;
    trianglePlaneOffset = (nx * triangle.vertices[0].x) + (ny * triangle.vertices[0].y) + (nz * triangle.vertices[0].z);
}

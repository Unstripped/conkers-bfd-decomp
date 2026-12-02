#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_75FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15048C30
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void decomposeMatrix(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150A7A48(void *, void *, void *);
void func_150A7BC0(void *);
void func_150A8050(void *, f32, f32, f32);

void matrixInverseRigid(u8 *matrix, void *inverse) {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    f32 rotX[4][4];
    f32 rotY[4][4];
    f32 rotZ[4][4];
    f32 translate[4][4];
    f32 translateRotZ[4][4];
    f32 translateRotZY[4][4];

    decomposeMatrix(matrix, (s32)&posX, (s32)&posY, (s32)&posZ, (s32)&angleX, (s32)&angleY, (s32)&angleZ,
                    (s32)&scaleX, (s32)&scaleY, (s32)&scaleZ);
    func_150A7BC0(translate);
    translate[3][0] = -posX;
    translate[3][1] = -posY;
    translate[3][2] = -posZ;
    func_150A8050(rotX, -angleX, 0.0f, 0.0f);
    func_150A8050(rotY, 0.0f, -angleY, 0.0f);
    func_150A8050(rotZ, 0.0f, 0.0f, -angleZ);
    func_150A7A48(translate, rotZ, translateRotZ);
    func_150A7A48(translateRotZ, rotY, translateRotZY);
    func_150A7A48(translateRotZY, rotX, inverse);
}
extern f32 D_80099020[];
extern f32 D_80099038[];
extern f32 D_8009904C[];
extern f32 D_8009905C[];
extern f32 D_80085FD0;
extern f32 D_80085FD4;
extern f32 D_80085FD8;
extern f32 D_80085FDC;
extern f32 D_80085FE0;
extern f32 D_80085FE4;
extern f32 D_80085FE8;
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

f32 func_15048C30(f32 x) {
    s32 word;
    s32 exponent;
    f32 square;
    f32 numerator;
    f32 denominator;
    f32 reduced;
    f32 root;
    f32 correction;

    word = *(s32 *)&x;
    exponent = (word >> 23) & 0xFF;
    if (exponent < 126) {
        if (exponent >= 99) {
            square = x * x;
            numerator = (((D_80099020[5] * square + D_80099020[4]) * square + D_80099020[3]) * square + D_80099020[2]) * square +
                D_80099020[1];
            denominator = (((square + D_80099038[3]) * square + D_80099038[2]) * square + D_80099038[1]) * square +
                D_80099038[0];
            return ((square * numerator) * x) / denominator + x;
        }
        return x;
    }
    if (exponent < 127) {
        square = fabsf(x);
        if (square < D_80085FE8) {
            square = x * x;
            reduced = (square + square) - D_80085FD0;
            square = reduced * reduced;
            numerator = (((D_80099020[5] * square + D_80099020[4]) * square + D_80099020[3]) * square + D_80099020[2]) * square +
                D_80099020[1];
            denominator = (((square + D_80099038[3]) * square + D_80099038[2]) * square + D_80099038[1]) * square +
                D_80099038[0];
            if (word > 0) {
                correction = ((square * numerator) * reduced) / denominator + reduced;
                return 0.5f * correction + D_80085FD8;
            }
            correction = ((square * numerator) * reduced) / denominator + reduced;
            return D_80085FE0 - 0.5f * correction;
        }
        reduced = (D_80085FD0 - square) * 0.5f;
        root = sqrtf(reduced);
        numerator = (D_8009904C[3] * reduced + D_8009904C[2]) * reduced + D_8009904C[1];
        denominator = ((reduced + D_8009905C[2]) * reduced + D_8009905C[1]) * reduced + D_8009905C[0];
        correction = ((reduced * numerator) * root) / denominator + root;
        if (word > 0) {
            return D_80085FDC - (correction + correction);
        }
        return (correction + correction) + D_80085FE4;
    }
    if (x != x) {
        return 0.0f;
    }
    if (x == D_80085FD0) {
        return D_80085FDC;
    }
    if (x == D_80085FD4) {
        return D_80085FE4;
    }
    return 0.0f;
}
void vec3Add(void *arg0, void *arg1, void *arg2) {
    Vec3f *a = arg0;
    Vec3f *b = arg1;
    Vec3f *sum = arg2;

    sum->x = a->x + b->x;
    sum->y = a->y + b->y;
    sum->z = a->z + b->z;
}
void vec3Subtract(void *arg0, void *arg1, void *arg2) {
    Vec3f *a = arg0;
    Vec3f *b = arg1;
    Vec3f *diff = arg2;

    diff->x = a->x - b->x;
    diff->y = a->y - b->y;
    diff->z = a->z - b->z;
}
void vec3Delta(void *arg0, void *arg1, void *arg2) {
    Vec3f *from = arg0;
    Vec3f *to = arg1;
    Vec3f *delta = arg2;

    delta->x = to->x - from->x;
    delta->y = to->y - from->y;
    delta->z = to->z - from->z;
}
f32 func_15048C30(f32);                        /* extern */
extern f32 D_80099070;
extern f32 D_80099074;


f32 func_15048FC8(f32 *v) {
    f32 z;
    f32 length;
    f32 angle;

    z = v[2];
    length = sqrtf((v[0] * v[0]) + (z * z));
    if (length == 0.0f) {
        return 0.0f;
    }
    angle = -v[0] / length; // FAKE: the angle local first holds the cosine argument; a dedicated cosine local moves the angle from $f12 to $f2 after the call
    angle = func_15048C30(angle);
    if (v[2] > 0.0f) {
        angle = 270.0f - (angle * D_80099070);
    } else {
        angle = (angle * D_80099074) + 90.0f;
    }
    angle -= 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

f32 func_15048864(f32, f32);                        /* extern */

s32 func_150490A8(void *arg0) {
    Vec3f *v = arg0;
    f32 x;
    f32 z;
    f32 length;
    s32 angle;

    x = v->x;
    z = v->z;
    length = sqrtf((x * x) + (z * z));
    if (length == 0.0f) {
        return 0;
    }
    length = x / length; // FAKE: the length local reused for the x/length cosine keeps the sqrt result and the call argument in $f12 (a dedicated cosine local puts the length in $f16)
    angle = (s32)func_15048864(length, x);
    if (v->z > 0.0f) {
        if (angle < 0x40) {
            angle = 0x80 - angle;
        } else {
            angle = 0x180 - angle;
        }
    }
    return angle;
}
void vec3Scale(void *arg0, f32 scale, void *arg2) {
    Vec3f *v = arg0;
    Vec3f *out = arg2;

    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}
f32 func_150AD930(Vec3f *);

void vec3Unit(void *arg0, void *arg1) {
    Vec3f *v = arg0;
    Vec3f *out = arg1;
    f32 scale;

    scale = func_150AD930(v);
    if (scale != 0.0f) {
        scale = 1.0f / scale;
    }
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}
void vec3UnitDirection(void *arg0, void *arg1, void *arg2) {
    Vec3f *to = arg1;
    Vec3f *from = arg0;
    Vec3f *dir = arg2;

    dir->x = to->x - from->x;
    dir->y = to->y - from->y;
    dir->z = to->z - from->z;
    vec3Unit(dir, dir);
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_64120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15036CE8
 * - func_15036F34
 * - actorJointPointWithinAngle
 * - func_150379DC
 * - func_150380C0
 * - func_15038620
 * - func_1503A08C
 * - func_1503A678
 * - func_1503A830
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game64120InitBlock {
    f32 first[3];
    f32 second[3];
    u8 pad18[0x18];
    u8 field30[3];
    u8 field33[3];
    u8 field36[3];
    u8 pad39;
    s16 field3A[3];
    s16 field40[3];
    u8 pad46[2];
} Game64120InitBlock;

typedef struct Game64120InitState {
    u8 pad0[0x324];
    Game64120InitBlock *block;
} Game64120InitState;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
extern f32 D_80098250;

typedef struct Game64120OutputBlock {
    u8 pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
} Game64120OutputBlock;

typedef struct Game64120Output {
    u8 pad0[0x40];
    Game64120OutputBlock block;
} Game64120Output;

typedef struct Game64120Record {
    s32 active;
    u8 kind;
    u8 pad5[0xF];
    f32 posX;
    f32 y;
    f32 posZ;
    u8 pad20[0x154];
    f32 x;
    f32 z;
    u8 pad17C[0x28];
    s16 aimX;
    u8 pad1A6[2];
    s16 aimZ;
    s16 aimY;
    u8 pad1AC[0x28];
    Game64120Output *output;
    u8 pad1D8[0x120];
    u16 flags;
    u8 pad2FA[0x2A];
    Game64120InitBlock *block324;
    u8 pad328[4];
} Game64120Record;

extern Game64120Record actors[];

void func_15036C70(Game64120InitState *arg0) {
    f32 value;
    s32 offset;
    Game64120InitBlock *block;

    block = func_10003C40(sizeof(*block), 1, 0, 0);
    arg0->block = block;
    func_100226F0(block, sizeof(*block));
    value = D_80098250;
    offset = 0;
    do {
        *(f32 *)((u8 *)arg0->block + offset) = value;
        *(f32 *)((u8 *)arg0->block + offset + 0xC) = value;
        offset += 4;
    } while (offset != 0xC);
}
void func_150379DC(f32 *, s32, s32, s32, f32, s32, s32);
void func_15038620(s32, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800C35EA[];
extern f32 D_800C3FE8[3];
extern void *currentActor;
extern u8 currentActorIndex;
extern u8 D_800C3FFA;

extern u8 D_800C3FFA;

void func_15036CE8(void) {
    Game64120Record *record;
    s32 first;
    s32 pad[5]; // FAKE: unused words, target slot spacing
    s32 last;
    u8 mode;
    Game64120InitBlock *block;

    record = &actors[currentActorIndex];
    block = record->block324;
    if (block != 0) {
        switch (record->kind) {
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            if (D_800C3FFA == 0) {
                D_800C3FFA = 1;
                return;
            }
            break;
        }
        if (D_800C35EA[0] == 1 && D_800C3FFA == 0) {
            D_800C3FFA = 1;
            return;
        }
        first = 0;
        last = 1;
        switch (D_800C3FFA) {
        case 0:
            mode = 7;
            last = 0;
            first = 1;
            if (*(u16 *)((u8 *)currentActor + 0x2F8) & 0x100) {
                block->field3A[0] = 0x2D;
                block->field40[0] = 0x40;
            } else if (-99999.0f == block->first[0]) {
                D_800C3FFA = 1;
                return;
            }
            break;
        default:
            mode = 0xC;
            break;
        }
        if (D_800C3FFA == 0 && !(*(u16 *)((u8 *)currentActor + 0x2F8) & 0x100)) {
            D_800C3FE8[0] = -99999.0f;
            D_800C3FE8[1] = -99999.0f;
            D_800C3FE8[2] = -99999.0f;
        } else {
            func_150379DC(D_800C3FE8, mode, 0, currentActorIndex, 90.0f, 0xFF, 0);
        }
        func_15038620(mode, 0, D_800C3FE8, currentActorIndex, first, 0,
                       D_800C3FFA, 3, 0, 0, 0, last, 0);
        D_800C3FFA++;
    }
}
void func_1503B708(void *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
extern f32 D_80098360;
extern f32 D_80098628;
typedef struct Game64120Entry {
    u8 data[0x18];
} Game64120Entry;

extern Game64120Entry D_80098068[];
extern u8 multiplayerActive;

void func_15036F34(void) {
    f32 value;
    s32 a;
    s32 c;
    s32 d;
    s32 e;
    s32 b;
    f32 probe;
    f32 yOffset;
    s32 g;
    s32 flags;
    s32 l;
    s32 i;
    s32 h;
    s32 j;
    s32 f;
    s32 n;
    s32 k;

    flags = 0x100;
    n = 1;
    c = 1;
    d = 2;
    e = 3;
    f = 0;
    g = 0;
    h = 0;
    i = 0;
    j = 0;
    k = 0;
    yOffset = 0.0f;
    l = 0;
    probe = D_80098360;
    switch (actors[currentActorIndex].kind) {
    case 130:
        a = 0xC;
        b = 1;
        break;
    case 162:
        a = 4;
        b = 3;
        break;
    case 164:
        a = 4;
        b = 3;
        break;
    case 94:
        a = 4;
        b = 3;
        break;
    case 151:
        a = 4;
        b = 3;
        break;
    case 49:
        a = 5;
        b = 4;
        break;
    case 139:
        a = 0x21;
        b = 0x20;
        break;
    case 135:
    case 181:
        a = 4;
        b = 3;
        break;
    case 134:
        if (D_800C3FFA == 0) {
            a = 4;
            b = 3;
            c = 0xA;
        } else {
            a = 5;
            b = 4;
        }
        break;
    case 153:
        if (D_800C3FFA == 0) {
            a = 4;
            b = 3;
            c = 0xA;
        } else {
            a = 5;
            b = 4;
        }
        break;
    case 17:
        if (D_800C3FFA == 0) {
            a = 4;
            b = 3;
            c = 0xA;
        } else {
            a = 5;
            b = 4;
        }
        break;
    case 20:
        if (D_800C3FFA == 0) {
            a = 4;
            b = 3;
            c = 0xA;
        } else {
            a = 5;
            b = 4;
        }
        break;
    case 121:
        a = 0x1B;
        b = 0x1A;
        break;
    case 33:
        a = 0x19;
        b = 0x18;
        break;
    case 123:
        if (D_800C3FFA == 0) {
            a = 3;
            b = 2;
        } else {
            yOffset = -165.0f;
            d = 0xA;
            c = 7;
            switch (*(u16 *)((u8 *)&actors[currentActorIndex] + 0x84)) {
            case 7:
            case 9:
                h = 1;
                break;
            case 0x14:
                flags = 0x7E;
                yOffset = 0.0f;
                c = 9;
                d = 0xB;
                break;
            default:
                l = 1;
            }
            if (D_800C3FFA == 1) {
                a = 0x16;
                b = 0x16;
                k = 2;
                f = 1;
            } else {
                a = 0x1A;
                b = 0x1A;
                k = 1;
            }
        }
        j = 1;
        break;
    case 124:
        a = 1;
        b = 0;
        h = 1;
        k = 3;
        break;
    case 108:
        a = 0x11;
        b = 0x10;
        break;
    case 52:
        a = 4;
        b = 3;
        break;
    case 118:
        a = 4;
        b = 3;
        break;
    case 105:
        a = 4;
        b = 3;
        break;
    case 138:
        if (multiplayerActive != 0) {
            return;
        }
        a = 4;
        if (*(s32 *)((u8 *)&actors[currentActorIndex] + 0x2E8) == 1) {
            return;
        }
        b = 0;
        yOffset = -100.0f;
        e = 2;
        d = 0xC;
        break;
    case 90:
    case 95:
    case 116:
    case 122:
    case 141:
        a = 3;
        b = 2;
        break;
    case 88:
        a = 4;
        b = 3;
        break;
    case 91:
        a = 4;
        b = 3;
        break;
    case 84:
        a = 0x1D;
        b = 0x1C;
        h = 1;
        break;
    case 41:
        a = 2;
        b = 1;
        break;
    case 75:
        if (D_800C3FFA == 0) {
            a = 0x2B;
            b = 4;
            c = 6;
            n = 0;
            h = 1;
        } else {
            a = 0x2C;
            b = 4;
            h = 1;
        }
        j = 1;
        break;
    case 80:
    case 154:
    case 155:
        a = 0xD;
        b = 2;
        break;
    case 74:
        a = 1;
        b = 0;
        e = 1;
        g = 1;
        break;
    case 71:
        a = 1;
        b = 0;
        e = 1;
        g = 1;
        break;
    case 68:
        a = 3;
        b = 3;
        break;
    case 40:
        if (D_800C3FFA == 0) {
            a = 2;
            b = 0;
            e = 1;
            g = 1;
            c = 4;
            i = 1;
        } else {
            a = 3;
            b = 2;
            e = 2;
            g = 1;
            c = 4;
            i = 1;
        }
        break;
    case 43:
        a = 1;
        b = 0;
        d = 3;
        c = 3;
        e = 1;
        g = 1;
        h = 1;
        break;
    case 58:
    case 61:
        a = 5;
        b = 4;
        d = 5;
        break;
    case 83:
    case 165:
        a = 5;
        b = 0;
        d = 7;
        break;
    case 54:
        a = 4;
        b = 3;
        d = 4;
        break;
    case 45:
        a = 5;
        b = 4;
        h = 1;
        break;
    case 12:
    case 22:
    case 34:
    case 179:
        a = 4;
        b = 3;
        break;
    case 125:
        a = 4;
        b = 3;
        break;
    case 32:
    case 140:
    case 147:
        a = 2;
        b = 1;
        break;
    case 5:
    case 173:
    case 174:
    case 175:
        if (D_800C3FFA == 0) {
            a = 1;
            b = 0;
            c = 2;
            n = 0;
        } else {
            a = 0x10;
            b = 1;
        }
        break;
    case 18:
        e = 2;
        d = 8;
        j = 1;
        if (D_800C3FFA == 0) {
            a = 1;
            b = 0;
        } else if (D_800C3FFA == 1) {
            a = 3;
            b = 0;
        } else {
            a = 5;
            b = 0;
        }
        h = 1;
        break;
    default:
        return;
    }
    if (l != 0) {
        value = D_80098628;
        D_800C3FE8[0] = value;
        D_800C3FE8[1] = value;
        D_800C3FE8[2] = value;
    } else if (D_800C3FFA == 0 || f != 0) {
        func_1503B708(D_800C3FE8, a, b, currentActorIndex,
                      *(f32 *)((u8 *)D_80098068 + d * 24 - 24) + *(f32 *)((u8 *)D_80098068 + d * 24 - 8), flags, &probe, g, h, j, k);
        D_800C3FE8[1] += yOffset;
    }
    func_15038620(a, b, D_800C3FE8, currentActorIndex, d, c, D_800C3FFA, e, g, i, 0, n, k);
    D_800C3FFA++;
}

extern s32 D_800CC4A4;
void func_15038468(f32 *, f32 *, f32, f32, f32, s32);


typedef struct D3SActorMatrices {
    f32 (*matrices)[16];
    u8 pad4[0x328];
} D3SActorMatrices;

#define D3S_ACTOR_MATRICES ((D3SActorMatrices *)&D_800CC4A4)

s32 actorJointPointWithinAngle(s32 actorIndex, s32 originJoint, s32 facingJoint, f32 pointX,
                               f32 pointY, f32 pointZ, f32 *output, f32 maxAngle, s32 ignoreAngle,
                               s32 forwardAxis) {
    f32 *first;
    f32 *second;
    f32 delta[3];
    f32 basis[3];
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 elevation;
    s32 pad[3];

    if (ignoreAngle != 0) {
        output[0] = pointX;
        output[1] = pointY;
        output[2] = pointZ;
        return 1;
    }
    first = D3S_ACTOR_MATRICES[actorIndex].matrices[originJoint];
    if (D3S_ACTOR_MATRICES[actorIndex].matrices == NULL) {
        return 0;
    }
    do { // FAKE: ends the uopt block after the w-column stores so the 20-load cut (Q0556) does not split x from the call (x keeps f0, pointX f14)
        second = D3S_ACTOR_MATRICES[actorIndex].matrices[facingJoint];
        second[11] = 0.0f;
        second[7] = 0.0f;
        second[3] = 0.0f;
        first[3] = 0.0f;
        first[7] = 0.0f;
        first[11] = 0.0f;
        second[15] = 1.0f;
        first[15] = 1.0f;
    } while (0);
    basis[0] = first[4];
    basis[1] = first[5];
    basis[2] = first[6];
    delta[0] = pointX - first[12];
    delta[1] = pointY - first[13];
    delta[2] = pointZ - first[14];
    x = delta[0] * second[0] + delta[1] * second[1] + delta[2] * second[2];
    y = delta[0] * second[4] + delta[1] * second[5] + delta[2] * second[6];
    z = delta[0] * second[8] + delta[1] * second[9] + delta[2] * second[10];
    func_15038468(&angle, &elevation, x, y, z, forwardAxis);
    if ((angle < maxAngle) && (-maxAngle < angle)) {
        output[0] = pointX;
        output[1] = pointY;
        output[2] = pointZ;
        return 1;
    }
    return 0;
}
extern f32 D_8009862C;
extern s16 D_800C3FF4[];
extern void *cameras;

s32 func_15037880(s32 arg0, f32 *arg1) {
    Game64120Record *temp_v0;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 temp_t8;

    temp_v0 = &actors[arg0];
    temp_t8 = (*(u16 *)((u8 *)temp_v0 + 0x2F8)) & 7;
    if (temp_t8 == 1) {
        arg1[0] = *(f32 *)((u8 *)cameras + 0x2F8);
        arg1[1] = *(f32 *)((u8 *)cameras + 0x2FC);
        arg1[2] = *(f32 *)((u8 *)cameras + 0x300);
        return 1;
    }
    if (temp_t8 == 2) {
        if (temp_v0->pad5[0] == 4) {
            temp_fv0 = *(f32 *)((u8 *)temp_v0 + 0x14) - (f32)D_800C3FF4[0];
            temp_fv1 = *(f32 *)((u8 *)temp_v0 + 0x1C) - (f32)D_800C3FF4[2];
            if (D_8009862C < ((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1))) {
                return 1;
            }
        }
        arg1[0] = (f32)D_800C3FF4[0];
        arg1[1] = (f32)D_800C3FF4[1];
        arg1[2] = (f32)D_800C3FF4[2];
        return 1;
    }
    if (temp_t8 == 3) {
        return 1;
    }
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_150379DC.s")
s32 actorJointPointWithinAngle(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);

s32 func_150380C0(f32 *output, s32 originJoint, s32 facingJoint, s32 ownerIndex, f32 maxAngle,
                   s32 preferredType, f32 *bestDistance, s32 ignoreAngle,
                   s32 arg8, s32 unlimitedRange, s32 forwardAxis) {
    s32 index;
    f32 distance;
    f32 dx;
    f32 dz;
    f32 dy;
    s32 found;
    f32 radius;
    s32 type;
    s32 ownerLink;
    s32 includeSameType;
    s32 excludedType;

    found = -1;
    includeSameType = 1;
    excludedType = -1;
    if (D_800C35EA[0] == 1 || D_800C35EA[1] == 1) {
        output[0] = -99999.0f;
        output[1] = -99999.0f;
        output[2] = -99999.0f;
        return 0;
    }
    ownerLink = ownerIndex + 1;
    type = actors[ownerIndex].kind;
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        includeSameType = 0;
    }
    if (type == 0x2D) {
        excludedType = 0x2C;
    }
    if (unlimitedRange == 0) {
        radius = (f32)(actors[ownerIndex].pad1D8[0x65] * 8);
        radius = radius * radius;
    } else {
        radius = 1600000000.0f;
    }
    for (index = 0; index != 0x19; index++) {
        if (actors[index].active == 0) {
            continue;
        }
        if (actors[index].kind == 0xFF) {
            continue;
        }
        if (index == ownerIndex) {
            continue;
        }
        if (ownerLink == actors[index].pad20[0x45]) {
            continue;
        }
        if (index + 1 == actors[ownerIndex].pad20[0x45]) {
            continue;
        }
        if (includeSameType == 0 && type == actors[index].kind) {
            continue;
        }
        if (excludedType == actors[index].kind) {
            continue;
        }
        if ((arg8 != 0 || (actors[ownerIndex].flags & 7) == 4) &&
            actors[index].pad20[0x107] == 0xFF) {
            continue;
        }
        if ((actors[ownerIndex].flags & 7) == 5 && actors[index].pad20[0x107] != 0xFF) {
            continue;
        }
        dx = actors[ownerIndex].posX - actors[index].posX;
        dz = actors[ownerIndex].posZ - actors[index].posZ;
        dy = actors[ownerIndex].y - actors[index].y;
        dx *= dx;
        dz *= dz;
        dy *= dy;
        distance = dx + dz + dy;
        if (index == actors[ownerIndex].pad1D8[0x4A] &&
            (actors[ownerIndex].pad1D8[0x4B] == 1 || actors[ownerIndex].pad1D8[0x4B] == 0xC)) {
            distance = 0.0f;
        }
        if ((distance < radius && distance < *bestDistance) ||
            preferredType == actors[index].kind) {
            if (actorJointPointWithinAngle(ownerIndex, originJoint, facingJoint,
                              actors[index].aimX,
                              actors[index].aimY,
                              actors[index].aimZ,
                              output, maxAngle, ignoreAngle, forwardAxis) != 0) {
                *bestDistance = distance;
                found = index;
                if (preferredType == actors[index].kind) {
                    break;
                }
            }
        }
    }
    if (found != -1) {
        return actors[found].pad20[0x11B] + 1;
    }
    output[0] = -99999.0f;
    output[1] = -99999.0f;
    output[2] = -99999.0f;
    return 0;
}
/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15038468(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 var_fv0;
    f32 factor;

    switch (arg5) {                                 /* irregular */
    case 0:
        *arg0 = func_150484A0(arg2, arg4);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 1:
        *arg0 = func_150484A0(-arg4, arg2);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 2:
        *arg0 = func_150484A0(arg4, -arg2);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 3:
        *arg0 = func_150484A0(arg4, -arg3);
        var_fv0 = func_150484A0(-arg2, sqrtf((arg3 * arg3) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    }
    factor = 57.295776f;
    *arg0 *= factor;
    *arg1 *= factor;
    var_fv0 = *arg0;
    if (var_fv0 > 180.0f) {
        *arg0 = var_fv0 - 360.0f;
    }
    var_fv0 = *arg1;
    if (var_fv0 > 180.0f) {
        *arg1 = var_fv0 - 360.0f;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_15038620.s")
Game64120Entry *func_15039A54(s32 arg0, s32 arg1) {
    return &D_80098068[arg1];
}
extern void * D_800CC5E8;

void func_15039A78(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, s32 arg6) {
    f32 *b;
    void *obj;

    obj = *(void **)((u8 *)&D_800CC5E8 + arg6 * 0x32C);
    b = (f32 *)func_15039A54(arg6, 0);
    if ((obj != NULL) && (*(s32 *)((u8 *)obj + 0x2C) != 0x100)) {
        if (((b[0] + b[4]) < *arg0) || (*arg0 < (b[1] - b[4]))) {
            *arg0 = arg4;
            *arg1 = arg5;
            if (arg2 != NULL) {
                *arg2 = *arg0;
                *arg3 = *arg1;
            }
        } else {
            if (arg2 != NULL) {
                *arg2 = *arg0;
                *arg3 = *arg1;
            }
            *arg0 = (*arg0 < b[1]) ? b[1] : ((b[0] < *arg0) ? b[0] : *arg0);
            if (((b[2] + b[5]) < *arg1) || (*arg1 < (b[3] - b[5]))) {
                *arg1 = arg5;
            } else {
                *arg1 = (*arg1 < b[3]) ? b[3] : ((b[2] < *arg1) ? b[2] : *arg1);
            }
        }
    } else {
        *arg0 = (*arg0 < b[1]) ? b[1] : ((b[0] < *arg0) ? b[0] : *arg0);
        *arg1 = (*arg1 < b[3]) ? b[3] : ((b[2] < *arg1) ? b[2] : *arg1);
    }
}
typedef struct Game64120ControllerView {
    s32 kind;
    u8 type;
    u8 pad05[0x37];
    f32 field3C;
    u8 pad40[0x44];
    u16 animation;
    u8 pad86[0x27];
    u8 fieldAD;
    u8 padAE[0x11C];
    u8 field1CA;
    u8 pad1CB[0x130];
    u8 flags2FB;
    u8 pad2FC[0x20];
    u8 *extra31C;
    u8 pad320[4];
    Game64120InitBlock *block324;
} Game64120ControllerView;

extern u16 *D_80084380[];
extern u8 D_80097E7C[];
extern u8 D_80098050[];
extern u8 D_800BE9B4;

void func_15039CC8(Game64120ControllerView *object) {
    Game64120InitBlock *block;
    s32 type;
    s32 group;
    s32 count;
    s32 index;
    u16 *animations;

    block = object->block324;
    if (block != 0) {
        type = object->type;
        if (((type == 0x53) && (object->animation == 0x15)) ||
            (D_800BE9B4 != 0)) {
            for (index = 0; index < 3; index++) {
                block->field30[index] = 0x28;
                block->field33[index] = 0;
                block->field36[index] = 4;
            }
        }
        group = D_80097E7C[type];
        if (group != 0) {
            group--;
            animations = D_80084380[group];
            count = D_80098050[group];
            for (index = 0; index < count; index++) {
                if (object->animation == animations[index]) {
                    object->flags2FB |= 4;
                    return;
                }
            }
            if (object->kind == 1) {
                if ((object->field1CA == 0) ||
                    ((object->fieldAD != 0) && (object->field3C < 5.0f)) ||
                    (object->extra31C[0x197] != 0) ||
                    (object->field3C > 20.0f)) {
                    object->flags2FB |= 4;
                }
            } else if (object->field1CA == 0) {
                object->flags2FB |= 4;
            }
        }
    }
}
void func_15039A78(f32 *, f32 *, f32 *, f32 *, f32, f32, s32);

void func_15039ED0(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3,
                   f32 *arg4, f32 arg5, f32 arg6, s32 arg7) {
    f32 *b;

    if (arg0 == 0) {
        func_15039A78(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    b = (f32 *)func_15039A54(arg7, arg0);
    if (((b[0] + b[4]) < *arg1) || (*arg1 < (b[1] - b[4]))) {
        *arg1 = arg5;
        *arg2 = arg6;
        if (arg3 != NULL) {
            *arg3 = *arg1;
            *arg4 = *arg2;
        }
    } else {
        if (arg3 != NULL) {
            *arg3 = *arg1;
            *arg4 = *arg2;
        }
        *arg1 = (*arg1 < b[1]) ? b[1] : ((b[0] < *arg1) ? b[0] : *arg1);
        if (((b[2] + b[5]) < *arg2) || (*arg2 < (b[3] - b[5]))) {
            *arg2 = arg6;
        } else {
            *arg2 = (*arg2 < b[3]) ? b[3] : ((b[2] < *arg2) ? b[2] : *arg2);
        }
    }
}
extern u8 *modelInfoTable[];
s32 func_1503D774(s32, void *);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

typedef struct D3MModel {
    s16 field0;
    u8 pad2[0x24];
    u8 field26;
    u8 pad27[9];
    s8 field30;
    u8 pad31[9];
    u8 field3A;
} D3MModel;

typedef struct D3MActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x50];
    s16 field1A4;
    s16 field1A6;
    s16 field1A8;
    s16 field1AA;
    s16 field1AC;
    s16 field1AE;
    s16 field1B0;
    s16 field1B2;
    s16 field1B4;
    s16 field1B6;
    s8 field1B8;
    s8 field1B9;
    s8 field1BA;
    u8 pad1BB[0x19];
    f32 *field1D4;
    u8 pad1D8[0xF2];
    u8 field2CA;
} D3MActor;

void func_1503A08C(D3MActor *actor) {
    D3MModel *model;
    f32 *rows;
    f32 cx, cy, cz;
    f32 norm;
    f32 ax, ay, az;
    f32 len;
    f32 bx, by, bz;
    f32 sq;
    s16 height, width, depth;
    s32 radius;

    if (actor->kind != 0xFF) {
        if (actor->field1D4 != 0 && modelInfoTable[actor->kind] != 0) {
            if (func_1503D774(actor->kind, 0) == 0) {
                model = (D3MModel *)modelInfoTable[actor->kind];
                rows = actor->field1D4;
                rows = (f32 *)((u8 *)rows + (model->field26 << 6));
                len = (f32)(u32)model->field3A * actor->scale;
                if (len != 0.0f) {
                    cx = rows[0];
                    cy = rows[1];
                    cz = rows[2];
                    {
                        sq = cx * cx + cy * cy + cz * cz;

                        norm = sq;
                        if (sq != 0.0f) {
                            norm = sqrtf(sq);
                        }
                    }
                    if (norm != 0.0f) {
                        norm = len / norm;
                    }
                    ax = cx * norm;
                    ay = cy * norm;
                    az = cz * norm;
                } else {
                    az = 0;
                    ay = 0;
                    ax = 0;
                }
                sq = (f32)model->field0 * actor->scale;
                if (sq != 0.0f) {
                    cx = rows[4];
                    cy = rows[5];
                    cz = rows[6];
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = sq / norm;
                    }
                    bx = cx * norm;
                    by = cy * norm;
                    bz = cz * norm;
                } else {
                    bz = 0;
                    by = 0;
                    bx = 0;
                }
                cx = rows[8];
                cy = rows[9];
                cz = rows[10];
                sq = (f32)model->field30 * actor->scale;
                if (sq != 0.0f) {
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = sq / norm;
                    }
                    cx = cx * norm;
                    cy = cy * norm;
                    cz = cz * norm;
                    len = 127.0f / sq;
                    actor->field1B8 = (s32)(cx * len);
                    actor->field1B9 = (s32)(cy * len);
                    actor->field1BA = (s32)(cz * len);
                } else {
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = 127.0f / norm;
                    }
                    actor->field1B8 = (s32)(cx * norm);
                    actor->field1B9 = (s32)(cy * norm);
                    actor->field1BA = (s32)(cz * norm);
                    cz = 0;
                    cy = 0;
                    cx = 0;
                }
                actor->field1A4 = (s32)(rows[12] + cx);
                actor->field1A6 = (s32)(rows[13] + cy);
                actor->field1A8 = (s32)(rows[14] + cz);
                actor->field1AA = (s32)(rows[13] + by);
                actor->field1AC = (s32)((f32)actor->field1A4 + ax + bx);
                actor->field1AE = (s32)((f32)actor->field1A6 + ay + by);
                actor->field1B0 = (s32)((f32)actor->field1A8 + az + bz);
                actor->field1B2 = (s32)(((f32)actor->field1A4 - ax) + bx);
                actor->field1B4 = (s32)(((f32)actor->field1A6 - ay) + by);
                actor->field1B6 = (s32)(((f32)actor->field1A8 - az) + bz);
            }
        } else {
            model = (D3MModel *)modelInfoTable[actor->kind];
            if (model != 0) {
                radius = model->field0;
            } else {
                radius = 0;
            }
            func_1507C3E0(actor, &height, &width, &depth);
            actor->field1A4 = (s32)actor->x;
            actor->field1A6 = (s32)(actor->y + (f32)((height * 7) / 8));
            actor->field1AC = actor->field1A4;
            actor->field1B2 = actor->field1A4;
            actor->field1A8 = (s32)actor->z;
            actor->field1AA = (s32)((f32)actor->field1A6 + (f32)radius * actor->scale);
            actor->field1AE = actor->field1AA;
            actor->field1B4 = actor->field1AA;
            actor->field1B0 = actor->field1A8;
            actor->field1B6 = actor->field1A8;
            actor->field2CA = 0;
        }
    }
}

void func_1503A60C(void) {
    Game64120OutputBlock *temp_v0;
    Game64120Record *temp_v1;

    temp_v0 = &actors[currentActorIndex].output->block;
    temp_v1 = &actors[currentActorIndex];
    temp_v0->x = temp_v1->x;
    temp_v0->y = actors[currentActorIndex].y;
    temp_v0->z = actors[currentActorIndex].z;
}
typedef struct Game64120Motion {
    u8 pad0[0xC];
    f32 zero0;
    u8 pad10[0xC];
    f32 zero1;
    u8 pad20[0xC];
    f32 zero2;
    f32 x;
    f32 y;
    f32 z;
    f32 one;
} Game64120Motion;

typedef union Game64120FloatBits {
    f32 value;
    u32 bits;
} Game64120FloatBits;

void func_150A7BC0(void *);
void func_150A7CB0(void *, u32, u32, u32);
void func_150A7A48(void *, void *, void *);
void func_10023A10(void *, void *, s32);
extern u8 D_80084404[];
extern u8 D_800C3FFA;

void func_1503A678(void) {
    Game64120Record *record;
    Game64120Motion *motion;
    Game64120FloatBits scaleZ;
    Game64120FloatBits scaleY;
    Game64120FloatBits scaleX;
    f32 factor;
    f32 inv;
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 original[3];
    s32 pad; // FAKE

    record = &actors[currentActorIndex];
    if (record->kind != 0x22) {
        return;
    }
    factor = (u32)record->pad1D8[0x32];
    factor *= 0.015625f;
    factor += 1.0f;
    switch (D_800C3FFA) {
    case 0:
        scaleX.value = factor;
        scaleY.value = 1.0f;
        scaleZ.value = factor;
        break;
    default:
        inv = 1.0f / factor;
        scaleX.value = inv;
        scaleY.value = 1.0f;
        scaleZ.value = inv;
        break;
    }
    motion = ((Game64120Motion *)record->output) + D_80084404[D_800C3FFA];
    motion->one = 1.0f;
    motion->zero0 = 0.0f;
    motion->zero1 = 0.0f;
    motion->zero2 = 0.0f;
    original[0] = motion->x;
    original[1] = motion->y;
    original[2] = motion->z;
    func_150A7BC0(transform);
    func_150A7CB0(transform, scaleX.bits, scaleY.bits, scaleZ.bits);
    func_150A7A48(motion, transform, transformed);
    func_10023A10(transformed, motion, 0x40);
    motion->x = original[0];
    motion->y = original[1];
    motion->z = original[2];
    D_800C3FFA++;
}
void func_15036F34(void);
void func_1503A678(void);

void func_1503A7F0(void) {
    s32 saved;

    saved = D_800C3FFA;
    D_800C3FFA = 0;
    func_15036F34();
    D_800C3FFA = saved;
    func_1503A678();
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_1503A830.s")
s32 func_15037880(s32, f32 *);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
extern f32 D_800C3FD0[];

void func_1503B708(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5, f32 *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    f32 *scratch;
    f32 value;

    scratch = D_800C3FD0;
    value = -99999.0f;
    *(f32 *)((u8 *)arg0 + 0) = value;
    *(f32 *)((u8 *)arg0 + 4) = value;
    *(f32 *)((u8 *)arg0 + 8) = value;
    scratch[0] = value;
    scratch[1] = value;
    scratch[2] = value;
    if (func_15037880(arg3, arg0) == 0) {
        func_150380C0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7,
                      arg8, arg9, arg10);
    }
}

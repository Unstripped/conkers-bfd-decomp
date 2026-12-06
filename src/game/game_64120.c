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

typedef struct Game64120Matrix {
    f32 values[16];
} Game64120Matrix;

typedef struct Game64120Record {
    s32 active;
    u8 kind;
    u8 pad5[0xF];
    f32 posX;
    f32 y;
    f32 posZ;
    u8 pad20[0x64];
    u16 animationIndex;
    u8 pad86[0xEE];
    f32 x;
    f32 z;
    u8 pad17C[0x28];
    s16 aimX;
    u8 pad1A6[2];
    s16 aimZ;
    s16 aimY;
    u8 pad1AC[0x28];
    Game64120Matrix *matrices;
    u8 pad1D8[0x110];
    s32 unk2E8;
    u8 pad2EC[0xC];
    u16 flags;
    u8 pad2FA[0x1E];
    void *entity;
    u8 pad31C[8];
    Game64120InitBlock *block324;
    u8 pad328[4];
} Game64120Record;

extern Game64120Record actors[];

void func_15036C70(Game64120InitState *state) {
    f32 value;
    s32 offset;
    Game64120InitBlock *block;

    block = func_10003C40(sizeof(*block), 1, 0, 0);
    state->block = block;
    func_100226F0(block, sizeof(*block));
    value = D_80098250;
    offset = 0;
    do {
        *(f32 *)((u8 *)state->block + offset) = value;
        *(f32 *)((u8 *)state->block + offset + 0xC) = value;
        offset += 4;
    } while (offset != 0xC);
}
void func_150379DC(f32 *, s32, s32, s32, f32, s32, s32);
void func_15038620(s32, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 cutsceneState[];
extern f32 D_800C3FE8[3];
extern Game64120Record *currentActor;
extern u8 currentActorIndex;
extern u8 D_800C3FFA;

void func_15036CE8(void) {
    Game64120Record *record;
    s32 first;
    s32 pad[5];
    s32 last;
    u8 mode;
    Game64120InitBlock *block;

    record = &actors[currentActorIndex];
    block = record->block324;
    if (block != 0) {
        switch (record->kind) {
        case MODEL_WISE_GUY:
        case MODEL_TEDIZ_VARIANT_2:
        case MODEL_SHC_SOLDIER_VARIANT:
        case MODEL_UGA_BUGA:
        case MODEL_SURF_PUNK_SUNGLASSES:
        case MODEL_CONKER_BLACK_OUTFIT:
        case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
        case MODEL_VILLAGER_BROWN_HAT:
        case MODEL_VILLAGER_STRIPED_BONNET:
        case MODEL_ZOMBIE_DARK_SUIT:
        case MODEL_ZOMBIE_PURPLE_DRESS:
        case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
            if (D_800C3FFA == 0) {
                D_800C3FFA = 1;
                return;
            }
            break;
        }
        if (cutsceneState[0] == 1 && D_800C3FFA == 0) {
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
            if (currentActor->flags & 0x100) {
                block->field3A[0] = 0x2D;
                block->field40[0] = 0x40;
            } else if (block->first[0] == -99999.0f) {
                D_800C3FFA = 1;
                return;
            }
            break;
        default:
            mode = 0xC;
            break;
        }
        if (D_800C3FFA == 0 && !(currentActor->flags & 0x100)) {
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
void func_1503B708(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
extern f32 D_80098360;
extern f32 D_80098628;
typedef struct Game64120Entry {
    f32 angleMax;
    f32 angleMin;
    f32 elevationMax;
    f32 elevationMin;
    f32 angleMargin;
    f32 elevationMargin;
} Game64120Entry;

extern Game64120Entry D_80098068[];
extern u8 multiplayerActive;

void func_15036F34(void) {
    f32 value;
    s32 originJoint;
    s32 c;
    s32 limitIndex;
    s32 e;
    s32 facingJoint;
    f32 bestDistance;
    f32 yOffset;
    s32 ignoreAngle;
    s32 preferredType;
    s32 skipTarget;
    s32 i;
    s32 h;
    s32 unlimitedRange;
    s32 forceTarget;
    s32 n;
    s32 forwardAxis;

    preferredType = 0x100;
    n = 1;
    c = 1;
    limitIndex = 2;
    e = 3;
    forceTarget = 0;
    ignoreAngle = 0;
    h = 0;
    i = 0;
    unlimitedRange = 0;
    forwardAxis = 0;
    yOffset = 0.0f;
    skipTarget = 0;
    bestDistance = D_80098360;
    switch (actors[currentActorIndex].kind) {
    case 130:
        originJoint = 0xC;
        facingJoint = 1;
        break;
    case 162:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 164:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 94:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 151:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 49:
        originJoint = 5;
        facingJoint = 4;
        break;
    case 139:
        originJoint = 0x21;
        facingJoint = 0x20;
        break;
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case 181:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 134:
        if (D_800C3FFA == 0) {
            originJoint = 4;
            facingJoint = 3;
            c = 0xA;
        } else {
            originJoint = 5;
            facingJoint = 4;
        }
        break;
    case 153:
        if (D_800C3FFA == 0) {
            originJoint = 4;
            facingJoint = 3;
            c = 0xA;
        } else {
            originJoint = 5;
            facingJoint = 4;
        }
        break;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
        if (D_800C3FFA == 0) {
            originJoint = 4;
            facingJoint = 3;
            c = 0xA;
        } else {
            originJoint = 5;
            facingJoint = 4;
        }
        break;
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
        if (D_800C3FFA == 0) {
            originJoint = 4;
            facingJoint = 3;
            c = 0xA;
        } else {
            originJoint = 5;
            facingJoint = 4;
        }
        break;
    case MODEL_COW:
        originJoint = 0x1B;
        facingJoint = 0x1A;
        break;
    case MODEL_BUGGER_LUGS:
        originJoint = 0x19;
        facingJoint = 0x18;
        break;
    case MODEL_THE_EXPERIMENT:
        if (D_800C3FFA == 0) {
            originJoint = 3;
            facingJoint = 2;
        } else {
            yOffset = -165.0f;
            limitIndex = 0xA;
            c = 7;
            switch (actors[currentActorIndex].animationIndex) {
            case 7:
            case 9:
                h = 1;
                break;
            case 0x14:
                preferredType = 0x7E;
                yOffset = 0.0f;
                c = 9;
                limitIndex = 0xB;
                break;
            default:
                skipTarget = 1;
            }
            if (D_800C3FFA == 1) {
                originJoint = 0x16;
                facingJoint = 0x16;
                forwardAxis = 2;
                forceTarget = 1;
            } else {
                originJoint = 0x1A;
                facingJoint = 0x1A;
                forwardAxis = 1;
            }
        }
        unlimitedRange = 1;
        break;
    case 124:
        originJoint = 1;
        facingJoint = 0;
        h = 1;
        forwardAxis = 3;
        break;
    case 108:
        originJoint = 0x11;
        facingJoint = 0x10;
        break;
    case MODEL_TNT_IMP:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 118:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 105:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 138:
        if (multiplayerActive != 0) {
            return;
        }
        originJoint = 4;
        if (actors[currentActorIndex].unk2E8 == 1) {
            return;
        }
        facingJoint = 0;
        yOffset = -100.0f;
        e = 2;
        limitIndex = 0xC;
        break;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_3:
    case 141:
        originJoint = 3;
        facingJoint = 2;
        break;
    case MODEL_SHC_SOLDIER:
        originJoint = 4;
        facingJoint = 3;
        break;
    case MODEL_RODENT:
        originJoint = 4;
        facingJoint = 3;
        break;
    case MODEL_BUGA_THE_KNUT:
        originJoint = 0x1D;
        facingJoint = 0x1C;
        h = 1;
        break;
    case 41:
        originJoint = 2;
        facingJoint = 1;
        break;
    case MODEL_HAYBOT:
        if (D_800C3FFA == 0) {
            originJoint = 0x2B;
            facingJoint = 4;
            c = 6;
            n = 0;
            h = 1;
        } else {
            originJoint = 0x2C;
            facingJoint = 4;
            h = 1;
        }
        unlimitedRange = 1;
        break;
    case 80:
    case 154:
    case 155:
        originJoint = 0xD;
        facingJoint = 2;
        break;
    case 74:
        originJoint = 1;
        facingJoint = 0;
        e = 1;
        ignoreAngle = 1;
        break;
    case MODEL_ROBO_SPIDER:
        originJoint = 1;
        facingJoint = 0;
        e = 1;
        ignoreAngle = 1;
        break;
    case 68:
        originJoint = 3;
        facingJoint = 3;
        break;
    case 40:
        if (D_800C3FFA == 0) {
            originJoint = 2;
            facingJoint = 0;
            e = 1;
            ignoreAngle = 1;
            c = 4;
            i = 1;
        } else {
            originJoint = 3;
            facingJoint = 2;
            e = 2;
            ignoreAngle = 1;
            c = 4;
            i = 1;
        }
        break;
    case MODEL_BIG_BIG_GUY:
        originJoint = 1;
        facingJoint = 0;
        limitIndex = 3;
        c = 3;
        e = 1;
        ignoreAngle = 1;
        h = 1;
        break;
    case 58:
    case 61:
        originJoint = 5;
        facingJoint = 4;
        limitIndex = 5;
        break;
    case MODEL_FANGY:
    case MODEL_RED_DINOSAUR:
        originJoint = 5;
        facingJoint = 0;
        limitIndex = 7;
        break;
    case MODEL_DINO_BABY:
        originJoint = 4;
        facingJoint = 3;
        limitIndex = 4;
        break;
    case 45:
        originJoint = 5;
        facingJoint = 4;
        h = 1;
        break;
    case 12:
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
    case 34:
    case 179:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 125:
        originJoint = 4;
        facingJoint = 3;
        break;
    case 32:
    case 140:
    case 147:
        originJoint = 2;
        facingJoint = 1;
        break;
    case 5:
    case 173:
    case 174:
    case 175:
        if (D_800C3FFA == 0) {
            originJoint = 1;
            facingJoint = 0;
            c = 2;
            n = 0;
        } else {
            originJoint = 0x10;
            facingJoint = 1;
        }
        break;
    case 18:
        e = 2;
        limitIndex = 8;
        unlimitedRange = 1;
        if (D_800C3FFA == 0) {
            originJoint = 1;
            facingJoint = 0;
        } else if (D_800C3FFA == 1) {
            originJoint = 3;
            facingJoint = 0;
        } else {
            originJoint = 5;
            facingJoint = 0;
        }
        h = 1;
        break;
    default:
        return;
    }
    if (skipTarget != 0) {
        value = D_80098628;
        D_800C3FE8[0] = value;
        D_800C3FE8[1] = value;
        D_800C3FE8[2] = value;
    } else if (D_800C3FFA == 0 || forceTarget != 0) {
        func_1503B708(D_800C3FE8, originJoint, facingJoint, currentActorIndex,
                      D_80098068[limitIndex - 1].angleMax + D_80098068[limitIndex - 1].angleMargin,
                      preferredType, &bestDistance, ignoreAngle, h, unlimitedRange, forwardAxis);
        D_800C3FE8[1] += yOffset;
    }
    func_15038620(originJoint, facingJoint, D_800C3FE8, currentActorIndex, limitIndex, c, D_800C3FFA, e,
                  ignoreAngle, i, 0, n, forwardAxis);
    D_800C3FFA++;
}

void func_15038468(f32 *, f32 *, f32, f32, f32, s32);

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
    first = actors[actorIndex].matrices[originJoint].values;
    if (actors[actorIndex].matrices == NULL) {
        return 0;
    }
    do { // FAKE: ends the uopt block after the w-column stores so the 20-load cut (Q0556) does not split x from the call (x keeps f0, pointX f14)
        second = actors[actorIndex].matrices[facingJoint].values;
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

s32 func_15037880(s32 actorIndex, f32 *output) {
    Game64120Record *actor;
    f32 dx;
    f32 dz;
    s32 mode;

    actor = &actors[actorIndex];
    mode = actor->flags & 7;
    if (mode == 1) {
        output[0] = *(f32 *)((u8 *)cameras + 0x2F8);
        output[1] = *(f32 *)((u8 *)cameras + 0x2FC);
        output[2] = *(f32 *)((u8 *)cameras + 0x300);
        return 1;
    }
    if (mode == 2) {
        if (actor->pad5[0] == 4) {
            dx = actor->posX - (f32)D_800C3FF4[0];
            dz = actor->posZ - (f32)D_800C3FF4[2];
            if (D_8009862C < ((dx * dx) + (dz * dz))) {
                return 1;
            }
        }
        output[0] = (f32)D_800C3FF4[0];
        output[1] = (f32)D_800C3FF4[1];
        output[2] = (f32)D_800C3FF4[2];
        return 1;
    }
    if (mode == 3) {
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
    if (cutsceneState[0] == 1 || cutsceneState[1] == 1) {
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
            actors[index].pad86[0xA1] == 0xFF) {
            continue;
        }
        if ((actors[ownerIndex].flags & 7) == 5 && actors[index].pad86[0xA1] != 0xFF) {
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
        return actors[found].pad86[0xB5] + 1;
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

void func_15038468(f32 *outYaw, f32 *outPitch, f32 x, f32 y, f32 z, s32 mode) {
    f32 angle;
    f32 factor;

    switch (mode) {                                 /* irregular */
    case 0:
        *outYaw = func_150484A0(x, z);
        angle = func_150484A0(y, sqrtf((x * x) + (z * z)));
        *outPitch = angle;
        break;
    case 1:
        *outYaw = func_150484A0(-z, x);
        angle = func_150484A0(y, sqrtf((x * x) + (z * z)));
        *outPitch = angle;
        break;
    case 2:
        *outYaw = func_150484A0(z, -x);
        angle = func_150484A0(y, sqrtf((x * x) + (z * z)));
        *outPitch = angle;
        break;
    case 3:
        *outYaw = func_150484A0(z, -y);
        angle = func_150484A0(-x, sqrtf((y * y) + (z * z)));
        *outPitch = angle;
        break;
    }
    factor = 57.295776f;
    *outYaw *= factor;
    *outPitch *= factor;
    angle = *outYaw;
    if (angle > 180.0f) {
        *outYaw = angle - 360.0f;
    }
    angle = *outPitch;
    if (angle > 180.0f) {
        *outPitch = angle - 360.0f;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_15038620.s")
Game64120Entry *func_15039A54(s32 unused, s32 index) {
    return &D_80098068[index];
}
void func_15039A78(f32 *angle, f32 *elevation, f32 *unclampedAngle, f32 *unclampedElevation,
                   f32 resetAngle, f32 resetElevation, s32 actorIndex) {
    Game64120Entry *limits;
    void *entity;

    entity = actors[actorIndex].entity;
    limits = func_15039A54(actorIndex, 0);
    if ((entity != NULL) && (*(s32 *)((u8 *)entity + 0x2C) != 0x100)) {
        if (((limits->angleMax + limits->angleMargin) < *angle) ||
            (*angle < (limits->angleMin - limits->angleMargin))) {
            *angle = resetAngle;
            *elevation = resetElevation;
            if (unclampedAngle != NULL) {
                *unclampedAngle = *angle;
                *unclampedElevation = *elevation;
            }
        } else {
            if (unclampedAngle != NULL) {
                *unclampedAngle = *angle;
                *unclampedElevation = *elevation;
            }
            *angle = (*angle < limits->angleMin) ? limits->angleMin
                     : ((limits->angleMax < *angle) ? limits->angleMax : *angle);
            if (((limits->elevationMax + limits->elevationMargin) < *elevation) ||
                (*elevation < (limits->elevationMin - limits->elevationMargin))) {
                *elevation = resetElevation;
            } else {
                *elevation = (*elevation < limits->elevationMin) ? limits->elevationMin
                             : ((limits->elevationMax < *elevation) ? limits->elevationMax : *elevation);
            }
        }
    } else {
        *angle = (*angle < limits->angleMin) ? limits->angleMin
                 : ((limits->angleMax < *angle) ? limits->angleMax : *angle);
        *elevation = (*elevation < limits->elevationMin) ? limits->elevationMin
                     : ((limits->elevationMax < *elevation) ? limits->elevationMax : *elevation);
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
extern u8 levelJustLoaded;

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
            (levelJustLoaded != 0)) {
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
s32 modelLoadCharacterDefaults(s32, void *);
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
            if (modelLoadCharacterDefaults(actor->kind, 0) == 0) {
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
    f32 *joint;

    joint = actors[currentActorIndex].matrices[1].values;
    joint[12] = actors[currentActorIndex].x;
    joint[13] = actors[currentActorIndex].y;
    joint[14] = actors[currentActorIndex].z;
}

void func_150A7BC0(void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_10023A10(void *, void *, s32);
extern u8 D_80084404[];
extern u8 D_800C3FFA;

void func_1503A678(void) {
    Game64120Record *record;
    Game64120Matrix *joint;
    f32 scale[3];
    f32 factor;
    f32 inv;
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 original[3];
    s32 pad;

    record = &actors[currentActorIndex];
    if (record->kind != 0x22) {
        return;
    }
    factor = (u32)record->pad1D8[0x32];
    factor *= 0.015625f;
    factor += 1.0f;
    switch (D_800C3FFA) {
    case 0:
        scale[0] = factor;
        scale[1] = 1.0f;
        scale[2] = factor;
        break;
    default:
        inv = 1.0f / factor;
        scale[0] = inv;
        scale[1] = 1.0f;
        scale[2] = inv;
        break;
    }
    joint = record->matrices + D_80084404[D_800C3FFA];
    joint->values[15] = 1.0f;
    joint->values[3] = 0.0f;
    joint->values[7] = 0.0f;
    joint->values[11] = 0.0f;
    original[0] = joint->values[12];
    original[1] = joint->values[13];
    original[2] = joint->values[14];
    func_150A7BC0(transform);
    func_150A7CB0(transform, scale[0], scale[1], scale[2]);
    func_150A7A48(joint, transform, transformed);
    func_10023A10(transformed, joint, 0x40);
    joint->values[12] = original[0];
    joint->values[13] = original[1];
    joint->values[14] = original[2];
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

void func_1503B708(f32 *output, s32 originJoint, s32 facingJoint, s32 ownerIndex, f32 maxAngle,
                   s32 preferredType, f32 *bestDistance, s32 ignoreAngle, s32 arg8,
                   s32 unlimitedRange, s32 forwardAxis) {
    f32 *scratch;

    scratch = D_800C3FD0;
    output[0] = -99999.0f;
    output[1] = -99999.0f;
    output[2] = -99999.0f;
    scratch[0] = -99999.0f;
    scratch[1] = -99999.0f;
    scratch[2] = -99999.0f;
    if (func_15037880(ownerIndex, output) == 0) {
        func_150380C0(output, originJoint, facingJoint, ownerIndex, maxAngle, preferredType,
                      bestDistance, ignoreAngle, arg8, unlimitedRange, forwardAxis);
    }
}

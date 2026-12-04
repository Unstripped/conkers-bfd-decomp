#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_157840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512A390
 * - func_1512AD54
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 currentLevel;
extern u8 D_800C3671;
extern u8 multiplayerActive;
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
void func_1510E8BC(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
void func_151236D0(u8 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* View of the camera's followed actor (struct127; unk17C is a pad there). */
typedef struct D9AICameraTarget {
    u8 pad0[0x18];
    f32 y_position;
    u8 pad1C[0xC];
    f32 heightAboveGround;
    u8 pad2C[0x55];
    u8 unk81;
    u8 pad82[0x2B];
    u8 in_water;
    u8 padAE[0x54];
    u8 unk102;
    u8 pad103[0x15];
    f32 groundY;
    u8 pad11C[0x1B];
    u8 unk137;
    u8 pad138[0x44];
    f32 unk17C;
    f32 unk180;
} D9AICameraTarget;

/* struct108::playerData. */
typedef struct D9AICameraPlayer {
    u8 pad0[0x4E];
    u8 unk4E;
    u8 pad4F[0xC5];
    s16 unk114;
} D9AICameraPlayer;

/* View of struct108 (include/types.h) with the fields its padding still hides. */
typedef struct D9AICamera {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x54];
    s32 unk84;
    u8 pad88[0x1B4];
    u8 snapToTarget;
    u8 pad23D[0x6B];
    f32 followY;
    u8 pad2AC[8];
    f32 previousTargetY;
    u8 pad2B8[0x40];
    f32 x;
    f32 y;
    f32 z;
    f32 unk304;
    f32 unk308;
    u8 pad30C[0x3C];
    f32 unk348;
    f32 unk34C;
    u8 pad350[4];
    f32 unk354;
    u8 pad358[4];
    f32 unk35C;
    f32 unk360;
    f32 unk364;
    u8 pad368[0x68];
    D9AICameraTarget *target;
    D9AICameraPlayer *player;
    u8 pad3D8[0x218];
    s32 unk5F0;
    u8 pad5F4[0x4C];
    s32 unk640;
    s32 unk644;
    u8 unk648[0x2C];
    f32 followRateTarget;
    u8 pad678[0x50];
    s32 unk6C8;
    u8 pad6CC[0x64];
    s16 unk730;
    u8 pad732[0x82];
    f32 smoothingStep;
    u8 pad7B8[0x3C];
    u16 transitionPhase;
    u8 pad7F6[0x52];
    u8 unk848;
    u8 pad849[0x7B];
    f32 unk8C4;
    f32 unk8C8;
    f32 unk8CC;
    s32 unk8D0;
    u8 pad8D4[0x54];
    f32 unk928;
    u8 unk92C;
} D9AICamera;

void func_1507C3E0(void *, s16 *, s16 *, s16 *);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
s32 func_15125490(void *);
void cameraUpdatePitch(void *);

void func_1512A390(D9AICamera *camera) {
    f32 heightAboveGround;
    s32 flag;
    s16 height16;
    s16 width;
    s16 depth;
    f32 height;
    D9AICameraPlayer *player;

    heightAboveGround = camera->target->heightAboveGround;
    player = camera->player;
    if (player != NULL) {
        flag = player->unk4E;
        height = player->unk114;
    } else {
        flag = 0;
        func_1507C3E0(camera->target, &height16, &width, &depth);
        height = height16;
    }
    if (!camera->unk84 & 0x40) { // ORIG: (!flags) & 0x40 is always 0 (sltiu/andi at 0x1512A40C)
        camera->unk35C = camera->unk354 = camera->target->unk180;
        return;
    }
    if (camera->snapToTarget != 0 || (camera->unk84 & 0x400000) || (camera->unk5F0 & 0x40) ||
        func_150A3FC4(camera->x, camera->z, camera->unk644, camera->unk648, &camera->unk35C) == 0) {
        func_1510E8BC((s32)&camera->unk644, (s32)camera->unk648, &camera->unk35C, (s32)&camera->unk360,
                      (s32)&camera->unk640, 0, camera->x, camera->unk35C, camera->z, camera->unk308, 0, 0,
                      -10000.0f, camera->y, 1);
    }
    if (currentLevel == 0x28) {
        camera->unk364 = -10000.0f;
        camera->unk360 = -10000.0f;
    }
    if (camera->unk364 != -10000.0f) {
        camera->unk360 = camera->unk364;
    }
    func_151236D0((u8 *)camera);
    if (heightAboveGround) {} // FAKE: a late use keeps the entry read stored to its home (0x7C)
    if (!(camera->unk84 & 0x10) && camera->target->unk102 == 0 && D_800C3671 == 0 && camera->unk92C == 0 &&
        camera->target->unk17C < camera->unk35C) {
        func_15128774((struct CameraCameraTargetState *)camera, (struct CameraCameraTarget *)camera->target);
    }
    if (camera->unk35C == -10000.0f) {
        if (multiplayerActive) {
            camera->unk35C = camera->target->unk180;
        } else {
            camera->unk35C = 10000.0f;
            camera->unk84 |= 0x800000;
            func_1510E8BC((s32)&camera->unk644, (s32)camera->unk648, &camera->unk35C, (s32)&camera->unk360,
                          (s32)&camera->unk640, 0, camera->x, camera->y, camera->z, camera->unk308, 0, 0,
                          -10000.0f, camera->y, 1);
        }
    } else {
        camera->unk84 &= ~0x800000;
    }
    if (camera->unk364 != -10000.0f) {
        camera->unk360 = camera->unk364;
    }
    if (camera->target->unk137 != 0) {
        camera->unk35C = camera->unk354 = camera->target->y_position;
    }
    if (D_800C3671 != 0 || camera->transitionPhase != 0) {
        camera->unk35C = camera->unk354 = camera->target->unk180;
        return;
    }
    if (((camera->unk2C & 0x100) || camera->unk2C != 0x80) && camera->unk35C < camera->unk360 &&
        camera->unk360 < camera->y) {
        camera->unk35C = camera->unk360;
        camera->unk354 = camera->unk360;
    } else {
        camera->unk354 = camera->unk35C;
    }
    if (camera->unk92C != 0) {
        if ((camera->unk354 == -10000.0f && camera->unk354 < camera->target->unk180) ||
            camera->unk928 < fabsf(camera->unk354 - camera->target->unk180)) {
            camera->unk354 = camera->target->unk180;
        }
    } else if (D_800C3671 == 0 && !(camera->unk84 & 0x20000000)) {
        if ((camera->unk84 & 0x10000000) && camera->unk354 < camera->target->unk180) {
            camera->unk35C = camera->unk354 = camera->target->unk180;
        }
        if (camera->unk2C != 0x80 || ((camera->unk5F0 & 0x80) && camera->target->unk81 != 0) ||
            (camera->unk84 & 0x800)) {
            if (camera->unk354 < camera->followY) {
                camera->unk354 = camera->followY;
            }
        }
    }
    if (!(camera->unk84 & 0x10000000) && camera->unk2C != 0x80) {
        if ((camera->unk5F0 & 1) && flag != 0) {
            camera->unk35C = camera->target->groundY;
        }
        if (camera->unk2C == 0x80) {
            if (camera->y < camera->unk354 + 30.0f) {
                camera->y = camera->unk354 + 30.0f;
            }
            cameraUpdatePitch(camera);
            return;
        }
        if (camera->unk6C8 != 0 && camera->unk730 != 0) {
            camera->unk348 = camera->unk730;
        } else {
            camera->unk348 = camera->unk34C;
        }
    } else {
        camera->unk354 = camera->unk35C;
    }
    camera->unk354 = camera->unk35C + (camera->unk354 - camera->unk35C);
    if (!(camera->unk84 & 0x4000) || func_15125490(camera) == 0) {
        if (camera->target->in_water == 1 && camera->unk2C != 0x80 && camera->unk360 != -10000.0f) {
            camera->unk354 = camera->unk360 + 50.0f;
        }
    }
    if ((camera->unk5F0 & 0x40) && camera->target->unk137 == 0) {
        f32 diff;

        diff = camera->followY - camera->previousTargetY;
        if (diff < -5.0f) {
            camera->unk8D0 = 2;
            camera->unk8C4 += 10.0f;
        } else if (diff > 5.0f) {
            camera->unk8D0 = 1;
            camera->unk8C4 -= 10.0f;
        } else {
            camera->unk8D0 = 0;
            camera->unk8C4 = 0.0f;
        }
        camera->unk8C4 = (camera->unk8C4 < -300.0f) ? -300.0f
                         : (camera->unk8C4 > 300.0f) ? 300.0f : camera->unk8C4;
        springApproach(&camera->unk8CC, camera->unk8C4, &camera->unk8C8, 1.0f, 1.5f, camera->smoothingStep);
        camera->unk354 = camera->followY + camera->unk8CC + height * 0.85f;
        camera->unk354 = (camera->unk354 < camera->target->unk180 + camera->unk348)
                             ? camera->target->unk180 + camera->unk348 : camera->unk354;
        camera->unk354 = (camera->unk354 < camera->unk35C + 50.0f) ? camera->unk35C + 50.0f : camera->unk354;
        camera->unk354 = (camera->unk354 < camera->unk360 + 50.0f) ? camera->unk360 + 50.0f : camera->unk354;
        camera->unk84 |= 0x10000000;
        camera->followRateTarget = 0.0f;
        camera->unk848 = 1;
    } else if (camera->unk848 != 0) {
        camera->followRateTarget = 1.0f;
        camera->unk84 &= ~0x10000000;
        camera->unk8D0 = 0;
        camera->unk848 = 0;
    }
    if (camera->unk2C != 0x100 && camera->target->unk137 == 0 && camera->y < camera->unk35C + 40.0f) {
        camera->y = camera->unk35C + 40.0f;
    }
}
typedef struct Game157840Record {
    s16 halves[4];
} Game157840Record;

/* One edge probe of a view: its state, the sample offset of the last hit, its trend and depth. */
typedef struct Game157840Probe {
    u8 state;
    u8 trend;
    u8 previousTrend;
    u8 pad03;
    s32 value;
    s32 depth;
} Game157840Probe;

/* D_800DC0C0 holds one 0x4C-byte probe set per player view. */
typedef struct Game157840ProbeSet {
    Game157840Probe slots[4];
    u8 side;
    u8 pad31[0x1B];
} Game157840ProbeSet;

void func_100226F0(void *, s32);
extern s32 maxPlayerIndex;
extern Game157840Record D_80089590[];
extern Game157840ProbeSet D_800DC0C0[4];
extern Game157840Record D_800DC200[4][4];

void func_1512ABF8(void) {
    u8 row;
    u8 column;

    for (row = 0; row < 4; row++) {
        column = 0;
        while (column < 4) {
            D_800DC200[row][column] = D_80089590[column];
            if ((maxPlayerIndex > 0) && (maxPlayerIndex < 4)) {
                D_800DC200[row][column].halves[0] *= 0.5f;
                D_800DC200[row][column].halves[1] *= 0.5f;
            }
            if ((currentLevel == 0x1B) || (currentLevel == 0x1E)) {
                D_800DC200[row][column].halves[0] *= 0.75f;
                D_800DC200[row][column].halves[1] *= 0.75f;
            }
            column++;
        }
    }
    func_100226F0(D_800DC0C0, sizeof(D_800DC0C0));
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_157840/func_1512AD54.s")
void func_1512AD54(void *);
extern u8 gamePaused;

void func_1512B100(void *camera) {
    u8 *base;
    s32 state;
    s32 flags;

    base = (u8 *)camera;
    state = *(s32 *)(base + 0x2C);
    if ((state & ~0x100) && (gamePaused == 0) && (D_800C3671 == 0)) {
        if (state != 0x40) {
            flags = *(s32 *)(base + 0x84);
            if ((flags & 8) && !(flags & 0x200) && (base[0x23C] == 0)) {
                if (!(*(s32 *)(base + 0x5F0) & 0x80) && !(*(s32 *)(base + 0x5F0) & 0x40)) {
                    func_1512AD54(camera);
                    return;
                }
            }
        }
        *(s16 *)(base + 0x5F8) = 1;
        *(s16 *)(base + 0x5FC) = 2;
        *(s16 *)(base + 0x5FE) = 0x3C;
    }
}
s32 func_1512B630(u8 *, Game157840Probe *, s32, s32, s32, s32);

/* Packed height sample decoding table: value = base + (mantissa << shift). */
typedef struct Game157840HeightScale {
    s32 shift;
    s32 base;
} Game157840HeightScale;

extern Game157840HeightScale D_80089630[];

void func_1512B1B8(u8 *camera, s32 centerX, s32 unused, s32 referenceDepth) {
    s16 radius;
    s32 depths[640];
    s32 index;
    Game157840Record *record;
    s32 targetY;
    u16 packed;
    s32 start;
    s32 found;

    record = &D_800DC200[camera[0x23D]][*(s16 *)(camera + 0x1B4)];
    radius = record->halves[0];
    targetY = record->halves[1];
    *(f32 *)(camera + 0x60C) += ((f32)radius - *(f32 *)(camera + 0x60C)) * 0.05f;
    radius = (s16)((f32)(s16)*(f32 *)(camera + 0x60C) + 0.5f);
    *(f32 *)(camera + 0x610) += ((f32)targetY - *(f32 *)(camera + 0x610)) * 0.05f;
    start = radius / 4;
    for (index = start; index < radius; index++) {
        if (renderViews[camera[0x23D]].left < (f32)(centerX - index)) {
            packed = (*(u16 **)(camera + 0x8BC))[centerX - index];
            {
                Game157840HeightScale *scale;

                scale = &D_80089630[packed >> 13];
                depths[radius - index] = referenceDepth - ((u32)(scale->base + (((packed >> 2) & 0x7FF) << scale->shift)) >> 3);
                found = func_1512B630(camera, &D_800DC0C0[camera[0x23D]].slots[0], depths[radius - index], index, radius * 3 / 4, 0);
            }
            if (found != 0) {
                index = radius;
            }
        }
    }
    for (index = start; index < radius; index++) {
        if ((f32)(centerX + index) < renderViews[camera[0x23D]].right) {
            packed = (*(u16 **)(camera + 0x8BC))[centerX + index];
            {
                Game157840HeightScale *scale;

                scale = &D_80089630[packed >> 13];
                depths[index + radius] = referenceDepth - ((u32)(scale->base + (((packed >> 2) & 0x7FF) << scale->shift)) >> 3);
                found = func_1512B630(camera, &D_800DC0C0[camera[0x23D]].slots[1], depths[index + radius], index, radius * 3 / 4, 0);
            }
            if (found != 0) {
                index = radius;
            }
        }
    }
}

s32 func_1512B53C(u8 *camera) {
    if (*(s16 *)(camera + 0x5FC) != 0) {
        s32 i;

        *(s16 *)(camera + 0x5F8) = 1;
        for (i = 0; i < renderViews[camera[0x23D]].width; i++) {
            (*(u16 **)(camera + 0x8BC))[i] = 0xFFFC;
        }
        *(f32 *)(camera + 0x60C) = 0.0f;
        *(s16 *)(camera + 0x5FC) -= 1;
        return 1;
    }
    return 0;
}
void func_1512B5FC(Game157840Probe *probe, s32 value, s32 depth) {
    probe->previousTrend = probe->trend;
    if (probe->value < value) {
        probe->trend = 0;
    } else {
        probe->trend = 1;
    }
    probe->depth = depth;
    probe->value = value;
}

s32 func_1512B630(u8 *camera, Game157840Probe *probe, s32 depth, s32 index, s32 arg4, s32 arg5) {
    s16 threshold;

    if (arg5 == 0) {
        threshold = D_800DC200[camera[0x23D]][*(s16 *)(camera + 0x1B4)].halves[2];
    } else {
        threshold = D_800DC200[camera[0x23D]][*(s16 *)(camera + 0x1B4)].halves[3];
    }
    if (*(s32 *)(camera + 0x84) & 0x8000) {
        threshold *= 2;
    }
    if ((threshold < depth) && (index < arg4)) {
        probe->state = 2;
        func_1512B5FC(probe, index, depth);
        return 1;
    }
    if ((threshold < depth) && (arg4 < index)) {
        probe->state = 1;
        func_1512B5FC(probe, index, depth);
        return 1;
    }
    probe->trend = 0;
    probe->state = 0;
    probe->depth = 0xFFFC;
    return 0;
}
extern f32 D_800A367C, D_800A3680, D_800A3684;
extern s32 frameTicks;

s32 func_1512B730(u8 *camera, f32 *offset, s32 unused) {
    Game157840ProbeSet *table = D_800DC0C0;
    s32 result;
    u8 first;
    u8 second;
    u8 third;
    u8 fourth;
    f32 low;
    f32 high;
    s32 timer;

    result = 0;
    first = table[camera[0x23D]].slots[0].state;
    second = table[camera[0x23D]].slots[1].state;
    third = table[camera[0x23D]].slots[2].state;
    fourth = table[camera[0x23D]].slots[3].state;
    low = (f32)table[camera[0x23D]].slots[0].value + 1.0f;
    high = (f32)table[camera[0x23D]].slots[1].value + 1.0f;
    if ((first == 2) && (second != 2)) {
        table[camera[0x23D]].side = 0;
    } else if ((first != 2) && (second == 2)) {
        table[camera[0x23D]].side = 1;
    }
    if ((third == 2) && (fourth != 2)) {
        table[camera[0x23D]].side = 2;
    } else if ((third != 2) && (fourth == 2)) {
        table[camera[0x23D]].side = 3;
    }
    if ((first == 2) || (second == 2)) {
        f32 base = (f32)(D_800DC200[camera[0x23D]][*(s16 *)(camera + 0x1B4)].halves[0] + 1);
        if ((first == 2) && (second == 2)) {
            if ((*(u8 **)(camera + 0x3D0))[0xAD] != 1) {
                if ((*(u8 **)(camera + 0x3D4))[0x120] == 0) {
                    *(s16 *)(camera + 0x5FE) -= frameTicks;
                    if (*(s16 *)(camera + 0x5FE) < 0) {
                        *(s16 *)(camera + 0x5FE) = 0;
                    }
                }
            }
            if (*(s32 *)(camera + 0x2C) != 0x80) {
                *(s16 *)(camera + 0x3F0) = 0x1E;
            }
            if (table[camera[0x23D]].slots[1].value < table[camera[0x23D]].slots[0].value) {
                *offset = base - low;
            } else if (table[camera[0x23D]].slots[0].value < table[camera[0x23D]].slots[1].value) {
                *offset = high - base;
            } else if (table[camera[0x23D]].side == 0) {
                *offset = base - low;
            } else {
                *offset = high - base;
            }
        } else {
            *(s16 *)(camera + 0x3F0) = 0;
            *(s16 *)(camera + 0x5FE) = 0x3C;
            if (table[camera[0x23D]].slots[0].state == 2) {
                if (camera[0x23C] != 0) { // ORIG: target loads camera[0x23C] (lbu at 0x1512B96C, beqzl 0x1512B970) and keeps both identical arms (0x1512B978-0x1512B994, 0x1512B998-0x1512B9B4)
                    *offset = base - ((f32)table[camera[0x23D]].slots[0].value + 1.0f);
                } else {
                    *offset = base - ((f32)table[camera[0x23D]].slots[0].value + 1.0f);
                }
            } else if (camera[0x23C] != 0) { // ORIG: target loads camera[0x23C] (lbu at 0x1512B9B8, delay-slot copy 0x1512B968; beqzl 0x1512B9BC) and keeps both identical arms (0x1512B9C4-0x1512B9E0, 0x1512B9E4-0x1512B9FC)
                *offset = ((f32)table[camera[0x23D]].slots[1].value + 1.0f) - base;
            } else {
                *offset = ((f32)table[camera[0x23D]].slots[1].value + 1.0f) - base;
            }
        }
        result = 1;
        *(f32 *)(camera + 0x26C) = D_800A367C;
    } else {
        table[camera[0x23D]].slots[0].state = 4;
        table[camera[0x23D]].slots[1].state = 4;
        *offset = *offset - *offset * D_800A3680;
        *(s16 *)(camera + 0x5FE) = 0x3C;
    }
    timer = *(s16 *)(camera + 0x3F0);
    if (timer != 0) {
        *(s16 *)(camera + 0x3F0) = timer - frameTicks;
        if (*(s16 *)(camera + 0x3F0) < 0) {
            *(s16 *)(camera + 0x3F0) = 0;
        }
        if (*(f32 *)(camera + 0x3F4) == -1.0f) {
            *(f32 *)(camera + 0x3F4) = *(f32 *)(camera + 0x374);
            *(f32 *)(camera + 0x3F8) = *(f32 *)(camera + 0x348);
            *(f32 *)(camera + 0x374) = 150.0f;
            *(f32 *)(camera + 0x348) = D_800A3684;
        }
    } else if (*(f32 *)(camera + 0x3F4) != -1.0f) {
        *(f32 *)(camera + 0x374) = *(f32 *)(camera + 0x3F4);
        *(f32 *)(camera + 0x348) = *(f32 *)(camera + 0x3F8);
        *(f32 *)(camera + 0x3F4) = -1.0f;
        *(f32 *)(camera + 0x3F8) = -1.0f;
    }
    return result;
}

typedef struct Game1512BB10Probe {
    s32 type;
    u8 pad04[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 field20;
    u8 pad24[4];
    f32 field28;
    u8 pad2C[0x14];
    f32 field40;
    u8 pad44[0x13C];
    f32 floor180;
    u8 pad184[4];
    s32 field188;
    u8 pad18C[0x18C];
    u8 *owner;
    u8 pad31C[0x10];
} Game1512BB10Probe;

s32 func_15044380(f32, f32, f32, void *, s32, s32);
extern u8 collisionSetEnabled[];
extern f32 D_800A3688;
extern f32 D_800A368C;
extern f32 D_800A3690;
extern u8 D_800CBDD2;
extern u8 D_800CBDD3;
extern u8 D_800CBDD4;

void func_1512BB10(u8 *camera) {
    s32 savedDD3;
    s32 flag;
    Game1512BB10Probe probe;
    s32 hit;
    s32 savedFlag2;
    s32 savedFlag1;
    s32 savedDD4;

    flag = 0;
    if (!(*(s32 *) (camera + 0x84) & 0x40000) && ((*(u8 **) (camera + 0x3D4))[0x95] == 0) &&
        *(s32 *) (camera + 0x2C) != 0x40 && !(*(s32 *) (camera + 0x84) & 0x80) && !(*(s32 *) (camera + 0x84) & 0x200)) {
        savedFlag2 = collisionSetEnabled[2];
        savedFlag1 = collisionSetEnabled[1];
        if (*(s32 *) (camera + 0x5F0) & 0x800) {
            *(f32 *) (camera + 0x94C) = 20.0f;
            *(f32 *) (camera + 0x950) = 40.0f;
        } else if (*(s32 *) (camera + 0x5F0) & 0x10) {
            *(f32 *) (camera + 0x94C) = 20.0f;
            *(f32 *) (camera + 0x950) = 72.0f;
        } else if (*(f32 *) (camera + 0x374) > 580.0f) {
            *(f32 *) (camera + 0x94C) = 70.0f;
            *(f32 *) (camera + 0x950) = 140.0f;
        } else if (currentLevel == 0x31 && camera[0x23E] == 3) {
            flag = 1;
            *(f32 *) (camera + 0x94C) = 20.0f;
            *(f32 *) (camera + 0x950) = 50.0f;
        } else {
            if ((*(s16 *) (camera + 0x73C) != 0 && *(s16 *) (camera + 0x73C) != 1 && *(s16 *) (camera + 0x73C) != 3) ||
                ((*(u8 **) (camera + 0x3D0))[0x102] != 0 &&
                 (*(f32 *) (camera + 0x2B0) != *(f32 *) (*(u8 **) (camera + 0x3D0) + 0x14) ||
                  *(f32 *) (camera + 0x2B8) != *(f32 *) (*(u8 **) (camera + 0x3D0) + 0x1C))) ||
                (*(u8 **) (camera + 0x3D4))[0x1B3] != 0) {
                *(f32 *) (camera + 0x94C) = 20.0f;
                *(f32 *) (camera + 0x950) = 20.0f;
            } else if ((*(u8 **) (camera + 0x3D0))[0x102] != 0) {
                flag = 1;
                *(f32 *) (camera + 0x94C) = 25.0f;
                *(f32 *) (camera + 0x950) = 30.0f;
            } else {
                *(f32 *) (camera + 0x94C) = 30.0f;
                *(f32 *) (camera + 0x950) = 60.0f;
            }
        }
        if (camera[0x23C] != 0) {
            *(f32 *) (camera + 0x954) = 0.0f;
            *(f32 *) (camera + 0x95C) = *(f32 *) (camera + 0x94C);
            *(f32 *) (camera + 0x958) = 0.0f;
            *(f32 *) (camera + 0x960) = *(f32 *) (camera + 0x950);
        } else {
            springApproach((f32 *) (camera + 0x95C), *(f32 *) (camera + 0x94C), (f32 *) (camera + 0x954), 4.0f, 6.0f,
                          *(f32 *) (camera + 0x7B4));
            springApproach((f32 *) (camera + 0x960), *(f32 *) (camera + 0x950), (f32 *) (camera + 0x958), 4.0f, 6.0f,
                          *(f32 *) (camera + 0x7B4));
        }
        probe.type = 0x2D;
        probe.owner = camera;
        probe.x = *(f32 *) (camera + 0x2F8);
        if (*(s32 *) (camera + 0x5F0) & 0x800) {
            probe.y = *(f32 *) (camera + 0x18C) + *(f32 *) (camera + 0x2FC);
        } else {
            probe.y = *(f32 *) (camera + 0x2FC);
        }
        probe.z = *(f32 *) (camera + 0x300);
        probe.field188 = *(s32 *) (camera + 0x644);
        probe.field28 = probe.y - *(f32 *) (camera + 0x354);
        probe.floor180 = *(f32 *) (camera + 0x354);
        probe.field20 = 0.0f;
        probe.field40 = *(f32 *) (camera + 0x37C);
        if ((*(s32 *) (camera + 0x84) & 0x80000000) || currentLevel == 0x37) {
            collisionSetEnabled[2] = 0;
        }
        if (*(s32 *) (camera + 0x84) & 0x10000) {
            collisionSetEnabled[1] = 0;
        }
        D_800CBDD2 = 1;
        savedDD3 = D_800CBDD3;
        if ((*(u8 **) (camera + 0x3D0))[0x102] != 0) {
            D_800CBDD3 = 1;
        } else {
            D_800CBDD3 = 0;
        }
        savedDD4 = D_800CBDD4;
        if (camera[0x23C] != 0 || (*(s32 *) (camera + 0x2C) == 0x100 && flag == 0)) {
            D_800CBDD4 = 1;
        } else {
            D_800CBDD4 = 0;
        }
        hit = func_15044380(*(f32 *) (camera + 0x304), *(f32 *) (camera + 0x308), *(f32 *) (camera + 0x30C), &probe, 0, 0);
        D_800CBDD4 = savedDD4;
        D_800CBDD2 = 0;
        D_800CBDD3 = savedDD3;
        collisionSetEnabled[2] = savedFlag2;
        collisionSetEnabled[1] = savedFlag1;
        if (hit != 0) {
            camera[0x3E8] = 0;
            *(f32 *) (camera + 0x26C) = D_800A3688;
        } else {
            camera[0x3E8] = 1;
            *(f32 *) (camera + 0x26C) += (1.0f - *(f32 *) (camera + 0x26C)) * D_800A368C;
        }
        *(f32 *) (camera + 0x2F8) = probe.x;
        if (*(s32 *) (camera + 0x2C) != 0x100) {
            if (*(s32 *) (camera + 0x5F0) & 0x800) {
                *(f32 *) (camera + 0x2FC) = probe.y - *(f32 *) (camera + 0x18C);
            } else {
                *(f32 *) (camera + 0x2FC) = probe.y;
            }
        }
        *(f32 *) (camera + 0x300) = probe.z;
        if (currentLevel != 0x1B && hit != 0 && *(s32 *) (camera + 0x2C) != 0x100) {
            f32 height;
            func_1510E8BC(0, 0, &height, 0, 0, 0, *(f32 *) (camera + 0x2F8), *(f32 *) (camera + 0x2FC),
                          *(f32 *) (camera + 0x300), *(f32 *) (camera + 0x308), 0, 0, D_800A3690,
                          *(f32 *) (camera + 0x2FC), 1);
            if (*(f32 *) (camera + 0x2FC) < height + 40.0f) {
                *(f32 *) (camera + 0x2FC) = height + 40.0f;
            }
        }
    } else {
        camera[0x3E8] = 1;
    }
    func_151236D0(camera);
}
void func_15123A54(u8 *);
void func_1512C150(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1512C068(u8 *camera) {
    f32 dz;
    f32 distance;
    f32 dx;
    f32 turnFactor;
    s32 state;

    if (*(f32 *)(camera + 0x390) < 180.0f) {
        turnFactor = 2.0f;
    } else {
        turnFactor = -2.0f;
    }
    state = *(s32 *)(camera + 0x2C);
    if ((state != 0x80) && (state != 0x40)) {
        dx = *(f32 *)(camera + 0x2F8) - *(f32 *)(camera + 0x2BC);
        dz = *(f32 *)(camera + 0x300) - *(f32 *)(camera + 0x2C4);
        distance = sqrtf((dx * dx) + (dz * dz));
        *(f32 *)(camera + 0x370) = distance;
        if (distance < 42.0f) {
            *(f32 *)(camera + 0x384) = *(f32 *)(camera + 0x37C) - 45.0f * turnFactor;
            *(f32 *)(camera + 0x5CC) = 0.0f;
            func_15123A54(camera);
            *(s32 *)(camera + 0x240) |= 2;
        }
    }
    func_1512C150(camera);
}
f32 angleDeltaDegrees(f32, f32);
extern f32 D_800A3694;
extern f32 D_800A3698;

void func_1512C150(void *camera) {
    f32 delta;

    *(f32 *)((u8 *)camera + 0x5CC) += D_800A3694;
    *(f32 *)((u8 *)camera + 0x5CC) = MIN(1.0f, *(f32 *)((u8 *)camera + 0x5CC));
    if (*(f32 *)((u8 *)camera + 0x5CC) == 1.0f) {
        *(f32 *)((u8 *)camera + 0x384) = D_800A3698;
        *(s32 *)((u8 *)camera + 0x240) &= ~2;
        return;
    }
    delta = angleDeltaDegrees(*(f32 *)((u8 *)camera + 0x384), *(f32 *)((u8 *)camera + 0x37C));
    *(f32 *)((u8 *)camera + 0x384) += delta * *(f32 *)((u8 *)camera + 0x5CC);
}
void func_1512C200(s32 unused) {

}
typedef struct GameC20CVector {
    f32 value[3];
} GameC20CVector;

typedef struct GameC20CActor {
    u8 pad0[0x2A4];
    GameC20CVector previous;
    u8 pad2B0[0x48];
    GameC20CVector current;
    u8 pad304[0x78];
    f32 headingDegrees;
    u8 pad380[0x5B0];
    f32 angle;
    u8 pad934[4];
    f32 radius;
    GameC20CVector anchor;
    u8 pending;
} GameC20CActor;

void wrapDegreesInPlace(f32 *);
void vec3Scale(void *, f32, void *);
void vec3UnitDirection(void *, void *, void *);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
extern f32 D_800895B0;

#define SQUARE(x) ((x) * (x))

void func_1512C20C(GameC20CActor *camera) {
    if (camera->pending) {
        f32 distance;
        GameC20CVector point;
        GameC20CVector direction;
        GameC20CVector unused;
        f32 delta;

        distance = sqrtf(SQUARE(camera->current.value[2] - camera->anchor.value[2]) +
                         SQUARE(camera->current.value[0] - camera->anchor.value[0]));
        point = camera->current;
        if (distance < camera->radius) {
            GameC20CVector previous;
            f32 opposite;
            f32 angle;

            previous = camera->previous;
            previous.value[1] = 0.0f;
            point.value[1] = 0.0f;
            camera->anchor.value[1] = 0.0f;
            vec3UnitDirection(&camera->anchor, &point, &direction);
            opposite = func_15048FC8(direction.value) - 180.0f;
            wrapDegreesInPlace(&opposite);
            vec3UnitDirection(&previous, &point, &unused);
            vec3Scale(&direction, camera->radius, &direction);
            point.value[0] = direction.value[0] + camera->anchor.value[0];
            point.value[1] = 0.0f;
            point.value[2] = direction.value[2] + camera->anchor.value[2];
            distance = sqrtf(SQUARE(previous.value[2] - point.value[2]) + SQUARE(previous.value[0] - point.value[0]));
            vec3Delta(&point, &previous, &direction);
            angle = func_15048FC8(direction.value);
            wrapDegreesInPlace(&angle);
            camera->angle = angle;
            delta = angleDeltaDegrees(opposite, angle);
            if (fabsf(delta) < 35.0f) {
                if (delta <= 0.0f) {
                    delta = 5.0f;
                } else {
                    delta = -5.0f;
                }
                func_1508EF80(point.value, camera->anchor.value, delta, point.value);
            }
            D_800895B0 = distance;
            point.value[1] = camera->current.value[1];
            camera->current = point;
        } else {
            D_800895B0 = 0.0f;
            camera->angle = camera->headingDegrees;
        }
    } else {
        D_800895B0 = 0.0f;
        camera->angle = 0.0f;
    }
    camera->pending = 0;
}

s32 func_1512C47C(s32 unused) {
    return 1;
}

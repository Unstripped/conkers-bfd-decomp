#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_14F8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15122440
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#ifdef NON_MATCHING
#include "game_vec.h"

typedef struct D2B3Cam {
    u8 pad0[0x23C];
    u8 snapToTarget;
    u8 pad23D[0x7F];
    f32 targetPos[3];
    u8 pad2C8[0x30];
    f32 pos[3];
    u8 pad304[0x40];
    f32 dy344;
    f32 dy348;
    u8 pad34C[8];
    f32 baseY;
    u8 pad358[4];
    f32 minY;
    u8 pad360[10];
    u16 flags36A;
    u16 *modePtr;
    f32 reach;
    f32 maxReach;
    u8 pad378[0x24];
    f32 heading;
    u8 pad3A0[0x20];
    f32 vel[3];
    u8 pad3CC[4];
    struct struct127 *target;
    u8 pad3D4[8];
    f32 yawStore;
    u8 pad3E0[8];
    u8 pad3E8;
    u8 pad3E9[0x1FF];
    f32 smooth;
    f32 smoothTarget;
    s32 flags5F0;
    u8 pad5F4[0x1C0];
    f32 unk7B4;
    u8 pad7B8[0xB4];
    f32 pitchOverride;
} D2B3Cam;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_1512A390(void *);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void vec3UnitDirection(f32 *, f32 *, f32 *);
extern Vec3f D_800894C8;
extern f32 D_800894C0;
extern f32 D_800A3480, D_800A3484, D_800A3488, D_800A348C, D_800A3490, D_800A3494, D_800A3498;

void func_15122440(D2B3Cam *cam) {
    Vec3f v = D_800894C8;
    f32 horiz;
    f32 yaw;
    f32 pitch;
    f32 yawSin;
    f32 yawCos;
    Vec3f goal;
    f32 speed, limit;

    yaw = (cam->target->yawDegrees + 90.0f) * D_800A3480;
    func_1512A390(cam);
    if (!(cam->flags5F0 & 1) && cam->target->unk102 == 0) {
        yaw = cam->heading - D_800A3484;
    }
    if (D_800A3488 != cam->pitchOverride) {
        pitch = cam->pitchOverride;
    } else if (cam->target->health == 0) {
        pitch = 0.0f;
    } else {
        pitch = (cam->target->unk102 != 0 ? 10.0f : 0.0f) + cam->target->pitchDegrees;
    }
    if (cam->target->unk102 != 0) {
        pitch *= 0.5f;
    }
    pitch = pitch < -88.0f ? -88.0f : (pitch > 88.0f ? 88.0f : pitch);
    if (fabsf(D_800894C0 - pitch) < 10.0f) {
        pitch = D_800894C0;
    } else {
        D_800894C0 = pitch;
    }
    pitch = pitch * D_800A348C;
    cameraUpdateTargetYawDelta((struct108 *)cam);
    if (*cam->modePtr & 0x10) {
        v.x = 150.0f;
    } else {
        v.x = cam->maxReach;
    }
    if (cam->target->unk102 != 0 && cam->pad3E8 == 0) {
        if (cam->reach < cam->maxReach) {
            v.x = cam->reach;
        }
    }
    horiz = func_15047C00(pitch) * v.x;
    v.y = func_15047D60(pitch) * v.x;
    v.x = horiz;
    yawSin = func_15047D60(yaw);
    yawCos = func_15047C00(yaw);
    cam->yawStore = yaw;
    v.z = -v.x * yawSin;
    v.x = v.x * yawCos;
    if (v.y < -200.0f) {
        v.y = -200.0f;
    } else if (v.y > 200.0f) {
        v.y = 200.0f;
    }
    goal.x = v.x = v.x + cam->targetPos[0];
    goal.y = v.y = v.y + cam->targetPos[1];
    goal.z = v.z = v.z + cam->targetPos[2];
    speed = 1.0f;
    if (cam->snapToTarget != 0) {
        cam->pos[0] = goal.x;
        cam->pos[1] = goal.y;
        cam->pos[2] = goal.z;
        cam->vel[0] = 0.0f;
        cam->vel[1] = 0.0f;
        cam->vel[2] = 0.0f;
    } else {
        speed = speed + speed;
        limit = D_800A3490 + D_800A3494;
        if (cam->target->unk102 != 0) {
            speed = speed + speed;
            limit = limit + limit;
        }
        springApproach(&cam->pos[0], goal.x, &cam->vel[0], speed, limit, cam->unk7B4);
        springApproach(&cam->pos[1], goal.y, &cam->vel[1], speed, limit, cam->unk7B4);
        springApproach(&cam->pos[2], goal.z, &cam->vel[2], speed, limit, cam->unk7B4);
    }
    if (cam->target->unk102 == 0 && !(cam->flags36A & 0x10)) {
        Vec3f dir;
        if (sqrtf((cam->pos[0] - cam->targetPos[0]) * (cam->pos[0] - cam->targetPos[0]) +
                  (cam->pos[1] - cam->targetPos[1]) * (cam->pos[1] - cam->targetPos[1]) +
                  (cam->pos[2] - cam->targetPos[2]) * (cam->pos[2] - cam->targetPos[2])) < 120.0f) {
            vec3UnitDirection(&cam->targetPos[0], &cam->pos[0], &dir.x);
            cam->pos[0] = cam->targetPos[0] + 120.0f * dir.x;
            cam->pos[1] = cam->targetPos[1] + 120.0f * dir.y;
            cam->pos[2] = cam->targetPos[2] + 120.0f * dir.z;
        }
    }
    if (cam->pos[1] < cam->minY + 30.0f) {
        cam->pos[1] = cam->minY + 30.0f;
    }
    cam->smooth = cam->smooth + (cam->smoothTarget - cam->smooth) * D_800A3498;
    cam->dy344 = cam->pos[1] - cam->baseY;
    cam->dy348 = cam->dy344;
    cam->reach = sqrtf((cam->pos[0] - cam->targetPos[0]) * (cam->pos[0] - cam->targetPos[0]) +
                       (cam->pos[2] - cam->targetPos[2]) * (cam->pos[2] - cam->targetPos[2]));
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_14F8F0/func_15122440.s")
#endif
typedef struct Game14F8F0Actor {
    u8 pad0[0x84];
    s32 flags;
    u8 pad88[0x54];
    s32 state;
    u8 padE0[0x1B8];
    s16 enabled;
    u8 pad29A[0x22];
    f32 first[3];
    f32 second[3];
    u8 pad2D4[0x24];
    f32 origin[3];
    u8 pad304[0x78];
    f32 field37C;
    u8 pad380[0x10];
    f32 field390;
    u8 pad394[8];
    f32 field39C;
    u8 pad3A0[0x414];
    f32 field7B4;
    u8 pad7B8[0x11C];
    f32 field8D4;
    f32 field8D8;
    f32 field8DC;
} Game14F8F0Actor;

f32 angleDeltaDegrees(f32, f32);
void func_15123A54(void *);
void func_1512A390(void *);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
void func_1512E140(void *);
extern f32 D_800A34A0;

void func_15122980(Game14F8F0Actor *arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp30;

    if (arg0->state != 4) {
        vec3Delta(arg0->origin, arg0->second, sp44);
        vec3Delta(arg0->origin, arg0->first, sp38);
        sp34 = func_15048FC8(sp44);
        sp30 = func_15048FC8(sp38);
        if (arg0->enabled == 0) {
            arg0->field8D4 = 0.0f;
        } else if ((arg0->flags & 0x100000) ||
                   ((arg0->field390 > 180.0f) &&
                    (arg0->field390 < 270.0f))) {
            arg0->field8D4 = 0.75f;
        } else {
            arg0->field8D4 = 0.5f;
        }
        springApproach(&arg0->field8DC, arg0->field8D4,
                        &arg0->field8D8, 1.0f, 2.0f, arg0->field7B4);
        arg0->field37C += angleDeltaDegrees(sp34, sp30) * arg0->field8DC;
        arg0->field39C = arg0->field37C * D_800A34A0;
    }
    func_15123A54(arg0);
    func_1512E140(arg0);
    func_1512A390(arg0);
}

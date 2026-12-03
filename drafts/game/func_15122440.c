// func_15122440 (src/game/game_14F8F0.c): stage 5: full=151 text=151 reloc=0 shape=32; D8AY structural rewrite (file keeps D8AT's park, full=126 shape=65); permuter score 3515 vs D8AT 5982; 367 vs 364 insns (extra nops/lui from FP scheduling), frame 0x78/s0 equal. Target-confirmed structure: v.y clamp is the nested ternary 'v.y = v.y < -200.0f ? -200.0f : (v.y > 200.0f ? 200.0f : v.y);' (same shape as pitch); goal copies 'v.x += targetPos.x; ...; { Vec3f goal; f32 speed, limit; goal.x = v.x; ...' (the block's .bgnb keeps as1 from renaming the forwarded reloads, so the target's mov.s f12/f14/f16 survive; v is address-taken so 'goal.x = v.x = e' reloads); D2B3Cam targetPos/pos/vel as Vec3f fields (array-index terms weigh more in cfe, which then evaluates the z square first; fields give x,y,z order). Remaining: FP colouring only. Rule: cfe gives all three f32 ?: results (10/0 select, pitch inner clamp, v.y inner clamp) ONE shared temp (-68, uopt bit 36, adjsave 3.0) coloured before the 0.5-adjsave constants, so it takes f0 and -88/88/200 move to f2/f12; the target colours the constants f0 and the temp f2 (the temp must lose priority or meet an f0 interference). Also dx/dy f2/f12 swapped (target f12/f2), goal-block ugen ring offset (target sums in f4/f10/f6). Permuter 600 s best hint: compute cam->reach before the dy344/dy348 stores.
#include "game_vec.h"

typedef struct D2B3Cam {
    u8 pad0[0x23C];
    u8 snapToTarget;
    u8 pad23D[0x7F];
    Vec3f targetPos;
    u8 pad2C8[0x30];
    Vec3f pos;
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
    Vec3f vel;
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
        pitch = (cam->target->unk102 != 0 ? 10.0f : 0.0f) + cam->target->unkB8;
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
    func_15123070((struct108 *)cam);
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
    v.y = v.y < -200.0f ? -200.0f : (v.y > 200.0f ? 200.0f : v.y);
    v.x += cam->targetPos.x;
    v.y += cam->targetPos.y;
    v.z += cam->targetPos.z;
    {
    Vec3f goal;
    f32 speed, limit;

    goal.x = v.x;
    goal.y = v.y;
    goal.z = v.z;
    speed = 1.0f;
    if (cam->snapToTarget != 0) {
        cam->pos.x = goal.x;
        cam->pos.y = goal.y;
        cam->pos.z = goal.z;
        cam->vel.x = 0.0f;
        cam->vel.y = 0.0f;
        cam->vel.z = 0.0f;
    } else {
        speed = speed + speed;
        limit = D_800A3490 + D_800A3494;
        if (cam->target->unk102 != 0) {
            speed = speed + speed;
            limit = limit + limit;
        }
        springApproach(&cam->pos.x, goal.x, &cam->vel.x, speed, limit, cam->unk7B4);
        springApproach(&cam->pos.y, goal.y, &cam->vel.y, speed, limit, cam->unk7B4);
        springApproach(&cam->pos.z, goal.z, &cam->vel.z, speed, limit, cam->unk7B4);
    }
    }
    if (cam->target->unk102 == 0 && !(cam->flags36A & 0x10)) {
        Vec3f dir;
        if (sqrtf((cam->pos.x - cam->targetPos.x) * (cam->pos.x - cam->targetPos.x) +
                  (cam->pos.y - cam->targetPos.y) * (cam->pos.y - cam->targetPos.y) +
                  (cam->pos.z - cam->targetPos.z) * (cam->pos.z - cam->targetPos.z)) < 120.0f) {
            vec3UnitDirection(&cam->targetPos.x, &cam->pos.x, &dir.x);
            cam->pos.x = cam->targetPos.x + 120.0f * dir.x;
            cam->pos.y = cam->targetPos.y + 120.0f * dir.y;
            cam->pos.z = cam->targetPos.z + 120.0f * dir.z;
        }
    }
    if (cam->pos.y < cam->minY + 30.0f) {
        cam->pos.y = cam->minY + 30.0f;
    }
    cam->smooth = cam->smooth + (cam->smoothTarget - cam->smooth) * D_800A3498;
    cam->dy344 = cam->pos.y - cam->baseY;
    cam->dy348 = cam->dy344;
    cam->reach = sqrtf((cam->pos.x - cam->targetPos.x) * (cam->pos.x - cam->targetPos.x) +
                       (cam->pos.z - cam->targetPos.z) * (cam->pos.z - cam->targetPos.z));
}

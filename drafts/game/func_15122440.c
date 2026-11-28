// func_15122440 (src/game/game_14F8F0.c): stage 5: full=126 text=126 reloc=0 shape=65 (size 1696 OK); D2E1: speed = 1.0f BEFORE if (snapToTarget) + speed = speed + speed in else gives the target single mtc1 1.0->f18 / add.s f0,f18,f18 (142->126; 1.0f+1.0f IS folded, also in func_150492CC). Remaining: goal.x/y/z reloaded from v (lwc1 f12,108) where target mov.s from the add ring temps (cfe chained assign = str v.x; lod v.x; uopt no forwarding: v is a struct-copy-initialised non-vreg); pitch clamp inner cfe ternary temp (adj 2.0) coloured f0 before the -88/88 constant candidates (0.5) -> f0/f2 swap; beqzl/mtc1 f18 delay copy follows from the goal mov.s. Tried (notes .scratch/D2E1/NOTES.md): goal spellings (sep/+=/goal=v/rev chain/scalar goalX/CSE), clamp if/else and flipped compares, v.y clamp as ternary (157); permuter 600s best is not semantics-preserving (pre-clamp v.y)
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
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_150491EC(f32 *, f32 *, f32 *);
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
        func_150495B0(&cam->pos[0], goal.x, &cam->vel[0], speed, limit, cam->unk7B4);
        func_150495B0(&cam->pos[1], goal.y, &cam->vel[1], speed, limit, cam->unk7B4);
        func_150495B0(&cam->pos[2], goal.z, &cam->vel[2], speed, limit, cam->unk7B4);
    }
    if (cam->target->unk102 == 0 && !(cam->flags36A & 0x10)) {
        Vec3f dir;
        if (sqrtf((cam->pos[0] - cam->targetPos[0]) * (cam->pos[0] - cam->targetPos[0]) +
                  (cam->pos[1] - cam->targetPos[1]) * (cam->pos[1] - cam->targetPos[1]) +
                  (cam->pos[2] - cam->targetPos[2]) * (cam->pos[2] - cam->targetPos[2])) < 120.0f) {
            func_150491EC(&cam->targetPos[0], &cam->pos[0], &dir.x);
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

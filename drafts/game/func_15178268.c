// func_15178268 (src/game/game_1A5440.c): stage 3: full=47 text=43 reloc=0 shape=34 (325 vs 328 insns, frame 0x90 OK); R5C round5: FP order is descending adjsave: unnamed quotient cand 252 adj 3.0 (3 refs, 1 live block) coloured first -> f2, target f18 needs adj<=2.0 (live in 2 blocks); heading temploc 0x20 vs 0x1C = target has 1 fewer temp word + 1 more var word (unused f32 local last gives frame 0x98); named scale propagated back; dead 'if (near) {}' between posX/posZ breaks posX memory residency; deadsweep sweep best only 47->46 (if (D_8008CA4C) {})
#include "game_view.h"

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct T2DFollowTarget {
    u8 pad00[0x18];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0xC];
    s16 yOffset;
    s16 radius;
} T2DFollowTarget;

typedef struct T2DFollower {
    u8 pad00[0x10];
    s32 field10;
    T2DFollowTarget *target;
    s32 state;
    s16 flipFlags;
    u8 pad1E[2];
    s16 x;
    s16 field22;
    s16 z;
    s16 velX;
    s16 velZ;
    s16 heading;
    u8 pad2C[4];
    s16 field30;
    s16 field32;
    u8 pad34[7];
    u8 turnRate;
    u8 pad3C[8];
    s16 field44;
} T2DFollower;

f32 func_15048A40(u8);
f32 func_150489B0(u8);
s32 func_150490A8(void *);
u32 func_150ADA20();
extern s32 D_8008CA4C[];
extern f32 D_800A71E0;

void func_15178268(T2DFollower *arg0) {
    s32 sector;
    f32 yawCos;
    s32 turnTo;
    s32 velX;
    s32 step;
    s32 heading;
    s32 angle;
    s32 angleBase;
    s32 turn;
    f32 length;
    f32 posX, posY, posZ;
    s32 randomOffset;
    f32 dir[3];
    struct108 *cam;
    s32 diff;
    f32 yawSin;
    f32 deltaX;
    f32 radius;
    u8 yaw;
    f32 deltaZ;
    T2DFollowTarget *target;
    s32 near;
    s32 absDiff;

    target = arg0->target;
    heading = arg0->heading;
    posX = (f32)target->x;
    posY = (f32)target->y;
    posZ = (f32)target->z;
    if (target->radius >= 0x321) {
        near = 1;
    } else {
        near = 0;
    }
    posY += (f32)target->yOffset;
    deltaX = posX - (f32)target->x;
    deltaZ = posZ - (f32)target->z;
    length = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
    if (length > 100.0f) {
        posX = deltaX * (100.0f / length) + (f32)target->x;
        posZ = deltaZ * (100.0f / length) + (f32)target->z;
    }
    dir[0] = posX - (f32)arg0->x;
    dir[2] = posZ - (f32)arg0->z;
    step = arg0->state & 0xF;
    if (step == 0) {
        angle = func_150490A8(dir);
        angleBase = func_150ADA20() & 0x1F;
        angle += angleBase;
        angle -= 0xF;
        if (near == 0) {
            step = 0xA;
        } else {
            step = 2;
        }
    } else {
        step = step - 1;
        angle = (arg0->state >> 4) & 0xFF;
    }
    arg0->state = ((angle & 0xFF) << 4) | step;
    turnTo = arg0->turnRate;
    if (near != 0) {
        turnTo = turnTo * 2;
    }
    if (heading < angle) {
        turn = turnTo;
    } else {
        turn = -turnTo;
    }
    diff = angle - heading;
    if (diff < 0) {
        absDiff = -diff;
    } else {
        absDiff = diff;
    }
    if (absDiff >= 0x80) {
        turn = -turn;
    }
    heading += turn;
    if (heading < 0) {
        heading += 0x100;
    } else if (heading >= 0x100) {
        heading -= 0x100;
    }
    radius = (f32)target->radius;
    velX = (s32)(func_15048A40((u8)heading) * radius);
    yawCos = func_150489B0((u8)heading);
    arg0->velX = velX;
    arg0->heading = heading;
    arg0->velZ = (s32)(-yawCos * radius);
    randomOffset = (func_150ADA20() & 0x7F) + 0x64;
    if ((f32)(func_150ADA20() & 0x3F) + (posY + 50.0f) < (f32)arg0->field22) {
        arg0->field32 = -randomOffset;
    } else {
        arg0->field32 = randomOffset;
    }
    if (arg0->field30 >= 0x401) {
        arg0->field30 = 0x400;
    } else if (arg0->field30 < -0x400) {
        arg0->field30 = -0x400;
    }
    cam = cameras;
    yaw = (u32)(cam->viewYawDegrees * D_800A71E0);
    yawSin = func_15048A40(yaw);
    yawCos = func_150489B0(yaw);
    diff = (s32)((f32)arg0->velX * yawCos - (f32)arg0->velZ * yawSin);
    if (diff >= 0) {
        arg0->field44 = 0;
    } else {
        arg0->field44 = 4;
        diff = -diff;
    }
    if (diff >= 0x201) {
        sector = 6;
    } else if (diff >= 0x101) {
        sector = 7;
    } else {
        diff = (s32)((f32)arg0->velX * yawSin + (f32)arg0->velZ * yawCos);
        if (diff >= 0) {
            sector = 8;
        } else {
            sector = 9;
        }
    }
    arg0->flipFlags ^= 0x100;
    arg0->field10 = D_8008CA4C[sector];
}

#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A5440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15177F90
 * - func_15178268
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct D2A4Packet {
    s32 f0;
    void *f4;
    s32 f8;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    u8 f1C[3];
    u8 f1F;
    s16 f20;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 f2D;
    u8 f2E;
    u8 f2F;
    u8 f30[4];
    s16 f34;
    s16 f36;
} D2A4Packet;

typedef struct D2A4Child {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xA];
    s16 f2E;
    s16 f30;
    s16 f32;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 f37;
    u8 pad38[0x10];
    s8 f48;
} D2A4Child;

extern s32 D_8008CA64;
void *func_15167A68(); // PROTO: unprototyped in this unit: u8 arg8 is promoted (ucvt candidate, s7)
u32 func_150ADA20();
f32 func_15048A40(u8);
f32 func_150489B0(u8);
void func_10023A10(void *, void *, s32);

void func_15177F90(u8 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 arg9, s32 arg10) {
    D2A4Packet packet;
    D2A4Child *child;
    s32 i;
    s32 count;
    D2A4Child *child2;
    s32 angle;
    f32 sinv;
    f32 cosv;
    f32 dist;
    s32 x;
    s32 y;
    s32 z;

    child = func_15167A68(0x3A, 0, 0x38, 0, arg8, 1);
    if (child == NULL) {
        return;
    }
    if (arg10 == 0) {
        arg10 = 0x118;
    } else {
        arg10 = 0x8C;
    }
    if (arg1 != 0) {
        child->f10 = arg1;
        child->f14 = 0x80000000;
    } else {
        child->f10 = (arg3 << 16) | (arg4 & 0xFFFF);
        child->f14 = arg5 << 16;
    }
    child->f18 = arg3;
    child->f1C = arg4;
    child->f20 = arg5;
    child->f30 = 0;
    child->f32 = 0x320;
    child->f35 = arg0;
    child->f34 = arg2;
    child->f37 = arg9;
    child->f2E = 0;
    packet.f0 = D_8008CA64;
    packet.f4 = child;
    packet.f16 = 0;
    packet.f18 = 0;
    packet.f1A = 0;
    packet.f1F = 6;
    packet.f20 = 0;
    packet.f22 = 0;
    packet.f24 = arg10;
    packet.f26 = arg10;
    packet.f28 = arg7;
    packet.f2A = 0;
    packet.f2C = 0xFF;
    packet.f2D = 0xFF;
    packet.f2E = 0xFF;
    packet.f2F = 0xFF;
    packet.f34 = 0;
    count = arg0; // FAKE: dead store; ends the pre-test block so i = 0 sits in the preheader (shares s3 with arg2) and the hoisted ucvt(arg0) bound takes s4
    for (i = 0; i < arg0; i++) {
        angle = func_150ADA20() & 0xFF;
        sinv = func_15048A40(angle);
        cosv = func_150489B0(angle);
        dist = (func_150ADA20() & 0xFFFF) * 50.0f * 0.0000152587890625f;
        x = (f32)arg3 + dist * sinv;
        z = (f32)arg5 + dist * cosv;
        y = (func_150ADA20() & 0xFF) + arg4 - 0x4E;
        packet.f2B = (func_150ADA20() & 7) + 7;
        packet.fC = 0;
        packet.fE = 0;
        packet.f10 = x;
        packet.f12 = y;
        packet.f14 = z;
        child2 = func_15167A68(0x3B, 0, 0x4C, 0, arg8, 1);
        if (child2 == NULL) {
            return;
        }
        func_10023A10(&packet, (u8 *)child2 + 0x10, 0x38);
        child2->f48 = -1;
    }
}

#include "game_view.h"

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct D2E1FollowTarget {
    u8 pad00[0x18];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0xC];
    s16 yOffset;
    s16 radius;
} D2E1FollowTarget;

typedef struct D2E1Follower {
    u8 pad00[0x10];
    s32 field10;
    D2E1FollowTarget *target;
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
} D2E1Follower;

s32 func_150490A8(void *);
extern s32 D_8008CA4C[];
extern f32 D_800A71E0;

void func_15178268(D2E1Follower *arg0) {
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
    D2E1FollowTarget *target;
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
    {
        f32 distSq;

        deltaX = posX - (f32)target->x;
        deltaZ = posZ - (f32)target->z;
        distSq = deltaX * deltaX + deltaZ * deltaZ;
        length = sqrtf(distSq);
        if (length > 100.0f) {
            length = 100.0f / length;
            posX = deltaX * length + (f32)target->x;
            posZ = deltaZ * length + (f32)target->z;
        }
    }
    dir[0] = posX - (f32)arg0->x;
    dir[2] = posZ - (f32)arg0->z;
    step = arg0->state & 0xF;
    if (step == 0) {
        angle = func_150490A8(dir);
        angleBase = func_150ADA20() & 0x1F; angle = angle + angleBase - 0xF; // FAKE: one source line (no .loc between the call and the sum) keeps as1 from filling the bnez delay slot with addiu -15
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
    arg0->velZ = (s32)(-yawCos * radius);
    arg0->heading = heading;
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
    arg0->field10 = D_8008CA4C[sector];
    arg0->flipFlags ^= 0x100;
}

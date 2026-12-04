// func_1512A390 (src/game/game_157840.c): stage 6 text-identical: full=16 text=0 reloc=16 shape=16; only diff = the -10000.0f/10000.0f/0.85f C literals form the TU's own .rodata pool (9 words = ROM 0x800A3650..0x800A3673, word +4 unreferenced as in ROM) where expected uses D_800A3650..D_800A3670; needs a game_157840 rodata split (pool 0x24 at 0x800A3650; func_1512B1B8's literal moves to .rodata+0x24, placed at 0x800A3678; D_800A3674 between is func_1512AD54's). 1 FAKE: dead if (heightAboveGround) {} keeps the entry store at 0x7C. Left as C in D9AI copy.
#include "types.h"
#include "game_functions.h"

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

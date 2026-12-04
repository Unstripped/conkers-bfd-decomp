#include "types.h"

/*
 * Reviewed source unit: src/game/game_7F710.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game7F710MotionController {
    u8 pad0[0x6B];
    u8 mode;
    s16 targetX;
    s16 targetY;
    s16 targetZ;
} Game7F710MotionController;

typedef struct Game7F710MotionObject {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 field24;
    f32 timer;
    u8 pad2C[0x57];
    s8 field83;
    u8 pad84[0x29];
    s8 fieldAD;
    u8 padAE[0x6A];
    f32 threshold;
    u8 pad11C[0xB0];
    f32 cachedY;
    u8 pad1D0[0x14C];
    Game7F710MotionController *controller;
} Game7F710MotionObject;

void actorStartAnimation(Game7F710MotionObject *, s32, f32, f32, f32, f32, s32);
void func_1505A770(Game7F710MotionObject *);
extern f32 D_8009933C;
extern f32 D_80099340;

void func_15052260(Game7F710MotionObject *actor) {
    Game7F710MotionController *controller;
    f32 factor;

    controller = actor->controller;
    if (controller->mode == 1 || controller->mode == 3) {
        factor = D_8009933C;
    } else {
        factor = 1.0f;
    }
    actor->cachedY = actor->y;
    if (controller->mode < 4) {
        actor->x = actor->x + ((f32)controller->targetX - actor->x) * factor;
        actor->y = actor->y + ((f32)(controller->targetY - 0x50) - actor->y) * factor;
        actor->z = actor->z + ((f32)controller->targetZ - actor->z) * factor;
        actorStartAnimation(actor, 0x14, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        actor->speed = -10.0f;
    } else {
        if ((s32)actor->timer == 0) {
            controller->mode = 0;
        } else {
            actorStartAnimation(actor, 0x38, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        }
        func_1505A770(actor);
    }
    actor->field24 = D_80099340;
    if (actor->y < actor->threshold) {
        actor->field24 = 0.0f;
        actor->speed = 0.0f;
        actor->controller->mode = 0;
        actor->field83 = 0;
        actor->fieldAD = 1;
    }
}
typedef struct {
    u8 pad_0[0x95];
    s8 field_95;
} Game7F710Nested;

typedef struct {
    u8 pad_0[0x24];
    f32 field_24;
    u8 pad_28[0x14];
    f32 field_3C;
    u8 pad_40[0x41];
    s8 field_81;
    u8 pad_82[1];
    s8 field_83;
    u8 pad_84[5];
    s8 field_89;
    u8 pad_8A[0x23];
    s8 field_AD;
    u8 pad_AE[4];
    s16 field_B2;
    u8 pad_B4[4];
    f32 field_B8;
    u8 pad_BC[0x10E];
    u8 field_1CA;
    u8 pad_1CB[0x151];
    Game7F710Nested *field_31C;
} Game7F710State;

void func_15052408(Game7F710State *actor) {
    actor->field_B2 = 0;
    actor->field_31C->field_95 = 0;
    if (actor->field_1CA != 0) {
        actor->field_81 = 0;
        actor->field_83 = 0;
        actor->field_89 = 6;
    }
    actor->field_AD = 0;
    actor->field_24 = 4.0f;
    actor->field_B8 = 0.0f;
    actor->field_3C = 15.0f;
}
void func_15052458(s32 unused) {

}
void actorDestroy(u8 *arg0, s32 arg1);

void func_15052464(u8 *actor) {
    if (actor[0x1CA] == 0) {
        actorDestroy(actor, 1);
    }
}
extern f32 actorFrameDelta;

void func_15052490(void *actor, u16 targetYaw, f32 rate, f32 arg3) {
    u16 temp_v0;

    temp_v0 = *(u16 *)((u8 *)actor + 0x7A);
    arg3 *= actorFrameDelta;
    *(f32 *)((u8 *)actor + 0x40) = (f32) ((f32) (temp_v0 + 0x4000) * 0.005493164f);
    if (((targetYaw - temp_v0) + 0x4000) & 0x8000) {
        *(f32 *)((u8 *)actor + 0xB8) = (f32) (*(f32 *)((u8 *)actor + 0xB8) - (rate * arg3));
        return;
    }
    *(f32 *)((u8 *)actor + 0xB8) = (f32) (*(f32 *)((u8 *)actor + 0xB8) + (rate * arg3));
}
void func_1505250C(void *actor, s32 unused) {
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = *(s16 *)((u8 *)actor + 0xCE);
    temp_v1 = *(s16 *)((u8 *)actor + 0xCC);
    if (temp_v0 != temp_v1) {
        if (temp_v1 < temp_v0) {
            *(s16 *)((u8 *)actor + 0xCC) = (s16) (temp_v1 + ((s32) (temp_v0 - temp_v1) / 12) + 1);
            if (temp_v0 < *(s16 *)((u8 *)actor + 0xCC)) {
                *(s16 *)((u8 *)actor + 0xCC) = temp_v0;
            }
        } else {
            *(s16 *)((u8 *)actor + 0xCC) = (s16) ((temp_v1 + ((s32) (temp_v0 - temp_v1) / 12)) - 1);
            if (*(s16 *)((u8 *)actor + 0xCC) < temp_v0) {
                *(s16 *)((u8 *)actor + 0xCC) = temp_v0;
            }
        }
    }
}

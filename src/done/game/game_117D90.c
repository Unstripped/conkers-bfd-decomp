#include "types.h"

/*
 * Reviewed source unit: src/game/game_117D90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_150EA8E0(s32 arg0) {
    func_150E5AE0();
}
extern s32 placedObjects;

void func_150EA904(s32 arg0, s32 arg1) {
    short tmp3;
    void *temp_v0;
    u8 *tmp1;
    u8 tmp2;

    temp_v0 = ((u8 (*)[0xA0])placedObjects)[arg1];
    if (*(u8 *)((u8 *)temp_v0 + 0x72) == 0xE0) {
        tmp2 = *(u8 *)((u8 *)temp_v0 + 0x73);
        tmp3 = tmp2;
        tmp1 = (u8 *)((u8 *)temp_v0 + 0x73);
        *tmp1 = (u8) (tmp3 | 3);
    }
}
extern s32 frameTicks;

typedef struct Game117D90Object {
    /* 0x00 */ f32 rotation[3];
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0x26];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 pad40[0x1A];
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ f32 spin[3];
    /* 0x6C */ u8 pad6C[2];
    /* 0x6E */ s8 unk6E;
    /* 0x6F */ u8 pad6F[4];
    /* 0x73 */ u8 flags73;
    /* 0x74 */ u8 pad74[8];
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ u8 pad80[0xA];
    /* 0x8A */ u8 timer8A;
} Game117D90Object;

void func_150EA944(Game117D90Object *obj) {
    f32 ticks;
    f32 angle;
    s32 timer;

    if ((obj->flags73 & 3) == 3) {
        ticks = frameTicks;
        obj->rotation[0] += obj->spin[0] * ticks;
        angle = obj->rotation[0];
        if (angle < 0.0f) {
            obj->rotation[0] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            obj->rotation[0] = angle - 360.0f;
        }
        obj->rotation[1] += obj->spin[1] * ticks;
        angle = obj->rotation[1];
        if (angle < 0.0f) {
            obj->rotation[1] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            obj->rotation[1] = angle - 360.0f;
        }
        obj->rotation[2] += obj->spin[2] * ticks;
        angle = obj->rotation[2];
        if (angle < 0.0f) {
            obj->rotation[2] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            obj->rotation[2] = angle - 360.0f;
        }
        timer = obj->timer8A;
        obj->unk5C = obj->unk5C - obj->unk3C * frameTicks;
        obj->unk10 += obj->unk5A * frameTicks;
        obj->unk7C += obj->unk5C * frameTicks;
        obj->unk12 = obj->unk7C >> 3;
        obj->unk14 += obj->unk5E * frameTicks;
        timer -= frameTicks * 4;
        if (timer > 0) {
            obj->timer8A = timer;
            return;
        }
        obj->unk6E = 1;
    }
}

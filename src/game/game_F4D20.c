#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_F4D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150C79BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameF4D20GlobalState {
    u8 pad0[0xA];
    u8 field_A;
} GameF4D20GlobalState;

typedef struct GameF4D20Effect {
    u8 pad0[0x13];
    s8 field_13;
} GameF4D20Effect;

/* A placed object (pool stride 0xA0). */
typedef struct GameF4D20Object {
    u8 pad0[0x10];
    s16 position[3];
    u8 pad16[0x26];
    union {
        s32 word; /* high halfword: the speed */
        s16 high;
    } packedSpeed;
    u8 pad40[0x33];
    u8 flags73;
    u8 pad74[8];
    GameF4D20Effect *effect;
    u8 pad80[0x20];
} GameF4D20Object;

void func_1511650C(void *, s32, s32, f32);
extern GameF4D20GlobalState *gameFlags;
extern GameF4D20Object *placedObjects;

void func_150C7870(GameF4D20Object *object) {
    if (!(gameFlags->field_A & 8)) {
        if (!(placedObjects->flags73 & 4)) {
            func_1511650C(object, 1, 0x353, 1000.0f);
        } else {
            func_1511650C(object, 1, 0x43, 400.0f);
        }
    }
}

void func_150C78E0(void *object) {
    GameF4D20Object *source;

    if (!(*((u8 *)object + 0x73) & 4)) {
        source = &placedObjects[3];
        *(s32 *)((u8 *)object + 0x3C) = -(source->packedSpeed.word & 0xFFFF0000) & 0xFFFF0000;
        func_151150BC(object);
    }
}

void func_150C7930(void *object) {
    GameF4D20Object *source;

    source = &placedObjects[3];
    *(s32 *)((u8 *)object + 0x3C) = source->packedSpeed.word & 0xFFFF0000;
    func_151150BC(object);
}

void func_15116110(void *);

void func_150C7968(GameF4D20Object *object) {
    GameF4D20Object *source;
    GameF4D20Effect *effect;
    s32 value;

    func_15116110(object);
    if (!(object->flags73 & 4)) {
        source = &placedObjects[3];
        effect = object->effect;
        value = source->packedSpeed.high >> 4;
        if (effect != NULL) {
            effect->field_13 = value;
        }
    }
}
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_15179FE0(u8, s16, s16, s16, s8, u16, u16, u8, u8, u8, s32);
extern s32 D_800887F4;
extern f32 D_800A04D0, D_800A04D4;
extern u8 *cameras;

#pragma GLOBAL_ASM("asm/nonmatchings/game_F4D20/func_150C79BC.s")
typedef struct GameF4D20State7C90 {
    u8 pad0[0x1C];
    Gfx *displayList;
    u8 pad20[0x1C];
    s32 flags;
    u8 pad40[0x3C];
    s32 tileSizeIndex;
} GameF4D20State7C90;

void func_150C7C90(GameF4D20State7C90 *state) {
    s32 ult;
    Gfx *gfx;
    s32 index;
    s32 current;
    GameF4D20Object *object;

    current = state->tileSizeIndex;
    if (current == 0) {
        gfx = state->displayList;
        index = 0;
        while ((gfx + index)->settilesize.cmd != -14) { /* G_SETTILESIZE as a signed byte */
            index++;
        }
        state->tileSizeIndex = index;
        current = index;
    }
    gfx = &state->displayList[current];
    object = placedObjectFindById(state->flags & 0xFF);
    ult = -0x29D - object->position[1];
    if (state->flags & 0x8000) {
        ult = 0x344 - ult;
    }
    while (ult < 0) {
        ult += 0x400;
    }
    while (ult >= 0x400) {
        ult -= 0x400;
    }
    gfx->words.w0 &= ~0xFFF;
    gfx->words.w0 |= ult;
}
struct127 *findActorByUniqueId(u8);

void func_150C7D7C(GameF4D20Object *object) {
    struct127 *actor;

    actor = findActorByUniqueId(12);
    object->position[0] = actor->x_position - 30.0f;
    object->position[1] = actor->y_position + 50.0f;
    object->position[2] = actor->z_position + 30.0f;
}

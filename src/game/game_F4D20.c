#include "types.h"
#include "game_functions.h"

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

typedef struct GameF4D20Flags {
    u8 pad0[0x73];
    u8 field_73;
} GameF4D20Flags;

void func_1511650C(void *, s32, s32, f32);
extern GameF4D20GlobalState *gameFlags;
extern void *placedObjects;

void func_150C7870(void *arg0) {
    if (!(gameFlags->field_A & 8)) {
        if (!(((GameF4D20Flags *)placedObjects)->field_73 & 4)) {
            func_1511650C(arg0, 1, 0x353, 1000.0f);
            return;
        }
        func_1511650C(arg0, 1, 0x43, 400.0f);
    }
}
extern void * placedObjects;

void func_150C78E0(void *arg0) {
    u8 *state;

    if (!(*(u8 *)((u8 *)arg0 + 0x73) & 4)) {
        state = placedObjects;
        state += 0x1E0;
        *(s32 *)((u8 *)arg0 + 0x3C) = (s32) (-(*(s32 *)(state + 0x3C) & 0xFFFF0000) & 0xFFFF0000);
        func_151150BC(arg0);
    }
}

void func_150C7930(void *arg0) {
    u8 *temp_v0;

    temp_v0 = placedObjects;
    temp_v0 += 0x1E0;
    *(s32 *)((u8 *)arg0 + 0x3C) = *(s32 *)(temp_v0 + 0x3C) & 0xFFFF0000;
    func_151150BC(arg0);
}
typedef struct {
    u8 pad_0[0x73];
    u8 field_73;
    u8 pad_74[8];
    void *field_7C;
} GameF4D20State;

void func_15116110(void *);

void func_150C7968(GameF4D20State *arg0) {
    u8 *var_v0;
    void *temp_v1;
    s32 value;

    func_15116110(arg0);
    if (!(arg0->field_73 & 4)) {
        var_v0 = placedObjects;
        var_v0 += 0x1E0;
        temp_v1 = arg0->field_7C;
        value = *(s16 *)(var_v0 + 0x3C) >> 4;
        if (temp_v1 != 0) {
            *(s8 *)((u8 *)temp_v1 + 0x13) = value;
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
typedef struct GameF4D20Entry7C90 {
    s8 marker;
    u8 pad1[7];
} GameF4D20Entry7C90;

typedef struct GameF4D20State7C90 {
    u8 pad0[0x1C];
    GameF4D20Entry7C90 *entries;
    u8 pad20[0x1C];
    s32 flags;
    u8 pad40[0x3C];
    s32 index;
} GameF4D20State7C90;

typedef struct GameF4D20Object7C90 {
    u8 pad0[0x12];
    s16 angle;
} GameF4D20Object7C90;

void func_150C7C90(GameF4D20State7C90 *arg0) {
    s32 angle;
    s32 *entry;
    s32 index;
    s32 current;

    current = arg0->index;
    if (current == 0) {
        entry = (s32 *)arg0->entries;
        index = 0;
        while (*(s8 *)((index << 3) + (s32)entry) != -14) { // FAKE: index-first int-cast address keeps the target's addu operand order (entries[index].marker scores 10)
            index++;
        }
        arg0->index = index;
        current = index;
    }
    entry = (s32 *)&arg0->entries[current];
    angle = -0x29D - ((GameF4D20Object7C90 *)placedObjectFindById(arg0->flags & 0xFF))->angle;
    if (arg0->flags & 0x8000) {
        angle = 0x344 - angle;
    }
    while (angle < 0) {
        angle += 0x400;
    }
    while (angle >= 0x400) {
        angle -= 0x400;
    }
    *entry &= ~0xFFF;
    *entry |= angle;
}
/* Call context: findActorByUniqueId: unique active project prototype */
void * findActorByUniqueId(u8);

void func_150C7D7C(void *arg0) {
    void *temp_v0;

    temp_v0 = findActorByUniqueId(0xCU);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x14) - 30.0f);
    *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x18) + 50.0f);
    *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x1C) + 30.0f);
}

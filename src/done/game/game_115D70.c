#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_115D70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct Game115D70State {
    u8 pad0[0x28];
    f32 timer_28;
} Game115D70State;

f32 randomUnitFloat(void);
void func_150E8930();
extern f32 D_800A1378;
extern f32 frameDelta;

void func_150E88C0(Game115D70State *arg0) {
    arg0->timer_28 -= frameDelta;
    if (arg0->timer_28 < 0.0f) {
        arg0->timer_28 = (randomUnitFloat() * D_800A1378) + 201.0f;
        func_150E8930(arg0);
    }
}
typedef struct Game115D70Pair {
    s32 first;
    s32 second;
} Game115D70Pair;

typedef struct Game115D70Spawn {
    s8 active;
    u8 pad1;
    s16 duration;
    s8 size;
    s8 enabled;
    s8 sentinel;
    u8 pad7;
} Game115D70Spawn;

extern Game115D70Pair D_80088A80;
extern u8 D_800BE9EB;
extern s32 weightedRegionList;
void effectBroadcastMessage(Game115D70Pair *, s32, s32, u8);
void func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(Game115D70Spawn *, s32, u8, s32);
void func_150E8A80(void);
void func_150E90DC(void);
void func_10010F30(s32, s32, s32, s16, s32);

void func_150E8930(void) {
    Game115D70Pair sp30;
    Game115D70Spawn sp28;
    s32 active;

    sp30 = D_80088A80;
    effectBroadcastMessage(&sp30, 2, 0, 0x1B);
    func_15164F0C(0, D_800BE9EB, 0, 0xFF, 1);
    sp28.active = 1;
    sp28.duration = (randomU32() % 21U) + 0x14;
    sp28.enabled = 1;
    sp28.size = (randomU32() % 6U) + 3;
    sp28.sentinel = -1;
    func_151D8868(&sp28, 0, 0xFF, 1);
    active = weightedRegionList;
    if (active != 0) {
        func_150E8A80();
        active = weightedRegionList;
    }
    if (active != 0) {
        func_150E90DC();
    }
    func_10010F30(0x4C8, 0x7FFF, 0x40,
                   (s16)(0x200 - (randomU32() & 0x400)), 0);
    func_10010F30(0x4CD, 0x5DC0, 0x40,
                   (s16)(0x200 - (randomU32() & 0x400)), 0);
}

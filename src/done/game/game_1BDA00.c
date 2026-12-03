#include "types.h"

/*
 * Reviewed source unit: src/game/game_1BDA00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game1BDA00CallbackState {
    u8 pad0[0x8A];
    u8 callback_index;
} Game1BDA00CallbackState;

typedef void (*Game1BDA00Callback)(Game1BDA00CallbackState *, void *, u8);

void func_151D33FC(void *, void *);
extern Game1BDA00Callback D_8008D684[];

void func_15190550(Game1BDA00CallbackState *arg0, void *arg1, u8 arg2) {
    Game1BDA00Callback callback;

    if (arg2 == 0x2A) {
        func_151D33FC(arg0, arg1);
    }
    callback = D_8008D684[arg0->callback_index];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
s32 func_1505D024(void *, s32, u16, s32);
extern s32 frameTicks;
extern u8 actors[];

typedef struct Game1BDA00Leaf {
    u8 pad0[0x46];
    s16 field_46;
    u8 pad48[0x3C];
    u8 field_84;
    u8 pad85[0x127];
    s8 field_1AC;
} Game1BDA00Leaf;

typedef struct Game1BDA00Inner {
    u8 pad0[0x31C];
    Game1BDA00Leaf *field_31C;
} Game1BDA00Inner;

/* Countdown that fires one event per elapsed interval for the actor it names. */
typedef struct Game1BDA00Timer {
    s32 interval;
    s32 elapsed;
    u8 *actor;
} Game1BDA00Timer;

typedef struct Game1BDA00Spawner {
    u8 pad0[0x10];
    Game1BDA00Inner *field_10;
    u8 pad14[0x7C];
    Game1BDA00Timer timer;
} Game1BDA00Spawner;

s32 func_151905BC(Game1BDA00Spawner *spawner) {
    s32 interval;
    Game1BDA00Timer *timer;
    Game1BDA00Leaf *leaf;

    timer = &spawner->timer;
    timer->elapsed += frameTicks;
    if (timer->elapsed >= timer->interval) {
        do {
            func_1505D024(spawner->field_10, 0x60021, 0, (timer->actor - actors) / 812);
            interval = timer->interval;
        } while ((timer->elapsed -= interval) >= interval);
    }
    leaf = spawner->field_10->field_31C;
    if (leaf != NULL && leaf->field_84 == 0) {
        leaf->field_46 = 1000;
    }
    return 1;
}

typedef struct Game1BDA00Object {
    u8 pad0[0x10];
    Game1BDA00Inner *field_10;
} Game1BDA00Object;

void func_151906C4(Game1BDA00Object *arg0) {
    Game1BDA00Leaf *leaf = arg0->field_10->field_31C;

    if (leaf) {
        leaf->field_1AC = 0;
    }
}

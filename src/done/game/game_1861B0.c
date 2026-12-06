#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1861B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_1519F400(void *arg0);

void func_15158D00(void *effect) {
    actorRemoveEffectsByObject(effect, *(void **)((u8 *)effect + 0x18));
    effectNodeFree(effect);
}
typedef struct Game58D2CState {
    u8 pad0[0x18];
    u8 *actor;
    u8 slot;
    u8 id;
    u8 pad1E[2];
    f32 position[3];
    u8 state[5];
    u8 flags;
} Game58D2CState;
typedef struct Game58D2CRule { u32 before; u32 after; } Game58D2CRule;
s32 func_15159084(void *, u8);
s32 func_15159120(void *, u8);
s32 func_15159184(void *, u8);
s32 func_15159230(void *, void *, u8);
s32 func_151592B8(void *, u8);
extern void (*D_8008AFD0[])(void *);
extern s8 *D_8008B02C[];
extern Game58D2CRule D_800A6200[];

void func_15158D2C(Game58D2CState *tracker) {
    s32 index;
    u8 result4;
    u8 old0;
    u8 old1;
    u8 old2;
    u8 old3;
    u8 old4;
    u32 after;
    s8 callback;
    Game58D2CRule *rule;

    old0 = tracker->state[0];
    old1 = tracker->state[1];
    old2 = tracker->state[2];
    old3 = tracker->state[3];
    old4 = tracker->state[4];
    if ((tracker->state[0] = func_15159084(tracker->actor, tracker->id)) == 0) {
        tracker->state[1] = func_15159120(tracker->actor, tracker->id);
    } else {
        tracker->state[1] = 2;
    }
    if (tracker->state[0] == 0) {
        if (tracker->state[1] == 0) {
            tracker->state[2] = 1;
        } else {
            tracker->state[2] = func_15159184(tracker->actor, tracker->id);
        }
    } else {
        tracker->state[2] = 0;
    }
    tracker->state[3] = func_15159230(tracker->actor, tracker->position, tracker->state[3]);
    tracker->position[0] = *(f32 *)(tracker->actor + 0x14);
    tracker->position[1] = *(f32 *)(tracker->actor + 0x18);
    tracker->position[2] = *(f32 *)(tracker->actor + 0x1C);
    tracker->state[4] = result4 = func_151592B8(tracker->actor, tracker->id);
    if (tracker->flags & 1) {
        after = (1 << (tracker->state[1] + 3)) | (1 << (tracker->state[2] + 6)) | (1 << (tracker->state[3] + 9)) | (1 << tracker->state[0]) | (1 << (result4 + 13));
        for (index = 0; index != 28; index++) {
            callback = D_8008B02C[tracker->id][index];
            rule = &D_800A6200[index];
            if (callback != -1) {
                u32 before = (1 << old0) | (1 << (old1 + 3)) | (1 << (old2 + 6)) | (1 << (old3 + 9)) |
                             (1 << (old4 + 13));
                if (rule->before == (rule->before | before) && rule->after == (rule->after | after)) {
                    D_8008AFD0[callback](tracker);
                }
            }
        }
    }
}
void func_15158FA4(u8 *effect, u8 *message, u8 messageType) {
    s32 temp_v0;

    temp_v0 = messageType;
    if (temp_v0 == 0) {
        if ((*(s32 *)(effect + 0x18) == *(s32 *)message) ||
            (effect[0x1C] == message[4])) {
            effectNodeDestroy(effect);
        }
    } else if (temp_v0 == 0x2D) {
        temp_v0 = *(s32 *)message;
        if (temp_v0 == *(s32 *)(effect + 0x18)) {
            *(s32 *)(effect + 0x18) = *(s32 *)(message + 4);
            effect[0x1C] = message[9];
        } else if (*(s32 *)(message + 4) == *(s32 *)(effect + 0x18)) {
            u8 *dst = effect;

            *(s32 *)(dst + 0x18) = temp_v0;
            dst[0x1C] = message[8];
        }
    } else if (temp_v0 == 4) {
        if ((*(s32 *)(effect + 0x18) == *(s32 *)message) ||
            (effect[0x1C] == message[4])) {
            func_1519F400(effect);
        }
    }
}
extern f32 D_800A63A0;

s32 func_15159084(void *actor, u8 id) {
    s32 flags;
    s32 result;

    flags = *(s32 *)((u8 *)actor + 0x184) & 0x1F;
    if ((id == 2) || (id == 3)) {
        result = 0;
    } else {
        if ((D_800A63A0 == *(f32 *)((u8 *)actor + 0x118)) && !(flags & 0xA)) {
            result = 1;
        } else if ((*(f32 *)((u8 *)actor + 0x118) < *(f32 *)((u8 *)actor + 0x18)) || (*(u8 *)((u8 *)actor + 0x137) != 0)) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

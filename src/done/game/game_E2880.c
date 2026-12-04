#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E2880.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

void *func_10022EC0(void *, const void *, u32);
void resourceRefAcquire(s32);

void *func_150B53D0(void *owner, s16 lifetime, u8 arg2, s32 arg3) {
    struct {
        void *owner;
        u8 selector;
        u8 pad[3];
        f32 x;
        f32 y;
        void *result;
    } locals;
    s32 duration;
    s32 var_v0;

    var_v0 = -1;
    if (owner == 0) {
        return 0;
    }
    locals.owner = owner;
    locals.selector = *(u8 *)((u8 *)owner + 0x3B);
    locals.x = 0.0f;
    locals.y = 0.0f;
    if (lifetime == var_v0) {
        duration = 0x12C;
    } else {
        duration = lifetime;
    }
    if (lifetime == var_v0) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    locals.result = effectTimedCreate((s16)duration, -1, 0x24, -1, var_v0,
                                  0x23, 0x10, arg2, arg3);
    if (locals.result != 0) {
        func_10022EC0((u8 *)locals.result + 0x28, &locals.owner, 0x10);
        resourceRefAcquire(6);
    }
    return locals.result;
}
typedef struct {
    u8 *owner;
    u8 selector;
    u8 pad[3];
    f32 first;
    f32 second;
} GameE2880Emitter;

f32 randomUnitFloat(void);
void *func_15107700(void *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void func_15107B78(void *, s16, s16, u8, s32);
extern f32 D_8009FC20, D_8009FC24, D_8009FC28, D_8009FC2C;
extern f32 frameDelta;

void func_150B54A8(u8 *effect) {
    u32 first;
    u32 second;
    u8 color[4];
    GameE2880Emitter *state;
    u8 *owner;

    owner = *(u8 **)(effect + 0x28);
    state = (GameE2880Emitter *)(effect + 0x28);
    if (*(s32 *)owner == 0 || state->selector != owner[0x3B] || owner[4] == 0xFF) {
        *(s16 *)(effect + 0xE) = -1;
        return;
    }
    func_1502EA98(owner, 0xFF, 0xFF, 0xFF, 0x1E, 0, 0xA);
    state->first += (D_8009FC20 + randomUnitFloat() * D_8009FC24) * frameDelta;
    while (state->first > 1.0f) {
        color[0] = 0xBA;
        color[1] = 0xD2;
        color[2] = 0xFF;
        color[3] = randomU32() % 126U + 0x82;
        first = randomU32();
        second = randomU32();
        func_15107700(owner, (s16)(first & 0xFF), (s16)(second % 101U - 0x3F),
                      (s16)((randomU32() & 0xF) + 0xF), 4, 129.0f,
                      randomUnitFloat() * 75.0f + 35.0f, 0, 1, color, effect[0xC], effect[1]);
        state->first -= 1.0f;
    }
    state->second += (D_8009FC28 + randomUnitFloat() * D_8009FC2C) * frameDelta;
    while (state->second > 1.0f) {
        second = randomU32();
        func_15107B78(owner, (s16)(second & 0xFF), (s16)(randomU32() % 101U - 0x3F), effect[0xC], effect[1]);
        state->second -= 1.0f;
    }
}
void func_150B57C4(u8 *unused) {
    resourceRefRelease(6);
}

void func_150B57E8(void *effect) {
    func_150B57C4(effect);
    effectNodeDestroyWithViewBuffers(effect);
}
void func_150B5814(void *effect) {
    func_150B57C4(effect);
    effectNodeFreeWithViewBuffers(effect);
}
/* Call context: effectNodeDestroy: unique active declaration in the allowed source */

void func_150B5840(u8 *effect, u8 *message, u8 messageType) {
    s32 temp_t6;
    u8 *temp_v0;

    temp_t6 = messageType;
    temp_v0 = effect + 0x28;
    if (temp_t6 == 0) {
        s32 temp_v1 = *(s32 *)message;

        if ((temp_v1 == *(s32 *)temp_v0) || (temp_v0[4] == *(u8 *)((u8 *)message + 4))) {
            effectNodeDestroy(effect);
        }
    } else if (temp_t6 == 0x2D) {
        if (*(s32 *)message == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)(message + 4);
            *(u8 *)(temp_v0 + 4) = *(u8 *)(message + 9);
        } else if (*(s32 *)(message + 4) == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)message;
            *(u8 *)(temp_v0 + 4) = *(u8 *)(message + 8);
        }
    }
}

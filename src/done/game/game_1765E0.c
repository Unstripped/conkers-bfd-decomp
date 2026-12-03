#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1765E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct Game1765E0EffectHeader {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
    s8 drawCallbackIndex;
    u8 callbackSetIndex;
    u8 data[0x10];
} Game1765E0EffectHeader;

void func_100226F0(void *, s32);

/*
 * Descriptive role: timer_callback_object_create.
 * Allocates 0x28 base bytes plus extraBytes, selects kind 0x23/0x5F from
 * flag bit 1, initializes the signed timer and callback selectors, and
 * clears only bytes +0x14..+0x23. Both kinds share the timer/draw dispatch.
 * arg7 and row are forwarded to the allocator unchanged (row selects the effect list).
 */
void *effectTimedCreate(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, s8 drawCallbackIndex,
                     u8 flags, u8 callbackSetIndex, s32 extraBytes, u8 arg7, s32 row) {
    Game1765E0EffectHeader *object;
    u8 objectKind;
    s32 size;

    size = extraBytes + 0x28;
    objectKind = (flags & 2) ? 0x5F : 0x23;
    object = func_15167A68(objectKind, row, size, 1, arg7, 1);
    if (object == 0) {
        return 0;
    }
    object->timer = initialTimer;
    object->callback_expired = expiryCallbackIndex;
    object->callback_tick = tickCallbackIndex;
    object->drawCallbackIndex = drawCallbackIndex;
    object->flags = flags;
    object->callbackSetIndex = callbackSetIndex;
    func_100226F0(object->data, 0x10);
    return object;
}

/*
 * Descriptive role: timer_callback_object_create_without_draw_callback.
 * Uses draw-callback selector -1 and returns the constructed object, which
 * callers keep. arg6 and row are forwarded unchanged.
 */
void *effectTimedCreateNoDraw(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, u8 flags, u8 callbackSetIndex,
                    s32 extraBytes, u8 arg6, s32 row) {
    return effectTimedCreate(initialTimer, expiryCallbackIndex, tickCallbackIndex, -1, flags, callbackSetIndex, extraBytes, arg6, row);
}
typedef struct Game1765E0Effect {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
} Game1765E0Effect;

extern s32 frameTicks;
extern void (*effectTimedExpiryCallbacks[])(Game1765E0Effect *);
extern void (*effectTimedTickCallbacks[])(Game1765E0Effect *);

/*
 * Descriptive role: timer_callback_object_update.
 * Optionally decrements the signed timer by frameTicks, then invokes the
 * selected tick callback. If negative, the timer permits the expiry callback.
 * Removal requires a negative timer even after any expiry callback and reload.
 */
void effectTimedUpdate(Game1765E0Effect *object) {
    s16 timerValue;
    s8 tickCallbackIndex;
    s8 expiryCallbackIndex;

    if (object->flags & 1) {
        object->timer = object->timer - frameTicks;
    }
    tickCallbackIndex = object->callback_tick;
    if (tickCallbackIndex != -1) {
        effectTimedTickCallbacks[tickCallbackIndex](object);
    }
    timerValue = object->timer;
    if (timerValue < 0) {
        expiryCallbackIndex = object->callback_expired;
        if (expiryCallbackIndex != -1) {
            effectTimedExpiryCallbacks[expiryCallbackIndex](object);
            timerValue = object->timer;
        }
    }
    if (timerValue < 0) {
        effectNodeDestroy(object);
    }
}
void effectNodeReleaseViewBuffers(u8 *node) {
    effectAttachmentViewBuffersRelease(node + 0x14, node);
}

void effectNodeDestroyWithViewBuffers(void *node) {
    effectNodeReleaseViewBuffers(node);
    effectNodeDestroyDefault(node);
}
void effectNodeFreeWithViewBuffers(void *node) {
    effectNodeReleaseViewBuffers(node);
    effectNodeFree(node);
}
typedef struct {
    u8 pad_0[0x13];
    u8 callbackSetIndex;
} Game1765E0State;

extern void (*D_8008A688[])(void);

void func_15149394(Game1765E0State *state) {
    s32 index;

    index = state->callbackSetIndex;
    if (index < 0) {
        index = 0;
    } else if (index >= 0x4A) {
        index = 0;
    }
    D_8008A688[index]();
}
extern void (*D_8008A7B0[])(void);

void func_151493E4(Game1765E0State *state) {
    s32 index;

    index = state->callbackSetIndex;
    if (index < 0) {
        index = 0;
    } else if (index >= 0x4A) {
        index = 0;
    }
    D_8008A7B0[index]();
}
extern void (*effectSetMessageHandlers[])(void *, void *, u8);

void effectSetHandleMessage(void *state, void *arg1, u8 arg2) {
    s32 index;

    index = *(u8 *)((u8 *)state + 0x13);
    if ((index < 0) || (index >= 0x4A)) {
        index = 0;
    }
    if (effectSetMessageHandlers[index] != 0) {
        effectSetMessageHandlers[index](state, arg1, arg2);
    }
}
typedef struct {
    u8 pad_0[0x12];
    s8 drawCallbackIndex;
} Game1765E0DispatchState;

extern s32 (*effectDrawCallbacks[])(s32, Game1765E0DispatchState *, s16);

s32 effectDispatchDraw(s32 arg0, Game1765E0DispatchState *state, s16 arg2) {
    s8 drawIndex;

    drawIndex = state->drawCallbackIndex;
    if (drawIndex != -1) {
        arg0 = effectDrawCallbacks[drawIndex](arg0, state, arg2);
    }
    return arg0;
}
void effectBroadcastMessage(void *, s32, void *, u8);
extern u8 D_800A5770;

void func_151494E0(void *arg0, u8 arg1) {
    effectBroadcastMessage(&D_800A5770, 2, arg0, arg1);
}
void effectOwnerLinkMessage(s32, u8, s32, s32, s32);

void func_15149514(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    effectOwnerLinkMessage(arg0, arg1, arg2, arg3, arg4);
}

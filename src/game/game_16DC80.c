#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_16DC80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151408A4
 * - func_151412BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game16DC80Descriptor {
    u8 field0;
    u8 field1;
    u8 pad2[0x3E];
    u32 flags40;
} Game16DC80Descriptor;

typedef struct Game16DC80Inner {
    u8 pad0[0x44];
    void *field_44;
    u8 pad48[0x11];
    s8 field59;
} Game16DC80Inner;

typedef struct Game16DC80Object {
    u8 pad0[0x110];
    Game16DC80Inner inner;
} Game16DC80Object;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D524();
extern s32 D_800DC9F0;

s32 func_151407D0(void *payload, u32 payloadSize, Game16DC80Descriptor *descriptor,
    u8 updateCallback, u8 updateCallback2, u8 expireCallback, u8 flipFlags, s8 arg7, u8 arg8, s32 arg9) {
    s32 result;
    s32 unused;
    Game16DC80Inner *inner;

    descriptor->field1 = 3;
    descriptor->flags40 |= 0x40400000;
    result = (s32) func_1513D524(descriptor, updateCallback, updateCallback2, expireCallback, 1, flipFlags, payloadSize, arg8, arg9);
    inner = (Game16DC80Inner *)(result + 0x110);
    if (result != 0) {
        func_10022EC0(inner, payload, payloadSize);
        inner->field59 = arg7;
        inner->field_44 = 0;
copy_done: // FAKE: unused label; its block boundary keeps the delay-slot schedule of the stores
        ;
    } else {
        return 0;
    }
    if (result) {
        D_800DC9F0 = D_800DC9F0 + 1;
    }
    return result;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_16DC80/func_151408A4.s")
void func_151411A4(void *effect) {
    effectGeneratedQuadDestroyDefault(effect);
}
void func_151411C4(void *effect) {
    effectGeneratedQuadDestroyFreeDefault(effect);
}
typedef struct Game1411E4State {
    u8 pad_0[0x154];
    void *field_154;
    u8 pad_158[0x10];
    u8 field_168;
} Game1411E4State;

void func_1517E134(void *);
extern u8 D_80089F9C[];
extern s32 D_800DC9F0;

void func_151411E4(Game1411E4State *effect) {
    void **attached = &effect->field_154;

    if (effect->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    (*(void (**)(Game1411E4State *))(D_80089F9C + (effect->field_168 * 4)))(effect);
}
extern u8 D_80089FE4[];

void func_15141250(Game1411E4State *effect) {
    void **attached = &effect->field_154;

    if (effect->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    (*(void (**)(Game1411E4State *))(D_80089FE4 + (effect->field_168 * 4)))(effect);
}
extern s32 maxPlayerIndex;
extern s32 effectGeneratedQuadKinds[];
extern s32 framebufferWidth;
extern s32 framebufferHeight;
extern u16 *depthBuffer;
extern u8 effectListHeads[];
extern u8 effectTraversalDepth[];

typedef struct Game16DC80EffectInner {
    u8 pad0[0x24];
    s32 x[4];
    s32 y[4];
    u8 pad44[0x8];
    u16 depth[4];
} Game16DC80EffectInner;

typedef struct Game16DC80EffectNode {
    u8 pad0[0x8];
    struct Game16DC80EffectNode *next;
} Game16DC80EffectNode;

typedef struct Game16DC80Effect {
    Game16DC80EffectNode node;
    u8 padC[0x58 - 0xC];
    s32 flags;
    u8 pad5C[0x110 - 0x5C];
    Game16DC80EffectInner inner;
} Game16DC80Effect;

void func_151412BC(void) {
    s32 i;
    u8 j;
    u8 k;
    Game16DC80EffectNode *node;
    Game16DC80Effect *effect;
    Game16DC80EffectInner *inner;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            for (node = ((Game16DC80EffectNode **)(effectListHeads + i * 0x1A0))[effectGeneratedQuadKinds[j]]; node != NULL;
                 node = node->next) {
                effect = (Game16DC80Effect *)node;
                if (effect->flags & 0x2000) {
                    effect->inner.depth[0] = effect->inner.depth[1] = effect->inner.depth[2] =
                        effect->inner.depth[3] = 0;
                    if (effect->flags & 0x10) {
                        inner = &effect->inner;
                        for (k = 0; k <= maxPlayerIndex; k++) {
                            if (inner->x[k] >= 0 && inner->x[k] < framebufferWidth && inner->y[k] >= 0 &&
                                inner->y[k] < framebufferHeight) {
                                inner->depth[k] = depthBuffer[inner->x[k] + inner->y[k] * framebufferWidth];
                            } else {
                                inner->depth[k] = 0x7FFF;
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_1514143C(void *effect) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec;
    typedef struct {
        u8 pad[0x44];
        Vec *positionOut;
    } EffectPositionLink;
    typedef struct {
        u8 pad0[0x34];
        f32 x;
        f32 y;
        f32 z;
        u8 pad40[0xD0];
        EffectPositionLink link;
    } Local;
    Local *node = effect;
    EffectPositionLink *link;

    if (node->link.positionOut != 0) {
    def_: // FAKE: unused label; its block boundary keeps the pointer load before the stores
        link = &node->link;
    use: // FAKE: unused label; second block boundary, both are needed
        link->positionOut->x = node->x;
        link->positionOut->y = node->y;
        link->positionOut->z = node->z;
    }
}
f32 randomUnitFloat();                                /* extern */
extern f32 frameDelta;

s32 func_15141478(u8 *effect) {
    struct Range { f32 base, low, high, target, timer, period, rate; };
    struct Output { u8 pad[0x48]; f32 value; };
    struct Output *out = (struct Output *)(effect + 0x110);
    struct Range *range = (struct Range *)(effect + 0x170);

    range->timer -= frameDelta;
    if (range->timer < 0.0f) {
        range->timer = randomUnitFloat() * range->period;
        if (randomU32() & 3) {
            range->target = randomUnitFloat() * (range->base - range->low) + range->low;
        } else {
            range->target = randomUnitFloat() * (range->high - range->base) + range->base;
        }
    }
    out->value = out->value + (range->target - out->value) * range->rate;
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 wrapAngle(f32);                             /* extern */

s32 func_15141564(u8 *effect) {
    typedef struct {
        f32 base;
        f32 scale;
        f32 value;
        f32 velocity;
    } Motion;
    void *pad;
    Motion *motion;
    f32 factor;

    motion = (Motion *)(effect + 0x170);
    factor = func_15047D60(motion->value);
    *(f32 *)((u8 *)effect + 0x158) =
        motion->base + motion->scale * factor;
    motion->value = motion->value + motion->velocity * frameDelta;
    motion->value = wrapAngle(motion->value);
    return 1;
}
s32 func_151415D4(void *effect) {
    typedef struct {
        f32 holdValue, baseValue, rampRange, time, riseStart, riseEnd, fallStart, period, rampRate;
    } EffectPulse;
    typedef struct {
        u8 pad[0x158];
        f32 value;
        u8 pad15C[0x14];
        EffectPulse pulse;
    } Local;
    Local *node = effect;
    EffectPulse *pulse = &node->pulse;
    f32 fall;
    if (pulse->time < pulse->riseStart) {
        node->value = pulse->baseValue;
    } else if (pulse->time < pulse->riseEnd) {
        f32 rise;
        rise = (pulse->time - pulse->riseStart) * pulse->rampRate;
        node->value = pulse->baseValue + (pulse->rampRange * rise);
    } else if (pulse->time < pulse->fallStart) {
        node->value = pulse->holdValue;
    } else {
        fall = 1.0f - ((pulse->time - pulse->fallStart) * pulse->rampRate);
        node->value = pulse->baseValue + (pulse->rampRange * fall);

    }
    pulse->time = pulse->time + frameDelta;

    while (pulse->period < pulse->time) {
        pulse->time = pulse->time - pulse->period;
    }
    return 1;
}
typedef void (*Game16DC80Callback)(u8 *, u8 *, u8);
extern Game16DC80Callback D_8008A02C[];

void func_151416E8(u8 *effect, u8 *payload, u8 message) {
    u8 *selector;
    s8 *state;

    selector = effect + 0x168;
    if (D_8008A02C[*selector] != 0) {
        D_8008A02C[*selector](effect, payload, message);
    }
    state = (s8 *)effect + 0x110;
    if ((message == 0x22) || (message == 0x24) || (message == 0x25)) {
        if (*payload == (u8)state[0x58]) {
            switch (message) {
                case 0x22:
                    effectNodeDestroy(effect);
                    return;
                case 0x24:
                    state[0x59] = -1;
                    return;
                case 0x25:
                    state[0x59] = 2;
                    break;
            }
        }
    }
}
typedef struct {
    s32 field_0;
    s32 field_4;
} Game16DC80Pair;

void effectBroadcastMessage(s32 *, s32, u8 *, u8);
extern Game16DC80Pair D_8008A074;

void func_151417C4(u8 id, u8 messageType) {
    u8 payload[1];
    /* Keep a real two-element array: casting a pair to s32 * does not make
     * its scalar members an array for the callee's indexed ID reads. */
    union { Game16DC80Pair pair; s32 ids[2]; } message;

    message.pair = D_8008A074;
    payload[0] = id;
    effectBroadcastMessage(message.ids, 2, payload, messageType);
}
s32 func_15141818(s32 unused1, s32 unused2) {
    return 0;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

void func_1514182C(u8 *effect, f32 *origin, f32 distance, f32 extension, f32 rotationXDegrees, f32 rotationZDegrees) {
    f32 dx, dy, dz;
    f32 matrix[4][4];

    func_150A8050(matrix, rotationXDegrees, 0.0f, rotationZDegrees);
    matrix[3][0] = origin[0];
    matrix[3][1] = origin[1];
    matrix[3][2] = origin[2];
    matrixTransformPoint(matrix, 0.0f, distance, 0.0f, (f32 *)(effect + 0x34), (f32 *)(effect + 0x38), (f32 *)(effect + 0x3C));
    dx = (*(f32 *)(effect + 0x34) - origin[0]) * extension;
    dy = (*(f32 *)(effect + 0x38) - origin[1]) * extension;
    dz = (*(f32 *)(effect + 0x3C) - origin[2]) * extension;
    *(f32 *)(effect + 0x40) = *(f32 *)(effect + 0x34) + (dx * 500.0f);
    *(f32 *)(effect + 0x44) = *(f32 *)(effect + 0x38) + (dy * 500.0f);
    *(f32 *)(effect + 0x48) = *(f32 *)(effect + 0x3C) + (dz * 500.0f);
}
void func_1514182C(u8 *, f32 *, f32, f32, f32, f32);

s32 func_15141928(void *effect) {
    f32 *rotationSource;

    rotationSource = *(f32 **)((u8 *)effect + 0x178);
    func_1514182C(effect,
                  (f32 *)((u8 *)effect + 0x17C),
                  *(f32 *)((u8 *)effect + 0x170),
                  *(f32 *)((u8 *)effect + 0x174),
                  rotationSource[0],
                  rotationSource[2]);
    return 1;
}

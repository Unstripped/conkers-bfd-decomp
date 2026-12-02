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

s32 func_151407D0(void *arg0, u32 arg1, Game16DC80Descriptor *arg2,
    u8 arg3, u8 arg4, u8 arg5, u8 arg6, s8 arg7, u8 arg8, s32 arg9) {
    s32 result;
    s32 unused;
    Game16DC80Inner *inner;

    arg2->field1 = 3;
    arg2->flags40 |= 0x40400000;
    result = (s32) func_1513D524(arg2, arg3, arg4, arg5, 1, arg6, arg1, arg8, arg9);
    inner = (Game16DC80Inner *)(result + 0x110);
    if (result != 0) {
        func_10022EC0(inner, arg0, arg1);
        inner->field59 = arg7;
        inner->field_44 = 0;
copy_done:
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
void func_151411A4(void *arg0) {
    effectGeneratedQuadDestroyDefault(arg0);
}
void func_151411C4(void *arg0) {
    effectGeneratedQuadDestroyFreeDefault(arg0);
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

void func_151411E4(Game1411E4State *arg0) {
    void **attached = &arg0->field_154;

    if (arg0->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    (*(void (**)(Game1411E4State *))(D_80089F9C + (arg0->field_168 * 4)))(arg0);
}
extern u8 D_80089FE4[];

void func_15141250(Game1411E4State *arg0) {
    void **attached = &arg0->field_154;

    if (arg0->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    (*(void (**)(Game1411E4State *))(D_80089FE4 + (arg0->field_168 * 4)))(arg0);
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

void func_1514143C(void *arg0) {
    typedef struct {
        f32 unk0;
        f32 unk4;
        f32 unk8;
    } Vec;
    typedef struct {
        u8 pad[0x44];
        Vec *unk44;
    } EffectPositionLink;
    typedef struct {
        u8 pad0[0x34];
        f32 unk34;
        f32 unk38;
        f32 unk3C;
        u8 pad40[0xD0];
        EffectPositionLink unk110;
    } Local;
    Local *a = arg0;
    EffectPositionLink *m;

    if (a->unk110.unk44 != 0) {
    def_:
        m = &a->unk110;
    use:
        m->unk44->unk0 = a->unk34;
        m->unk44->unk4 = a->unk38;
        m->unk44->unk8 = a->unk3C;
    }
}
f32 randomUnitFloat();                                /* extern */
extern f32 frameDelta;

s32 func_15141478(u8 *arg0) {
    struct Range { f32 base, low, high, target, timer, period, rate; };
    struct Output { u8 pad[0x48]; f32 value; };
    struct Output *out = (struct Output *)(arg0 + 0x110);
    struct Range *range = (struct Range *)(arg0 + 0x170);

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

s32 func_15141564(u8 *arg0) {
    typedef struct {
        f32 base;
        f32 scale;
        f32 value;
        f32 velocity;
    } Motion;
    void *sp18;
    Motion *temp_v1;
    f32 factor;

    temp_v1 = (Motion *)(arg0 + 0x170);
    factor = func_15047D60(temp_v1->value);
    *(f32 *)((u8 *)arg0 + 0x158) =
        temp_v1->base + temp_v1->scale * factor;
    temp_v1->value = temp_v1->value + temp_v1->velocity * frameDelta;
    sp18 = temp_v1;
    temp_v1->value = wrapAngle(temp_v1->value);
    return 1;
}
s32 func_151415D4(void *arg0) {
    typedef struct {
        f32 holdValue, baseValue, rampRange, time, riseStart, riseEnd, fallStart, period, rampRate;
    } EffectPulse;
    typedef struct {
        u8 pad[0x158];
        f32 unk158;
        u8 pad15C[0x14];
        EffectPulse unk170;
    } Local;
    Local *a = arg0;
    EffectPulse *m = &a->unk170;
    f32 d;
    if (m->time < m->riseStart) {
        a->unk158 = m->baseValue;
    } else if (m->time < m->riseEnd) {
        f32 s;
        s = (m->time - m->riseStart) * m->rampRate;
        a->unk158 = m->baseValue + (m->rampRange * s);
    } else if (m->time < m->fallStart) {
        a->unk158 = m->holdValue;
    } else {
        d = 1.0f - ((m->time - m->fallStart) * m->rampRate);
        a->unk158 = m->baseValue + (m->rampRange * d);

    }
    m->time = m->time + frameDelta;

    while (m->period < m->time) {
        m->time = m->time - m->period;
    }
    return 1;
}
typedef void (*Game16DC80Callback)(u8 *, u8 *, u8);
extern Game16DC80Callback D_8008A02C[];

void func_151416E8(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *selector;
    s8 *state;

    selector = arg0 + 0x168;
    if (D_8008A02C[*selector] != 0) {
        D_8008A02C[*selector](arg0, arg1, arg2);
    }
    state = (s8 *)arg0 + 0x110;
    if ((arg2 == 0x22) || (arg2 == 0x24) || (arg2 == 0x25)) {
        if (*arg1 == (u8)state[0x58]) {
            switch (arg2) {
                case 0x22:
                    effectNodeDestroy(arg0);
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

void func_151417C4(u8 arg0, u8 arg1) {
    u8 payload[1];
    /* Keep a real two-element array: casting a pair to s32 * does not make
     * its scalar members an array for the callee's indexed ID reads. */
    union { Game16DC80Pair pair; s32 ids[2]; } message;

    message.pair = D_8008A074;
    payload[0] = arg0;
    effectBroadcastMessage(message.ids, 2, payload, arg1);
}
s32 func_15141818(s32 arg0, s32 arg1) {
    return 0;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

void func_1514182C(u8 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 dx, dy, dz;
    f32 matrix[4][4];

    func_150A8050(matrix, arg4, 0.0f, arg5);
    matrix[3][0] = arg1[0];
    matrix[3][1] = arg1[1];
    matrix[3][2] = arg1[2];
    matrixTransformPoint(matrix, 0.0f, arg2, 0.0f, (f32 *)(arg0 + 0x34), (f32 *)(arg0 + 0x38), (f32 *)(arg0 + 0x3C));
    dx = (*(f32 *)(arg0 + 0x34) - arg1[0]) * arg3;
    dy = (*(f32 *)(arg0 + 0x38) - arg1[1]) * arg3;
    dz = (*(f32 *)(arg0 + 0x3C) - arg1[2]) * arg3;
    *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x34) + (dx * 500.0f);
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x38) + (dy * 500.0f);
    *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x3C) + (dz * 500.0f);
}
void func_1514182C(u8 *, f32 *, f32, f32, f32, f32);

s32 func_15141928(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x178);
    func_1514182C(arg0,
                  (f32 *)((u8 *)arg0 + 0x17C),
                  *(f32 *)((u8 *)arg0 + 0x170),
                  *(f32 *)((u8 *)arg0 + 0x174),
                  *(f32 *)((u8 *)temp_v0 + 0),
                  *(f32 *)((u8 *)temp_v0 + 8));
    return 1;
}

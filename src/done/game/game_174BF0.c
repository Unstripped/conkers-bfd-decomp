#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_174BF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_effect_dispatch_engine.md
 */

extern s32 frameTicks;
extern s32 (*D_8008A200[])(u8 *, s32);
extern s32 (*D_8008A23C[])(u8 *, s32);
extern s32 (*D_8008A284[])(u8 *, s32);

void func_15147740(u8 *node) {
    s8 light;
    u8 type;
    u8 effect;
    u8 behaviour;
    s8 done;

    done = 0;
    if (*(u16 *)(node + 0x1E) & 1) {
        *(s16 *)(node + 0x1C) -= frameTicks;
        if (*(s16 *)(node + 0x1C) < 0) {
            done = 1;
        }
    }
    type = node[0x2F];
    if (type >= 0xF) {
        effectNodeDestroy(node);
        return;
    }
    behaviour = type;
    if (behaviour != 0 && done == 0) {
        if (D_8008A200[type](node, done) == 0) {
            done = 1;
        }
    }
    effect = node[0x30];
    if (effect >= 0x12) {
        effectNodeDestroy(node);
        return;
    }
    if (effect != 0 && done == 0) {
        if (D_8008A23C[effect](node, done) == 0) {
            done = 1;
        }
    }
    if (*(u16 *)(node + 0x1E) & 0x10) {
        light = *(s8 *)(node + 0x24);
        if (light < -1 || light >= 8) {
            effectNodeDestroy(node);
            return;
        }
        if (light != -1 && done == 0) {
            if (D_8008A284[light](node, done) == 0) {
                done = 1;
            }
        }
    }
    if (done != 0) {
        effectNodeDestroy(node);
    }
}
void func_151478D0(u8 *node) {
    effectAttachmentViewBuffersRelease(node + 0x84, node);
}
void func_1514795C(u8 *arg0);

void func_151478F4(void *node) {
    func_151478D0(node);
    func_1514795C(node);
    effectNodeDestroyDefault(node);
}
void func_15147928(void *node) {
    func_151478D0(node);
    func_1514795C(node);
    effectNodeFree(node);
}
void func_100043B4(void *, s32);
extern s32 maxPlayerIndex;

void func_1514795C(u8 *node) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (((s32 *)((u8 *)node + 0x3C))[i] != 0) {
            func_100043B4((void *)((s32 *)((u8 *)node + 0x3C))[i], 4);
        }
    }
    if (*(s32 *)((u8 *)node + 0x4C) != 0) {
        func_100043B4((void *)*(s32 *)((u8 *)node + 0x4C), 4);
    }
}
typedef struct {
    u8 pad_0[0x20];
    s32 field_20;
} Game174BF0State;

extern void (*D_8008A2F0[])(void);

void func_151479E0(Game174BF0State *state) {
    s32 index;

    index = state->field_20;
    if (index < 0) {
        index = 0;
    } else if (index >= 0x14) {
        index = 0;
    }
    D_8008A2F0[index]();
}
extern void (*D_8008A340[])(void);

void func_15147A30(Game174BF0State *state) {
    s32 index;

    index = state->field_20;
    if (index < 0) {
        index = 0;
    } else if (index >= 0x14) {
        index = 0;
    }
    D_8008A340[index]();
}
void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
void *effectAttachmentViewBufferCreate(s32);

typedef struct Game174BF0Packet {
    u32 words[7];
    u8 state1C;
    u8 pad1D[3];
    u32 word20;
} Game174BF0Packet;

typedef struct Game174BF0Allocation {
    u8 pad0[0x10];
    u8 header[0x1C];
    u8 state2C;
    u8 state2D;
    u8 state2E;
    u8 selector2F;
    u8 selector30;
    u8 selector31;
    u8 pad32[2];
    s32 parameter34;
    u8 state38;
    u8 pad39[3];
    void *slots[4];
    void *list;
    s32 parameter50;
    f32 position[3];
    Game174BF0Packet packet;
    u8 storage[0x10];
    void *end;
    void *start;
    u8 pad9C[4];
} Game174BF0Allocation;

void *func_15147A80(u8 *header, s32 dataSize, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   Game174BF0Packet *packet, u8 arg9, s32 row) {
    Game174BF0Allocation *allocation;
    s32 i;
    s32 size;
    u8 type;

    size = header[0x15] * arg2;
    type = (*(u16 *)(header + 0xE) & 0x40) ? 0x4D : 0x22;
    allocation = func_15167A68(type, row, dataSize + size + sizeof(Game174BF0Allocation), 1, arg9, 1);
    if (allocation == NULL) {
        return NULL;
    }
    allocation->start = allocation + 1;
    allocation->end = (u8 *)allocation->start + dataSize;
    func_10022EC0(allocation->header, header, 0x1C);
    allocation->state2C = 0;
    allocation->state2D = 0;
    allocation->state2E = 0;
    allocation->selector2F = arg3;
    allocation->selector30 = arg4;
    allocation->selector31 = arg5;
    if (packet != NULL) {
        allocation->packet = *packet;
    } else {
        allocation->packet.state1C = 0;
    }
    allocation->parameter34 = arg6;
    allocation->parameter50 = arg7;
    allocation->state38 = 0;
    for (i = 0; i < 4; i++) {
        allocation->slots[i] = NULL;
    }
    allocation->list = NULL;
    if (arg6 != 0) {
        for (i = 0; i <= maxPlayerIndex; i++) {
            allocation->slots[i] = effectAttachmentViewBufferCreate(arg6);
        }
        allocation->list = effectAttachmentSharedCreate();
    }
    allocation->position[0] = 0.0f;
    allocation->position[1] = 0.0f;
    allocation->position[2] = 0.0f;
    func_100226F0(allocation->storage, 0x10);
    return allocation;
}
s32 func_151462C8(s32, void *, u8, s32, u8, s16, void *, u8, s32);
extern s32 (*D_8008A2A4[])(u8 *, s32, s16);

s32 func_15147C4C(s32 value, u8 *node, s16 arg2) {
    u8 index;

    value = func_151462C8(value, node + 0x34, 0, 0, 0, arg2, node + 0x54, 2, (*(u16 *)(node + 0x1E) & 0x20) ? *(s32 *)(node + 0x28) : 0);
    index = node[0x31];
    if (index >= 0x13) {
        effectNodeDestroy(node);
        return value;
    }
    if (index != 0) {
        return D_8008A2A4[index](node, value, arg2);
    }
    return value;
}
extern void (*D_8008A390[])(void *, s32, u8);

void func_15147D1C(void *node, s32 arg1, u8 arg2) {
    void (*callback)(void *, s32, u8);

    callback = D_8008A390[*(s32 *)((u8 *)node + 0x20)];
    if (callback != 0) {
        callback(node, arg1, arg2);
    }
}
void effectBroadcastMessage(void *, s32, s32, u8);
extern u8 D_800A5760;

void func_15147D64(s32 arg0, u8 arg1) {
    effectBroadcastMessage(&D_800A5760, 2, arg0, arg1);
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_185560.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 */

struct Game185560Node;
void func_15158A20(struct Game185560Node *);
void *func_151580B0(const void *source, s32 attachmentCount, s32 arg2, u8 variant, s32 extraSize, u8 arg5, s32 row);

void *func_10022EC0(void *, const void *, u32);
s32 effectAttachmentViewBufferCreate(s32);
extern s32 maxPlayerIndex;

/* Per-view buffers of 0x60-byte records plus one shared 0x10-byte buffer, freed by func_15158A20. */
typedef struct Game185560Attachments {
    s32 count;
    s8 flag;
    u8 pad5[3];
    s32 viewBuffers[4];
    s32 sharedBuffer;
    s32 arg2;
} Game185560Attachments;

typedef struct Game185560Node {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s8 updateIndex;
    s8 drawCallback;
    s16 timer;
    u8 listIndex, pad17;
    s32 state, geometry0, geometry1, presetIndex;
    u8 pad28[3];
    u8 combine;
    s32 flags2C, flags30;
    s8 colorMode0, colorMode1;
    u8 pad36[2];
    u8 color0[4], color1[4];
    void *owner;
    u8 generation, attachmentMode;
    u8 pad46[2];
    f32 position[3];
    u8 pad54[4];
    u8 matrices[0x80];
    Game185560Attachments attachments;
    s16 fadeTime;
    u8 padFA[2];
    s32 fadeRate;
} Game185560Node;

void *func_151580B0(const void *source, s32 attachmentCount, s32 arg2, u8 variant, s32 extraSize, u8 arg5, s32 row) {
    s32 i;
    s32 kind;
    Game185560Node *node;

    if (variant) {
        kind = 0x55;
    } else {
        kind = 0x37;
    }
    node = func_15167A68(kind, row, extraSize + 0xF8, 1, arg5, 1);
    if (node == 0) {
        return 0;
    }
    func_10022EC0((u8 *)node + 0x10, source, 0x44);
    node->attachments.count = attachmentCount;
    node->attachments.arg2 = arg2;
    node->attachments.flag = 0;
    for (i = 0; i < 4; i++) {
        node->attachments.viewBuffers[i] = 0;
    }
    node->attachments.sharedBuffer = 0;
    if (attachmentCount != 0) {
        for (i = 0; i <= maxPlayerIndex; i++) {
            node->attachments.viewBuffers[i] = (s32)effectAttachmentViewBufferCreate(attachmentCount);
        }
        node->attachments.sharedBuffer = (s32)effectAttachmentSharedCreate();
    }
    return node;
}
void func_151581D8(void *source, u8 variant, s32 extraSize, u8 arg3, s32 row) {
    func_151580B0(source, 0, 0, variant, extraSize, arg3, row);
}
typedef s32 (*Game185560Callback)(void *);

extern Game185560Callback D_8008AE00[];
extern s32 frameTicks;

void func_15158224(Game185560Node *node) {
    s32 pad;
    u8 pending = 0;

    if (node->flags & 1) {
        node->timer = (s16)(node->timer - frameTicks);
        if (node->timer < 0) {
            pending = 1;
        }
    }
    if (pending == 0) {
        s8 callback = node->updateIndex;
        if (callback != -1) {
            if (D_8008AE00[callback](node) == 0) {
                pending = 1;
            }
        }
    }
    if (pending) {
        effectNodeDestroy(node);
    }
}
typedef struct Game185560RenderColor {
    s16 alpha, blue, green, red;
} Game185560RenderColor;

typedef struct Game185560RenderPreset {
    s32 first, second;
} Game185560RenderPreset;

typedef struct Game185560Command {
    u32 opcode, data;
} Game185560Command;

typedef s32 (*Game185560DrawCallback)(void *, Game185560Node *);
extern Game185560DrawCallback D_8008AE0C[];
extern u32 D_8008AFB8[];
extern Game185560RenderPreset renderModePresets[];
extern u8 drawBufferIndex;
s32 *effectGfxSetGeometryMode(s32 *, s32, s32);
void *effectGfxSetEnvColor(void *, s32, s32, s32, s32, u8 *);
void *effectGfxSetPrimColor(void *, s32, s32, s32, s32, s32, s32, u8 *);
void *effectGfxSetCombine(void *, u8, u8 *);
void *effectGfxSetOtherMode(void *, s32, s32, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 func_151462C8(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Game185560Command *func_151582C8(Game185560Command *list, Game185560Node *node, s16 viewIndex) {
    s32 callback;
    Game185560RenderColor first;
    Game185560RenderColor second;
    u8 sync;
    s32 flags;
    s32 attached;

    sync = 1;
    callback = node->drawCallback;
    if (callback != -1 && D_8008AE0C[callback](&node->matrices[drawBufferIndex << 6], node) == 0) {
        return list;
    }
    list = (Game185560Command *) effectGfxSetGeometryMode((s32 *) list, node->geometry0, node->geometry1);
    effectResolvePrimColor(&first.red, &first.green, &first.blue, &first.alpha,
        node->color1[0], node->color1[1], node->color1[2], node->color1[3],
        node->color0[0], node->color0[1], node->color0[2], node->color0[3],
        255, node->colorMode0);
    effectResolveEnvColor(&second.red, &second.green, &second.blue, &second.alpha,
        node->color1[0], node->color1[1], node->color1[2], node->color1[3],
        node->color0[0], node->color0[1], node->color0[2], node->color0[3],
        255, node->colorMode1);
    list = effectGfxSetEnvColor(list, second.red, second.green, second.blue, second.alpha, &sync);
    list = effectGfxSetPrimColor(list, 0, 0, first.red, first.green, first.blue, first.alpha, &sync);
    list = effectGfxSetCombine(list, node->combine, &sync);
    list = effectGfxSetOtherMode(list, node->state | 0x80000 | 0x2000 | 0xC00 | node->flags2C | node->flags30,
                        renderModePresets[node->presetIndex].first | renderModePresets[node->presetIndex].second, &sync);
    flags = node->flags;
    if (flags & 2) {
        if (flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        list = (Game185560Command *) func_151462C8((s32) list, &node->attachments, node->attachmentMode,
            (s32) node->owner, node->generation, viewIndex, node->position, attached, 0);
    }
    { Game185560Command *command = list++; command->opcode = 0xDA380003; command->data = (u32)&node->matrices[drawBufferIndex << 6]; }
    { Game185560Command *command = list++; command->opcode = 0xDE000000; command->data = D_8008AFB8[node->listIndex]; }
    return list;
}

/* Node of the kinds whose update callbacks build a matrix from position, rotation and scale. */
typedef struct Game185560TransformArgs {
    u8 pad0[0x48];
    Vec3f position;
    u8 pad54[0xA4];
    f32 rotationScale[4];
} Game185560TransformArgs;

void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

s32 func_1515858C(s32 destination, Game185560TransformArgs *node) {
    f32 *rotation;
    f32 matrix[4][4];

    rotation = node->rotationScale;
    func_150A8050(matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = node->position.x;
    matrix[3][1] = node->position.y;
    matrix[3][2] = node->position.z;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    func_150A7790(matrix, destination);
    return 1;
}

typedef struct Game185560Motion {
    Vec3f angle;
    f32 scale;
    Vec3f velocity;
    Vec3f angularVelocity;
    f32 acceleration;
    f32 damping;
} Game185560Motion;

typedef struct Game185560MovingActor {
    u8 unknown0[0x48];
    Vec3f position;
    u8 unknown54[0xA4];
    Game185560Motion motion;
} Game185560MovingActor;

extern f32 frameDelta;
extern f32 frameDeltaInverse;

s32 func_15158684(Game185560MovingActor *node) {
    Game185560Motion *motion;
    Vec3f initialVelocity;
    u32 remaining;

    motion = &node->motion;
    initialVelocity = motion->velocity;
    remaining = (u32)frameTicks;
    if (remaining != 0U) {
        do {
            motion->velocity.x = motion->velocity.x * motion->damping;
            motion->velocity.z = motion->velocity.z * motion->damping;
            remaining -= 1U;
        } while (remaining != 0U);
    }
    {
        f32 accelerationX;
        f32 accelerationY;
        f32 accelerationZ;

        motion->velocity.y = motion->velocity.y + motion->acceleration * frameDelta;
        accelerationX = (motion->velocity.x - initialVelocity.x) * frameDeltaInverse;
        accelerationY = motion->acceleration;
        accelerationZ = (motion->velocity.z - initialVelocity.z) * frameDeltaInverse;
        node->position.x = node->position.x + (initialVelocity.x + (0.5f * accelerationX) * frameDelta) * frameDelta;
        node->position.y = node->position.y + (initialVelocity.y + (0.5f * accelerationY) * frameDelta) * frameDelta;
        node->position.z = node->position.z + (initialVelocity.z + (0.5f * accelerationZ) * frameDelta) * frameDelta;
    }
    motion->angle.x = motion->angle.x + motion->angularVelocity.x * frameDelta;
    motion->angle.y = motion->angle.y + motion->angularVelocity.y * frameDelta;
    motion->angle.z = motion->angle.z + motion->angularVelocity.z * frameDelta;
    return 1;
}
typedef struct {
    f32 values[16];
} Game185560Matrix;

/* Node of the kind whose update callback scales the matrix by one size value. */
typedef struct Game185560ScaleNode {
    u8 pad0[0x48];
    Vec3f position;
    u8 pad54[0xA4];
    f32 size;
} Game185560ScaleNode;

extern Game185560Matrix D_8008AE18;
extern f32 D_800A6070;

s32 func_15158920(s32 destination, Game185560ScaleNode *node) {
    s32 pad;
    f32 scale;
    Game185560Matrix matrix;

    matrix = D_8008AE18;
    scale = node->size * D_800A6070;
    matrix.values[12] = node->position.x;
    matrix.values[13] = node->position.y;
    matrix.values[14] = node->position.z;
    matrix.values[0] *= scale;
    matrix.values[1] *= scale;
    matrix.values[2] *= scale;
    matrix.values[4] *= scale;
    matrix.values[5] *= scale;
    matrix.values[6] *= scale;
    matrix.values[8] *= scale;
    matrix.values[9] *= scale;
    matrix.values[10] *= scale;
    func_150A7790(&matrix, destination);
    return 1;
}
void func_100043B4(void *, s32);

void func_15158A20(Game185560Node *node) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (node->attachments.viewBuffers[i] != 0) {
            func_100043B4((void *)node->attachments.viewBuffers[i], 4);
        }
    }
    if (node->attachments.sharedBuffer != 0) {
        func_100043B4((void *)node->attachments.sharedBuffer, 4);
    }
}
void func_15158AA4(Game185560Node *node) {
    func_15158A20(node);
    effectNodeDestroyDefault(node);
}
void func_15158AD0(Game185560Node *node) {
    func_15158A20(node);
    effectNodeFree(node);
}
s32 func_15158AFC(Game185560Node *node) {
    s16 timer;
    s32 faded;

    timer = node->timer;
    if (timer < node->fadeTime) {
        faded = timer;
        faded *= node->fadeRate;
        if (faded < (s32) node->color0[3]) {
            node->color0[3] = (u8) faded;
        }
    }
    return 1;
}

/* Message 0x2D: two owners swap; the node follows its owner to the other side. */
typedef struct Game185560OwnerSwap {
    void *first;
    void *second;
    u8 firstGeneration;
    u8 secondGeneration;
} Game185560OwnerSwap;

/* Message 0: an owner goes away. */
typedef struct Game185560OwnerRelease {
    void *owner;
    u8 generation;
} Game185560OwnerRelease;

typedef union Game185560Message {
    Game185560OwnerSwap swap;
    Game185560OwnerRelease release;
} Game185560Message;

void func_15158B3C(Game185560Node *node, Game185560Message *message, u8 type) {
    if (type == 0x2D) {
        void *first = message->swap.first;

        if (node->owner == first) {
            node->owner = message->swap.second;
            node->generation = message->swap.secondGeneration;
        } else if (node->owner == message->swap.second) {
            node->owner = first;
            node->generation = message->swap.firstGeneration;
        }
    } else if (type == 0) {
        void *owner = message->release.owner;

        if (node->owner == owner || message->release.generation == node->generation) {
            node->owner = NULL;
            node->generation = 0;
        }
    }
}

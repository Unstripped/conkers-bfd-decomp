#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_205C90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

extern u8 playerControllerChannel[4];
extern u8 rumblePakReady[4];

s32 func_151D87E0(u8 playerMask) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (playerMask & (1 << i)) {
            u8 mapped = playerControllerChannel[i];
            if (mapped >= 4) {
                return 0;
            }
            if (rumblePakReady[mapped] != 0) {
                return 1;
            }
        }
    }
    return 0;
}
s32 func_15181CC8(s32);
s32 screenFadeAlpha(s32);
void *func_10022EC0(void *, const void *, u32);
void rumbleRequestLevel(u8, u8);
extern s32 maxPlayerIndex;
extern u8 gamePaused;
extern u8 pauseRequested;
extern u8 D_800BEAC2;
extern u8 D_800BEAC3;
extern u8 menuState;

/* The 8 bytes callers pass in and the node keeps at +0xE. */
typedef struct Game205C90Descriptor {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} Game205C90Descriptor;

/* Distance fade payload that follows the node header. */
typedef struct Game205C90Fade {
    Vec3f position;
    f32 innerRadius;
    f32 outerRange;
    f32 falloffScale;
    u8 viewIndex;
} Game205C90Fade;

typedef struct Game205C90Node {
    u8 pad0[0xE];
    Game205C90Descriptor descriptor;
    u8 appliedLevel;
    u8 pad17;
    Game205C90Fade fade;
} Game205C90Node;

void *func_151D8868(Game205C90Descriptor *descriptor, s32 extraSize, u8 arg2, s32 row) {
    u8 i;
    Game205C90Node *node;

    if (menuState != 0) {
        return 0;
    }
    if (func_151D87E0(descriptor->playerMask) == 0) {
        return 0;
    }
    if (gamePaused != 0 || pauseRequested != 0 || D_800BEAC2 != 0 || D_800BEAC3 != 0) {
        return 0;
    }
    {
        u8 slot;

        for (slot = 0; slot <= maxPlayerIndex; slot++) {
            if (descriptor->playerMask & (1 << slot)) {
                if (func_15181CC8(slot) == 0 || screenFadeAlpha(slot) != 0) {
                    return 0;
                }
            }
        }
    }
    node = func_15167A68(0x3F, row, extraSize + 0x18, 1, arg2, 1);
    if (node == 0) {
        return 0;
    }
    func_10022EC0(&node->descriptor, descriptor, sizeof(Game205C90Descriptor));
    for (i = 0; i < 4; i++) {
        if (node->descriptor.playerMask & (1 << i)) {
            rumbleRequestLevel(i, descriptor->level);
        }
    }
    node->appliedLevel = descriptor->level;
    return node;
}
void rumbleStop(u8);
extern void (*D_8008FCC0[])(void *);
extern s32 frameTicks;

void func_151D8A24(void *node) {
    s32 pad;
    u8 expired;
    u8 i;
    s8 updateIndex;

    expired = 0;
    if (*(u8 *)((u8 *)node + 0xE) & 1) {
        *(s16 *)((u8 *)node + 0x10) = *(s16 *)((u8 *)node + 0x10) - frameTicks;
        if (*(s16 *)((u8 *)node + 0x10) < 0) {
            expired = 1;
        }
    }
    updateIndex = *(s8 *)((u8 *)node + 0x14);
    if (updateIndex != -1) {
        D_8008FCC0[updateIndex](node);
    }
    if (*(u8 *)((u8 *)node + 0x12) != *(u8 *)((u8 *)node + 0x16)) {
        for (i = 0; i < 4; i++) {
            if (*(u8 *)((u8 *)node + 0x13) & (1 << i)) {
                rumbleStop(i);
                rumbleRequestLevel(i, *(u8 *)((u8 *)node + 0x12));
            }
        }
        *(u8 *)((u8 *)node + 0x16) = *(u8 *)((u8 *)node + 0x12);
    }
    if (expired != 0) {
        effectNodeDestroy(node);
    }
}

void func_151D8B24(Game205C90Node *node) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (node->descriptor.playerMask & (1 << i)) {
            rumbleStop(i);
        }
    }
}

void func_151D8B88(Game205C90Node *node) {
    func_151D8B24(node);
    effectNodeDestroyDefault(node);
}
void func_151D8BB4(Game205C90Node *node) {
    func_151D8B24(node);
    effectNodeFree(node);
}
void func_151D8C00(void *, u8 *);
void func_151D8BE0(s32 node) {
    func_151D8C00((void *)node, (u8 *)(node + 0x18));
}
s32 cameraGetPosition(s32);

void func_151D8C00(void *node, u8 *fade) {
    f32 delta;
    Vec3f difference;
    f32 distance;
    f32 alpha;
    f32 *origin;

    origin = (f32 *)cameraGetPosition(fade[0x18]);
    difference.x = *(f32 *)(fade) - origin[0];
    difference.y = *(f32 *)(fade + 4) - origin[1];
    difference.z = *(f32 *)(fade + 8) - origin[2];
    distance = vec3Length(&difference.x);
    if (distance < *(f32 *)(fade + 0xC)) {
        alpha = 1.0f;
    } else if ((*(f32 *)(fade + 0x10) + *(f32 *)(fade + 0xC)) < distance) {
        alpha = 0.0f;
    } else {
        alpha = 1.0f - (*(f32 *)(fade + 0x14) * (distance - *(f32 *)(fade + 0xC)));
    }
    *(s8 *)((u8 *)node + 0x12) = (s8)(u32)(alpha * 8.0f);
}
void func_151D8D5C(void *node, s32 message, u8 type) {
    if (type == 0x58) {
        effectNodeDestroy(node);
        return;
    }
    if (type == 0x47) {
        effectNodeDestroy(node);
    }
}
void effectBroadcastMessage(void *arg0, s32 arg1, s32 arg2, u8 arg3);
extern u8 D_800AB300;

void func_151D8DB4(s32 message, u8 type) {
    effectBroadcastMessage(&D_800AB300, 1, message, type);
}
extern s8 D_800E0A00;

void func_151D8DE8(void) {
    D_800E0A00 = 1;
    func_151D8DB4(0, 0x58);
}

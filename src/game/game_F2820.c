#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_F2820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 *
 * Effect node kind 0x46: a point that follows an owner actor (its position is refreshed from the
 * owner or from one of the owner's joint matrices) and keeps its distance to it in `distance`.
 */

void *func_10022EC0(void *, const void *, u32);

/* The 0x14 bytes after the node header: whom the node follows. */
typedef struct GameF2820Link {
    struct127 *owner;
    u8 ownerId;
    u8 jointIndex;               /* matrix of the owner the offset is relative to */
    u8 pad6[2];
    f32 offset[3];
} GameF2820Link;

typedef struct GameF2820Node {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ s32 flags;           /* bit 0: live */
    /* 0x14 */ s32 field14;
    /* 0x18 */ f32 pos[3];
    /* 0x24 */ f32 anchor[3];       /* the owner's position, refreshed every update */
    /* 0x30 */ s8 followMode;       /* index into D_80088760, -1: none */
    /* 0x31 */ u8 pad31[7];
    /* 0x38 */ u8 kind;             /* selects the entries of D_800887B8, D_800887C0 and D_800887C8 */
    /* 0x39 */ u8 pad39[0x87];
    /* 0xC0 */ f32 distance;        /* |pos - anchor| */
    /* 0xC4 */ u8 padC4[4];
    /* 0xC8 */ GameF2820Link link;
} GameF2820Node;

void *func_150C5370(void *initialState, s32 ownerBlockSize) {
    GameF2820Node *object;

    object = func_15167A68(0x46, 0, ownerBlockSize + 0xC8, 1, 0xFF, 1);
    if (object == 0) {
        return 0;
    }
    func_10022EC0(object->pos, initialState, 0x24);
    {
        f32 delta[3];

        delta[0] = object->pos[0] - object->anchor[0];
        delta[1] = object->pos[1] - object->anchor[1];
        delta[2] = object->pos[2] - object->anchor[2];
        object->distance = func_15143E64(delta);
    }
    object->flags = 1;
    object->field14 = 0;
    return object;
}

void func_150C5430(void *node) {
    effectNodeDestroyDefault(node);
}
void func_150C5450(void *node) {
    effectNodeFree(node);
}

extern void (*D_800887B8[])(void *);

void func_150C5470(GameF2820Node *node) {
    s32 kind;

    kind = node->kind;
    if (kind < 0) {
        kind = 0;
    } else if (kind >= 2) {
        kind = 0;
    }
    D_800887B8[kind](node);
}
extern void (*D_800887C0[])(void *);

void func_150C54C0(GameF2820Node *node) {
    s32 kind;

    kind = node->kind;
    if (kind < 0) {
        kind = 0;
    } else if (kind >= 2) {
        kind = 0;
    }
    D_800887C0[kind](node);
}

void func_150C5510(GameF2820Node *node) {
    actorRemoveEffectsByObject(node, node->link.owner);
    func_150C5430(node);
}

void func_150C553C(GameF2820Node *node) {
    actorRemoveEffectsByObject(node, node->link.owner);
    func_150C5450(node);
}
extern s32 (*D_80088760[])(GameF2820Node *);

void func_150C5568(GameF2820Node *node) {
    s32 result;
    u8 removed;
    f32 oldOffsetZ;
    f32 oldOffsetY;
    f32 oldOffsetX;
    Vec3f offset;
    s8 handler;

    if (node->flags & 1) {
        removed = 0;
        handler = node->followMode;
        oldOffsetX = node->pos[0] - node->anchor[0];
        oldOffsetY = node->pos[1] - node->anchor[1];
        oldOffsetZ = node->pos[2] - node->anchor[2];
        if (handler != -1) {
            result = D_80088760[handler](node);
            if (result == 0) {
                removed = 1;
            }
        }
        if (removed == 0) {
            offset.x = node->pos[0] - node->anchor[0];
            offset.y = node->pos[1] - node->anchor[1];
            offset.z = node->pos[2] - node->anchor[2];
            if (offset.x != oldOffsetX || offset.y != oldOffsetY || offset.z != oldOffsetZ) {
                node->distance = func_15143E64(&offset);
            }
        }
        if (removed) {
            effectNodeDestroy(node);
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_F2820/func_150C56A4.s")
s32 func_150C5B88(GameF2820Node *node) {
    GameF2820Link *link;

    link = &node->link;
    if (link->owner->interaction_state == 0) {
        return 0;
    }
    node->anchor[0] = link->owner->x_position;
    node->anchor[1] = link->owner->y_position;
    node->anchor[2] = link->owner->z_position;
    return 1;
}
void matrixTransformOffset(f32 *, f32 *, s32);

s32 func_150C5BD4(GameF2820Node *node) {
    GameF2820Link *link;
    u8 *matrices;

    link = &node->link;
    if (link->owner->interaction_state == 0) {
        return 0;
    }
    if (link->owner->unique_id != link->ownerId) {
        return 0;
    }
    matrices = (u8 *)link->owner->matrices;
    if (matrices == 0) {
        node->anchor[0] = link->owner->x_position;
        node->anchor[1] = link->owner->y_position;
        node->anchor[2] = link->owner->z_position;
    } else {
        matrixTransformOffset(link->offset, node->anchor,
                      (s32)((u8 (*)[0x40])matrices)[link->jointIndex]);
    }
    return 1;
}
s32 actorEffectsCommand(void *, s16, s32, s32);

void func_150C5C74(void *actor) {
    actorEffectsCommand(actor, 0x15, 1, 0);
}
void func_150C5C9C(void *actor) {
    actorEffectsCommand(actor, 0x15, 2, 0);
}
extern void (*D_800887C8[])(void *, void *, u8);

void func_150C5CC4(GameF2820Node *node, void *message, u8 type) {
    void (*handler)(void *, void *, u8);

    handler = D_800887C8[node->kind];
    if (handler != 0) {
        handler(node, message, type);
    }
}

/* Message 0: an object is gone; message 0x2D: two owners swap places. */
typedef struct GameF2820RemoveMessage {
    struct127 *owner;
    u8 ownerId;
} GameF2820RemoveMessage;

typedef struct GameF2820SwapMessage {
    struct127 *first;
    struct127 *second;
    u8 firstId;
    u8 secondId;
} GameF2820SwapMessage;

void func_150C5D0C(GameF2820Node *node, void *message, u8 type) {
    GameF2820Link *link;
    link = &node->link;
    if (type == 0) {
        if (((GameF2820RemoveMessage *)message)->owner == link->owner ||
            (((GameF2820RemoveMessage *)message)->ownerId == link->ownerId)) {
            effectNodeDestroy(node);
        }
    } else if (type == 0x2D) {
        if (link->owner == ((GameF2820SwapMessage *)message)->first) {
            link->owner = ((GameF2820SwapMessage *)message)->second;
            link->ownerId = ((GameF2820SwapMessage *)message)->secondId;
        } else if (link->owner == ((GameF2820SwapMessage *)message)->second) {
            link->owner = ((GameF2820SwapMessage *)message)->first;
            link->ownerId = ((GameF2820SwapMessage *)message)->firstId;
        }
    }
}

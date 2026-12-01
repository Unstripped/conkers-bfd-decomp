#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1104D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150E3738
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1104D0Slot {
    u8 type;
    u8 pad1[7];
    struct Game1104D0Slot *next;
    u8 padC[4];
    f32 x;
    f32 y;
    f32 z;
    f32 target[3];
    f32 direction[3];
    f32 speed;
    f32 initialY;
    s32 flags;
    s32 owner;
    s32 zero44;
    u8 index;
    u8 pad49;
    u16 sound;
    f32 motion[3];
    u8 pad58[0x14];
    s32 zero6C;
    u8 zero70;
    u8 zero71;
    u8 pad72[2];
    s32 zero74;
    s32 reference;
    s16 kind;
} Game1104D0Slot;

extern Game1104D0Slot *D_800D99D0[8];

extern f32 D_800A1030;

Game1104D0Slot *func_150E3020(s32 x, s32 y, s32 z, s32 targetX, s32 targetY, s32 targetZ,
                              s32 owner, f32 speed, s32 flags, f32 dirX, f32 dirY, f32 dirZ,
                              s32 reference, s16 kind) {
    Game1104D0Slot *object;
    s32 i;

    object = func_15167A68(0x27, 0, 0x80, 1, 0xFF, 1);
    if (object == NULL) {
        return NULL;
    }
    object->motion[0] = 0.0f;
    object->motion[1] = 0.0f;
    object->motion[2] = D_800A1030;
    object->zero6C = 0;
    object->zero70 = 0;
    object->zero71 = 0;
    object->zero74 = 0;
    object->kind = kind;
    object->reference = reference;
    object->x = x;
    object->y = y;
    object->z = z;
    object->target[0] = targetX;
    object->target[1] = targetY;
    object->target[2] = targetZ;
    object->direction[0] = dirX;
    object->direction[1] = dirY;
    object->direction[2] = dirZ;
    object->speed = speed;
    object->initialY = y;
    object->flags = flags;
    object->owner = owner;
    object->zero44 = 0;
    object->sound = 0;
    for (i = 0; i < 8; i++) {
        if (D_800D99D0[i] == NULL) {
            D_800D99D0[i] = object;
            object->index = i;
            return object;
        }
    }
    object->index = 0;
    return object;
}
/* Call context: func_150AD9A0: unique active project prototype */
s32 func_150AD9A0(s32, s32, s32);

s32 func_150E3208(s32 x, s32 y, s32 z, s32 targetX, s32 targetY, s32 targetZ, s32 owner, s32 duration) {
    Game1104D0Slot *object;

    object = func_150E3020(x, y, z, targetX, targetY, targetZ, owner,
                           (f32) func_150AD9A0(x - targetX, y - targetY, z - targetZ) / (f32) duration,
                           0, 0.0f, 0.0f, 0.0f, 0, -0x63);
    if (object != NULL) {
        return object->index + 1;
    }
    return 0;
}

s32 func_150E32D0(s32 x, s32 y, s32 z, s32 flags, s32 owner, f32 speed) {
    Game1104D0Slot *object;

    object = func_150E3020(x, y, z, 0, 0, 0, owner, speed, flags, 0.0f, 0.0f, 0.0f, 0, -0x63);
    if (object != NULL) {
        return object->index + 1;
    }
    return 0;
}

void func_150E3340(f32 *direction, s32 *position, s32 reference, s16 kind) {
    s32 x;
    s32 y;
    s32 z;

    x = position[0];
    y = position[1];
    z = position[2];
    func_150E3020(x, y, z, x, y, z, 0x1A, 10.0f, 0, direction[0], direction[1], direction[2], reference, kind);
}
void func_1000E7A0(s32, s32);

s32 func_150E33CC(s32 arg0, s32 arg1, void **arg2, s32 arg3) {
    if (*arg2 == NULL) {
        return 1;
    }
    func_1000E7A0(2, (s32)*arg2);
    return 0;
}

s32 func_150E3414(s32 soundX, s32 soundY, s32 soundZ, s32 x, s32 y, s32 z, s32 flags, s32 owner, f32 speed) {
    Game1104D0Slot *object;

    object = func_150E3020(x, y, z, 0, 0, 0, owner, speed, flags,
                           (f32) soundX, (f32) soundY, (f32) soundZ, 0, -0x63);
    if (object != NULL) {
        object->sound = func_1000FA64(
            0x2D0, (s16) soundX, (s16) soundY, (s16) soundZ,
            0x5DC0, 0x1770, 0x3E8, (void *)func_150E33CC, 0, 0, 0, 0);
        return object->index + 1;
    }
    return 0;
}

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);

void func_150E3514(Game1104D0Slot *object) {
    Game1104D0Slot **slot;
    u16 handle;
    u8 index;

    index = object->index;
    if (index >= 0) {
        slot = &D_800D99D0[index];
        if (object == *slot) {
            *slot = NULL;
        }
    }
    handle = object->sound;
    if (handle != 0) {
        func_100111C8(handle);
        object->sound = 0;
        func_10010F88(0x2D7, 0x5DC0, 0, 0, 0,
                      (s32) object->direction[0],
                      (s32) object->direction[1],
                      (s32) object->direction[2],
                      0x3E8, 0x1770);
    }
    effectNodeDestroy(object);
}
extern u8 effectListHeads[];
extern s8 effectTraversalDepth;
extern void *effectTraversalNext[];

void func_150E35DC(s32 id) {
    u8 *block;
    u8 *end;

    id -= 1;
    for (block = effectListHeads, end = effectListHeads + 0x340; block != end; block += 0x1A0) {
        Game1104D0Slot *node = *(Game1104D0Slot **)(block + 0x9C);

        effectTraversalDepth += 1;
        while (node != NULL) {
            effectTraversalNext[effectTraversalDepth] = node->next;
            if ((id == -1) || (id == node->index)) {
                func_150E3514(node);
            }
            node = effectTraversalNext[effectTraversalDepth];
        }
        effectTraversalDepth -= 1;
    }
}

void func_150E36BC(s32 id, s32 *outX, s32 *outY, s32 *outZ) {
    Game1104D0Slot *slot;

    id--;
    if ((id >= 0) && (id < 8)) {
        slot = D_800D99D0[id];
        if ((slot != NULL) && (slot->type == 0x27)) {
            *outX = (s32) slot->x;
            *outY = (s32) slot->y;
            *outZ = (s32) slot->z;
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1104D0/func_150E3738.s")

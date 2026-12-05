#include "types.h"

/*
 * Reviewed source unit: src/game/game_1B74A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1518A094
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

s32 func_15189FF0(void *arg0, void *arg1, void *arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s32 result;

    *(u8 *)((u8 *)arg1 + 0x58) = 0xB;
    result = func_151407D0(arg1, 0x80, arg0, arg3, arg4, arg5, arg6, -1, 0xFF, 1);
    if (result != 0) {
        u8 *inner = (u8 *)result + 0x170;

        func_10022EC0(inner, arg2, 0x20);
    } else {
        return 0;
    }
    return result;
}
typedef s32 (*Game18A094Callback)(void *, u8 *);
extern Game18A094Callback D_8008D5A0[];
void *findActorByUniqueId(u8);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game1B74A0AttachTarget {
    s32 active;
    u8 pad4[0x3B - 0x4];
    u8 uniqueId;
    u8 pad3C[0x1D4 - 0x3C];
    u8 *matrices;
} Game1B74A0AttachTarget;

typedef struct Game1B74A0AttachLink {
    f32 start[3];
    f32 end[3];
    Game1B74A0AttachTarget *target;
    u8 matrixIndex;
    u8 uniqueId;
    s8 callback;
} Game1B74A0AttachLink;

typedef struct Game1B74A0AttachOwner {
    u8 pad0[0x34];
    f32 start[3];
    f32 end[3];
    u8 pad4C[0x58 - 0x4C];
    s32 flags;
    u8 pad5C[0x170 - 0x5C];
    Game1B74A0AttachLink link;
} Game1B74A0AttachOwner;

s32 func_1518A094(Game1B74A0AttachOwner *arg0) {
    Game1B74A0AttachLink *link;

    link = &arg0->link;
    if (arg0->link.target == NULL) {
        link->target = findActorByUniqueId(link->uniqueId);
        if (link->target == NULL) {
            return 0;
        }
    }
    if (link->target->active != 0 && link->target->uniqueId == link->uniqueId) {
        if (link->callback != -1) {
            u8 keep;

            if (D_8008D5A0[link->callback](arg0, &keep) != 0) {
                if (keep == 0) {
                    return 1;
                }
            } else {
                return 0;
            }
        }
        if (link->target->matrices != NULL) {
            u8 *mtx = link->target->matrices + (link->matrixIndex << 6);
            s32 pad;

            matrixTransformPoint(mtx, link->start[0], link->start[1], link->start[2], &arg0->start[0],
                                 &arg0->start[1], &arg0->start[2]);
            matrixTransformPoint(mtx, link->end[0], link->end[1], link->end[2], &arg0->end[0], &arg0->end[1],
                                 &arg0->end[2]);
            arg0->flags |= 2;
            arg0->flags &= ~4;
        } else {
            arg0->flags &= ~2;
        }
    } else {
        return 0;
    }
    return 1;
}

extern f32 D_800A73C0;
extern f32 D_800A73C4;
extern f32 D_800A73C8;

s32 func_1518A214(void *arg0, s8 *arg1) {
    s32 mode;
    u8 *scale = (u8 *)arg0 + 0x110;
    f32 value;

    mode = *(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x68) - 0xF;
    switch (mode) {
    default:
        value = D_800A73C0;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x28) = 0xFF;
        *(u8 *)arg1 = 1;
        break;
    case 0:
        *(s32 *)((u8 *)arg0 + 0x58) &= ~2;
        *(u8 *)arg1 = 0;
        break;
    case 1:
        value = D_800A73C4;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x28) = 0x80;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)arg1 = 1;
        break;
    case 2:
        value = D_800A73C8;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x28) = 0xFF;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)arg1 = 1;
        break;
    }
    return 1;
}
s32 func_1518A2E8(void *arg0, s8 *arg1) {
    s32 var_v0;
    u8 temp_t0;

    temp_t0 = 1;
    var_v0 = 1;
    if (*(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x6A) != 0) {
        *(s32 *)((u8 *)arg0 + 0x58) = *(s32 *)((u8 *)arg0 + 0x58) & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
s32 func_1518A324(void *arg0, s8 *arg1) {
    s32 var_v0;
    s32 temp_t0;

    var_v0 = 1;
    temp_t0 = 1;
    if (*(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x6F) == 0) {
        *(s32 *)((u8 *)arg0 + 0x58) = *(s32 *)((u8 *)arg0 + 0x58) & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
void func_1518A360(u8 *owner, u8 *message, u8 event) {
    Game1B74A0AttachLink *link;
    struct {
        Game1B74A0AttachTarget *actorA;
        Game1B74A0AttachTarget *actorB;
        u8 uniqueIdA;
        u8 uniqueIdB;
    } *swap;

    link = &((Game1B74A0AttachOwner *)owner)->link;
    swap = (void *)message;
    if (event == 0x2D) {
        if (link->target == swap->actorA) {
            link->target = swap->actorB;
            link->uniqueId = swap->uniqueIdB;
            return;
        }
        if (link->target == swap->actorB) {
            link->target = swap->actorA;
            link->uniqueId = swap->uniqueIdA;
        }
    }
}

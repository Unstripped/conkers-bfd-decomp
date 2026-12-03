#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A5C00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151787AC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 func_15168118(s32, void *, s16);

s32 func_15178750(s32 arg0, void *arg1, s16 arg2) {
    s32 temp_t0;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg1 + 0x14);
    temp_t0 = 1 << arg2;
    if (*(u8 *)((u8 *)temp_v0 + 0x36) & temp_t0) {
        return func_15168118(arg0, arg1, arg2);
    }
    return arg0;
}
void func_151787A4(void) {

}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 maxPlayerIndex;
extern u8 *renderViews;
extern s32 frameTicks;
extern u8 viewFloatMatrices[];

typedef struct D8AASoundEmitter {
    u8 pad0[0x10];
    union {
        f32 *vec;
        struct {
            s16 x;
            s16 y;
            s16 z;
        } s;
    } pos;
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[4];
    s16 prevX;
    s16 prevY;
    s16 prevZ;
    u16 sound;
    s16 yOffset;
    s16 volume;
    u8 pad34[2];
    u8 viewMask;
    u8 active;
} D8AASoundEmitter;

void func_151787AC(D8AASoundEmitter *arg0) {
    s32 pad[4];
    s32 mask;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 px;
    s32 py;
    s32 pz;
    s32 z;
    s32 d2;

    arg0->prevX = arg0->x;
    arg0->prevY = arg0->y;
    arg0->prevZ = arg0->z;
    if (arg0->pos.s.z == -0x8000) {
        f32 *vec = arg0->pos.vec;

        tx = vec[0];
        ty = vec[1];
        tz = vec[2];
    } else {
        tx = arg0->pos.s.x;
        ty = arg0->pos.s.y;
        z = arg0->pos.s.z; // FAKE: an else-arm variable (as1 drops its move) takes v1, so the entry's x/y/z field loads colour a1-a3
        tz = z;
    }
    dx = tx - arg0->x;
    dy = ty - arg0->y;
    dz = tz - arg0->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 1.0f) {
        dist = 16.0f / dist;
        arg0->x = arg0->x + dx * dist;
        arg0->y = arg0->y + dy * dist;
        arg0->z = arg0->z + dz * dist;
    }
    {
        s32 i;

        mask = 0;
        for (i = 0; i <= maxPlayerIndex; i++) {
            if (func_150A6360(renderViews + i * 0x180, viewFloatMatrices + i * 0x40, arg0->x, arg0->y,
                              arg0->z, 100.0f, 100.0f, 2500.0f)) {
                mask |= 1 << i;
            }
        }
    }
    arg0->viewMask = mask;
    if (arg0->active) {
        if (arg0->sound == 0) {
            arg0->sound = func_10010F88(0x4A2, 10000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 100, 800);
        } else {
            func_1000F91C(arg0->sound, 10000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 100, 800);
        }
    }
    if (arg0->pos.s.z == -0x8000) {
        f32 *vec = arg0->pos.vec;

        px = vec[0];
        py = vec[1];
        pz = vec[2];
    } else {
        px = arg0->pos.s.x;
        py = arg0->pos.s.y;
        pz = arg0->pos.s.z;
    }
    py += arg0->yOffset;
    d2 = (px - arg0->x) * (px - arg0->x) + (py - arg0->y) * (py - arg0->y) +
         (pz - arg0->z) * (pz - arg0->z);
    if (d2 > 10000) {
        if (arg0->volume != 1600) {
            arg0->volume = arg0->volume + frameTicks + 40;
            if (arg0->volume > 1600) {
                arg0->volume = 1600;
            }
        }
    } else {
        if (arg0->volume != 800) {
            arg0->volume = arg0->volume - frameTicks - 40;
            if (arg0->volume < 800) {
                arg0->volume = 800;
            }
        }
    }
}

extern void *D_800DCF38;

void *func_15178B98(u8 arg0) {
    void *var_v1;
    u8 target;

    var_v1 = D_800DCF38;
    target = arg0;
    while (var_v1 != 0) {
        if (target == *(u8 *)((u8 *)var_v1 + 0x34)) {
            return var_v1;
        }
        var_v1 = *(void **)((u8 *)var_v1 + 8);
    }
    return 0;
}
/* Call context: func_15178B98: unique active project prototype */
void * func_15178B98(u8);

void func_15178BE4(u8 arg0, void *arg1, s16 arg2) {
    void *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        *(void **)((u8 *)temp_v0 + 0x10) = arg1;
        *(s32 *)((u8 *)temp_v0 + 0x14) = 0x80000000;
        *(s16 *)((u8 *)temp_v0 + 0x30) = arg2;
    }
}
/* Call context: func_15178B98: unique active project prototype */

void func_15178C34(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    void *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)temp_v0 + 0x10) = (s32) ((arg1 << 0x10) | (arg2 & 0xFFFF));
        *(s32 *)((u8 *)temp_v0 + 0x14) = (s32) (arg3 << 0x10);
        *(s16 *)((u8 *)temp_v0 + 0x30) = arg4;
    }
}
extern s32 actors;

s32 func_15178C9C(u8 arg0, s32 arg1) {
    s32 temp_ft2;
    s32 temp_ft3;
    s32 temp_ft4;
    u8 *temp_a2;
    u8 *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        temp_a2 = (arg1 * 0x32C) + (u8 *)&actors;
        temp_ft4 = (s32)(*(f32 *)(temp_a2 + 0x14) -
                             (f32)*(s32 *)(temp_v0 + 0x18));
        temp_ft3 = (s32)(*(f32 *)(temp_a2 + 0x18) -
                             (f32)*(s32 *)(temp_v0 + 0x1C));
        temp_ft2 = (s32)(*(f32 *)(temp_a2 + 0x1C) -
                             (f32)*(s32 *)(temp_v0 + 0x20));
        temp_ft4 *= temp_ft4;
        temp_ft3 *= temp_ft3;
        temp_ft2 *= temp_ft2;
        return (s32)sqrtf((f32)(temp_ft4 + temp_ft3 + temp_ft2));
    }
    return 1;
}
typedef struct Game1A5C00Owner {
    u8 pad0[0x2E];
    u16 field_2E;
} Game1A5C00Owner;

typedef struct Game1A5C00Node {
    u8 pad0[8];
    struct Game1A5C00Node *next_8;
    u8 padC[8];
    Game1A5C00Owner *owner_14;
} Game1A5C00Node;

void func_100111C8(s32, Game1A5C00Node *);
extern Game1A5C00Node *D_800DCF3C;

void func_15178DA4(Game1A5C00Owner *arg0) {
    Game1A5C00Node *next;
    Game1A5C00Node *node;

    node = D_800DCF3C;
    func_100111C8(arg0->field_2E, node);
    while (node != 0) {
        next = node->next_8;
        if (arg0 == node->owner_14) {
            effectNodeDestroy((u8 *)node);
        }
        node = next;
    }
    effectNodeFree(arg0);
}
void *func_15178B98(u8);
void func_15178DA4(Game1A5C00Owner *);

void func_15178E14(u8 arg0) {
    func_15178DA4(func_15178B98(arg0));
}

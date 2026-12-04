#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A5C00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 *
 * TODO: Implement these source-unit functions:
 * - soundEmitterUpdate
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

void soundEmitterUpdate(D8AASoundEmitter *emitter) {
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

    emitter->prevX = emitter->x;
    emitter->prevY = emitter->y;
    emitter->prevZ = emitter->z;
    if (emitter->pos.s.z == -0x8000) {
        f32 *vec = emitter->pos.vec;

        tx = vec[0];
        ty = vec[1];
        tz = vec[2];
    } else {
        tx = emitter->pos.s.x;
        ty = emitter->pos.s.y;
        z = emitter->pos.s.z; // FAKE: an else-arm variable (as1 drops its move) takes v1, so the entry's x/y/z field loads colour a1-a3
        tz = z;
    }
    dx = tx - emitter->x;
    dy = ty - emitter->y;
    dz = tz - emitter->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 1.0f) {
        dist = 16.0f / dist;
        emitter->x = emitter->x + dx * dist;
        emitter->y = emitter->y + dy * dist;
        emitter->z = emitter->z + dz * dist;
    }
    {
        s32 i;

        mask = 0;
        for (i = 0; i <= maxPlayerIndex; i++) {
            if (func_150A6360(renderViews + i * 0x180, viewFloatMatrices + i * 0x40, emitter->x, emitter->y,
                              emitter->z, 100.0f, 100.0f, 2500.0f)) {
                mask |= 1 << i;
            }
        }
    }
    emitter->viewMask = mask;
    if (emitter->active) {
        if (emitter->sound == 0) {
            emitter->sound = func_10010F88(0x4A2, 10000, 0, 0, 0, emitter->x, emitter->y, emitter->z, 100, 800);
        } else {
            func_1000F91C(emitter->sound, 10000, 0, 0, 0, emitter->x, emitter->y, emitter->z, 100, 800);
        }
    }
    if (emitter->pos.s.z == -0x8000) {
        f32 *vec = emitter->pos.vec;

        px = vec[0];
        py = vec[1];
        pz = vec[2];
    } else {
        px = emitter->pos.s.x;
        py = emitter->pos.s.y;
        pz = emitter->pos.s.z;
    }
    py += emitter->yOffset;
    d2 = (px - emitter->x) * (px - emitter->x) + (py - emitter->y) * (py - emitter->y) +
         (pz - emitter->z) * (pz - emitter->z);
    if (d2 > 10000) {
        if (emitter->volume != 1600) {
            emitter->volume = emitter->volume + frameTicks + 40;
            if (emitter->volume > 1600) {
                emitter->volume = 1600;
            }
        }
    } else {
        if (emitter->volume != 800) {
            emitter->volume = emitter->volume - frameTicks - 40;
            if (emitter->volume < 800) {
                emitter->volume = 800;
            }
        }
    }
}

extern void *D_800DCF38;

void *soundEmitterFindById(u8 id) {
    void *var_v1;
    u8 target;

    var_v1 = D_800DCF38;
    target = id;
    while (var_v1 != 0) {
        if (target == *(u8 *)((u8 *)var_v1 + 0x34)) {
            return var_v1;
        }
        var_v1 = *(void **)((u8 *)var_v1 + 8);
    }
    return 0;
}
/* Call context: soundEmitterFindById: unique active project prototype */
void * soundEmitterFindById(u8);

void soundEmitterSetTargetVector(u8 id, void *target, s16 yOffset) {
    void *temp_v0;

    temp_v0 = soundEmitterFindById(id);
    if (temp_v0 != 0) {
        *(void **)((u8 *)temp_v0 + 0x10) = target;
        *(s32 *)((u8 *)temp_v0 + 0x14) = 0x80000000;
        *(s16 *)((u8 *)temp_v0 + 0x30) = yOffset;
    }
}
/* Call context: soundEmitterFindById: unique active project prototype */

void soundEmitterSetTargetPosition(u8 id, s32 x, s32 y, s32 z, s16 yOffset) {
    void *temp_v0;

    temp_v0 = soundEmitterFindById(id);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)temp_v0 + 0x10) = (s32) ((x << 0x10) | (y & 0xFFFF));
        *(s32 *)((u8 *)temp_v0 + 0x14) = (s32) (z << 0x10);
        *(s16 *)((u8 *)temp_v0 + 0x30) = yOffset;
    }
}
extern s32 actors;

s32 soundEmitterDistanceToActor(u8 id, s32 actorIndex) {
    s32 dz;
    s32 dy;
    s32 dx;
    u8 *actor;
    u8 *emitter;

    emitter = soundEmitterFindById(id);
    if (emitter != 0) {
        actor = (actorIndex * 0x32C) + (u8 *)&actors;
        dx = (s32)(*(f32 *)(actor + 0x14) -
                             (f32)*(s32 *)(emitter + 0x18));
        dy = (s32)(*(f32 *)(actor + 0x18) -
                             (f32)*(s32 *)(emitter + 0x1C));
        dz = (s32)(*(f32 *)(actor + 0x1C) -
                             (f32)*(s32 *)(emitter + 0x20));
        dx *= dx;
        dy *= dy;
        dz *= dz;
        return (s32)sqrtf((f32)(dx + dy + dz));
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

void soundEmitterDestroy(Game1A5C00Owner *emitter) {
    Game1A5C00Node *next;
    Game1A5C00Node *node;

    node = D_800DCF3C;
    func_100111C8(emitter->field_2E, node);
    while (node != 0) {
        next = node->next_8;
        if (emitter == node->owner_14) {
            effectNodeDestroy((u8 *)node);
        }
        node = next;
    }
    effectNodeFree(emitter);
}
void *soundEmitterFindById(u8);
void soundEmitterDestroy(Game1A5C00Owner *);

void soundEmitterDestroyById(u8 id) {
    soundEmitterDestroy(soundEmitterFindById(id));
}

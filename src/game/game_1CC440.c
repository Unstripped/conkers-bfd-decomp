#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1CC440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1519F1C8
 * - func_1519F7F0
 * - func_1519FE6C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1CC440NodeData {
    s32 field0;
    u8 pad4[4];
    s32 field8;
} Game1CC440NodeData;

typedef struct Game1CC440Node {
    u8 pad0[0x18];
    void *field18;
    u8 field1C;
    u8 pad1D[0x3B];
    Game1CC440NodeData data58;
} Game1CC440Node;

typedef struct Game1CC440State {
    u8 pad0[0x20];
    s32 mode;
    u8 pad24[0x74];
    Game1CC440Node **link98;
} Game1CC440State;

typedef struct Game1CC440Attachments {
    Game1CC440State *field0;
    Game1CC440State *field4;
    Game1CC440State *field8;
    Game1CC440State *fieldC;
} Game1CC440Attachments;

typedef struct Game1CC440AttachmentOwner {
    u8 pad0[0x58];
    Game1CC440Attachments attachments;
} Game1CC440AttachmentOwner;


/* Call context: byteAngleSin: unique active project prototype */
/* Call context: actorFacingByteAngle: unique active project prototype */
s32 actorFacingByteAngle(u16 *);
extern f32 D_800A8CE0;
extern f32 D_800A8CE4;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1519EF90(u8 *config, u8 mode, u8 *outPosition) {
    f32 *state;
    f32 *data;
    f32 dx;
    f32 dz;
    f32 dirX;
    f32 dirZ;
    f32 dist;

    data = (f32 *)(*(u8 **)config + 0x58);
    state = *(f32 **)(*(u8 **)config + 0x18);
    if (*(s32 *)((u8 *)state + 0x1D4) == 0) {
        return 0;
    }
    dx = state[5] - *(f32 *)(config + 0x20);
    dz = state[7] - *(f32 *)(config + 0x24);
    if ((D_800A8CE0 < fabsf(dx)) || (D_800A8CE0 < fabsf(dz))) {
        f32 inv;

        inv = 1.0f / sqrtf((dx * dx) + (dz * dz));
        dirX = dz * inv;
        dirZ = dx * inv;
    } else {
        u8 angle;

        angle = actorFacingByteAngle((u16 *)state);
        dirX = byteAngleSin(angle);
        dirZ = byteAngleSin(angle - 0x40);
    }
    if (mode == 6) {
        dist = data[4];
    } else {
        dist = -data[4];
    }
    *(f32 *)outPosition = state[5] + (dist * dirX);
    *(f32 *)(outPosition + 8) = state[7] - (dist * dirZ);
    if (state[0x46] < D_800A8CE4) {
        *(f32 *)(outPosition + 4) = state[6];
    } else {
        *(f32 *)(outPosition + 4) = state[0x46];
    }
    return 1;
}
void func_1519F108(Game1CC440State *effect) {
    Game1CC440Node **link;
    Game1CC440NodeData *data;

    link = effect->link98;
    if (*link != NULL) {
        data = &(*link)->data58;
        if (effect->mode == 6) {
            data->field0 = 0;
        }
        if (effect->mode == 7) {
            data->field8 = 0;
        }
    }
    func_151478F4(effect);
}
void func_1519F168(Game1CC440State *effect) {
    Game1CC440Node **link;
    Game1CC440NodeData *data;

    link = effect->link98;
    if (*link != NULL) {
        data = &(*link)->data58;
        if (effect->mode == 6) {
            data->field0 = 0;
        }
        if (effect->mode == 7) {
            data->field8 = 0;
        }
    }
    func_15147928(effect);
}

typedef struct Game1CC440Spawn {
    Vec3f position;
    s16 duration;
    u16 flags;
    s32 mode;
    u8 pad14;
    u8 field15;
    u8 pad16[2];
} Game1CC440Spawn;

typedef struct Game1CC440Config {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 field8;
    f32 fieldC;
    Vec3f position;
    f32 field1C;
    f32 field20;
    f32 field24;
    s16 field28;
    u8 color[3];
    u8 pad2D;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    u8 pad36[2];
    f32 field38;
    f32 field3C;
    u8 field40;
    u8 field41;
    u8 field42;
    u8 field43;
    u8 field44;
    u8 field45;
    s16 field46;
    s16 field48;
    s16 field4A;
    f32 field4C;
} Game1CC440Config;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
u8 func_151D8E20(void);
s32 func_1519EF90(u8 *, u8, u8 *);
extern f32 D_800A8CE8;
extern f32 D_800A8CEC;
extern u8 D_800AB414[][3];

s32 func_1519F1C8(owner, requestedMode)
    void *owner;
    u8 requestedMode;
{
    u8 *actor;
    u16 mode;
    Game1CC440Spawn spawn;
    Game1CC440Config config;
    void *result;
    u8 colorId;

    actor = *(u8 **)((u8 *)owner + 0x18);
    colorId = func_151D8E20();
    config.owner = owner;
    spawn.flags = 0x42;
    spawn.duration = 0x12C;
    spawn.field15 = 0xA;
    config.field2E = 0xC8;
    config.type = 6;
    config.field40 = 3;
    config.field41 = 0x55;
    config.field42 = 3;
    config.field43 = 0x55;
    config.field44 = 0x88;
    config.field45 = 0xC4;
    config.field28 = 0;
    config.field46 = 0;
    config.field30 = 0xFF;
    config.field32 = 0x28;
    config.field34 = 0x19;
    config.field48 = 6;
    config.field4A = 0x325;
    config.field8 = D_800A8CE8;
    config.field38 = D_800A8CEC;
    config.field3C = 1.0f;
    config.fieldC = 0.0f;
    config.field1C = 0.0f;
    mode = requestedMode;
    spawn.mode = mode;
    config.field4C = 1.5f;
    config.field20 = *(f32 *)(actor + 0x14);
    config.field24 = *(f32 *)(actor + 0x1C);
    if (func_1519EF90((u8 *)&config, mode, (u8 *)&spawn.position) != 0) {
        config.position = spawn.position;
        spawn.flags |= 4;
    }
    config.color[0] = D_800AB414[colorId][0];
    config.color[1] = D_800AB414[colorId][1];
    config.color[2] = D_800AB414[colorId][2];
    result = func_15147A80(&spawn, (void *)0x50, 0x24, 5, 5, 5, 0, 0,
                           (s32)((u8 *)owner + 0x34), 0xFF, 1);
    if (result != NULL) {
        func_10022EC0(*(void **)((u8 *)result + 0x98), &config, 0x50);
    }
    return (s32)result;
}

void func_1519F3B8(void *owner) {
    void *slots;

    slots = (u8 *)owner + 0x58;
    *(s32 *)slots = func_1519F1C8(owner, 6);
    *(s32 *)((u8 *)slots + 4) = 0;
    *(s32 *)((u8 *)slots + 8) = func_1519F1C8(owner, 7);
    *(s32 *)((u8 *)slots + 0xC) = 0;
}
void func_1519F48C(Game1CC440State *);
void func_151A0928(void *);

void func_1519F400(void *owner) {
    Game1CC440State *effect;
    register void *slots;

    slots = (u8 *)owner + 0x58;
    if (*(Game1CC440State **)slots != 0) {
        func_1519F48C(*(Game1CC440State **)slots);
    }
    effect = *(Game1CC440State **)((u8 *)slots + 8);
    if (effect != 0) {
        func_1519F48C(effect);
    }
    effect = *(Game1CC440State **)((u8 *)slots + 4);
    if (effect != 0) {
        func_151A0928(effect);
        effectNodeDestroy(*(void **)((u8 *)slots + 4));
    }
    effect = *(Game1CC440State **)((u8 *)slots + 0xC);
    if (effect != 0) {
        func_151A0928(effect);
        effectNodeDestroy(*(void **)((u8 *)slots + 0xC));
    }
}
void func_1519F48C(Game1CC440State *effect) {
    u8 *record;
    u8 *object;
    u8 *fields;

    record = *(u8 **)((u8 *)effect + 0x98);
    object = *(u8 **)record;
    fields = object;
    if (object != 0) {
        fields += 0x58;
        if (*(s32 *)((u8 *)effect + 0x20) == 6) {
            *(s32 *)fields = 0;
        }
        if (*(s32 *)((u8 *)effect + 0x20) == 7) {
            *(s32 *)(fields + 8) = 0;
        }
        *(void **)record = 0;
    }
    *(s8 *)((u8 *)effect + 0x30) = 0;
    *(u16 *)((u8 *)effect + 0x1E) = (u16) (*(u16 *)((u8 *)effect + 0x1E) & 0xFFFD);
    *(u8 *)((u8 *)record + 4) = (u8) (*(u8 *)((u8 *)record + 4) | 1);
}
typedef struct Game1CC440TrailPoint {
    f32 x, z, y, fieldC;
    s16 size, delay, alpha;
    u8 pad16[2];
    s16 life;
    u8 pad1A[2];
    f32 velocityX, velocityZ;
} Game1CC440TrailPoint;

s32 func_15045800(Vec3f *, u16, f32, void *);
extern f32 frameDelta;
extern s32 frameTicks;

s32 func_1519F4F0(u8 *effect) {
    Game1CC440TrailPoint *base;
    Game1CC440TrailPoint *point;
    Game1CC440Config *config;
    s32 index, expired;

    config = *(Game1CC440Config **)(effect + 0x98);
    base = *(Game1CC440TrailPoint **)(effect + 0x94);
    if (*(s8 *)(effect + 0x2C) < 2 && (config->type & 1)) return 0;
    index = *(s8 *)(effect + 0x2E);
    if (index != *(s8 *)(effect + 0x2D)) {
        do {
            index--;
            expired = 0;
            if (index < 0) index = effect[0x25] - 1;
            point = base + index;
            point->life = (u32)point->life - (u32)frameTicks;
            if (point->life < 0) expired = 1;
            point->alpha = 255;
            if (point->delay > 0) point->delay = (u32)point->delay - (u32)frameTicks;
            else point->size = (u32)point->size - (u32)config->field34 * (u32)frameTicks;
            point->fieldC += config->field3C * frameDelta;
            point->x += point->velocityX * frameDelta;
            point->z += point->velocityZ * frameDelta;
            {
                Vec3f probe;
                probe.x = point->x;
                probe.y = point->y + 30.0f;
                probe.z = point->z;
                if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) expired = 1;
                else if (func_15045800(&probe, 0, point->y - 30.0f, effect + 0x60) != 0) {
                    point->y = *(f32 *)(effect + 0x60);
                } else expired = 1;
            }
            if (point->size < 0) expired = 1;
            if (expired != 0) {
                if (index != *(s8 *)(effect + 0x2D)) {
                    do {
                        *(s8 *)(effect + 0x2D) += 1;
                        if (effect[0x25] == *(s8 *)(effect + 0x2D)) *(s8 *)(effect + 0x2D) = 0;
                        *(s8 *)(effect + 0x2C) -= 1;
                    } while (index != *(s8 *)(effect + 0x2D));
                }
                base[*(s8 *)(effect + 0x2D)].size = 0;
            }
        } while (index != *(s8 *)(effect + 0x2D));
    }
    config->field46 = (u32)config->field46 + (u32)config->field48 * (u32)frameTicks;
    if (*(s8 *)(effect + 0x2C) > 0) {
        *(f32 *)(effect + 0x54) = base[*(s8 *)(effect + 0x2D)].x;
        *(f32 *)(effect + 0x58) = base[*(s8 *)(effect + 0x2D)].y;
        *(f32 *)(effect + 0x5C) = base[*(s8 *)(effect + 0x2D)].z;
    } else {
        *(f32 *)(effect + 0x54) = 0.0f;
        *(f32 *)(effect + 0x58) = 0.0f;
        *(f32 *)(effect + 0x5C) = 0.0f;
    }
    return 1;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CC440/func_1519F7F0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CC440/func_1519FE6C.s")
/* Call context: func_151A0928: unique active project prototype */
void func_151A0928(void *);
s32 func_1519F1C8(); // FAKE: callee prototype steer (func_151A084C passes stale a2/a3)

void func_151A084C(u8 *effect) {
    struct Lookup { Game1CC440Node *node; u8 mode; };
    s32 result;
    Game1CC440NodeData *data;
    u8 *object;
    u8 done;
    struct Lookup *lookup;

    done = 0;
    lookup = (struct Lookup *)(effect + 0x28);
    object = lookup->node->field18;
    data = &lookup->node->data58;
    if (*(s32 *)object == 0) {
        done = 1;
    }
    if (lookup->node->field1C != object[0x3B]) {
        done = 1;
    }
    if ((done == 0) && (*(s32 *)(object + 0x1D4) != 0)) {
        done = 1;
        result = func_1519F1C8(lookup->node, lookup->mode, lookup, effect);
        if (lookup->mode == 6) {
            data->field0 = result;
        } else {
            data->field8 = result;
        }
    }
    if (done) {
        func_151A0928(effect);
        *(s16 *)(effect + 0xE) = -1;
        effect[0xD] |= 1;
    }
}
void func_151A0928(void *effect) {
    void *slots;

    slots = (void *)(*(s32 *)((u8 *)effect + 0x28) + 0x58);
    if (*(u8 *)((u8 *)effect + 0x2C) == 6) {
        *(s32 *)((u8 *)slots + 4) = 0;
        return;
    }
    *(s32 *)((u8 *)slots + 0xC) = 0;
}
typedef struct {
    void *field0;
    u8 field4;
} Game1CC440Lookup;

void func_1519F48C(Game1CC440State *);

void func_151A0950(Game1CC440State *effect, Game1CC440Lookup *payload, u8 message) {
    Game1CC440Node **link;
    Game1CC440Node *node;

    link = effect->link98;
    if (message == 0xA) {
        node = *link;
        if (node != 0) {
            void *key = node->field18;
            if ((payload->field0 == key) ||
                (payload->field4 == node->field1C)) {
                func_1519F48C(effect);
            }
        }
    }
}

void func_151A09B4(void *effect, void *payload, u8 message) {
    void *actor;

    actor = *(void **)(*(u8 **)((u8 *)effect + 0x28) + 0x18);
    if ((message == 0) && ((actor == *(void **)payload) ||
        (*(u8 *)((u8 *)actor + 0x3B) == *(u8 *)((u8 *)payload + 4)))) {
        func_151A0928(effect);
        effectNodeDestroy(effect);
    }
}

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1E37D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151B65D4
 * - func_151B7328
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1E37D0Owner {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x1B];
    u8 type;
} Game1E37D0Owner;

typedef struct Game1E37D0Link {
    Game1E37D0Owner *owner;
    u8 type;
    u8 pad5[3];
    Vec3f position;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    u8 pad28[8];
} Game1E37D0Link;

typedef struct Game1E37D0Spawn {
    Vec3f position;
    s16 lifetime;
    u16 flags;
    s32 kind;
    u8 pad14;
    u8 count;
    u8 pad16[2];
} Game1E37D0Spawn;

typedef struct Game1E37D0Effect {
    u8 pad0[0x98];
    void *data;
} Game1E37D0Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void func_151B6320(void *arg0, u8 arg1, s32 arg2) {
    Game1E37D0Owner *owner = arg0;
    Game1E37D0Spawn spawn;
    Game1E37D0Link link;
    Game1E37D0Effect *result;

    spawn.count = 0xA;
    spawn.position.x = owner->position.x;
    spawn.position.y = owner->position.y;
    spawn.position.z = owner->position.z;
    spawn.lifetime = 0x12C;
    spawn.flags = 6;
    link.owner = owner;
    link.type = owner->type;
    link.position = spawn.position;
    link.field14 = 0.0f;
    link.field18 = 0.0f;
    link.field20 = -16384.0f;
    link.field1C = -16384.0f;
    link.field24 = 0.0f;
    spawn.kind = 0xD;
    result = func_15147A80(&spawn, (void *)0x30, 0x1C, 0xB,
                           0xB, 0xB, 0, 0, 0, arg1, arg2);
    if (result != 0) {
        func_10022EC0(result->data, &link, 0x2C);
    }
}
typedef struct Game1B6420Record {
    Vec3f position;
    f32 countdown;
    u8 intensity;
    u8 pad11[3];
    f32 texture;
    f32 time;
} Game1B6420Record;

typedef struct Game1B6420Actor {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    Vec3f output;
    u8 pad60[0x24];
    void *buffers[4];
    Game1B6420Record *records;
} Game1B6420Actor;

extern f32 frameDelta;

s32 func_151B6420(Game1B6420Actor *actor) {
    Game1B6420Record *records;
    Game1B6420Record *record;
    s32 index;
    s32 intensity;
    f32 baseTime;
    f32 diff;

    records = actor->records;
    if (actor->count < 2 && (actor->flags & 8)) {
        return 0;
    }
    index = actor->tail;
    if (index != actor->head) {
        do {
            index--;
            if (index < 0) {
                index = actor->capacity - 1;
            }
            record = &records[index];
            record->countdown -= frameDelta;
            if (record->countdown < 0.0f && index != actor->head) {
                do {
                    actor->head++;
                    if (actor->head == actor->capacity) {
                        actor->head = 0;
                    }
                    actor->count--;
                } while (index != actor->head);
            }
        } while (index != actor->head);
    }
    if (actor->count > 0) {
        index = actor->head;
        baseTime = records[index].time;
        do {
            record = &records[index];
            diff = record->time - baseTime;
            intensity = diff * 0.49400002f;
            if (intensity >= 0x9C) {
                record->intensity = 0x9B;
            } else {
                record->intensity = intensity;
            }
            index++;
            if (index >= actor->capacity) {
                index = 0;
            }
        } while (index != actor->tail);
    }
    if (actor->count > 0) {
        actor->output = records[actor->head].position;
    } else {
        actor->output.x = 0.0f;
        actor->output.y = 0.0f;
        actor->output.z = 0.0f;
    }
    return 1;
}
extern f32 D_800AA474;
extern f32 D_800AA478;

typedef struct D6ETrailOwner {
    s32 active;
    u8 pad4[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 type;
    f32 range;
} D6ETrailOwner;

typedef struct D6ETrailActor {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F;
    s8 active;
    u8 pad31[0x63];
    Game1B6420Record *records;
    Game1E37D0Link *link;
} D6ETrailActor;

s32 func_151B65D4(D6ETrailActor *actor) {
    Game1E37D0Link *link;
    Game1B6420Record *records;
    D6ETrailOwner *owner;
    Vec3f delta;
    f32 dist;
    f32 inv;
    f32 countdown;
    f32 texture;
    Vec3f position;
    f32 time;
    s32 pad;

    link = actor->link;
    records = actor->records;
    owner = (D6ETrailOwner *)link->owner;
    if (owner->active == 0 || owner->type != link->type || owner->range < 15.0f) {
        actor->active = 0;
        actor->flags |= 8;
        return 1;
    }
    actor->position.x = owner->position.x;
    actor->position.y = owner->position.y;
    actor->position.z = owner->position.z;
    delta.x = actor->position.x - link->position.x;
    delta.y = actor->position.y - link->position.y;
    delta.z = actor->position.z - link->position.z;
    dist = vec3Length(&delta);
    link->field14 += dist * D_800AA474 * frameDelta;
    link->field1C += dist * D_800AA478;
    if (link->field14 > 1.0f) {
        f32 range;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 textureStep;
        f32 timeStep;
        f32 countdownStep;
        Game1B6420Record *record;

        inv = 1.0f / link->field14;
        countdown = link->field18 + frameDelta;
        position = link->position;
        texture = link->field20;
        time = link->field24;
        countdownStep = -(countdown * inv);
        stepX = delta.x * inv;
        stepY = delta.y * inv;
        stepZ = delta.z * inv;
        range = link->field1C - link->field20;
        textureStep = range * inv;
        timeStep = dist * inv;
        do {
            record = &records[actor->tail];
            record->position = position;
            record->intensity = 0x9B;
            record->texture = texture;
            record->countdown = 13.0f - countdown;
            countdown += countdownStep;
            if (texture > 16384.0f) {
                do {
                    record->texture -= 32768.0f;
                } while (record->texture > 16384.0f);
            }
            record->time = time;
            actor->tail++;
            if (actor->tail == actor->capacity) {
                actor->tail = 0;
            }
            actor->count++;
            if (actor->tail == actor->head) {
                actor->head++;
                if (actor->head == actor->capacity) {
                    actor->head = 0;
                }
                actor->count--;
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            texture += textureStep;
            time += timeStep;
            link->field14 -= 1.0f;
        } while (link->field14 > 1.0f);
        link->position = position;
        link->field20 = texture;
        link->field24 = time;
        link->field18 = countdown;
    }
    return 1;
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_151B6928(Game1B6420Actor *effect, Gfx *commands, s16 viewIndex) {
    Vtx_t *vtx;
    Game1B6420Record *records;
    Vec3f *camera;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    f32 scale;
    f32 nextTexture;
    f32 curTexture;
    s32 curAlpha;
    s32 nextAlpha;

    if (effect->count >= 2) {
        doubleBufferAcquire(effect->buffers, viewIndex, (effect->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            records = effect->records;
            camera = (Vec3f *)cameraGetPosition(viewIndex);
            flag = 1;
            commands = (Gfx *)effectGfxSetTexture((s32)commands, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            commands = effectGfxSetEnvColor(commands, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            commands = effectGfxSetCombine(commands, 0x4E, &flag);
            commands = effectGfxSetGeometryMode(commands, 0x200005, 0x1F0600);
            commands = effectGfxSetOtherMode(commands, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
            if (effect->flags & 2) {
                index = effect->tail - 1;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                cur = effect->position;
                curAlpha = 0x80;
                curTexture = 0.0f;
            } else {
                previous = effect->tail - 1;
                if (previous < 0) {
                    previous = effect->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                cur = records[previous].position;
                curAlpha = records[previous].intensity;
                curTexture = records[previous].texture;
            }
            next = records[index].position;
            nextAlpha = records[index].intensity;
            nextTexture = records[index].texture;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = 10.0f / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0x7FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = 10.0f / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0x7FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(commands++, vtx - 4, 4, 0);
                gSP1Triangle(commands++, 0, 1, 2, 0);
                gSP1Triangle(commands++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = effect->capacity - 1;
                }
                if (previous != effect->head) {
                    cur = next;
                    next = records[index].position;
                    nextAlpha = records[index].intensity;
                    nextTexture = records[index].texture;
                }
            } while (previous != effect->head);
        }
    }
    return commands;
}
void func_151B70B4(void *effect, void *payload, u8 message) {
    void *target;
    s32 current;
    s32 value;

    target = *(void **)((u8 *)effect + 0x98);
    current = *(s32 *)target;
    if (message == 0) {
        if (current == *(s32 *)payload) {
            u16 *flags = (u16 *)((u8 *)effect + 0x1E);

            *(s8 *)((u8 *)effect + 0x30) = 0;
            *flags |= 8;
        }
    } else if (message == 0x2D) {
        value = *(s32 *)payload;
        if (value == *(s32 *)target) {
            *(s32 *)target = *(s32 *)((u8 *)payload + 4);
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)payload + 9);
            return;
        }
        if (*(s32 *)((u8 *)payload + 4) == *(s32 *)target) {
            *(s32 *)target = value;
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)payload + 8);
        }
    }
}
typedef struct Game1E37D0ParticleSpawn {
    s32 code;
    s32 zero4;
    s16 texture;
    s16 lifetime;
    s32 zeroC;
    s32 zero10;
    u8 colors[8];
    u8 alpha;
    u8 kind;
    s16 width;
    s16 height;
    s16 duration;
    f32 scale;
    f32 sizeX;
    f32 sizeY;
    f32 position[3];
    f32 velocity[3];
    f32 acceleration[3];
    f32 zero54;
    u32 flags;
    s32 field5C;
    s8 mode0;
    s8 mode1;
    s8 negative0;
    s8 negative1;
    s8 negative2;
    s8 zero65;
    u8 pad66[0xA];
} Game1E37D0ParticleSpawn;

f32 randomUnitFloat(void);
extern f32 D_800AA47C;

void func_151B7144(u8 *actor, u8 arg1, s32 arg2) {
    Game1E37D0ParticleSpawn spawn;
    s32 secondFlag;
    s32 firstFlag;

    spawn.kind = 0x29;
    spawn.texture = 0xE03;
    spawn.code = 0x200005;
    spawn.zero4 = 0;
    spawn.zeroC = 0;
    spawn.zero10 = 0;
    spawn.width = 0x12;
    spawn.height = 0xE;
    if (randomU32() & 1) {
        firstFlag = 0x40;
    } else {
        firstFlag = 0;
    }
    if (randomU32() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.flags = secondFlag | 1 | firstFlag | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x10000;
    spawn.mode0 = 3;
    spawn.mode1 = 3;
    spawn.negative0 = -1;
    spawn.negative1 = -1;
    spawn.negative2 = -1;
    spawn.zero65 = 0;
    spawn.duration = 0x28;
    spawn.colors[0] = 0xDD;
    spawn.colors[1] = 0xD3;
    spawn.colors[2] = 0xCD;
    spawn.colors[3] = 0xFF;
    spawn.colors[4] = 0x57;
    spawn.colors[5] = 0x55;
    spawn.colors[6] = 0x5A;
    spawn.alpha = 0xFF;
    spawn.zero54 = 0.0f;
    spawn.scale = D_800AA47C;
    spawn.position[0] = *(f32 *)(actor + 0x14);
    spawn.position[1] = *(f32 *)(actor + 0x18);
    spawn.position[2] = *(f32 *)(actor + 0x1C);
    spawn.velocity[0] = 0.0f;
    spawn.velocity[1] = 0.0f;
    spawn.velocity[2] = 0.0f;
    spawn.colors[7] = (randomU32() % 56U) + 0xC8;
    spawn.lifetime = (randomU32() % 10U) + 0x1E;
    spawn.sizeX = spawn.sizeY = (randomUnitFloat() * 50.0f) + 89.0f;
    spawn.acceleration[0] = 0.0f;
    spawn.acceleration[1] = 0.0f;
    spawn.acceleration[2] = 0.0f;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
}

typedef struct Game1E37D0RingEntry {
    Vec3f position;
    f32 distance;
    u8 state;
    u8 pad11[3];
} Game1E37D0RingEntry;

typedef struct Game1E37D0RingState {
    u8 *linked;
    u8 pad4[4];
    u8 selector;
} Game1E37D0RingState;

typedef struct Game1E37D0RingObject {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x55];
    void *buffers[4];
    Game1E37D0RingEntry *entries;
    Game1E37D0RingState *state;
} Game1E37D0RingObject;

extern s32 frameTicks;
extern s32 (*D_8008FB90[])(Game1E37D0RingObject *, Vec3f *);


typedef struct Game1E37D0RingConfig {
    Vec3f position;
    s16 lifetime, count;
    s32 flags;
    s8 mode, kind;
} Game1E37D0RingConfig;

typedef struct Game1E37D0FourChoices {
    s32 values[4];
} Game1E37D0FourChoices;

extern Vec3f D_800A5480;
extern Game1E37D0FourChoices D_800AA460;
extern f32 D_800AA480;

#ifdef NON_MATCHING
Game1E37D0RingObject *func_151B7328(void *arg0, u8 arg1, u32 arg2, u8 arg3, s32 arg4) {
    s32 flags;
    Game1E37D0RingConfig config;
    Game1E37D0RingObject *result;
    Game1E37D0RingState initial;
    Game1E37D0RingState *state;
    Game1E37D0ParticleSpawn packet;
    Game1E37D0FourChoices choices;

    initial.linked = 0;
    *(s32 *)initial.pad4 = 0;
    initial.selector = arg1;
    config.kind = 0x14;
    config.position = D_800A5480;
    config.lifetime = 0x12C;
    config.count = 0x14;
    config.flags = 0x10;
    config.mode = 2;
    result = func_15147A80(&config, (void *)(arg2 + 0x10), 0x14, 0, 0xE, 0xE,
                           0, 0, 0, arg3, arg4);
    if (result != 0) {
        state = result->state;
        func_10022EC0(state, &initial, 0xC);
        *(void **)state->pad4 = (u8 *)state + 0x10;
        func_10022EC0((u8 *)state + 0x10, arg0, arg2);
        if (D_8008FB90[arg1](result, &result->position) == 0) {
            effectNodeDestroy(result);
            return 0;
        }
        choices = D_800AA460;
        packet.kind = choices.values[randomU32() & 3];
        packet.texture = 0x1303;
        packet.code = 0x200005;
        packet.zero4 = 0;
        packet.lifetime = 0x12C;
        packet.zeroC = 0;
        packet.zero10 = 0;
        packet.colors[0] = 0xFF;
        packet.colors[1] = 0xFF;
        packet.colors[2] = 0xFF;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0xFF;
        packet.colors[5] = 0xFF;
        packet.colors[6] = 0xFF;
        packet.colors[7] = 0xFF;
        packet.alpha = 0xFF;
        packet.sizeX = packet.sizeY = randomUnitFloat() * 800.0f + D_800AA480;
        *(Vec3f *)packet.position = config.position;
        *(Vec3f *)packet.velocity = D_800A5480;
        *(Vec3f *)packet.acceleration = D_800A5480;
        packet.width = 1;
        packet.height = 0xFF;
        packet.duration = 1;
        packet.zero54 = 0.0f;
        packet.scale = 1.0f;
        flags = ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0);
        packet.flags = flags | 0x8000 | 0x4000 | 0x40000;
        packet.mode0 = 6;
        packet.mode1 = 5;
        packet.negative0 = -1;
        packet.negative1 = -1;
        packet.negative2 = -1;
        packet.zero65 = 0;
        packet.field5C = 0;
        packet.pad66[0] = 0xFF;
        state->linked = func_15130280(&packet, 1, 0, 0, arg3, arg4);
    }
    return result;
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_1E37D0/func_151B7328.s")
#endif
typedef struct {
    s32 field_0;
    u8 pad_4[0x10];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad_20[0x1B];
    u8 field_3B;
} Game1E37D0Data;

typedef struct {
    Game1E37D0Data *field_0;
    u8 field_4;
} Game1E37D0Entry;

typedef struct {
    u8 pad_0[4];
    Game1E37D0Entry *field_4;
} Game1E37D0Root;

typedef struct {
    u8 pad_0[0x98];
    Game1E37D0Root *field_98;
} Game1E37D0State;

s32 func_151B7678(void *effect, f32 *outPosition) {
    u8 *container;
    void *lookup;
    void *actor;

    container = *(u8 **)((u8 *)effect + 0x98);
    lookup = *(void **)(container + 4);
    actor = *(void **)lookup;
    if ((*(s32 *)actor == 0) || (*(u8 *)((u8 *)lookup + 4) != *(u8 *)((u8 *)actor + 0x3B))) {
        return 0;
    }
    outPosition[0] = *(f32 *)((u8 *)actor + 0x14);
    outPosition[1] = *(f32 *)((u8 *)actor + 0x18);
    outPosition[2] = *(f32 *)((u8 *)actor + 0x1C);
    return 1;
}
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, s32, f32, s32);

typedef struct Game1E37D0TransformLocals {
    u8 pad0[4];
    f32 matrix[12];
    f32 translation[3];
    u8 pad40[4];
} Game1E37D0TransformLocals;

s32 func_151B76CC(void *effect, f32 *outPosition) {
    void *entry;
    void *root;
    void *data;
    Game1E37D0TransformLocals local;

    root = *(void **)((u8 *)effect + 0x98);
    entry = *(void **)((u8 *)root + 4);
    data = *(void **)entry;
    func_150A8050(local.matrix, *(s32 *)((u8 *)data + 0x20),
                    *(f32 *)((u8 *)data + 0x24), *(s32 *)((u8 *)data + 0x28));
    local.translation[0] = *(f32 *)((u8 *)data + 0x38);
    local.translation[1] = *(f32 *)((u8 *)data + 0x3C);
    local.translation[2] = *(f32 *)((u8 *)data + 0x40);
    local.matrix[0] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[1] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[2] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[4] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[5] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[6] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[8] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[9] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[10] *= *(f32 *)((u8 *)data + 0x18);
    matrixTransformPoint(local.matrix, 0.0f, 0.0f, -250.0f, outPosition,
                  (f32 *)((u8 *)outPosition + 4), (f32 *)((u8 *)outPosition + 8));
    return 1;
}

s32 func_151B77F4(Game1E37D0RingObject *effect) {
    Game1E37D0RingState *state;
    Game1E37D0RingEntry *entries;
    Vec3f previous;
    Vec3f delta;
    f32 distance;

    state = effect->state;
    entries = effect->entries;
    if (frameTicks > 0) {
        previous = effect->position;
        if (D_8008FB90[state->selector](effect, &effect->position) == 0) {
            return 0;
        }
        if (state->linked != 0) {
            *(Vec3f *)(state->linked + 0x40) = effect->position;
        }
        delta.x = effect->position.x - previous.x;
        delta.y = effect->position.y - previous.y;
        delta.z = effect->position.z - previous.z;
        distance = vec3Length(&delta);
        {
            Game1E37D0RingEntry *entry = &entries[effect->head];

            entry->position = effect->position;
            entry->distance = distance;
            entry->state = 0xFF;
        }
        effect->head++;
        if (effect->head == effect->capacity) {
            effect->head = 0;
        }
        effect->count++;
        if (effect->head == effect->tail) {
            effect->tail++;
            if (effect->tail == effect->capacity) {
                effect->tail = 0;
            }
            effect->count--;
        }
    }
    return 1;
}

s32 func_151B7998(Game1E37D0RingObject *effect) {
    Game1E37D0RingEntry *entries;
    f32 total;
    f32 inverse;
    s32 count;

    entries = effect->entries;
    count = effect->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        Game1E37D0RingEntry *entry;

        total = 0.0f;
        index = effect->head - 1;
        if (index < 0) index = effect->capacity - 1;
        if (index != effect->tail) {
            limit = 1198.0f;
            do {
                current = index;
                index--;
                if (index < 0) index = effect->capacity - 1;
                entry = &entries[current];
                total += entry->distance;
                if (limit < total) {
                    if (entry->distance != 0) {
                        Game1E37D0RingEntry *previous;
                        f32 ratio;
                        f32 px, py, pz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / entry->distance;
                        previous = &entries[index];
                        px = previous->position.x; py = previous->position.y; pz = previous->position.z;
                        dx = px - entry->position.x; dy = py - entry->position.y; dz = pz - entry->position.z;
                        previous->position.x = px - dx * ratio;
                        previous->position.y = py - dy * ratio;
                        previous->position.z = pz - dz * ratio;
                        entry->distance *= 1.0f - ratio;
                    }
                    if (index != effect->tail) {
                        do {
                            effect->tail++;
                            if (effect->tail == effect->capacity) {
                                effect->tail = 0;
                            }
                            effect->count--;
                        } while (index != effect->tail);
                    }
                    total = limit;
                }
            } while (index != effect->tail);
            count = effect->count;
        }
        if (total != 0) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (count >= 2) {
        f32 scale;
        f32 remaining;
        s32 index;

        index = effect->head;
        remaining = total;
        scale = 255.0f * inverse;
        do {
            Game1E37D0RingEntry *entry;

            index--;
            if (index < 0) index = effect->capacity - 1;
            entry = &entries[index];
            entry->state = remaining * scale;
            remaining -= entry->distance;
        } while (index != effect->tail);
    }
    return 1;
}
extern u8 D_80091100[];

Gfx *func_151B7C38(Game1E37D0RingObject *effect, Gfx *commands, s16 viewIndex) {
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    Game1E37D0RingEntry *entries;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    u8 curAlpha;
    u8 nextAlpha;
    Vtx_t *vtx;

    if (effect->count < 2) {
        return commands;
    }
    entries = effect->entries;
    doubleBufferAcquire(effect->buffers, viewIndex, (effect->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return commands;
    }
    camera = (Vec3f *)cameraGetPosition(viewIndex);
    flag = 1;
    commands = (Gfx *)effectGfxSetTexture((s32)commands, (s32)D_80091100, 0, 0, 0, 0, 0x78, 0, 0, &flag, 3);
    commands = effectGfxSetGeometryMode(commands, 0x200005, 0x1F0600);
    commands = effectGfxSetCombine(commands, 0x56, &flag);
    commands = effectGfxSetOtherMode(commands, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
    previous = effect->head - 1;
    if (previous < 0) {
        previous = effect->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = effect->capacity - 1;
    }
    cur = entries[previous].position;
    curAlpha = entries[previous].state;
    next = entries[index].position;
    nextAlpha = entries[index].state;
    delta.x = cur.x - next.x;
    delta.y = cur.y - next.y;
    delta.z = cur.z - next.z;
    toCamera.x = cur.x - camera->x;
    toCamera.y = cur.y - camera->y;
    toCamera.z = cur.z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared != 0.0f) {
        f32 scale = 29.0f / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = 5;
    vtx->tc[1] = 0;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = 0x1FA4;
    vtx->tc[1] = 0;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        delta.x = cur.x - next.x;
        delta.y = cur.y - next.y;
        delta.z = cur.z - next.z;
        toCamera.x = next.x - camera->x;
        toCamera.y = next.y - camera->y;
        toCamera.z = next.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared != 0.0f) {
            f32 scale = 29.0f / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = 5;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = 0x1FA4;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(commands++, vtx - 4, 4, 0);
        gSP2Triangles(commands++, 0, 1, 2, 0, 1, 3, 2, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = effect->capacity - 1;
        }
        if (previous != effect->tail) {
            cur = entries[previous].position;
            next = entries[index].position;
            nextAlpha = entries[index].state;
        }
    } while (previous != effect->tail);
    return commands;
}
extern void (*D_8008FB98[])(void *, s32, u8);

void func_151B82CC(void *effect, s32 payload, u8 message) {
    u8 *state;
    void (*handler)(void *, s32, u8);

    state = *(u8 **)((u8 *)effect + 0x98);
    handler = D_8008FB98[state[8]];
    if (handler != 0) {
        handler(effect, payload, message);
    }
}

void func_151B8318(void *effect, void *payload, u8 message) {
    u8 *state;
    void *lookup;
    s32 value;

    state = *(u8 **)((u8 *)effect + 0x98);
    lookup = *(void **)(state + 4);
    if (message == 0) {
        value = *(s32 *)payload;
        if ((value == *(s32 *)lookup) ||
            (*(u8 *)((u8 *)lookup + 4) == *(u8 *)((u8 *)payload + 4))) {
            effectNodeDestroy(effect);
        }
    }
}

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D0840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151A37C0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1D0840LaunchPacket {
    void *owner;
    u8 identity;
    u8 transformIndex;
    u8 pad6[2];
    f32 inputX;
    f32 inputY;
    f32 inputZ;
    f32 distanceScale;
    s16 life;
    s16 delay;
    s16 fadeRate;
    u8 pad1E[2];
    f32 width;
    f32 widthRate;
    u8 textureStep;
    u8 textureStepRange;
    u8 textureScroll;
    u8 fadeInCount;
    u8 fadeInStep;
    u8 fadeOutCount;
    u8 fadeOutStep;
    u8 pad2F;
} Game1D0840LaunchPacket;

void *func_151A3504(void *, u8);
void func_151A4590(void *, u8);
void func_151A499C(void *, u8);
void func_10010154(s32, void *, s32, s32, s32);
struct225 *lightEffectCreateFollowActorJoint(void *, u8, void *, u8, s16, s32, s32, s32, s32, s32, s32, s8, s32, u8, u8, s32);
extern f32 D_800A8D50;
extern f32 D_800A8D54;

void func_151A3390(u8 *owner, u8 tag) {
    Game1D0840LaunchPacket packet;
    f32 origin[3];

    packet.owner = owner;
    packet.identity = owner[0x3B];
    packet.transformIndex = 1;
    packet.inputX = 0.0f;
    packet.inputY = 0.0f;
    packet.inputZ = 0.0f;
    packet.fadeInCount = 1;
    packet.fadeInStep = 0xFF;
    packet.fadeOutCount = 8;
    packet.fadeOutStep = 0x1F;
    packet.life = 0xAA;
    packet.delay = 0x28;
    packet.fadeRate = 7;
    packet.textureStep = 2;
    packet.textureStepRange = 4;
    packet.textureScroll = 1;
    packet.distanceScale = D_800A8D50;
    packet.width = 30.0f;
    packet.widthRate = D_800A8D54;
    func_151A3504(&packet, tag);
    func_151A4590(owner, tag);
    func_151A499C(owner, tag);
    func_10010154(0x1AA, owner, 0x55F0, 0x3E8, 0xFA0);
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    lightEffectCreateFollowActorJoint(owner, 1, origin, 2, 0x12C, 0x50, 0xFF, 0xFF,
                   0x75, 0xFF, 0, -1, 0, 0, tag, 1);
}

typedef struct Game1D0840TimedEntry {
    Vec3f position;
    f32 width;
    s16 intensity;
    s16 delay;
    u8 alpha;
    u8 texture;
    u8 pad16[2];
} Game1D0840TimedEntry;

typedef struct Game1D0840TimedState {
    struct127 *owner;
    u8 identity;
    u8 transformIndex;
    u8 pad06[2];
    Vec3f input;
    f32 distanceScale;
    s16 life;
    s16 delay;
    s16 fadeRate;
    u8 pad1E[2];
    f32 width;
    f32 widthRate;
    u8 textureStep;
    u8 textureStepRange;
    s8 textureScroll;
    u8 fadeInCount;
    u8 fadeInStep;
    u8 fadeOutCount;
    u8 fadeOutStep;
    u8 pad2F;
    u8 flags;
    u8 pad31[3];
    Vec3f previous;
    f32 carry;
    u8 textureCursor;
    u8 pad45[3];
    f32 age;
    u8 textureOffset;
    u8 pad4D[3];
} Game1D0840TimedState;

typedef struct Game1D0840TimedObject {
    u8 pad0[0xC];
    u8 tag;
    u8 pad0D[3];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F;
    s8 field30;
    u8 pad31[0x23];
    Vec3f output54;
    u8 pad60[0x24];
    void *slots84[4];
    Game1D0840TimedEntry *entries;
    Game1D0840TimedState *state;
} Game1D0840TimedObject;

typedef struct Game1D0840SpawnLocals {
    Game1D0840TimedState state;
    Vec3f output50;
    s16 field5C;
    u16 flags;
    s32 field60;
    u8 pad64;
    s8 capacity;
    u8 pad66[2];
    u8 tail68[4];
} Game1D0840SpawnLocals;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 func_151A4E34(Game1D0840TimedState *, f32 *);

void *func_151A3504(void *request, u8 tag) {
    Game1D0840SpawnLocals locals;
    Game1D0840TimedObject *node;

    if (*(s32 *)request == 0) {
        return 0;
    }
    func_10022EC0(&locals.state, request, 0x30);
    locals.state.textureCursor = 0;
    locals.capacity = 0x32;
    locals.flags = 2;
    locals.field5C = 0x3E8;
    locals.state.flags = 6;
    locals.state.textureOffset = 0;
    locals.state.carry = 0.0f;
    locals.state.age = 0.0f;
    if (func_151A4E34(&locals.state, &locals.output50.x) != 0) {
        locals.state.previous = locals.output50;
        locals.flags |= 4;
    }
    locals.field60 = 8;
    node = func_15147A80(&locals.output50, 0x50, 0x18, 6, 6, 6,
                           0, 0, 0, tag, 0);
    if (node != 0) {
        func_10022EC0(node->state, &locals.state, 0x50);
    }
    return node;
}
extern s32 frameTicks;
extern f32 frameDelta;

s32 func_151A361C(Game1D0840TimedObject *object) {
    Game1D0840TimedState *state = object->state;
    Game1D0840TimedEntry *entries = object->entries;
    Game1D0840TimedEntry *entry;
    s32 index;

    if (object->count < 2 && (state->flags & 1)) {
        return 0;
    }
    state->textureOffset += state->textureScroll * frameTicks;
    index = object->head;
    if (index != object->tail) {
        do {
            index--;
            if (index < 0) {
                index = object->capacity - 1;
            }
            entry = &entries[index];
            if (entry->delay > 0) {
                entry->delay -= frameTicks;
            } else {
                entry->intensity -= frameTicks * state->fadeRate;
            }
            entry->alpha = 0xFF;
            entry->width += frameDelta * state->widthRate;
            if (entry->intensity < 0) {
                state->flags &= ~2;
                while (index != object->tail) {
                    object->tail++;
                    if (object->tail == object->capacity) {
                        object->tail = 0;
                    }
                    object->count--;
                }
                entries[object->tail].intensity = 0;
            }
        } while (index != object->tail);
    }
    if (object->count > 0) {
        object->output54 = entries[object->tail].position;
    } else {
        object->output54.x = 0.0f;
        object->output54.y = 0.0f;
        object->output54.z = 0.0f;
    }
    return 1;
}
void func_151A4E9C(Game1D0840TimedObject *);
f32 sqrtf(f32);
f32 fabsf(f32);
extern f32 D_800A8D58;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151A37C0 CURRENT (12270) */
s32 func_151A37C0(Game1D0840TimedObject *object) {
    u8 snapshot[0x30];
    Vec3f point;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 inverse;
    f32 age;
    f32 ageStep;
    f32 value;
    f32 valueStep;
    f32 zStep;
    Game1D0840TimedState *state;
    Game1D0840TimedEntry *entries;
    Game1D0840TimedEntry *entry;
    s32 initialized;
    s32 spawned;
    Vec3f *previous;

    state = object->state;
    entries = object->entries;
    if (state->owner->interaction_state == 0) {
        return 0;
    }
    if (state->identity != state->owner->unique_id) {
        return 0;
    }
    initialized = 0;
    if (!(object->flags & 4)) {
        if (func_151A4E34(state, &object->position.x) != 0) {
            initialized = 1;
            state->previous = object->position;
            object->flags |= 4;
        } else {
            return 1;
        }
    }
    if ((initialized == 0) &&
        (func_151A4E34(state, &object->position.x) == 0)) {
        func_151A4E9C(object);
        func_10022EC0(&snapshot, state, 0x30);
        spawned = effectTimedCreateNoDraw(0x12C, -1, 0xA, 0, 5, 0x30,
                               object->tag, 0);
        if (spawned != 0) {
            func_10022EC0((void *) (spawned + 0x28), &snapshot, 0x30);
        }
    } else {
        dx = object->position.x - state->previous.x;
        dy = object->position.y - state->previous.y;
        dz = object->position.z - state->previous.z;
        if ((D_800A8D58 < fabsf(dx)) || (D_800A8D58 < fabsf(dy)) ||
            (D_800A8D58 < fabsf(dz))) {
            state->carry += sqrtf(dx * dx + dy * dy + dz * dz) * state->distanceScale;
        }
        distance = state->carry;
        if (distance > 1.0f) {
            inverse = 1.0f / distance;
            previous = &state->previous;
            point = *previous;
            age = state->age + frameDelta;
            ageStep = age * inverse;
            value = state->width + state->widthRate * age;
            zStep = dz * inverse;
            valueStep = (state->width - value) * inverse;
            do {
                entry = &entries[object->head];
                entry->position = point;
                entry->width = value;
                entry->intensity = state->life;
                entry->delay = state->delay;
                entry->texture = state->textureCursor;
                state->textureCursor += state->textureStep +
                    randomU32() % (u32) (state->textureStepRange + 1);
                entry->alpha = 0xFF;
                object->head++;
                if (object->capacity == object->head) {
                    object->head = 0;
                }
                object->count++;
                if (object->tail == object->head) {
                    object->tail++;
                    if (object->capacity == object->tail) {
                        object->tail = 0;
                    }
                    object->count--;
                }
                value += valueStep;
                point.x += dx * inverse;
                point.y += dy * inverse;
                age -= ageStep;
                point.z += zStep;
                state->carry -= 1.0f;
            } while (state->carry > 1.0f);
            *previous = point;
            state->age = age;
        }
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151A37C0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1D0840/func_151A37C0.s")
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 textureLutMode;

Gfx *func_151A3BE4(Game1D0840TimedObject *object, Gfx *arg1, s16 viewIndex) {
    Vtx_t *vtx;
    Game1D0840TimedEntry *entries;
    Game1D0840TimedState *state;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    u8 nextTexture;
    u8 curTexture;
    u8 nextAlpha;
    u8 curAlpha;
    u8 flag;

    if (object->count >= 2) {
        doubleBufferAcquire(object->slots84, viewIndex, (object->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = (Vec3f *)&cameras[viewIndex].x_position;
            state = object->state;
            entries = object->entries;
            flag = 1;
            {
                s32 cursor;

                if (state->flags & 2) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = state->fadeInCount;
                    cursor = object->tail;
                    do {
                        entries[cursor].alpha = value;
                        cursor++;
                        value += state->fadeInStep;
                        if (cursor == object->capacity) {
                            cursor = 0;
                        }
                        remaining--;
                    } while (remaining != 0 && cursor != object->head);
                }
                if (state->flags & 4) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = state->fadeOutCount;
                    cursor = object->head - 1;
                    if (cursor < 0) {
                        cursor = object->capacity - 1;
                    }
                    do {
                        entries[cursor].alpha = (entries[cursor].alpha * value) >> 8;
                        cursor--;
                        value += state->fadeOutStep;
                        remaining--;
                        if (cursor < 0) {
                            cursor = object->capacity - 1;
                        }
                    } while (remaining != 0 && cursor != object->head);
                }
            }
            arg1 = (Gfx *)effectGfxSetTexture((s32)arg1, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            arg1 = effectGfxSetGeometryMode(arg1, 1, 0x160600);
            arg1 = effectGfxSetEnvColor(arg1, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            arg1 = effectGfxSetPrimColor(arg1, 0, 0, 0, 0, 0, 0, &flag);
            arg1 = effectGfxSetCombine(arg1, 6, &flag);
            arg1 = effectGfxSetOtherMode(arg1, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (object->flags & 2) {
                index = object->head - 1;
                if (index < 0) {
                    index = object->capacity - 1;
                }
                cur = object->position;
                curTexture = entries[index].texture + state->textureOffset;
                curAlpha = (entries[index].intensity * entries[index].alpha) >> 8;
            } else {
                previous = object->head - 1;
                if (previous < 0) {
                    previous = object->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = object->capacity - 1;
                }
                cur = entries[previous].position;
                curTexture = entries[previous].texture + state->textureOffset;
                curAlpha = (entries[previous].intensity * entries[previous].alpha) >> 8;
            }
            next = entries[index].position;
            nextTexture = entries[index].texture + state->textureOffset;
            nextAlpha = (entries[index].intensity * entries[index].alpha) >> 8;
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
                f32 scale = entries[index].width / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture << 6;
            vtx->tc[1] = 0x7C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture << 6;
            vtx->tc[1] = 0;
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
                    f32 scale = entries[index].width / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture << 6;
                vtx->tc[1] = 0x7C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture << 6;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = object->capacity - 1;
                }
                if (previous != object->tail) {
                    curTexture = nextTexture;
                    cur = next;
                    next = entries[index].position;
                    nextTexture = entries[index].texture + state->textureOffset;
                    nextAlpha = (entries[index].intensity * entries[index].alpha) >> 8;
                }
            } while (previous != object->tail);
        }
    }
    return arg1;
}
extern f32 D_800A8D5C;

typedef struct Game1D0840DripPacket {
    s32 target[2];
    u8 ownerId;
    u8 pad9[3];
    void *owner;
    s8 transformIndex;
    u8 pad11[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 radius;
    f32 rate;
    s16 lifetime;
    s8 flags;
    s8 emitter;
    s8 callback;
    s8 pad2D;
} Game1D0840DripPacket;

void func_151A4590(void *owner, u8 tag) {
    Game1D0840DripPacket packet;

    if (0 != owner) { // FAKE: subject-last test (0 != owner) steers the branch operand order
        packet.target[0] = 0;
        packet.target[1] = 0;
        packet.ownerId = *(u8 *)((u8 *)owner + 0x3B);
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.transformIndex = 1;
        packet.radius = D_800A8D5C;
        packet.lifetime = 0x64;
        packet.flags = 0xA;
        packet.emitter = 1;
        packet.callback = -1;
        packet.pad2D = 0;
        packet.owner = owner;
        packet.rate = 3.0f;
        func_1513418C(&packet, 0, tag, 0);
    }
}
typedef struct Game1D0840Node {
    u8 pad0;
    u8 row;
    u8 pad2[0xA];
    u8 tag;
} Game1D0840Node;

typedef struct Game1D0840EmitterPacket {
    u32 flags;
    s32 resource;
    u16 renderFlags;
    s16 lifetime;
    s32 frame;
    s32 frameStep;
    u8 primaryR;
    u8 primaryG;
    u8 primaryB;
    u8 primaryA;
    u8 secondaryR;
    u8 secondaryG;
    u8 secondaryB;
    u8 secondaryA;
    u8 intensity;
    u8 effect;
    s16 fadeStart;
    s16 fadeRate;
    s16 resizeStart;
    f32 resizeRate;
    f32 width;
    f32 height;
    Vec3f position;
    u8 pad3C[0xC];
    Vec3f velocity;
    f32 acceleration;
    u32 behavior;
    u8 pad5C[4];
    u8 colorMode;
    u8 alternateColorMode;
    u8 update;
    s8 death;
    u8 pad64[0xC];
} Game1D0840EmitterPacket;

f32 randomUnitFloat(void);
void *func_15130374(void *, u8, s32, u8, s32);
extern f32 D_800A8D60;
extern f32 frameDeltaInverse;

void func_151A4638(f32 x, f32 y, f32 z, f32 velocityX, f32 velocityY,
                   f32 velocityZ, Game1D0840Node *owner) {
    Game1D0840EmitterPacket packet;
    f32 scale;
    s16 parameters[6];
    u8 *particle;

    packet.effect = 0x27;
    packet.renderFlags = 0x1401;
    packet.flags = 0x200005;
    packet.resource = 0;
    packet.lifetime = (randomU32() % 5U) + 0xF;
    packet.frame = 0;
    packet.frameStep = 0;
    packet.primaryR = 0x8A;
    packet.primaryG = 0;
    packet.primaryB = 0;
    packet.primaryA = 0xFF;
    packet.secondaryR = 0;
    packet.secondaryG = 0;
    packet.secondaryB = 0;
    packet.fadeStart = 1;
    packet.fadeRate = 0xFF;
    packet.resizeStart = 1;
    packet.resizeRate = 1.0f;
    packet.width = packet.height = randomUnitFloat() * 50.0f + 500.0f;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    scale = D_800A8D60 * frameDeltaInverse;
    packet.velocity.x = -velocityX * scale;
    packet.velocity.y = -velocityY * scale;
    packet.behavior = 0xD;
    packet.colorMode = 1;
    packet.alternateColorMode = 1;
    packet.velocity.z = -velocityZ * scale;
    packet.acceleration = 0.0f;
    if (randomU32() & 1) {
        packet.behavior |= 0x40;
    }
    if (randomU32() & 1) {
        packet.behavior |= 0x80;
    }
    packet.secondaryA = 0xFF;
    packet.intensity = 0xFF;
    packet.update = 0;
    packet.death = -1;
    parameters[0] = 0x10;
    parameters[1] = 0xF;
    parameters[2] = 0xD;
    parameters[3] = 0x13;
    parameters[4] = 0x11;
    parameters[5] = -0x18;
    particle = func_15130374(&packet, 0, 0xC, owner->tag, 1);
    if (particle != 0) {
        func_10022EC0(particle + 0xA8, parameters, 0xC);
    }
}

typedef struct Game1D0840FadeParams {
    s16 brightenBelow;
    s16 brightenRate;
    s16 fadeAlphaBelow;
    s16 fadeAlphaRate;
    s16 resizeBelow;
    s16 resizeRate;
} Game1D0840FadeParams;

typedef struct Game1D0840FadeParticle {
    u8 pad0[0x18];
    s16 renderFlags;
    s16 lifetime;
    u8 pad1C[0xF];
    s8 secondaryA;
    s8 intensity;
    u8 pad2D[0xB];
    f32 width;
    f32 height;
    u8 pad40[0x30];
    s8 colorMode;
    s8 alternateColorMode;
    s8 update;
    u8 pad73[0x35];
    Game1D0840FadeParams params;
} Game1D0840FadeParticle;

s32 func_151A483C(Game1D0840FadeParticle *particle, s32 unused) {
    Game1D0840FadeParams *params = &particle->params;

    if (particle->lifetime < particle->params.fadeAlphaBelow) {
        particle->secondaryA = particle->lifetime * particle->params.fadeAlphaRate;
    }
    if (particle->lifetime < params->resizeBelow) {
        f32 resizeDelta = params->resizeRate * frameTicks;

        particle->width = particle->width + resizeDelta;
        particle->height = particle->height + resizeDelta;
    }
    if (particle->lifetime < params->brightenBelow) {
        particle->update = 1;
        particle->colorMode = 2;
        particle->alternateColorMode = 2;
        particle->intensity = particle->lifetime * params->brightenRate;
        particle->renderFlags = 0x5203;
    }
    return 1;
}

s32 func_151A4900(Game1D0840FadeParticle *particle, s32 unused) {
    Game1D0840FadeParams *params = &particle->params;

    if (particle->lifetime < particle->params.fadeAlphaBelow) {
        particle->secondaryA = particle->lifetime * particle->params.fadeAlphaRate;
    }
    if (particle->lifetime < params->resizeBelow) {
        f32 resizeDelta = params->resizeRate * frameTicks;

        particle->width = particle->width + resizeDelta;
        particle->height = particle->height + resizeDelta;
    }
    particle->intensity = particle->lifetime * params->brightenRate;
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A8D64;

typedef struct Game1D0840EffectPacket {
    struct127 *owner;
    u8 id;
    u8 pad5[3];
    f32 rate;
    f32 accumulator;
    u8 transformIndex;
    u8 pad11[3];
    Vec3f input;
} Game1D0840EffectPacket;

typedef struct Game1D0840LinkNode {
    u8 pad0;
    u8 row;
    u8 pad2[0xA];
    u8 tag;
    u8 flags;
    s16 timer;
    u8 pad10[0x18];
    Game1D0840EffectPacket packet;
} Game1D0840LinkNode;

typedef union Game1D0840Message {
    struct {
        struct127 *target;
        u8 id;
    } link;
    struct {
        struct127 *first;
        struct127 *second;
        u8 firstId;
        u8 secondId;
    } swap;
} Game1D0840Message;

void func_151A499C(void *owner, u8 tag) {
    s32 pad;
    Game1D0840EffectPacket packet;
    Game1D0840LinkNode *node;

    packet.owner = owner;
    packet.id = *(u8 *)((u8 *)owner + 0x3B);
    packet.rate = D_800A8D64;
    packet.accumulator = 0.0f;
    packet.transformIndex = 1;
    packet.input.x = 0.0f;
    packet.input.y = 0.0f;
    packet.input.z = 0.0f;
    node = effectTimedCreateNoDraw(0x12C, -1, 5, 0, 1, 0x20, (s32) tag, 0);
    if (node != 0) {
        func_10022EC0(&node->packet, &packet, 0x20);
    }
}
typedef struct Game1D0840BurstPacket {
    s16 count;
    s16 countRange;
    u8 kind;
    u8 pad05;
    u16 field06;
    u32 flags;
    s32 field0C;
    s16 timer;
    s16 timerRange;
    s32 field14;
    s32 field18;
    u8 field1C;
    u8 field1D;
    u8 field1E;
    u8 field1F;
    u8 field20;
    u8 field21;
    u8 field22;
    u8 field23;
    u8 field24;
    u8 field25;
    s16 field26;
    s16 field28;
    s16 field2A;
    f32 field2C;
    f32 field30;
    f32 field34;
    Vec3f position;
    s16 yaw;
    s16 pitch;
    s16 yawRange;
    s16 pitchRange;
    f32 speed;
    f32 speedRange;
    f32 field54;
    f32 field58;
    u32 flags5C;
    s8 field60;
    s8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 pad65[3];
    f32 field68;
} Game1D0840BurstPacket;

void matrixTransformOffset(f32 *, f32 *, s32);
void func_15153634(Game1D0840BurstPacket *, u8, u8, s32);

void func_151A4A38(Game1D0840LinkNode *object) {
    Game1D0840EffectPacket *state;
    Vec3f position;
    Game1D0840BurstPacket packet;
    s16 angle;

    state = &object->packet;
    if ((state->owner->interaction_state == 0) ||
        (state->owner->interaction_state == 8) ||
        (state->owner->unique_id != state->id)) {
        object->timer = -1;
        object->flags |= 1;
        return;
    }
    if ((state->owner->matrices != 0) &&
        ((state->owner->hiddenFromPlayerMask & 0xF) != 0xF)) {
        state->accumulator += state->rate * frameDelta;
        if (state->accumulator > 1.0f) {
            angle = (state->owner->movingAngle >> 8) - 0x40;
            matrixTransformOffset(&state->input.x, &position.x,
                         (s32) state->owner->matrices +
                         (state->transformIndex << 6));
            packet.count = (s32) state->accumulator;
            packet.countRange = 0;
            state->accumulator -= (f32) packet.count;
            packet.kind = 0x28;
            packet.field06 = 0xC01;
            packet.flags = 0x200005;
            packet.field0C = 0;
            packet.timer = 0x17;
            packet.timerRange = 0xD;
            packet.field14 = 0;
            packet.field18 = 0;
            packet.field1C = 0;
            packet.field1D = 0;
            packet.field1E = 0;
            packet.field1F = 0xFF;
            packet.field20 = 0;
            packet.field21 = 0;
            packet.field22 = 0;
            packet.field30 = 300.0f;
            packet.field34 = 400.0f;
            packet.position = position;
            packet.field2C = 1.0f;
            packet.field26 = 1;
            packet.field28 = 0;
            packet.field2A = 1;
            packet.field64 = 0;
            packet.yaw = angle - 0x19;
            packet.pitch = -0x2C;
            packet.yawRange = 0x32;
            packet.pitchRange = 0x32;
            packet.flags5C = 7;
            packet.field62 = 1;
            packet.field63 = 0;
            packet.field54 = -0.5f;
            packet.field58 = -0.5f;
            packet.speed = 0.0f;
            packet.speedRange = 15.0f;
            if (randomU32() & 1) {
                packet.flags5C |= 0x40;
            }
            if (randomU32() & 1) {
                packet.flags5C |= 0x80;
            }
            packet.field23 = 0xFF;
            packet.field24 = 0;
            packet.field25 = 0xFF;
            packet.field60 = -1;
            packet.field61 = -1;
            func_15153634(&packet, 0xFF, object->tag, object->row);
        }
    }
}
void func_151A4CE0(Game1D0840TimedObject *object, Game1D0840Message *message, u8 messageType) {
    Game1D0840TimedState *state;
    struct127 *first;

    state = object->state;
    if (messageType == 0) {
        if ((message->link.target == state->owner) || (message->link.id == state->identity)) {
            func_151A4E9C(object);
        }
    } else if (messageType == 0x2D) {
        first = message->swap.first;
        if (first == state->owner) {
            state->owner = message->swap.second;
            state->identity = message->swap.secondId;
            return;
        }
        if (state->owner == message->swap.second) {
            state->owner = first;
            state->identity = message->swap.firstId;
        }
    }
}

void func_151A4D88(Game1D0840LinkNode *node, Game1D0840Message *message, u8 messageType) {
    Game1D0840EffectPacket *link;

    link = &node->packet;
    if (messageType == 0) {
        if ((message->link.target == link->owner) || (message->link.id == link->id)) {
            effectNodeDestroy(node);
        }
    } else if (messageType == 0x2D) {
        if (link->owner == message->swap.first) {
            link->owner = message->swap.second;
            link->id = message->swap.secondId;
        } else if (link->owner == message->swap.second) {
            link->owner = message->swap.first;
            link->id = message->swap.firstId;
        }
    }
}
s32 func_151A4E34(Game1D0840TimedState *state, f32 *output) {
    struct255 *matrices;
    struct127 *owner;

    owner = state->owner;
    matrices = owner->matrices;
    if (matrices == 0) {
        return 0;
    }
    if ((owner->hiddenFromPlayerMask & 0xF) == 0xF) {
        return 0;
    }
    matrixTransformOffset(&state->input.x, output, (s32)matrices + (state->transformIndex << 6));
    return 1;
}
void func_151A4E9C(Game1D0840TimedObject *object) {
    Game1D0840TimedState *state;

    state = object->state;
    object->field30 = 0;
    object->flags &= ~2;
    state->flags |= 1;
    state->flags |= 4;
}
extern void *func_151A3504(void *arg0, u8 arg1);

void func_151A4ECC(Game1D0840LinkNode *node) {
    Game1D0840EffectPacket *link;
    u8 dirty;
    struct127 *target;

    dirty = 0;
    link = &node->packet;
    if (node->packet.owner->interaction_state == 0) {
        dirty = 1;
    }
    target = link->owner;
    if (target->unique_id != link->id) {
        dirty = 1;
    }
    if (!dirty && (target->matrices != 0) && ((target->hiddenFromPlayerMask & 0xF) != 0xF)) {
        func_151A3504(&node->packet, node->tag);
        dirty = 1;
    }
    if (dirty != 0) {
        node->timer = -1;
        node->flags |= 1;
    }
}
void func_151A4F7C(Game1D0840LinkNode *node, Game1D0840Message *message, u8 messageType) {
    Game1D0840EffectPacket *link = &node->packet;

    if ((messageType == 0) && ((message->link.target == link->owner) ||
        (message->link.id == link->id))) {
        effectNodeDestroy(node);
    }
}

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_105FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D8FAC
 * - func_150D942C
 * - func_150DA67C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150DA484(void *arg0);
void func_100111C8(s32 arg0, u16 arg1);
void actorGetFacingBasis(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4);
extern f32 D_800A0B40;
extern f32 D_800A0B44;
extern u8 multiplayerActive;

void func_150D8B10(void *actor, void *position) {
    Vec3f *out = position;

    out->x = *(f32 *)((u8 *)actor + 0x14);
    out->y = *(f32 *)((u8 *)actor + 0x18) + 20.0f;
    out->z = *(f32 *)((u8 *)actor + 0x1C);
}

void func_150D8B3C(void *actor, void *direction) {
    Vec3f first;
    Vec3f second;
    actorGetFacingBasis(actor, &first, &second, direction,
                  (multiplayerActive != 0) ? D_800A0B40 : D_800A0B44);
}
typedef struct Game105FC0Spawn {
    Vec3f position;
    s16 life;
    s16 count;
    s32 mode;
    s8 kind;
    s8 rate;
    s32 flags;
} Game105FC0Spawn;
typedef struct Game105FC0Payload {
    void *owner;
    u8 kind;
    Vec3f first;
    Vec3f second;
    Vec3f velocity;
    f32 value2C;
    s16 sound;
    f32 value34;
    f32 value38;
    f32 value3C;
    Vec3f offset;
    u8 flags;
    s8 timer;
} Game105FC0Payload;
void func_1000D96C(s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);
void func_150D8B3C(void *, void *);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 func_151EF610(void);
extern f32 D_800A0B48;
extern s32 currentLevel;

void func_150D8B88(void *actor) {
    Game105FC0Spawn spawn;
    void *effect;
    Game105FC0Payload payload;
    Vec3f position;
    void *playerRecord;

    if (*(void **)((u8 *)actor + 0x31C) != 0) {
        if (currentLevel == 0xA) {
            func_1000D96C(0xA, 0x37, 0);
        }
        func_150D8B10(actor, &spawn.position);
        payload.timer = 0;
        payload.flags = 1;
        payload.owner = actor;
        payload.kind = *(u8 *)((u8 *)actor + 0x3B);
        position = spawn.position;
        payload.first = position;
        payload.second = position;
        func_150D8B3C(actor, &payload.velocity);
        payload.value3C = D_800A0B48;
        payload.sound = func_10010F88((func_151EF610() % 2) + 0x1B6, 0x7FFFU, 0, 0, 0, 0, 0, 0, 500, 5000);
        payload.value34 = 0.0f;
        payload.value2C = 0.0f;
        payload.offset.x = 0.0f;
        payload.offset.y = 0.0f;
        payload.offset.z = 0.0f;
        payload.value38 = -16384.0f;
        playerRecord = *(void **)((u8 *)actor + 0x31C);
        if (playerRecord != 0 && *(u8 *)((u8 *)playerRecord + 0x84) != 0) {
            payload.flags &= 0xFFFE;
        }
        spawn.rate = 0x32;
        spawn.life = 0x12C;
        spawn.count = 0x36;
        spawn.mode = 2;
        spawn.kind = 5;
        spawn.flags = 0;
        effect = func_15147A80(&spawn, (void *)0x50, 0x24, 0xE, 1, 0x11, 3, 0xFF, 0, 0xFF, 1);
        if (effect != 0) {
            func_10022EC0(*(void **)((u8 *)effect + 0x98), &payload, 0x50U);
        }
    }
}
extern f32 D_800A0B4C;
extern f32 D_800A0B50;


void func_150D8D84(Vec3f *position, Vec3f *velocity, f32 time) {
    Vec3f oldVelocity;

    oldVelocity = *velocity;
    velocity->y += D_800A0B4C * time;
    position->x += oldVelocity.x * time;
    position->y += (oldVelocity.y * time) + (D_800A0B50 * time * time);
    position->z += oldVelocity.z * time;
}
void func_150D8E1C(void *trail) {
    *(s8 *)((u8 *)trail + 0x30) = 0;
    *(u16 *)((u8 *)trail + 0x1E) &= 0xFFFD;
    *(u16 *)((u8 *)trail + 0x1E) |= 8;
    *(u16 *)((u8 *)trail + 0x1E) |= 1;
    *(s16 *)((u8 *)trail + 0x1C) = 0x28;
}
typedef struct Game105FC0Sub {
    u8 pad0[0x1AA];
    s16 count;
} Game105FC0Sub;

typedef struct Game105FC0Owner {
    u8 pad0[0x31C];
    Game105FC0Sub *sub;
} Game105FC0Owner;

typedef struct Game105FC0Timer {
    Game105FC0Owner *owner;
    u8 pad4[0x49];
    s8 count;
} Game105FC0Timer;

typedef struct Game105FC0State {
    u8 pad0[0x1E];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 mode;
    s8 stop;
    s8 current;
    u8 pad2F[0x25];
    Vec3f position;
    u8 pad60[0x34];
    u8 *samples;
    Game105FC0Timer *timer;
} Game105FC0State;

extern f32 frameDelta;
extern s32 frameTicks;

typedef struct Game105FC0TrailRecord {
    Vec3f position;
    Vec3f velocity;
    u8 pad18[4];
    u8 alpha;
    u8 pad1D[3];
    f32 texture;
} Game105FC0TrailRecord;

s32 func_150D8E4C(Game105FC0State *trail) {
    Game105FC0Timer *timer;
    Game105FC0TrailRecord *samples;

    timer = trail->timer;
    samples = (Game105FC0TrailRecord *)trail->samples;
    if ((trail->mode < 2) && (trail->flags & 8)) {
        return 0;
    } else {
        s32 index = trail->current;

        while (index != trail->stop) {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            func_150D8D84(&samples[index].position, &samples[index].velocity, frameDelta);
        }
    }
    if (trail->mode > 0) {
        trail->position = samples[trail->stop].position;
    } else {
        trail->position.x = 0.0f;
        trail->position.y = 0.0f;
        trail->position.z = 0.0f;
    }
    timer->count += frameTicks;
    if (timer->count >= 0x3D) {
        if (timer->owner != NULL && timer->owner->sub != NULL) {
            timer->owner->sub->count += 1;
        }
        timer->count = 0;
    }
    return 1;
}
typedef struct D2F1TrailSub {
    u8 pad0[0x78];
    u8 mode;
    u8 pad79[0x11];
    u16 flags;
} D2F1TrailSub;
typedef struct D2F1TrailOwner {
    s32 active;
    u8 pad4[0x37];
    u8 kind;
    u8 pad3C[0x18E];
    u8 count;
    u8 pad1CB[0x151];
    D2F1TrailSub *sub;
} D2F1TrailOwner;
typedef struct D2F1TrailTimer {
    D2F1TrailOwner *owner;
    u8 kind;
    u8 pad5[0xF];
    Vec3f pos;
    Vec3f vel;
    f32 time;
    u8 pad30[4];
    f32 ratio;
    u8 pad38[4];
    f32 scale;
    u8 pad40[0xC];
    u8 flags;
} D2F1TrailTimer;
typedef struct D2F1TrailRecord {
    Vec3f pos;
    Vec3f vel;
    f32 unk18;
    u8 alpha;
    u8 pad1D[3];
    f32 unk20;
} D2F1TrailRecord;
typedef struct D2F1TrailState {
    u8 pad0[0x10];
    Vec3f origin;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 mode;
    s8 stop;
    s8 current;
    u8 pad2F[0x65];
    D2F1TrailRecord *samples;
    D2F1TrailTimer *timer;
} D2F1TrailState;
extern f32 D_800A0B54;
extern f32 D_800A0B58;
extern f32 D_800A0B5C;
extern f32 D_800A0B60;
extern f32 D_800A0B64;

s32 func_150D8FAC(D2F1TrailState *trail) {
    D2F1TrailTimer *timer;
    D2F1TrailRecord *samples;
    D2F1TrailOwner *owner;
    Vec3f pos;
    Vec3f vel;
    f32 mx;
    f32 my;
    f32 mz;
    f32 step;
    f32 dz;
    f32 dy;
    f32 dx;
    Vec3f dvel;
    Vec3f curPos;
    Vec3f curVel;
    f32 temp;

    timer = trail->timer;
    samples = trail->samples;
    owner = timer->owner;
    if (owner->sub->mode != 3 || owner->count <= 0) {
        func_150D8E1C(trail);
    }
    if (owner->active == 0 || owner->kind != timer->kind) {
        return 0;
    }
    func_150D8B10(owner, &pos);
    func_150D8B3C(owner, &vel);
    trail->origin = pos;
    if (timer->flags & 1) {
        u16 flags;

        flags = owner->sub->flags;
        if (flags & 0x2000) {
            temp = D_800A0B54;
            timer->scale += D_800A0B58 * frameDelta;
            if (temp < timer->scale) {
                timer->scale = temp;
            }
        } else {
            temp = D_800A0B5C;
            timer->scale -= D_800A0B60 * frameDelta;
            if (timer->scale < temp) {
                timer->scale = temp;
            }
        }
    }
    timer->ratio += D_800A0B64 * frameDelta;
    if (1.0f < timer->ratio) {
        f32 time;
        f32 mvx;
        f32 mvy;
        f32 mvz;

        time = timer->time + frameDelta;
        temp = 1.0f / timer->ratio;
        step = time * temp;
        curPos = timer->pos;
        curVel = timer->vel;
        dx = pos.x - timer->pos.x;
        dy = pos.y - timer->pos.y;
        dz = pos.z - timer->pos.z;
        dvel.x = vel.x - timer->vel.x;
        dvel.y = vel.y - timer->vel.y;
        dvel.z = vel.z - timer->vel.z;
        mx = dx * temp;
        my = dy * temp;
        mz = dz * temp;
        mvx = dvel.x * temp;
        mvy = dvel.y * temp;
        mvz = dvel.z * temp;
        do {
            D2F1TrailRecord *rec;

            rec = &samples[trail->current];
            rec->pos = curPos;
            rec->vel.x = timer->scale * curVel.x;
            rec->vel.y = timer->scale * curVel.y;
            rec->vel.z = timer->scale * curVel.z;
            rec->unk18 = 0.0f;
            rec->alpha = 0xFF;
            rec->unk20 = 0.0f;
            func_150D8D84(&rec->pos, &rec->vel, time);
            trail->current++;
            time -= step;
            if (trail->current == trail->capacity) {
                trail->current = 0;
            }
            trail->mode++;
            if (trail->current == trail->stop) {
                trail->stop++;
                if (trail->stop == trail->capacity) {
                    trail->stop = 0;
                }
                trail->mode--;
            }
            curPos.x += mx;
            curPos.y += my;
            curPos.z += mz;
            curVel.x += mvx;
            curVel.y += mvy;
            curVel.z += mvz;
            timer->ratio -= 1.0f;
        } while (1.0f < timer->ratio);
        timer->pos = curPos;
        timer->vel = curVel;
        timer->time = time;
    }
    return 1;
}

typedef struct D9ACHalfBlock18 {
    u16 h[9];
} D9ACHalfBlock18;
typedef struct D9ACContact {
    struct127 *actor;
    f32 distance;
    Vec3f position;
    u8 pad14[0x30];
    D9ACHalfBlock18 points;
    u8 pad56[3];
    u8 type;
    u8 pad5A[2];
    u8 *placedObject;
    s32 field60;
} D9ACContact;
typedef struct D9ACState {
    struct127 *owner;
    u8 pad4[0x2C];
    u16 sound;
    u8 pad32[6];
    f32 phase;
    u8 pad3C[4];
    f32 splatTimer;
    f32 sprayTimer;
    f32 debrisTimer;
} D9ACState;
typedef struct D9ACTrail {
    u8 pad0[0x10];
    Vec3f origin;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 stop;
    s8 current;
    u8 pad2F[0x65];
    D2F1TrailRecord *records;
    D9ACState *state;
} D9ACTrail;
void func_150DA67C(u8 *effect, D9ACContact *contact, Vec3f *normal);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 func_150484A0(f32, f32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
f32 wrapFloatRange(f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 actors[];

s32 func_150D942C(D9ACTrail *trail) {
    D9ACState *state;
    D2F1TrailRecord *records;
    f32 total;
    struct127 *owner;
    s32 index;
    D2F1TrailRecord *prev;

    if (1) {} // FAKE: +2 CFG nodes so uopt's first-use FP callee-save cost reaches 20 (phaseSum caller-saved, -9999.0f uncoloured)

    state = trail->state;
    records = trail->records;
    owner = state->owner;
    if (trail->count >= 2) {
        total = 0.0f;
        index = trail->current;
        if (trail->flags & 2) {
            prev = (D2F1TrailRecord *)&trail->origin;
        } else {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            prev = &records[index];
        }
        do {
            Vec3f delta;
            D2F1TrailRecord *rec;
            f32 scale;
            Vec3f dir;
            struct127 *actor;
            D9ACContact contact;
            s32 pad[3];

            scale = -9999.0f;
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            rec = &records[index];
            delta.x = rec->pos.x - prev->pos.x;
            delta.y = rec->pos.y - prev->pos.y;
            delta.z = rec->pos.z - prev->pos.z;
            rec->unk18 = vec3Length(&delta);
            total += rec->unk18;
            if (1195.0f < total) {
                if (rec->unk18 != 0.0f) {
                    f32 cut;

                    scale = 1.0f / rec->unk18;
                    dir.x = delta.x * scale;
                    dir.y = delta.y * scale;
                    dir.z = delta.z * scale;
                    cut = (total - 1195.0f) * scale;
                    rec->pos.x -= delta.x * cut;
                    rec->pos.y -= delta.y * cut;
                    rec->pos.z -= delta.z * cut;
                    rec->unk18 *= 1.0f - cut;
                }
                total = 1195.0f;
                while (index != trail->stop) {
                    trail->stop++;
                    if (trail->stop == trail->capacity) {
                        trail->stop = 0;
                    }
                    trail->count--;
                }
            }
            if (rec->unk18) {
                if (scale == -9999.0f) {
                    scale = 1.0f / rec->unk18;
                    dir.x = delta.x * scale;
                    dir.y = delta.y * scale;
                    dir.z = delta.z * scale;
                }
                func_15081690(owner, prev->pos.x, prev->pos.y, prev->pos.z, dir.x, dir.y, dir.z, &contact, rec->unk18, 0, 0, 1, -1, 0, 0);
                if (contact.type != 0) {
                    func_150DA67C((u8 *)trail, &contact, &dir);
                    if (contact.type >= 2) {
                        actor = contact.actor;
                        actor->unk2EC = 1;
                        if (actor->id == 0x3A) {
                            actor->unk232 = 0xA;
                            actor->unk218 = NULL;
                        } else if (actor->id == 0x10 && actor->unk251 == 1) {
                            f32 dx = actor->x_position - contact.position.x;
                            f32 dz = actor->z_position - contact.position.z;

                            func_1505A250(dx, dz, (1.0f - (total - 50.0f) * 0.0010526315f) * 0.455f + 0.201f,
                                          &actor->unk164, &actor->unk168);
                            if (actor->unk232 == 0xF) {
                                actor->unk218 = NULL;
                            }
                        } else if (actor->id == 0x10) {
                            f32 dx = rec->pos.x - owner->x_position;
                            f32 dz = rec->pos.z - owner->z_position;

                            if (actor->unk232 == 0x10) {
                                f32 inv;

                                actor->xz_velocity *= 0.72f;
                                inv = 1.0f / (sqrtf(dx * dx + dz * dz) * -0.07f);
                                func_1505A250(dx * inv, dz * inv, 0.7f, &actor->unk164, &actor->unk168);
                            }
                            if (actor->immune == 0) {
                                actor->unk232 = 0xF;
                                actor->unk218 = NULL;
                            }
                        } else if (actor->id == 0x91) {
                            actor->unk232 = 3;
                            actor->unk218 = NULL;
                        } else if (actor->id == 0x90) {
                            actor->unk232 = 0x2C;
                            actor->unk218 = NULL;
                        } else {
                            func_1505D024(actor, 0xE0036, (u16)(func_150484A0(dir.x, dir.z) * 10430.378f) - 0x4000 | 1,
                                          ((u8 *)owner - actors) / 0x32C);
                        }
                    }
                    total -= rec->unk18;
                    rec->pos = contact.position;
                    rec->unk18 = contact.distance;
                    total += rec->unk18;
                    while (index != trail->stop) {
                        trail->stop++;
                        if (trail->stop == trail->capacity) {
                            trail->stop = 0;
                        }
                        trail->count--;
                    }
                    if (state->sound != 0) {
                        func_1000F91C(state->sound, 0x7FFF, 0, 0, 0, rec->pos.x, rec->pos.y, rec->pos.z, 500, 5000);
                    }
                }
            }
            prev = rec;
        } while (index != trail->stop);
    }
    if (trail->count >= 2) {
        s32 i;
        D2F1TrailRecord *rec;
        f32 phaseSum;

        state->phase += -395.0f * frameDelta;
        state->phase = wrapFloatRange(state->phase, 16383.0f, -16384.0f);
        phaseSum = 0.0f;
        i = trail->current;
        do {
            i--;
            if (i < 0) {
                i = trail->capacity - 1;
            }
            rec = &records[i];
            phaseSum += rec->unk18;
            rec->unk20 = wrapFloatRange(state->phase + phaseSum * 29.029999f, 16383.0f, -16384.0f);
        } while (i != trail->stop);
    }
    if (trail->count >= 2) {
        s32 j;
        D2F1TrailRecord *rec;
        f32 sum;
        f32 fade;
        f32 range;
        f32 inv;

        sum = 0.0f;
        fade = total * 0.80200005f;
        j = trail->current;
        range = total - fade;
        inv = 1.0f / range;
        do {
            j--;
            if (j < 0) {
                j = trail->capacity - 1;
            }
            rec = &records[j];
            sum += rec->unk18;
            if (fade < sum) {
                u8 alpha = (range - (sum - fade)) * inv * 155.0f;

                rec->alpha = alpha;
            } else {
                rec->alpha = 155;
            }
        } while (j != trail->stop);
    }
    return 1;
}
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80091238[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_150D9C7C(u8 *effect, Gfx *arg1, s16 viewIndex) {
    Game105FC0TrailRecord *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    u8 *state;
    Vec3f *camera;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    u8 alpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;

    if (*(s8 *)(effect + 0x2C) < 2) {
        return arg1;
    }
    state = *(u8 **)(effect + 0x98);
    records = *(Game105FC0TrailRecord **)(effect + 0x94);
    doubleBufferAcquire(effect + 0x84, viewIndex, (effect[0x25] * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return arg1;
    }
    camera = (Vec3f *)cameraGetPosition(viewIndex);
    flag = 1;
    arg1 = (Gfx *)effectGfxSetTexture((s32)arg1, (s32)D_80091238, 0, 0, 0, 0, 0x92, 0, 0, &flag, 3);
    arg1 = effectGfxSetGeometryMode(arg1, 0x220005, 0x1D0600);
    arg1 = effectGfxSetCombine(arg1, 0x4E, &flag);
    arg1 = effectGfxSetOtherMode(arg1, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
    if (*(u16 *)(effect + 0x1E) & 2) {
        index = *(s8 *)(effect + 0x2E) - 1;
        if (index < 0) {
            index = effect[0x25] - 1;
        }
        cur = *(Vec3f *)(effect + 0x10);
        curTexture = *(f32 *)(state + 0x38);
    } else {
        previous = *(s8 *)(effect + 0x2E) - 1;
        if (previous < 0) {
            previous = effect[0x25] - 1;
        }
        index = previous - 1;
        if (index < 0) {
            index = effect[0x25] - 1;
        }
        cur = records[previous].position;
        curTexture = records[previous].texture;
    }
    next = records[index].position;
    alpha = records[index].alpha;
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
    if (lengthSquared != 0.0f) {
        f32 scale = 4.0f / sqrtf(lengthSquared);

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
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x400;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = alpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = alpha;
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
            f32 scale = 4.0f / sqrtf(lengthSquared);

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
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x400;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = alpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = alpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(arg1++, vtx - 4, 4, 0);
        gSP1Triangle(arg1++, 0, 1, 2, 0);
        gSP1Triangle(arg1++, 1, 3, 2, 0);
        if (nextTexture < curTexture) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = effect[0x25] - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        alpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != *(s8 *)(effect + 0x2D));
    return arg1;
}
void func_150DA484(void *effect) {
    u8 *state;
    u16 sound;

    state = *(u8 **)((u8 *)effect + 0x98);
    sound = *(u16 *)(state + 0x30);
    if (sound != 0) {
        func_100111C8(sound & 0xFFFF, sound);
    }
}
void func_150DA4B4(void *effect) {
    func_150DA484(effect);
    func_151478F4(effect);
}
void func_150DA4E0(void *effect) {
    func_150DA484(effect);
    func_15147928(effect);
}

void func_150DA50C(u8 *effect, u8 *payload, u8 message) {
    s32 messageType;
    u8 *state;

    state = *(u8 **)(effect + 0x98);
    messageType = message;
    if (messageType == 0x44) {
        if ((*(s32 *)state == *(s32 *)payload) || (state[4] == payload[4])) {
            u8 *dst = state;

            *(f32 *)(dst + 0x3C) = *(f32 *)(payload + 8);
        }
    } else if (messageType == 0) {
        messageType = *(s32 *)payload;
        if ((messageType == *(s32 *)state) || (payload[4] == state[4])) {
            effectNodeDestroy(effect);
        }
    } else if (messageType == 0x2D) {
        if (*(s32 *)payload == *(s32 *)state) {
            *(s32 *)state = *(s32 *)(payload + 4);
            state[4] = payload[9];
        } else if (*(s32 *)(payload + 4) == *(s32 *)state) {
            u8 *dst = state;

            *(s32 *)dst = *(s32 *)payload;
            dst[4] = payload[8];
        }
    }
}
void func_15147D64(void *, u8);

void func_150DA5EC(void *actor, f32 value) {
    struct {
        void *object;
        u8 type;
        f32 value;
    } packet;

    packet.object = actor;
    packet.type = *(u8 *)((u8 *)actor + 0x3B);
    packet.value = value;
    func_15147D64(&packet, 0x44);
}
void particleSwayUpdate(s32, s32, s32, s32);
void vec3ScalePerTick(void *, f32, s32);

s32 func_150DA628(s32 arg0, s32 unused) {
    struct {
        s32 state;
        s32 pad;
    } locals;

    locals.state = arg0 + 0xA8;
    particleSwayUpdate(arg0, arg0 + 0xAC, locals.state, arg0 + 0xAA);
    vec3ScalePerTick((void *)(arg0 + 0x58), *(f32 *)(locals.state + 0xC), locals.state);
    return 1;
}
typedef struct D9AHPacket {
    u32 field00, field04;
    s16 field08, field0A;
    u32 field0C, field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, scaleX, scaleY;
    Vec3f position;
    f32 field3C, field40, field44;
    Vec3f field48;
    f32 speed;
    u32 flags;
    u8 pad5C[4];
    s8 field60, field61, field62, field63, field64, field65;
    u8 pad66[0xA];
} D9AHPacket;
typedef struct D9AHExtension {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} D9AHExtension;
typedef struct D9AHSprayConfig {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange;
    f32 scaleBase, scaleRange;
    f32 directionBase, directionRange;
    s16 countBase, countRange;
    s16 variantBase, variantRange;
    s16 lifeBase, lifeRange;
    s16 modeBase, modeRange;
    u8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} D9AHSprayConfig;
typedef struct D9AHEmitter {
    u8 flags;
    u8 pad1[3];
    Vec3f direction;
    Vec3f first;
    Vec3f second;
    f32 radius;
} D9AHEmitter;
typedef struct D9AHTriangleEmitter {
    Vec3f direction;
    D9ACHalfBlock18 points;
    u8 pad1E[2];
    f32 radius;
} D9AHTriangleEmitter;
f32 randomUnitFloat(void);
void func_150472C0(Game71820Hit *, void *);
void func_15153CCC(void *, D9AHSprayConfig *, void *, u8, s32);
void func_15153C84(void *, D9AHSprayConfig *, void *, u8, s32);
void particleSplatSpawn(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
extern Vec3f D_800A5480;

void func_150DA67C(u8 *effect, D9ACContact *contact, Vec3f *normal) {
    D9ACState *state;
    struct127 *object;

    state = *(D9ACState **)(effect + 0x98);
    object = contact->actor;
    if (contact->type != 0) {
        if (contact->type >= 2 && (object->id == 0x33 || object->id == 0x3A)) {
            state->debrisTimer += (0.19900002f + randomUnitFloat() * 0.15400001f) * frameDelta;
            if (state->debrisTimer > 1.0f) {
                D9AHPacket packet;
                D9AHExtension extension;
                void *result;

                extension.z = 0.993627f;
                packet.field1D = 0x6C;
                packet.field08 = 0x5103;
                packet.field00 = 0x200005;
                packet.field1E = 0x2E;
                packet.field20 = 5;
                packet.flags = 0x90DE07;
                packet.field60 = 8;
                packet.field61 = 6;
                packet.field04 = 0;
                packet.field0C = 0;
                packet.field10 = 0;
                packet.field62 = 0x24;
                packet.field63 = -1;
                packet.field64 = -1;
                packet.field65 = 0;
                packet.field22 = 0x2E;
                packet.field14 = 0xDD;
                packet.field15 = 0xD3;
                packet.field16 = 0xCD;
                packet.field17 = 0xFF;
                packet.field18 = 0x57;
                packet.field19 = 0x55;
                packet.field1A = 0x5A;
                packet.field1C = 0xFF;
                packet.field3C = 0.0f;
                packet.field40 = 0.0f;
                packet.field44 = 0.0f;
                packet.field24 = 1.038235f;
                packet.position = contact->position;
                packet.field48 = D_800A5480;
                do {
                    extension.field0 = randomU32() & 0xFF;
                    extension.field1 = randomU32() & 0xFF;
                    extension.field2 = randomU32() % 5U + 4;
                    extension.field3 = randomU32() % 5U + 4;
                    extension.x = randomUnitFloat() * 10.0f;
                    extension.y = randomUnitFloat() * 10.0f;
                    packet.speed = randomUnitFloat() * 0.091000006f + 0.101f;
                    packet.flags &= ~0xC0;
                    packet.flags |= (randomU32() & 1 ? 0x40 : 0) | (randomU32() & 1 ? 0x80 : 0);
                    packet.field1B = randomU32() % 101U + 0x64;
                    packet.field0A = randomU32() % 11U + 0x46;
                    packet.scaleX = packet.scaleY = randomUnitFloat() * 116.0f + 131.0f;
                    result = func_15130280(&packet, 1, NULL, 0x10, effect[0xC], effect[1]);
                    if (result != NULL) {
                        func_10022EC0((u8 *)result + 0xA8, &extension, 0x10);
                    }
                    state->debrisTimer -= 1.0f;
                } while (state->debrisTimer > 1.0f);
            }
        } else {
            state->sprayTimer += (0.060000002f + randomUnitFloat() * 0.060000002f) * frameDelta;
            if (state->sprayTimer > 1.0f) {
                D9AHSprayConfig spray;
                Game71820Hit hit;

                func_150472C0(&hit, contact);
                spray.position = contact->position;
                spray.magnitudeBase = 3.48f;
                spray.magnitudeRange = 2.6599998f;
                spray.scaleBase = 1.3310001f;
                spray.scaleRange = 1.1600001f;
                spray.directionBase = 0.015f;
                spray.directionRange = 0.0069999998f;
                spray.countBase = 1;
                spray.countRange = 2;
                spray.variantBase = 3;
                spray.variantRange = 1;
                spray.lifeBase = 0x14;
                spray.lifeRange = 0xA;
                spray.modeBase = 0xC8;
                spray.modeRange = 0x37;
                spray.chance = 0.2f;
                spray.field3C = 0x10;
                spray.field3E = 0xF;
                spray.field40 = 0;
                spray.kind = 3;
                if (contact->type >= 2) {
                    D9AHEmitter emitter;

                    emitter.flags = 1;
                    emitter.direction.x = -normal->x;
                    emitter.direction.y = -normal->y;
                    emitter.direction.z = -normal->z;
                    emitter.first = emitter.second = D_800A5480;
                    emitter.radius = 300.0f;
                    do {
                        func_15153CCC(&emitter, &spray, &hit, effect[0xC], effect[1]);
                        state->sprayTimer -= 1.0f;
                    } while (state->sprayTimer > 1.0f);
                } else {
                    D9AHTriangleEmitter triangle;

                    triangle.direction.x = -normal->x;
                    triangle.direction.y = -normal->y;
                    triangle.direction.z = -normal->z;
                    triangle.points = contact->points;
                    triangle.radius = 300.0f;
                    do {
                        func_15153C84(&triangle, &spray, &hit, effect[0xC], effect[1]);
                        state->sprayTimer -= 1.0f;
                    } while (state->sprayTimer > 1.0f);
                }
            }
        }
        if (contact->type == 1) {
            state->splatTimer += (0.2f + randomUnitFloat() * 0.104f) * frameDelta;
            if (state->splatTimer > 1.0f) {
                do {
                    particleSplatSpawn(3, randomUnitFloat() * 30.0f + 15.0f, randomU32() % 101U + 0x64,
                                       (s32)&contact->points, &contact->position.x, randomU32() % 81U + 0x3C, 1, 1, 1,
                                       effect[0xC], effect[1]);
                    state->splatTimer -= 1.0f;
                } while (state->splatTimer > 1.0f);
            }
        }
    }
}

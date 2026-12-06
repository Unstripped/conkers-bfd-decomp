#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_100810.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_audio_effect.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D3A68
 * - func_150D3FD4
 * - func_150D4300
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150D4C2C(void *arg0);

void *coreNodeFind(void *, s32, s32);
s32 func_150D4AE0(f32 *arg0, f32 *arg1, void *arg2, s32 arg3);
s32 func_150D5124(u8 *, s32, u32 *, s32, s32 *, s32, u16 *);
extern s8 playerActorCount;
extern s32 D_800A09C0[];

typedef struct Game100810Link {
    u8 *id;
    u8 slot;
    u8 active;
    u8 pad6[2];
    void *handle;
    s32 effects[2];
    f32 field14;
    f32 field18;
} Game100810Link;

typedef struct Game100810Spawn {
    Vec3f position;
    s16 life;
    u16 flags;
    s32 mode;
    u8 kind;
    u8 rate;
    s32 field18;
} Game100810Spawn;

typedef struct Game100810EffectDescriptor {
    u8 kind, mode;
    u16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 callback0, callback1;
    u8 colors[4];
    f32 field14, field18;
    Vec3f position, direction;
    f32 scales[3];
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 field4C;
    u8 pad4D[0xB];
} Game100810EffectDescriptor;

typedef struct Game100810EffectParameters {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 state;
    s8 mode;
} Game100810EffectParameters;

typedef struct Game100810EffectLink {
    s16 timer;
    f32 scale;
} Game100810EffectLink;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

void func_150D3360(void *arg0, u8 arg1, s32 arg2) {
    Game100810Spawn spawn;
    Game100810Link owner;
    void *object;
    Vec3f direction;
    Game100810Link *link;

    spawn.rate = 0x19;
    spawn.life = 0x12C;
    spawn.flags = 0x12;
    spawn.mode = 0xF;
    spawn.kind = 1;
    owner.field18 = 20.0f;
    owner.field14 = 20.0f;
    owner.active = 1;
    owner.effects[0] = 0;
    owner.effects[1] = 0;
    owner.id = arg0;
    owner.slot = *(u8 *)((u8 *)arg0 + 0x3B);
    owner.handle = coreNodeFind(arg0, (*(u8 *)((u8 *)arg0 + 4) == 0x48) ? 0x7A : 0x79, 0);
    if (owner.handle == NULL) {
        return;
    }
    if (func_150D4AE0(&spawn.position.x, &direction.x, arg0, (s32)owner.handle) != 0) {
        spawn.flags |= 4;
    } else {
        spawn.position.x = 0.0f;
        spawn.position.y = 0.0f;
        spawn.position.z = 0.0f;
        direction.x = 0.0f;
        direction.z = 0.0f;
        direction.y = 500.0f;
    }
    object = func_15147A80(&spawn, (void *)0x20, 0x14, 0, 0xD, 0xD, 0, 0, 0, arg1, arg2);
    if (object == NULL) {
        return;
    }
    link = *(Game100810Link **)((u8 *)object + 0x98);
    func_10022EC0(link, &owner, 0x1C);
    if (playerActorCount < 5) {
        func_1000FA64(0x5B3, *(f32 *)(link->id + 0x14), *(f32 *)(link->id + 0x18),
                      *(f32 *)(link->id + 0x1C), 1000, 1000, 200, func_150D5124, (s32)link, 0x5B3, 0xC, 0);
    }
    func_1000FA64(0x5B4, *(f32 *)(link->id + 0x14), *(f32 *)(link->id + 0x18),
                  *(f32 *)(link->id + 0x1C), 1000, 1000, 200, func_150D5124, (s32)link, 0x5B4, 0xC, 0);
    if (playerActorCount < 7 || *(s32 *)((u8 *)arg0 + 0x318) != 0) {
        func_1000FA64(0x5BC, *(f32 *)(link->id + 0x14), *(f32 *)(link->id + 0x18),
                      *(f32 *)(link->id + 0x1C), 1000, 1000, 200, func_150D5124, (s32)link, 0x5BC, 0xC, 0);
    }
    {
        Game100810EffectParameters glowParameters;
        Game100810EffectDescriptor glow;

        glowParameters.values[0] = 200.0f;
        glowParameters.values[1] = 40.0f;
        glowParameters.values[2] = 40.0f;
        glowParameters.values[3] = 40.0f;
        glowParameters.values[4] = 0.05f;
        glowParameters.values[5] = 0.05f;
        glowParameters.values[6] = 0.45f;
        glowParameters.values[7] = 0.3f;
        glowParameters.values[8] = 0.000001f;
        glowParameters.handles[0] = -1;
        glowParameters.links[0] = -1;
        glowParameters.handles[1] = -1;
        glowParameters.links[1] = -1;
        glowParameters.handles[2] = -1;
        glowParameters.links[2] = -1;
        glowParameters.handles[3] = -1;
        glowParameters.links[3] = -1;
        glowParameters.count = 0;
        glowParameters.multiplier = 1.0f;
        glowParameters.angles[0] = 0;
        glowParameters.angles[1] = 0;
        glowParameters.angles[2] = 0;
        glowParameters.angles[3] = 0;
        glowParameters.colors[0] = 0;
        glowParameters.colors[1] = 0;
        glowParameters.colors[2] = 0;
        glowParameters.colors[3] = 0;
        glowParameters.state = 0;
        glowParameters.mode = -1;
        glow.kind = 0x15;
        glow.mode = 3;
        glow.flags = 0x5503;
        glow.lifetime = 0x12C;
        glow.callback0 = 0;
        glow.callback1 = 0;
        glow.colors[0] = 0xFF;
        glow.colors[1] = 0xFF;
        glow.colors[2] = 0xFF;
        glow.colors[3] = 0xFF;
        glow.field14 = 100.0f;
        glow.field18 = 100.0f;
        glow.position = spawn.position;
        glow.direction = direction;
        glow.scales[0] = 1.0f;
        glow.scales[1] = 1.0f;
        glow.scales[2] = 1.0f;
        glow.options = 0xCD2006;
        glow.channels[0] = 0xFF;
        glow.channels[1] = 0xFF;
        glow.channels[2] = 0;
        glow.channels[3] = 6;
        glow.parameter = 0;
        glow.field4C = 0xFF;
        link->effects[0] = func_151407D0(&glowParameters, 0x60, &glow, 0, 0, 0, 0, -1, arg1, arg2);
    }
    {
        Game100810EffectParameters sparkParameters;
        Game100810EffectDescriptor spark;
        Game100810EffectLink sparkLink;

        sparkLink.timer = 0;
        sparkLink.scale = 1.0f;
        sparkParameters.values[1] = 45.0f;
        sparkParameters.values[0] = 45.0f;
        sparkParameters.values[3] = 25.5f;
        sparkParameters.values[2] = 25.5f;
        sparkParameters.values[4] = 0.1f;
        sparkParameters.values[5] = 0.1f;
        sparkParameters.values[6] = 1.0f;
        sparkParameters.handles[0] = -1;
        sparkParameters.links[0] = -1;
        sparkParameters.handles[1] = -1;
        sparkParameters.links[1] = -1;
        sparkParameters.handles[2] = -1;
        sparkParameters.links[2] = -1;
        sparkParameters.handles[3] = -1;
        sparkParameters.links[3] = -1;
        sparkParameters.count = 0;
        sparkParameters.multiplier = 1.0f;
        sparkParameters.angles[0] = 0;
        sparkParameters.angles[1] = 0;
        sparkParameters.angles[2] = 0;
        sparkParameters.angles[3] = 0;
        sparkParameters.colors[0] = 0;
        sparkParameters.colors[1] = 0;
        sparkParameters.colors[2] = 0;
        sparkParameters.colors[3] = 0;
        sparkParameters.state = 0;
        sparkParameters.mode = -1;
        sparkParameters.values[7] = 0.8f;
        sparkParameters.values[8] = 0.000001f;
        spark.kind = D_800A09C0[randomU32() & 3];
        spark.mode = 3;
        spark.flags = 0x2203;
        spark.lifetime = 0x12C;
        spark.callback0 = 0;
        spark.callback1 = 0;
        spark.colors[0] = 0xFF;
        spark.colors[1] = 0xFF;
        spark.colors[2] = 0xFF;
        spark.colors[3] = 0xFF;
        spark.field14 = 100.0f;
        spark.field18 = 100.0f;
        spark.position = spawn.position;
        spark.direction = direction;
        spark.options = 0xCD2006;
        spark.channels[0] = 0xFF;
        spark.channels[1] = 0xFF;
        spark.channels[2] = 0;
        spark.channels[3] = 7;
        spark.parameter = 0;
        spark.field4C = 0xFF;
        spark.scales[0] = 1.0f;
        spark.scales[1] = 1.0f;
        spark.scales[2] = 1.0f;
        link->effects[1] = func_151407D0(&sparkParameters, 0x68, &spark, 0, 0x27, 0, 0, -1, arg1, arg2);
        if (link->effects[1] != 0) {
            func_10022EC0((void *)(link->effects[1] + 0x170), &sparkLink, 8);
        }
    }
}
typedef struct Game100810Beam {
    u8 pad0[0x34];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0xC];
    s32 flags;
} Game100810Beam;

typedef struct Game100810Track {
    u8 *id;
    u8 slot, state;
    u8 pad6[2];
    void *handle;
    Game100810Beam *beams[2];
    f32 field14, field18;
} Game100810Track;

typedef struct Game100810Sample {
    Vec3f position;
    f32 length;
    f32 weight;
} Game100810Sample;

typedef struct Game100810Follower {
    u8 pad0, field01;
    u8 pad2[0xA];
    u8 field0C;
    u8 pad0D[3];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count, head, tail;
    u8 pad2F[0x65];
    Game100810Sample *samples;
    Game100810Track *track;
} Game100810Follower;

extern s32 frameTicks;
extern u8 actors;
extern void **playerPadTable;
extern f32 D_800A0A04;
extern f32 D_800A0A08;
extern f32 D_800A0A0C;
extern Vec3f D_800A5480;
void func_150D4D58(Vec3f *arg0, Vec3f *arg1, f32 arg2, u8 arg3, s32 arg4);

s32 func_150D3A68(Game100810Follower *arg0) {
    Game100810Track *track;
    Game100810Sample *samples;
    u8 *actor;
    s32 handle;
    Vec3f previous;
    Vec3f delta;
    f32 length;
    Vec3f direction;
    f32 *light;
    u8 oldState;
    s32 index;

    track = arg0->track;
    samples = arg0->samples;
    actor = track->id;
    handle = (s32)track->handle;
    if (*(s32 *)actor == 0 || track->slot != actor[0x3B]) {
        return 0;
    }
    if (frameTicks > 0) {
        previous = arg0->position;
        switch (func_150D4AE0(&arg0->position.x, &direction.x, actor, handle)) {
        case 0:
            if (track->beams[0] != NULL) {
                track->beams[0]->flags &= ~2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->flags &= ~2;
            }
            arg0->flags &= ~4;
            return 1;
        case 1:
            if (!(arg0->flags & 4)) {
                previous = arg0->position;
            }
            arg0->flags |= 4;
            if (track->beams[0] != NULL) {
                track->beams[0]->start = arg0->position;
                track->beams[0]->end = direction;
                track->beams[0]->flags &= ~4;
                track->beams[0]->flags |= 2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->start = arg0->position;
                track->beams[1]->end = direction;
                track->beams[1]->flags &= ~4;
                track->beams[1]->flags |= 2;
            }
            break;
        case 2:
            if (!(arg0->flags & 4)) {
                previous = arg0->position;
            }
            arg0->flags |= 4;
            if (track->beams[0] != NULL) {
                track->beams[0]->flags &= ~2;
            }
            if (track->beams[1] != NULL) {
                track->beams[1]->flags &= ~2;
            }
            break;
        default:
            break;
        }
        delta.x = arg0->position.x - previous.x;
        delta.y = arg0->position.y - previous.y;
        delta.z = arg0->position.z - previous.z;
        length = vec3Length(&delta);
        {
            Game100810Sample *sample = &samples[arg0->tail];

            sample->position = arg0->position;
            sample->length = length;
            sample->weight = 100.0f;
        }
        arg0->tail++;
        if (arg0->tail == arg0->capacity) {
            arg0->tail = 0;
        }
        arg0->count++;
        if (arg0->tail == arg0->head) {
            arg0->head++;
            if (arg0->head == arg0->capacity) {
                arg0->head = 0;
            }
            arg0->count--;
        }
        if (*(u8 **)(actor + 0x31C) != NULL) {
            light = (track->beams[1] != NULL) ? (f32 *)((u8 *)track->beams[1] + 0x170) : NULL;
            oldState = track->state;
            if (*(*(u8 **)(actor + 0x31C) + 0x84) != 0) {
                if (*(f32 *)(actor + 0x44) > 6.0f) {
                    track->state = 0;
                } else if (*(f32 *)(actor + 0x44) > 3.0f) {
                    track->state = 1;
                } else {
                    track->state = 2;
                }
            } else {
                index = ((actor - &actors) / 0x32C) & 0xFF;
                if (index >= 4) {
                    track->state = 1;
                } else {
                    if (*(s8 *)((u8 *)playerPadTable[index] + 3) >= 0x15) {
                        track->state = 0;
                    } else if (*(s8 *)((u8 *)playerPadTable[index] + 3) < -0x14) {
                        track->state = 2;
                    } else {
                        track->state = 1;
                    }
                }
            }
            if (track->state == 0) {
                if (light != NULL) {
                    light[1] = D_800A0A04;
                }
                track->field18 = 50.0f;
                if (oldState != track->state) {
                    u8 *velocity;

                    if (func_1515C0F8((struct Game1890A0State *)actor, &velocity) == 0) {
                        velocity = (void *)&D_800A5480;
                    }
                    func_150D4D58(&arg0->position, (Vec3f *)velocity, *(f32 *)(actor + 0x40), arg0->field0C, arg0->field01);
                }
            } else if (track->state == 2) {
                if (light != NULL) {
                    light[1] = D_800A0A08;
                }
                track->field18 = 10.0f;
                if (oldState != track->state) { // ORIG: the target reloads track->state (lbu at 0x150D3F60), tests it against oldState (beq at 0x150D3F6C) and keeps the empty then-block (b at 0x150D3F74)
                }
            } else {
                track->field18 = 20.0f;
                if (light != NULL) {
                    light[1] = 1.0f;
                }
            }
        }
    }
    track->field14 = track->field14 + (track->field18 - track->field14) * D_800A0A0C;
    return 1;
}
extern f32 D_800A0A10;
extern u8 cutsceneState;
extern void *cameras;

typedef struct D8HTrailSample {
    Vec3f position;
    f32 length;
    f32 weight;
} D8HTrailSample;

typedef struct D8HTrailTrack {
    u8 *id;
    u8 pad04[0x10];
    f32 field14;
} D8HTrailTrack;

typedef struct D8HTrail {
    u8 pad00[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x55];
    void *buffers[4];
    D8HTrailSample *samples;
    D8HTrailTrack *track;
} D8HTrail;

s32 func_150D3FD4(D8HTrail *arg0) {
    D8HTrailTrack *track;
    D8HTrailSample *samples;
    f32 total;
    f32 inverse;
    u8 *velocity;
    f32 distance;
    f32 limit;
    s32 i;
    D8HTrailSample *from;
    f32 x1, y1, z1;
    f32 dx, dy, dz;

    track = arg0->track;
    samples = arg0->samples;
    if (cutsceneState != 1) {
        if (func_1515C0F8((struct Game1890A0State *)track->id, &velocity) != 0) {
            distance = vec3Length(velocity);
        } else {
            distance = 0.0f;
        }
    } else if (*(s32 *)((u8 *)cameras + 0x5F0) & 4) {
        distance = 0.0f;
    } else {
        distance = 128.0f;
    }
    if (distance < 10.0f) {
        limit = 0.0f;
    } else if (distance > 70.0f) {
        limit = 600.0f;
    } else {
        limit = (distance - 10.0f) * D_800A0A10 * 600.0f;
    }
    if (arg0->count >= 2) {
        s32 index;
        s32 previous;

        total = 0.0f;
        index = arg0->tail - 1;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        while (index != arg0->head) {
            previous = index;
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            from = &samples[previous];
            total += from->length;
            if (limit < total) {
                f32 ratio;
                D8HTrailSample *to;

                if (from->length) {
                    ratio = (total - limit) / from->length;
                    to = &samples[index];
                    x1 = to->position.x;
                    y1 = to->position.y;
                    z1 = to->position.z;
                    dx = x1 - from->position.x;
                    dy = y1 - from->position.y;
                    dz = z1 - from->position.z;
                    to->position.x = x1 - dx * ratio;
                    to->position.y = y1 - dy * ratio;
                    to->position.z = z1 - dz * ratio;
                    from->length *= 1.0f - ratio;
                }
                total = limit;
                while (index != arg0->head) {
                    arg0->head++;
                    if (arg0->head == arg0->capacity) {
                        arg0->head = 0;
                    }
                    arg0->count--;
                }
            }
        }
        if (total) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (arg0->count >= 2) {
        i = arg0->tail;
        x1 = total; // FAKE: x1 (the loop-1 x coordinate) reused as the loop-2 running length: a dedicated local adds a frame word (0x90 -> 0x98)
        distance = track->field14 * inverse; // FAKE: distance (the speed) reused as the loop-2 weight scale: a dedicated local adds a frame word (0x90 -> 0x98)
        do {
            typedef s32 D8SLatchScope; // FAKE: storage-free block declaration; its .endb is the as1 block boundary before the do-while test (bnel latch)

            i--;
            if (i < 0) {
                i = arg0->capacity - 1;
            }
            from = &samples[i];
            from->weight = x1 * distance;
            x1 -= from->length;
        } while (i != arg0->head);
    }
    return 1;
}

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 D_80091100[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_150D4300(D8HTrail *trail, Gfx *gdl, s16 cameraIndex) {
    s32 i;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    D8HTrailSample *samples;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    f32 nextWidth;
    f32 curWidth;
    D8HTrailTrack *track;
    Vtx_t *vtx;
    u8 fresh;

    if (trail->count < 2) {
        return gdl;
    }
    track = trail->track;
    samples = trail->samples;
    if (*(s32 *)(track->id + 0x1D4) == 0 || (track->id[0x74] & 0xF) == 0xF) {
        return gdl;
    }
    doubleBufferAcquire(trail->buffers, cameraIndex, (trail->capacity * 3 + 15) * sizeof(Vtx_t), (void **)&vtx, &fresh);
    if (fresh) {
        Vtx_t *v;

        v = trail->buffers[cameraIndex];
        for (i = 0; i < trail->capacity * 2 + 10; i++) {
            v[0].tc[0] = 5;
            v[0].tc[1] = 0;
            v[0].flag = 0;
            v[1].tc[0] = 0xFFA;
            v[1].tc[1] = 0;
            v[1].flag = 0;
            v[2].tc[0] = 0x1FA4;
            v[2].tc[1] = 0;
            v[2].flag = 0;
            v += 3;
        }
    }
    camera = (Vec3f *)cameraGetPosition(cameraIndex);
    flag = 1;
    gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80091100, 0, 0, 0, 0, 0x78, 0, 0, &flag, 0x3E);
    gdl = effectGfxSetEnvColor(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
    gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
    gdl = effectGfxSetCombine(gdl, 0x55, &flag);
    gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
    previous = trail->tail - 1;
    if (previous < 0) {
        previous = trail->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = trail->capacity - 1;
    }
    cur = samples[previous].position;
    curWidth = samples[previous].weight;
    next = samples[index].position;
    nextWidth = samples[index].weight;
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
        f32 scale = curWidth / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    {
        s32 x, y, z;
        s32 nx, ny, nz;

        x = cur.x;
        y = cur.y;
        z = cur.z;
        nx = normal.x;
        ny = normal.y;
        nz = normal.z;
        vtx->ob[0] = x + nx;
        vtx->ob[1] = y + ny;
        vtx->ob[2] = z + nz;
        vtx++;
        vtx->ob[0] = x;
        vtx->ob[1] = y;
        vtx->ob[2] = z;
        vtx++;
        vtx->ob[0] = x - nx;
        vtx->ob[1] = y - ny;
        vtx->ob[2] = z - nz;
        vtx++;
    }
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
            f32 scale = nextWidth / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        {
            s32 x, y, z;
            s32 nx, ny, nz;

            x = next.x;
            y = next.y;
            z = next.z;
            nx = normal.x;
            ny = normal.y;
            nz = normal.z;
            vtx->ob[0] = x + nx;
            vtx->ob[1] = y + ny;
            vtx->ob[2] = z + nz;
            vtx++;
            vtx->ob[0] = x;
            vtx->ob[1] = y;
            vtx->ob[2] = z;
            vtx++;
            vtx->ob[0] = x - nx;
            vtx->ob[1] = y - ny;
            vtx->ob[2] = z - nz;
            vtx++;
        }
        gSPVertex(gdl++, vtx - 6, 6, 0);
        gSP2Triangles(gdl++, 0, 1, 3, 0, 1, 4, 3, 0);
        gSP2Triangles(gdl++, 2, 1, 5, 0, 1, 4, 5, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        if (previous != trail->head) {
            cur = samples[previous].position;
            next = samples[index].position;
            nextWidth = samples[index].weight;
        }
    } while (previous != trail->head);
    return gdl;
}

typedef union {
    struct {
        u8 *id;
        u8 slot;
    } object;
    struct {
        u8 *first;
        u8 *second;
        u8 firstSlot;
        u8 secondSlot;
    } swap;
} Game100810Msg;
void func_150D49C0(u8 *arg0, Game100810Msg *arg1, u8 arg2) {
    Game100810Link *link;
    u8 *other;

    link = *(Game100810Link **)(arg0 + 0x98);
    if ((arg2 == 0) || (arg2 == 0x2E) || (arg2 == 3)) {
        other = arg1->object.id;
        if ((other == link->id) || (arg1->object.slot == link->slot)) {
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (link->id == arg1->swap.first) {
            link->id = arg1->swap.second;
            link->slot = arg1->swap.secondSlot;
            link->handle = coreNodeFind(link->id, (link->id[4] == 0x48) ? 0x7A : 0x79, 0);
        } else if (link->id == arg1->swap.second) {
            link->id = arg1->swap.first;
            link->slot = arg1->swap.firstSlot;
            link->handle = coreNodeFind(link->id, (link->id[4] == 0x48) ? 0x7A : 0x79, 0);
        }
    }
}
s32 func_1514654C(void *, s32, s32, void **, void **, s32);
extern u8 D_800A09D0;
extern u8 D_800A09DC;

s32 func_150D4AE0(f32 *arg0, f32 *arg1, void *arg2, s32 arg3) {
    void *nodeNames[2];
    void *positions[2];

    if (*(s32 *)((u8 *)arg2 + 0x1D4) != 0) {
        nodeNames[0] = &D_800A09D0;
        nodeNames[1] = &D_800A09DC;
        positions[0] = arg0;
        positions[1] = arg1;
        if (func_1514654C(arg2, arg3, 0, nodeNames, positions, 2) != 0) {
            return 1;
        }
        return 0;
    }
    arg0[0] = *(f32 *)((u8 *)arg2 + 0x14);
    arg0[1] = *(f32 *)((u8 *)arg2 + 0x18) + 100.0f;
    arg0[2] = *(f32 *)((u8 *)arg2 + 0x1C);
    arg1[0] = *(f32 *)((u8 *)arg2 + 0x14);
    arg1[1] = *(f32 *)((u8 *)arg2 + 0x18) + 100.0f + 500.0f;
    arg1[2] = *(f32 *)((u8 *)arg2 + 0x1C);
    return 2;
}
void func_150D4BD4(void *arg0) {
    func_150D4C2C(arg0);
    func_151478F4(arg0);
}
void func_150D4C00(void *arg0) {
    func_150D4C2C(arg0);
    func_15147928(arg0);
}
void func_1000FD38(void *, void *, s32);

void func_150D4C2C(void *arg0) {
    void *link;

    link = *(void **)((u8 *)arg0 + 0x98);
    if (playerActorCount < 5) {
        func_1000FD38((void *)&func_150D5124, link, 0x5B3);
    }
    func_1000FD38((void *)&func_150D5124, link, 0x5B4);
    func_1000FD38((void *)&func_150D5124, link, 0x5BC);
    if (*(void **)((u8 *)link + 0xC) != 0) {
        effectNodeDestroy(*(void **)((u8 *)link + 0xC));
    }
    if (*(void **)((u8 *)link + 0x10) != 0) {
        effectNodeDestroy(*(void **)((u8 *)link + 0x10));
    }
}
extern s32 frameTicks;
extern f32 D_800A0A14;

s32 func_150D4CC4(void *arg0) {
    f32 current;
    void *state;

    state = (u8 *)arg0 + 0x110;
    *(s16 *)((u8 *)arg0 + 0x170) =
        (s16)(*(s16 *)((u8 *)arg0 + 0x170) - frameTicks);
    if (*(s16 *)((u8 *)arg0 + 0x170) < 0) {
        *(s8 *)((u8 *)arg0 + 0x18) =
            (s8)D_800A09C0[randomU32() & 3];
        *(s16 *)((u8 *)arg0 + 0x170) =
            (s16)((randomU32() & 7) + 3);
    }
    current = *(f32 *)((u8 *)state + 0x48);
    *(f32 *)((u8 *)state + 0x48) +=
        (*(f32 *)((u8 *)arg0 + 0x174) - current) * D_800A0A14;
    return 1;
}

typedef struct {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 scale, size1, size2;
    Vec3f position, base, velocity;
    f32 field54;
    s32 flags, field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66, pad67[9];
} Game100810Descriptor;

f32 randomUnitFloat(void);
void yawPitchRadiusToVector(s16, s16, f32, void *);
extern Vec3f D_800A5480;

void func_150D4D58(Vec3f *arg0, Vec3f *arg1, f32 arg2, u8 arg3, s32 arg4) {
    Game100810Descriptor packet;
    u32 random1;
    u32 random0;
    s32 count;
    s16 yaw;
    f32 speed;

    count = (randomU32() % 11U) + 10;
    packet.field08 = 0x2203;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0xFF;
    packet.colors[5] = 0xFF;
    packet.colors[6] = 0xFF;
    packet.field1C = 0xFF;
    packet.position = *arg0;
    packet.base = D_800A5480;
    packet.field1E = 10;
    packet.field20 = 25;
    packet.field22 = 1;
    packet.flags = 0x4C207;
    packet.field60 = 0;
    packet.field61 = 7;
    packet.field62 = -1;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 0;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.scale = 1.0f;
    yaw = arg2 * 182.04445f;
    yaw >>= 8;
    yaw += 0x40;
    do {
        speed = randomUnitFloat() * 0.223f + 0.80500007f;
        packet.field1D = D_800A09C0[randomU32() & 3];
        packet.field0A = (randomU32() % 18U) + 27;
        packet.colors[7] = (randomU32() % 156U) + 100;
        packet.size1 = packet.size2 = (randomUnitFloat() * 233.0f) + 199.0f;
        random1 = randomU32();
        random0 = randomU32();
        yawPitchRadiusToVector((random1 % 130U) + yaw, (random0 % 81U) - 64,
                      (randomUnitFloat() * 10.0f) + 5.0f, &packet.velocity);
        packet.velocity.x -= arg1->x * speed;
        packet.velocity.z -= arg1->z * speed;
        packet.field54 = randomUnitFloat() * 0.646f + -0.794f;
        packet.flags &= ~0xC0;
        random1 = (randomU32() & 1) ? 0x80 : 0;
        random0 = (randomU32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        func_15130280(&packet, 1, NULL, 0, arg3, arg4);
        count--;
    } while (count > 0);
}

void func_100111C8(u16);

s32 func_150D5124(u8 *arg0, s32 arg1, u32 *arg2, s32 arg3, s32 *arg4, s32 arg5, u16 *arg6) {
    s32 target = 0;
    s32 pitch = 0;
    u8 *state;
    s32 level;
    s32 currentPitch;
    u8 *owner;

    state = *(u8 **)(arg0 + 0x18);
    level = *(s32 *)(arg0 + 0xC);
    currentPitch = *arg4;
    if ((*(s32 *)(arg0 + 0x1C)) == 0x5B3) {
        owner = *(u8 **)state;
        if (owner != 0) {
            target = (*(f32 *)(owner + 0x28)) * 25.0f;
            if (target > 5000) {
                target = 5000;
            } else if (target < 500) {
                target = 0;
            }
            pitch += (*(f32 *)(owner + 0x28)) * 5.0f;
            if (pitch > 1000) {
                pitch = 1000;
            }
        }
        if (state[5] == 2) {
            target += 7000;
        } else if (state[5] == 1) {
            target += 7000;
            pitch = 400;
        } else {
            pitch = 400;
            if (target != 0) {
                level = target;
            }
        }
    } else if ((*(s32 *)(arg0 + 0x1C)) == 0x5BC) {
        target = 24000;
        if (state[5] == 0) {
            level = 24000;
        } else {
            target = 400;
        }
    } else if ((*(s32 *)(arg0 + 0x1C)) == 0x5B4) {
        if (state[5] == 0) {
            target = 16000;
            pitch = 400;
            level = 16000;
        } else if (state[5] == 1 || playerActorCount >= 5) {
            target = 12000;
        } else {
            pitch = 400;
        }
    }
    if (level != target) {
        if (level < target) {
            level += frameTicks << 8;
            if (level > target) {
                level = target;
            }
        } else {
            level -= frameTicks << 8;
            if (level < target) {
                level = target;
            }
        }
    }
    if (currentPitch != pitch) {
        if (currentPitch < pitch) {
            currentPitch += frameTicks << 8;
            if (currentPitch > pitch) {
                currentPitch = pitch;
            }
        } else {
            currentPitch -= frameTicks * 8;
            if (currentPitch < pitch) {
                currentPitch = pitch;
            }
        }
    }
    if (level < 500) {
        level = 0;
    } else if (*arg6 == 0) {
        *(s16 *)arg0 = (*(s32 *)(arg0 + 0x1C));
        *arg6 = (*(s32 *)(arg0 + 0x1C));
    }
    *(s16 *)(arg0 + 2) = (s32)*(f32 *)(*(u8 **)state + 0x14);
    *(s16 *)(arg0 + 4) = (s32)*(f32 *)(*(u8 **)state + 0x18);
    *(s16 *)(arg0 + 6) = (s32)*(f32 *)(*(u8 **)state + 0x1C);
    if (cutsceneState == 1) {
        *(s32 *)(arg0 + 0xC) = level >> 1;
        *arg2 >>= 1;
    } else {
        *(s32 *)(arg0 + 0xC) = level;
    }
    *(s16 *)(arg0 + 0x20) = currentPitch;
    *arg4 = (s16)currentPitch;
    if (*arg2 == 0) {
        if (*(u16 *)(arg0 + 0x24) != 0) {
            func_100111C8(*(u16 *)(arg0 + 0x24));
            *(u16 *)(arg0 + 0x24) = 0;
        }
        *arg6 = 0;
    }
    return 0;
}

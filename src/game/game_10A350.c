#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10A350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150DD640
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 randomUnitFloat(void);
extern f32 frameDelta;
extern s32 frameTicks;

typedef struct Game10A350Emission {
    s32 texture;
    char pad4[8];
    s16 frame;
    s16 frame_rate;
    s16 position[3];
    s16 velocity_x;
    s16 velocity_z;
    char pad1A[2];
    u8 fraction_x;
    u8 fraction_y;
    u8 fraction_z;
    s8 callback;
    s16 velocity_y;
    s16 acceleration;
    s16 width;
    s16 height;
    s16 lifetime;
    s8 fade;
    char pad2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 environment[3];
    char pad33;
    u16 flags;
    char pad36[2];
} Game10A350Emission;

typedef struct Game10A350Record {
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 color;
    u8 pad17;
} Game10A350Record;

typedef struct Game10A350State {
    f32 swayX;
    u8 angleX;
    u8 pad5;
    s16 angleXRange;
    f32 swayZ;
    u8 angleZ;
    u8 padD;
    s16 angleZRange;
    f32 x;
    f32 z;
    f32 gravity;
    f32 rate;
    f32 count;
    u8 pad24[4];
    u8 shade;
    u8 alpha;
    u8 pad2A[2];
    f32 widthBase;
    f32 widthRange;
    u8 widthAngle;
    u8 pad35;
    s16 widthAngleRange;
    f32 speed;
    u8 colorStep;
    u8 pad3D;
    s16 colorStepRange;
    u8 color;
    u8 textureIndex;
    u8 modes;
    u8 pad43[0x1D];
    u8 orientation;
    u8 pad61[3];
    f32 spawnRate;
    f32 spawnCount;
    f32 radius;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    s16 lifetime;
    s16 accelBase;
    f32 accelRange;
    s16 fadeBase;
    s16 fadeRange;
    s16 sizeBase;
    u8 pad8A[2];
    f32 sizeRange;
    s32 texture;
    s32 frameRate;
    s8 callback;
    u8 pad99[0x7F];
    s16 timer;
} Game10A350State;

typedef struct Game10A350Actor {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    f32 x;
    f32 y;
    f32 z;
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
    u8 pad31[0x53];
    void *buffer;
    u8 pad88[0xC];
    Game10A350Record *records;
    Game10A350State *state;
} Game10A350Actor;

s32 func_150DCEA0(Game10A350Actor *arg0) {
    Game10A350State *state;
    Game10A350Record *records;
    u8 angle2;
    s32 index;
    f32 stepScale;
    f32 inverse;
    f32 scale;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 speed;

    state = arg0->state;
    records = arg0->records;
    state->angleX += (randomU32() % (u32)(state->angleXRange + 1)) * frameTicks;
    state->angleZ += (randomU32() % (u32)(state->angleZRange + 1)) * frameTicks;
    state->count += state->rate * frameDelta;
    if (state->count > 0.99999f) {
        inverse = 1.0f / state->count;
        {
            Game10A350Emission packet;
            f32 stepX;
            f32 stepZ;
            f32 sine1;
            f32 cosine1;
            f32 sine2;
            f32 cosine2;
            u8 angle;
            s32 ok;

            scale = frameDelta;
            stepScale = frameDelta * inverse;
            x = state->x;
            z = state->z;
            dx = ((byteAngleSin((u8)(state->angleX - 0x40)) * state->swayX) + arg0->x) - state->x;
            dz = ((byteAngleSin((u8)(state->angleZ - 0x40)) * state->swayZ) + arg0->z) - state->z;
            if (state->count > 1.0f) {
                stepX = dx * inverse;
                stepZ = dz * inverse;
                do {
                    state->spawnCount += state->spawnRate;
                    if (state->spawnCount > 1.0f) {
                        packet.fraction_x = 0;
                        packet.fraction_z = 0;
                        packet.fraction_y = 0;
                        packet.red = 0xFF;
                        packet.green = 0xFF;
                        packet.blue = 0xFF;
                        packet.environment[0] = 0;
                        packet.environment[1] = 0;
                        packet.environment[2] = 0;
                        packet.alpha = 0xFF;
                        packet.callback = state->callback;
                        packet.flags = 0x12;
                        packet.frame = 0;
                        ok = 1;
                        packet.frame_rate = state->frameRate;
                        packet.texture = state->texture;
                        packet.position[1] = (s16)arg0->y;
                        packet.lifetime = state->lifetime;
                        do {
                            speed = randomUnitFloat() * state->speedRange + state->speedBase;
                            angle = randomU32();
                            sine1 = byteAngleSin(angle);
                            cosine1 = byteAngleSin((u8)(angle - 0x40));
                            angle2 = ((randomU32() % (u32)(state->pitchRange + 1)) + state->pitchBase);
                            sine2 = byteAngleSin(angle2);
                            cosine2 = byteAngleSin((u8)(angle2 - 0x40));
                            packet.position[0] = (s16)(arg0->x + state->radius * cosine1);
                            packet.position[2] = (s16)(arg0->z + state->radius * sine1);
                            packet.velocity_x = (s16)(speed * sine2 * cosine1);
                            packet.velocity_y = (s16)(-speed * cosine2);
                            packet.velocity_z = (s16)(speed * sine2 * sine1);
                            packet.acceleration = (s16)(randomUnitFloat() * state->accelRange + state->accelBase);
                            packet.fade = (randomU32() % (u32)(state->fadeRange + 1)) + state->fadeBase;
                            packet.width = packet.height = (s32)(randomUnitFloat() * state->sizeRange + state->sizeBase);
                            if (func_15167D84(&packet, 0, 0, -1, arg0->fieldC, arg0->field1) == NULL) {
                                ok = 0;
                            }
                            state->spawnCount -= 1.0f;
                        } while (state->spawnCount > 1.0f && ok != 0);
                        while (state->spawnCount > 1.0f) {
                            state->spawnCount -= 1.0f;
                        }
                    }
                    records[arg0->tail].x = x;
                    records[arg0->tail].y = arg0->y;
                    records[arg0->tail].z = z;
                    records[arg0->tail].speed = state->speed;
                    state->widthAngle += randomU32() % (u32)(state->widthAngleRange + 1);
                    records[arg0->tail].width = byteAngleSin((u8)(state->widthAngle - 0x40)) * state->widthRange + state->widthBase;
                    records[arg0->tail].alpha = state->alpha;
                    records[arg0->tail].color = state->color;
                    state->color += state->colorStep + (randomU32() % (u32)(state->colorStepRange + 1));
                    records[arg0->tail].speed += state->gravity * scale;
                    records[arg0->tail].y += records[arg0->tail].speed * scale;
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
                    x += stepX;
                    z += stepZ;
                    scale -= stepScale;
                    state->count -= 1.0f;
                } while (state->count > 1.0f);
            }
        }
        state->x = x;
        state->z = z;
    }
    state->timer -= frameTicks;
    if (state->timer < 0) {
        index = arg0->tail - 1;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0x3F;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0x7F;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0xBE;
        arg0->active = 0;
        arg0->flags &= ~2;
    }
    return 1;
}

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/* Stores a texture coordinate on the selected axis; both arms are the same store. */
#define SET_AXIS_TC(vtx, axis, value) if (axis) { (vtx)->tc[axis] = (value); } else { (vtx)->tc[axis] = (value); } // ORIG: identical arms after beqz on the axis at 0x150DD984

typedef struct D9AMVertex {
    s16 x, y, z;
    s16 flag;
    s16 tc[2];
    u8 r, g, b, a;
} D9AMVertex;

typedef struct D9AMTextureInfo {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} D9AMTextureInfo;

typedef struct D9AMPoint {
    Vec3f position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 color;
    u8 pad17;
} D9AMPoint;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern D9AMTextureInfo effectTextureDescriptors[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

Gfx *func_150DD640(Game10A350Actor *trail, Gfx *gdl, s16 viewIndex) {
    D9AMVertex *vtx;
    Game10A350State *state;
    Vec3f next;
    Vec3f previous;
    s32 index;
    s32 last;
    D9AMPoint *points;
    u8 axis[2];
    u8 tNext;
    u8 tPrev;
    u8 flag;
    u8 preset;
    u8 combine;
    f32 sine;
    f32 cosine;

    if (trail->count >= 2) {
        doubleBufferAcquire(&trail->buffer, viewIndex, (trail->capacity * 2 + 10) * sizeof(D9AMVertex),
                            (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = trail->state;
            points = (D9AMPoint *)trail->records;
            flag = 1;
            preset = state->modes & 0xF;
            combine = (state->modes & 0xF0) >> 4;
            sine = cameraAngleSine[viewIndex];
            cosine = cameraAngleCosine[viewIndex];
            if (state->orientation == 2) {
                axis[0] = 1;
                axis[1] = 0;
            } else {
                axis[0] = 0;
                axis[1] = 1;
            }
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)(effectTextureDescriptors + state->textureIndex), 0, 0, 0, 0,
                                             state->textureIndex, 0, 0, &flag, 3);
            gdl = effectGfxSetEnvColor(gdl, state->shade, state->shade, state->shade, 0xFF, &flag);
            gdl = effectGfxSetCombine(gdl, combine, &flag);
            gdl = effectGfxSetGeometryMode(gdl, 1, 0x160600);
            gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                        renderModePresets[preset][0] | renderModePresets[preset][1], &flag);
            if (trail->flags & 2) {
                index = trail->tail - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = *(Vec3f *)&trail->x;
                next = points[index].position;
                tNext = points[index].color;
                tPrev = tNext;
            } else {
                last = trail->tail - 1;
                if (last < 0) {
                    last = trail->capacity - 1;
                }
                index = last - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
                next = points[index].position;
                tPrev = points[last].color;
                tNext = points[index].color;
            }
            vtx->x = previous.x + points[index].width * cosine;
            vtx->y = previous.y;
            vtx->z = previous.z - points[index].width * sine;
            SET_AXIS_TC(vtx, axis[0], tPrev << 6);
            vtx->tc[axis[1]] = 0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha; // ORIG: last is unset on the flags & 2 path (target reads its home, 0x150DD83C)
            vtx->flag = 0;
            vtx++;
            vtx->x = previous.x - points[index].width * cosine;
            vtx->y = previous.y;
            vtx->z = previous.z + points[index].width * sine;
            SET_AXIS_TC(vtx, axis[0], tPrev << 6);
            SET_AXIS_TC(vtx, axis[1], (effectTextureDescriptors[state->textureIndex].width - 1) << 6);
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                vtx->x = next.x + points[index].width * cosine;
                vtx->y = next.y;
                vtx->z = next.z - points[index].width * sine;
                SET_AXIS_TC(vtx, axis[0], tNext << 6);
                vtx->tc[axis[1]] = 0;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->x = next.x - points[index].width * cosine;
                vtx->y = next.y;
                vtx->z = next.z + points[index].width * sine;
                SET_AXIS_TC(vtx, axis[0], tNext << 6);
                SET_AXIS_TC(vtx, axis[1], (effectTextureDescriptors[state->textureIndex].width - 1) << 6);
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (tPrev < tNext) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                }
                tPrev = tNext;
                last = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = points[last].position;
                next = points[index].position;
                tNext = points[index].color;
            } while (last != trail->head);
        }
    }
    return gdl;
}

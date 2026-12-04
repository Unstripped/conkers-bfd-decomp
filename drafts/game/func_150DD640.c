// func_150DD640 (src/game/game_10A350.c): stage 5: full=2 text=2 reloc=0 shape=2; frame/regs match; only loop-top as1 order of 'move a1,a2' vs 'sll v0,a2,6' differs
f32 randomUnitFloat(void);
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

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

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
            if (axis[0]) {
                vtx->tc[axis[0]] = tPrev << 6;
            } else {
                vtx->tc[axis[0]] = tPrev << 6;
            }
            vtx->tc[axis[1]] = 0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = points[last].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->x = previous.x - points[index].width * cosine;
            vtx->y = previous.y;
            vtx->z = previous.z + points[index].width * sine;
            if (axis[0]) {
                vtx->tc[axis[0]] = tPrev << 6;
            } else {
                vtx->tc[axis[0]] = tPrev << 6;
            }
            if (axis[1]) {
                vtx->tc[axis[1]] = (effectTextureDescriptors[state->textureIndex].width - 1) << 6;
            } else {
                vtx->tc[axis[1]] = (effectTextureDescriptors[state->textureIndex].width - 1) << 6;
            }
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
                if (axis[0]) {
                    vtx->tc[axis[0]] = tNext << 6;
                } else {
                    vtx->tc[axis[0]] = tNext << 6;
                }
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
                if (axis[0]) {
                    vtx->tc[axis[0]] = tNext << 6;
                } else {
                    vtx->tc[axis[0]] = tNext << 6;
                }
                if (axis[1]) {
                    vtx->tc[axis[1]] = (effectTextureDescriptors[state->textureIndex].width - 1) << 6;
                } else {
                    vtx->tc[axis[1]] = (effectTextureDescriptors[state->textureIndex].width - 1) << 6;
                }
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

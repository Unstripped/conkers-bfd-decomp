#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1897A0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1515C388
 * - func_1515C6F4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void *func_1515C2F0(void *arg0, void *arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void *temp_v0;
    void *sp3C;

    *(s32 *)((u8 *)arg0 + 0x10) = 0xA;
    temp_v0 = func_15147A80(arg0, (u8 *)arg1 + 0x40, 0x10, 8, 8, 8, 0, 0,
                            arg3, arg4, arg5);
    if (temp_v0 == 0) {
        return 0;
    }
    sp3C = temp_v0;
    func_10022EC0(*(void **)((u8 *)temp_v0 + 0x98), (void *)arg2, 0x3C);
    return sp3C;
}
extern f32 frameDelta;
typedef s32 (*Game1897A0UpdateCallback)(void *);
extern Game1897A0UpdateCallback D_8008B080[];

typedef struct Game1897A0Position {
    s32 values[3];
} Game1897A0Position;

typedef struct D8CEffectVec {
    f32 x;
    f32 y;
    f32 z;
} D8CEffectVec;

typedef struct D8CEffectPoint {
    D8CEffectVec pos;
    f32 vy;
} D8CEffectPoint;

typedef struct D8CEffectSettings {
    u8 pad00[4];
    f32 vx;
    u8 pad08[4];
    f32 vz;
    f32 gravity;
    u8 pad14[0x24];
    s8 callbackIndex;
} D8CEffectSettings;

typedef struct D8CEffect {
    u8 pad00[0x25];
    u8 count;
    u8 pad26[6];
    s8 active;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    D8CEffectVec position;
    u8 pad60[0x34];
    D8CEffectPoint *points;
    D8CEffectSettings *settings;
} D8CEffect;

s32 func_1515C388(D8CEffect *arg0) {
    D8CEffectSettings *settings;
    u8 failed;
    D8CEffectPoint *points;
    D8CEffectVec initial;
    f32 velocity;
    s32 index;

    settings = arg0->settings;
    failed = 0;
    points = arg0->points;
    if (arg0->active) {
        initial = points[arg0->head].pos;
        index = arg0->head;
        if (index != arg0->tail) {
            do {
                velocity = points[index].vy;
                points[index].pos.x += settings->vx * frameDelta;
                points[index].pos.y += velocity * frameDelta + settings->gravity * frameDelta * frameDelta * 0.5f;
                points[index].pos.z += settings->vz * frameDelta;
                points[index].vy = (f32)velocity + settings->gravity * frameDelta; // FAKE: add.s operand order (velocity first, Q2090)
                index++;
                if (index == arg0->count) {
                    index = 0;
                }
            } while (index != arg0->tail);
        }
    }
    if (settings->callbackIndex != -1) {
        failed = D_8008B080[settings->callbackIndex](arg0) == 0;
    }
    if (arg0->active > 0) {
        arg0->position = points[arg0->head].pos;
    } else {
        arg0->position.x = 0.0f;
        arg0->position.y = 0.0f;
        arg0->position.z = 0.0f;
    }
    if (failed != 0) {
        return 0;
    }
    return 1;
}
extern s32 frameTicks;
typedef s32 (*Game1897A0ActionCallback)(void *, void *);
extern Game1897A0ActionCallback D_8008B084[];

s32 func_1515C534(void *arg0) {
    struct Actor {
        u8 pad00[0x1C];
        s16 time;
        u8 pad1E[0x7A];
        void *settings;
    };
    struct Settings {
        f32 value;
        u8 pad04[0x10];
        u8 flags;
        u8 pad15[5];
        u8 intensity;
        u8 pad1B[0x11];
        s16 start;
        s16 slope;
        s16 end;
        u8 paused;
        u8 pad33;
        f32 attenuation;
        u8 pad38;
        s8 callbackIndex;
    } *settings;
    struct Actor *actor = arg0;
    s32 callbackFailed;
    u32 count;

    settings = actor->settings;
    callbackFailed = 0;
    if (settings->callbackIndex != -1) {
        callbackFailed = (D_8008B084[settings->callbackIndex](arg0, settings) == 0) & 0xFF;
    }
    if (callbackFailed == 0) {
        if (settings->flags & 4) {
            s16 time = actor->time;
            s32 newValue;

            if (time < settings->start) {
                newValue = time * settings->slope;
                if (newValue < settings->intensity) {
                    settings->intensity = newValue;
                }
            }
        }
        if ((settings->flags & 8) && actor->time < settings->end && settings->paused == 0) {
            count = frameTicks;
            if (count != 0) {
                do {
                    settings->value *= settings->attenuation;
                    count--;
                } while (count != 0);
            }
        }
    }
    if (callbackFailed != 0) {
        return 0;
    }
    return 1;
}

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

typedef struct D9ATRibbonSettings {
    f32 width;
    u8 pad4[0x10];
    u8 flags;
    u8 primMode;
    u8 envMode;
    u8 color0[4];
    u8 color1[4];
    u8 intensity;
    u8 preset;
    u8 combine;
    u8 pad22[2];
    s32 geometrySet;
    s32 geometryClear;
} D9ATRibbonSettings;

typedef struct D9ATRibbonPoint {
    Vec3f position;
    f32 width;
} D9ATRibbonPoint;

typedef struct D9ATRibbon {
    u8 pad0[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x55];
    void *buffer;
    u8 pad88[0xC];
    D9ATRibbonPoint *points;
    D9ATRibbonSettings *settings;
} D9ATRibbon;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void **, s16, s32, void **, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern struct108 *cameras;
extern u8 D_80090E78[];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_1515C6F4(D9ATRibbon *ribbon, Gfx *gdl, s16 viewIndex) {
    Vtx_t *vtx;
    D9ATRibbonSettings *settings;
    u8 flag;
    Vec3f next;
    Vec3f previous;
    D9ATRibbonPoint *points;
    f32 segmentScale;
    f32 *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s16 primR, primG, primB, primA;
    s16 envR, envG, envB, envA;
    s32 index;
    s32 last;
    s32 mode;
    s32 texCoord;
    s32 texStep;
    s32 alpha;
    s32 alphaAccum;
    s32 alphaStep;

    if (ribbon->count >= 2) {
        doubleBufferAcquire(&ribbon->buffer, viewIndex, (ribbon->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx,
                            NULL);
        if (vtx != NULL) {
            settings = ribbon->settings;
            flag = 1;
            camera = &cameras[viewIndex].x_position;
            points = ribbon->points;
            effectResolvePrimColor(&primR, &primG, &primB, &primA, settings->color1[0], settings->color1[1],
                                   settings->color1[2], settings->color1[3], settings->color0[0], settings->color0[1],
                                   settings->color0[2], settings->color0[3], settings->intensity, settings->primMode);
            effectResolveEnvColor(&envR, &envG, &envB, &envA, settings->color1[0], settings->color1[1],
                                  settings->color1[2], settings->color1[3], settings->color0[0], settings->color0[1],
                                  settings->color0[2], settings->color0[3], settings->intensity, settings->envMode);
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80090E78, 0, 0, 0, 0, 0x42, 0, 0, &flag, 0x3E);
            gdl = effectGfxSetCombine(gdl, settings->combine, &flag);
            gdl = effectGfxSetGeometryMode(gdl, settings->geometrySet, settings->geometryClear);
            gdl = effectGfxSetPrimColor(gdl, 0, 0, primR, primG, primB, primA, &flag);
            gdl = effectGfxSetEnvColor(gdl, envR, envG, envB, envA, &flag);
            if (settings->flags & 1) {
                mode = 0x100000;
            } else {
                mode = 0;
            }
            gdl = effectGfxSetOtherMode(gdl, mode | 0x80000 | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                        renderModePresets[settings->preset][0] | renderModePresets[settings->preset][1],
                                        &flag);
            last = ribbon->tail - 1;
            if (last < 0) {
                last = ribbon->capacity - 1;
            }
            index = last - 1;
            if (index < 0) {
                index = ribbon->capacity - 1;
            }
            previous = points[last].position;
            next = points[index].position;
            texStep = 0x800 / (ribbon->count - 1);
            alphaStep = 0xFF / (ribbon->count - 1);
            delta.x = previous.x - next.x;
            delta.y = previous.y - next.y;
            delta.z = previous.z - next.z;
            toCamera.x = previous.x - camera[0];
            toCamera.y = previous.y - camera[1];
            toCamera.z = previous.z - camera[2];
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = settings->width / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = previous.x + normal.x;
            vtx->ob[1] = previous.y + normal.y;
            vtx->ob[2] = previous.z + normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0x3FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = previous.x - normal.x;
            vtx->ob[1] = previous.y - normal.y;
            vtx->ob[2] = previous.z - normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = 0;
            vtx->flag = 0;
            vtx++;
            if (1) {} // FAKE: adds uopt CFG nodes that raise the s-register first-use cost so camera takes t4 like the target
            texCoord = texStep;
            alphaAccum = alphaStep;
            do {
                toCamera.x = next.x - camera[0];
                toCamera.y = next.y - camera[1];
                toCamera.z = next.z - camera[2];
                delta.x = previous.x - next.x;
                delta.y = previous.y - next.y;
                delta.z = previous.z - next.z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    segmentScale = settings->width / sqrtf(lengthSquared);
                    normal.x *= segmentScale;
                    normal.y *= segmentScale;
                    normal.z *= segmentScale;
                }
                alpha = (settings->color0[3] * alphaAccum) >> 8;
                alphaAccum += alphaStep;
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = texCoord;
                vtx->tc[1] = 0x3FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = texCoord;
                texCoord += texStep;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                last = index;
                index--;
                if (index < 0) {
                    index = ribbon->capacity - 1;
                }
                previous = next;
                next = points[index].position;
            } while (last != ribbon->head);
        }
    }
    return gdl;
}

typedef struct Game1897A0TrailPoint {
    Vec3i position;
    f32 width;
} Game1897A0TrailPoint;

typedef struct Game1897A0Trail {
    u8 pad0[0x10];
    Vec3i position;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    u8 pad2D;
    s8 head;
    u8 pad2F[0x65];
    Game1897A0TrailPoint *points;
} Game1897A0Trail;

s32 func_1515CF9C(Game1897A0Trail *arg0, u8 *arg1) {
    s8 count;

    count = arg0->count;
    if (count < arg0->capacity - 1) {
        Game1897A0TrailPoint *points = arg0->points;

        arg0->count = count + 1;
        points[arg0->head].position = arg0->position;
        points[arg0->head].width = *(f32 *)(arg1 + 8);
        arg0->head++;
        if (arg0->head == arg0->capacity) {
            arg0->head = 0;
        }
    } else {
        *(s8 *)(arg1 + 0x39) = -1;
    }
    return 1;
}
s32 func_1515D030(void *arg0, s32 arg1) {
    s32 var_v1;
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0x2C);
    var_v1 = 1;
    if (temp_v0 >= 3) {
        *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (temp_v0 - 1);
        *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(s8 *)((u8 *)arg0 + 0x2E) - 1);
        if (*(s8 *)((u8 *)arg0 + 0x2E) < 0) {
            *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(u8 *)((u8 *)arg0 + 0x25) - 1);
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 func_1515D088(void *arg0) {
    s32 temp_v0;
    struct { void *owner; f32 value; s8 selector; } packet;

    packet.selector = (s8)*(s32 *)((u8 *)arg0 + 0x18);
    temp_v0 = (u8)packet.selector;
    if ((temp_v0 < 0) || (temp_v0 >= 2)) {
        return 0;
    }
    packet.owner = arg0;
    packet.value = 0.0f;
    temp_v0 = (s32)effectTimedCreateNoDraw(0x12C, -1, 0x11, 0, 0xD, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)temp_v0 + 0x28, &packet, 0xC);
    }
    return temp_v0;
}

typedef struct Game1897A0EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1897A0EmitterParticle;

typedef struct Game1897A0EmitterSettings {
    f32 field0;
    f32 field4;
    s32 field8;
    s32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    s32 field28;
    s32 field2C;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    f32 field3C;
} Game1897A0EmitterSettings;

typedef struct Game1897A0EmitterState {
    s16 *origin;
    f32 accumulator;
    u8 selector;
} Game1897A0EmitterState;

typedef struct Game1897A0EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    Game1897A0EmitterState state28;
} Game1897A0EmitterOwner;

void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_15152B38(void *, u8, s32);
f32 randomUnitFloat();
extern Game1897A0EmitterSettings D_800A64A0[];

void func_1515D130(Game1897A0EmitterOwner *arg0) {
    Game1897A0EmitterSettings *settings;
    Game1897A0EmitterState *state;
    Game1897A0EmitterParticle descriptor;
    s32 random;

    settings = &D_800A64A0[arg0->state28.selector];
    state = &arg0->state28;
    state->accumulator += settings->field0 + randomUnitFloat() * settings->field4;
    if (state->accumulator > 1.0f) {
        do {
            descriptor.field0 = settings->field8;
            descriptor.field4 = settings->fieldC;
            descriptor.field14 = settings->field10;
            descriptor.field18 = settings->field14;
            descriptor.field1C = settings->field18;
            descriptor.field20 = settings->field1C;
            descriptor.field24 = settings->field20;
            descriptor.field28 = settings->field24;
            descriptor.field2C = 0;
            descriptor.field2E = 0xFF;
            descriptor.field30 = -0x3F;
            descriptor.field32 = 0x50;
            descriptor.field34 = settings->field28;
            descriptor.field38 = settings->field2C;
            descriptor.field3C = settings->field30;
            descriptor.field3E = settings->field32;
            descriptor.field40 = 1;
            descriptor.fields42[0] = 0xC;
            descriptor.fields42[1] = 2;
            descriptor.fields42[2] = 3;
            descriptor.fields42[3] = 0xB4;
            descriptor.fields42[4] = 0;
            descriptor.fields42[5] = 0;
            descriptor.fields42[6] = 0x9B;
            descriptor.fields42[7] = 0x32;
            descriptor.fields42[8] = 0x64;
            descriptor.fields42[9] = 0;
            descriptor.fields42[10] = 0x64;
            descriptor.fields42[11] = 0xFF;
            descriptor.fields42[12] = 0xFF;
            descriptor.fields42[13] = 0xFF;
            descriptor.fields42[14] = 0xFF;
            descriptor.fields42[15] = 0;
            descriptor.fields42[16] = 0;
            descriptor.fields42[17] = 0;
            descriptor.fields42[18] = 0;
            descriptor.fields42[19] = 0xFF;
            descriptor.fields42[20] = 0;
            descriptor.fields42[21] = 1;
            descriptor.fields42[22] = 0x24;
            descriptor.field5C = 0x200005;
            descriptor.field60 = 0x60600;
            descriptor.field64 = settings->field34;
            descriptor.field66 = settings->field36;
            descriptor.field68 = settings->field38;
            descriptor.field6A = 0;
            descriptor.field6C = settings->field3C;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            random = randomU32();
            yawPitchRadiusToVector((s16)(random & 0xFF),
                         (s16)(0x40 - (randomU32() & 0x7F)),
                         (f32)state->origin[3], &descriptor.position8);
            descriptor.position8.x += (f32)state->origin[0];
            descriptor.position8.y += (f32)state->origin[1];
            descriptor.position8.z += (f32)state->origin[2];
            func_15152B38(&descriptor, arg0->fieldC, arg0->field1);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

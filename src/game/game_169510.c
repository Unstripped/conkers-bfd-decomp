#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_169510.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1513E2AC
 * - func_1513FAB4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void effectEmbeddedQuadReleaseResources(u8 *arg0);
void effectGeneratedQuadReleaseResources(void *arg0);

extern s32 (*effectUpdateCallbacks[])(u8 *);
extern s32 (*effectExpireCallbacks[])(u8 *);
extern u8 D_80090B64[];
extern s32 frameTicks;

void effectEmbeddedQuadUpdate(u8 *effect) {
    s32 boundary;
    s8 expired;
    s32 lifetime, speed;
    u8 callback;
    s32 size;

    if (!(*(s32 *)(effect + 0x10) & 1)) return;
    expired = 0;
    if (*(s32 *)(effect + 0x18) & 1) {
        *(s16 *)(effect + 0x1C) -= frameTicks;
        if (*(s16 *)(effect + 0x1C) < 0) expired = 1;
    }
    callback = effect[0x80];
    if (callback != 0) {
        if (effectUpdateCallbacks[callback](effect) == 0) expired = 1;
    }
    if ((*(s32 *)(effect + 0x18) & 0x8000) && expired == 0) {
        lifetime = *(s16 *)(effect + 0x1C);
        if (lifetime < *(s16 *)(effect + 0x3A)) {
            if (lifetime * *(s16 *)(effect + 0x3C) < effect[0x28]) {
                effect[0x28] = lifetime * *(s16 *)(effect + 0x3C);
            }
        }
    }
    if ((*(s32 *)(effect + 0x18) & 0x10000) && expired == 0) {
        lifetime = *(s16 *)(effect + 0x1C);
        if (lifetime < *(s16 *)(effect + 0x3A)) {
            if (lifetime * *(s16 *)(effect + 0x3C) < effect[0x28]) effect[0x2D] = lifetime * *(s16 *)(effect + 0x3C);
        }
    }
    if (expired == 0) {
        speed = *(s32 *)(effect + 0x24);
        if (speed != 0) {
            size = D_80090B64[effect[0x1E] * 12];
            boundary = (size << 16) - 1;
            *(s32 *)(effect + 0x20) += speed * frameTicks;
            if (boundary < *(s32 *)(effect + 0x20)) {
                if (*(s32 *)(effect + 0x18) & 2) expired = 1;
                else if (*(s32 *)(effect + 0x18) & 0x40) {
                    *(s32 *)(effect + 0x24) = 0;
                    *(s32 *)(effect + 0x20) = boundary;
                } else if (*(s32 *)(effect + 0x18) & 4) {
                    *(s32 *)(effect + 0x20) = boundary - *(s32 *)(effect + 0x20) % boundary;
                    *(s32 *)(effect + 0x24) = -speed;
                } else {
                    do {
                        *(s32 *)(effect + 0x20) -= boundary;
                    } while (boundary < *(s32 *)(effect + 0x20));
                }
            } else if (*(s32 *)(effect + 0x20) < 0) {
                if (*(s32 *)(effect + 0x18) & 8) expired = 1;
                else if (*(s32 *)(effect + 0x18) & 0x80) {
                    *(s32 *)(effect + 0x24) = 0;
                    *(s32 *)(effect + 0x20) = 0;
                } else if (*(s32 *)(effect + 0x18) & 4) {
                    *(s32 *)(effect + 0x20) = -*(s32 *)(effect + 0x20) % boundary;
                    *(s32 *)(effect + 0x24) = -speed;
                } else {
                    do {
                        *(s32 *)(effect + 0x20) += boundary;
                    } while (*(s32 *)(effect + 0x20) < 0);
                }
            }
        }
    }
    if (expired != 0) {
        callback = effect[0x81];
        if (callback != 0) {
            if (effectExpireCallbacks[callback](effect) != 0) effectNodeDestroy(effect);
        } else effectNodeDestroy(effect);
    }
}

void *func_10022EC0(void *, const void *, u32);
void effectQuadSetTexCoords(void *, u8, u8);
void effectQuadSetVertexColors(void *, void *);
s32 effectAttachmentViewBufferCreate(s32);
extern u8 defaultVertexColors;
extern s32 maxPlayerIndex;

void *func_1513C350(s32 descriptor, s32 vertexColors, u8 updateCallback, u8 expireCallback,
                     s32 flipFlags, s32 arg5, s32 arg6, void *position,
                     s32 payloadSize, s32 arg9, s32 arg10) {
    u8 *effect;
    u8 *cursor;
    s32 index;
    u8 kind;

    if (vertexColors == 0) {
        vertexColors = (s32)&defaultVertexColors;
    }
    kind = (*(s32 *)descriptor & 0x40000) ? 0x4A : 0x1B;
    effect = func_15167A68(kind, arg10, payloadSize + 0xB0, 1,
                           ((u8 *)&arg9)[3], 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect + 0x18, (void *)descriptor, 0x28);
    cursor = effect + 0x40;
    effectQuadSetTexCoords(cursor, effect[0x1E], (u8)flipFlags);
    effectQuadSetVertexColors(cursor, (void *)vertexColors);
    effect[0x80] = updateCallback;
    effect[0x81] = expireCallback;
    *(s32 *)(effect + 0x10) = 1;
    *(s32 *)(effect + 0x14) = 0;
    *(s32 *)(effect + 0x84) = arg5;
    *(s32 *)(effect + 0xA0) = arg6;
    for (index = 0; index < 4; index++) {
        ((s32 *)(effect + 0x8C))[index] = 0;
    }
    *(s32 *)(effect + 0x9C) = 0;
    if (arg5 != 0) {
        for (index = 0; index <= maxPlayerIndex; index++) {
            ((s32 *)(effect + 0x8C))[index] = effectAttachmentViewBufferCreate(arg5);
        }
        *(void **)(effect + 0x9C) = effectAttachmentSharedCreate();
    }
    if (position != 0) {
        *(Vec3i *)(effect + 0xA4) = *(Vec3i *)position;
    }
    return effect;
}
void *func_1513C350(s32, s32, u8, u8, s32, s32, s32, void *, s32, s32, s32);
void *effectSetQuadVertices(void *, f32, f32, f32, f32, f32, u8);

void *func_1513C4EC(void *descriptor, s32 vertexColors, u8 updateCallback, u8 expireCallback, f32 posX,
    f32 posY, f32 posZ, f32 width, f32 depth, u8 angle, u8 flipFlags, s32 arg11,
    s32 arg12, s32 payloadSize, u8 arg14, s32 arg15) {
    void *effect;
    struct {
        f32 first;
        f32 second;
        f32 third;
    } packet;

    packet.first = posX;
    packet.second = posY;
    packet.third = posZ;
    effect = func_1513C350((s32)descriptor, vertexColors, updateCallback, expireCallback,
        (s32)flipFlags, arg11, arg12, &packet, payloadSize, (s32)arg14, arg15);
    if (effect == 0) {
        return 0;
    }
    effectSetQuadVertices(effect, posX, posY, posZ, width, depth, angle);
    return effect;
}

void *func_1513C5B0(void *descriptor, void *vertexColors, u8 updateCallback, u8 expireCallback, f32 posX,
    f32 posY, f32 posZ, f32 width, f32 depth, u8 angle, u8 flipFlags,
    s32 payloadSize, u8 arg12, s32 arg13) {
    void *effect;

    effect = func_1513C350((s32)descriptor, (s32)vertexColors, updateCallback, expireCallback, (s32)flipFlags,
                            0, 0, 0, payloadSize, (s32)arg12, arg13);
    if (effect == 0) {
        return 0;
    }
    effectSetQuadVertices(effect, posX, posY, posZ, width, depth, angle);
    return effect;
}
s32 func_1513E2AC(void *, s32, s32, f32, f32, f32, f32, f32, s32);

void *func_1513C650(s32 descriptor, u8 updateCallback, u8 expireCallback, s32 arg3, f32 posX,
    f32 posY, f32 posZ, f32 width, f32 depth, u8 angle, u8 flipFlags, s32 arg11,
    s32 arg12, s32 payloadSize, u8 arg14, s32 arg15) {
    void *object;
    struct {
        f32 x;
        f32 y;
        f32 z;
    } packet;

    packet.x = posX;
    packet.y = posY;
    packet.z = posZ;
    object = func_1513C350(descriptor, 0, updateCallback, expireCallback, (s32)flipFlags, arg11,
                           arg12, &packet, payloadSize, (s32)arg14, arg15);
    if (object == 0) {
        return 0;
    }
    if (func_1513E2AC(object, 0, arg3, posX, posY, posZ, width, depth,
                      (s32)angle) == 0) {
        effectNodeDestroy(object);
        return 0;
    }
    return object;
}

void *func_1513C73C(s32 descriptor, u8 updateCallback, u8 expireCallback, s32 arg3, f32 posX,
    f32 posY, f32 posZ, f32 width, f32 depth, u8 angle, u8 flipFlags, s32 payloadSize,
    u8 arg12, s32 arg13) {
    void *effect;

    effect = func_1513C350(descriptor, 0, updateCallback, expireCallback, (s32)flipFlags,
                            0, 0, 0, payloadSize, (s32)arg12, arg13);
    if (effect == 0) {
        return 0;
    }
    if (func_1513E2AC(effect, 0, arg3, posX, posY, posZ, width, depth,
                      angle) == 0) {
        effectNodeDestroy(effect);
        return 0;
    }
    return effect;
}
void *func_1513C804(s32 descriptor, s32 unused, u8 updateCallback, u8 expireCallback, s32 arg4,
                    f32 posX, f32 posY, f32 posZ, f32 width, f32 depth,
                    u8 angle, u8 flipFlags, s32 payloadSize, u8 arg13, s32 arg14) {
    void *result;

    result = func_1513C350(descriptor, 0, updateCallback, expireCallback, flipFlags, 0, 0, 0, payloadSize,
                           arg13, arg14);
    if (result == 0) {
        return 0;
    }
    if (func_1513E2AC(result, 0, arg4, posX, posY, posZ, width, depth,
                      angle) == 0) {
        effectNodeDestroy(result);
        return 0;
    }
    return result;
}
void effectEmbeddedQuadDestroyDefault(void *effect) {
    effectEmbeddedQuadReleaseResources(effect);
    effectNodeDestroyDefault(effect);
}
void effectEmbeddedQuadDestroyFreeDefault(void *effect) {
    effectEmbeddedQuadReleaseResources(effect);
    effectNodeFree(effect);
}
void func_100043B4(void *, s32);

void effectEmbeddedQuadReleaseResources(u8 *effect) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (((s32 *)(effect + 0x8C))[i] != 0) {
            func_100043B4((void *)((s32 *)(effect + 0x8C))[i], 4);
        }
    }
    if (*(s32 *)(effect + 0x9C) != 0) {
        func_100043B4((void *)*(s32 *)(effect + 0x9C), 4);
    }
}
extern void (*effectEmbeddedQuadDestroyHooks[])(void);

void effectEmbeddedQuadDestroy(void *effect) {
    u8 index;

    if (*(s32 *)((u8 *)effect + 0x18) & 0x1000) {
        index = *(u8 *)((u8 *)effect + 0x1F);
    } else {
        index = 0;
    }
    effectEmbeddedQuadDestroyHooks[index]();
}
extern void (*effectEmbeddedQuadDestroyFreeHooks[])(void);

void effectEmbeddedQuadDestroyFree(void *effect) {
    u8 index;

    if (*(s32 *)((u8 *)effect + 0x18) & 0x1000) {
        index = *(u8 *)((u8 *)effect + 0x1F);
    } else {
        index = 0;
    }
    effectEmbeddedQuadDestroyFreeHooks[index]();
}
void effectGeneratedQuadReleaseBuffers(u8 *effect) {
    effectAttachmentViewBuffersRelease(effect + 0x100, effect);
}
void effectGeneratedQuadDestroyDefault(void *effect) {
    effectGeneratedQuadReleaseBuffers(effect);
    effectGeneratedQuadReleaseResources(effect);
    effectNodeDestroyDefault(effect);
}
void effectGeneratedQuadDestroyFreeDefault(void *effect) {
    effectGeneratedQuadReleaseBuffers(effect);
    effectGeneratedQuadReleaseResources(effect);
    effectNodeFree(effect);
}
void effectGeneratedQuadReleaseResources(void *effect) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (((s32 *)((u8 *)effect + 0xA4))[i] != 0) {
            func_100043B4((void *)((s32 *)((u8 *)effect + 0xA4))[i], 4);
        }
    }
    if (*(s32 *)((u8 *)effect + 0xB4) != 0) {
        func_100043B4((void *)*(s32 *)((u8 *)effect + 0xB4), 4);
    }
}
extern void (*effectGeneratedQuadDestroyHooks[])(void);

void effectGeneratedQuadDestroy(void *effect) {
    u8 index;

    if (*(s32 *)((u8 *)effect + 0x58) & 0x400000) {
        index = *(u8 *)((u8 *)effect + 0x19);
    } else {
        index = 0;
    }
    effectGeneratedQuadDestroyHooks[index]();
}
extern void (*effectGeneratedQuadDestroyFreeHooks[])(void);

void effectGeneratedQuadDestroyFree(void *effect) {
    u8 index;

    if (*(s32 *)((u8 *)effect + 0x58) & 0x400000) {
        index = *(u8 *)((u8 *)effect + 0x19);
    } else {
        index = 0;
    }
    effectGeneratedQuadDestroyFreeHooks[index]();
}


typedef struct {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} Game169510TextureInfo;

extern Game169510TextureInfo effectTextureDescriptors[];

typedef struct Game169510DrawOwner {
    u8 pad0[0x10];
    s32 active;
    s32 state;
    s32 flags;
    s16 lifetime;
    u8 texture;
    u8 pad1F;
    s32 frame;
    s32 speed;
    u8 alpha;
    u8 blend;
    u8 red;
    u8 green;
    u8 blue;
    u8 intensity;
    u8 colorMode;
    u8 alphaMode;
    s32 renderMode;
    s32 transformMode;
    u8 viewportMask;
    u8 pad39[7];
    u8 vertices[0x40];
    u8 pad80[4];
    u8 transform[0x20];
    u8 auxiliary[1];
} Game169510DrawOwner;

Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 func_151462C8(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *effectDrawEmbeddedQuad(Gfx *gdl, Game169510DrawOwner *owner, s16 viewport) {
    s32 *blendMode;
    u8 changed;
    u8 renderMode;
    u8 combineMode;
    s16 savedFlags;
    s32 geometry;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;

    if (owner->active & 1) {
        if ((owner->flags & 0x2000) && !(owner->viewportMask & (1 << viewport))) {
            return gdl;
        }
        changed = 1;
        renderMode = owner->renderMode & 0xFF;
        combineMode = (owner->renderMode & 0xFFFF0000) >> 16;
        savedFlags = owner->flags & 0x30;
        gdl = (Gfx *)func_151462C8((s32)gdl, owner->transform, 0, 0, 0,
                                  viewport, (f32 *)owner->auxiliary, 2, (owner->flags & 0x4000) ? owner->transformMode : 0);
        effectResolvePrimColor(&red, &green, &blue, &alpha, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x100) ? owner->colorMode : 3);
        effectResolveEnvColor(&red2, &green2, &blue2, &alpha2, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x200) ? owner->alphaMode : 4);
        geometry = 0;
        if (savedFlags & 0x10) {
            geometry = 0x200;
        }
        if (savedFlags & 0x20) {
            geometry |= 0x400;
        }
        gdl = effectGfxSetGeometryMode(gdl, ((owner->flags & 0x400) ? 0x20000 : 0) | geometry | 1, 0x600);
        if (owner->texture != 255) {
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)&effectTextureDescriptors[owner->texture],
                                     owner->frame, 2, 0, 0, owner->texture, 0, 0,
                                     &changed, (owner->flags & 0x20000) ? 0x3E : 3);
        }
        gdl = effectGfxSetEnvColor(gdl, red2, green2, blue2, alpha2, &changed);
        gdl = effectGfxSetPrimColor(gdl, 0, 0, red, green, blue, alpha, &changed);
        gdl = effectGfxSetCombine(gdl, combineMode, &changed);
        blendMode = renderModePresets[renderMode];
        gdl = effectGfxSetOtherMode(gdl, ((owner->texture == 255) ? 0 : textureLutMode) | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                           blendMode[0] | blendMode[1], &changed);
        gSPVertex(gdl++, owner->vertices, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}

extern void (*effectEmbeddedQuadMessageHook)(s32, s32, u8);

void effectEmbeddedQuadHandleMessage(s32 effect, s32 message, u8 event) {
    effectEmbeddedQuadMessageHook(effect, message, event);
}
void func_1513CFD0(s32 effect, s32 message, s32 event) {
}
extern s32 (*effectUpdateCallbacksA[])(void *);
extern s32 (*effectUpdateCallbacksB[])(void *);
extern s32 (*effectExpireCallbacks2[])(void *);

void effectGeneratedQuadUpdate(void *effect) {
    s32 flags;
    s8 expired;
    s32 lifetime, speed, boundary;
    u8 width;
    u8 callback;

    if (*(s32 *)((u8 *)effect + 0x10) & 1) {
        expired = 0;
        if (*(s32 *)((u8 *)effect + 0x58) & 1) {
            *(s16 *)((u8 *)effect + 0x1C) -= frameTicks;
            if (*(s16 *)((u8 *)effect + 0x1C) < 0) expired = 1;
        }
        callback = *((u8 *)effect + 0x70);
        if (callback != 0) {
            if (effectUpdateCallbacksA[callback](effect) == 0) expired = 1;
        }
        callback = *((u8 *)effect + 0x71);
        if (callback != 0) {
            if (effectUpdateCallbacksB[callback](effect) == 0) expired = 1;
        }
        flags = *(s32 *)((u8 *)effect + 0x58);
        if ((flags & 0x08000000) && expired == 0) {
            lifetime = *(s16 *)((u8 *)effect + 0x1C);
            if (lifetime < *(s16 *)((u8 *)effect + 0x6C)) {
                if (lifetime * *(s16 *)((u8 *)effect + 0x6E) < *((u8 *)effect + 0x5C)) {
                    *((u8 *)effect + 0x5C) = lifetime * *(s16 *)((u8 *)effect + 0x6E);
                    flags = *(u32 *)((u8 *)effect + 0x58);
                }
            }
        }
        if ((flags & 0x10000000) && expired == 0) {
            lifetime = *(s16 *)((u8 *)effect + 0x1C);
            if (lifetime < *(s16 *)((u8 *)effect + 0x6C)) {
                if (lifetime * *(s16 *)((u8 *)effect + 0x6E) < *((u8 *)effect + 0x5C)) {
                    *((u8 *)effect + 0x2B) = lifetime * *(s16 *)((u8 *)effect + 0x6E);
                }
            }
        }
        if (expired == 0) {
            speed = *(s32 *)((u8 *)effect + 0x24);
            if (speed != 0) {
                width = D_80090B64[*((u8 *)effect + 0x18) * 12];
                boundary = (width << 16) - 1;
                *(s32 *)((u8 *)effect + 0x20) += speed * frameTicks;
                if (boundary < *(s32 *)((u8 *)effect + 0x20)) {
                    if (*(s32 *)((u8 *)effect + 0x58) & 0x800) expired = 1;
                    else if (*(s32 *)((u8 *)effect + 0x58) & 0x400) {
                        *(s32 *)((u8 *)effect + 0x20) = boundary - *(s32 *)((u8 *)effect + 0x20) % boundary;
                        *(s32 *)((u8 *)effect + 0x24) = -speed;
                    } else {
                        do {
                            *(s32 *)((u8 *)effect + 0x20) -= boundary;
                        } while (boundary < *(s32 *)((u8 *)effect + 0x20));
                    }
                } else if (*(s32 *)((u8 *)effect + 0x20) < 0) {
                    if (*(s32 *)((u8 *)effect + 0x58) & 0x1000) expired = 1;
                    else if (*(s32 *)((u8 *)effect + 0x58) & 0x400) {
                        *(s32 *)((u8 *)effect + 0x20) = -*(s32 *)((u8 *)effect + 0x20) % boundary;
                        *(s32 *)((u8 *)effect + 0x24) = -speed;
                    } else {
                        do {
                            *(s32 *)((u8 *)effect + 0x20) += boundary;
                        } while (*(s32 *)((u8 *)effect + 0x20) < 0);
                    }
                }
            }
        }
        if (expired != 0) {
            callback = *((u8 *)effect + 0x72);
            if (callback != 0) {
                if (effectExpireCallbacks2[callback](effect) != 0) expired = 0;
            }
        }
        if (expired != 0) effectNodeDestroy(effect);
    }
}
typedef struct Game169510Effect {
    u8 pad0[0x10];
    s32 active;
    s32 state;
    u8 descriptor[0x58];
    u8 type;
    u8 variant;
    u8 flag72;
    u8 flag73;
    u8 flag74;
    u8 pad75[3];
    f32 scale;
    u8 pad7C[0x14];
    s32 field90;
    u8 flag94;
    u8 flag95;
    u8 pad96[2];
    s32 field98;
    s32 resource;
    u8 flagA0;
    u8 padA1[3];
    s32 resources[4];
    void *resourceState;
    s32 fieldB8;
    u8 padBC[4];
    u8 transform[0x40];
    u8 data[0x10];
} Game169510Effect;

void func_100226F0(void *, s32);
extern f32 D_800A5184;

void *effectQuadCreate(s32 descriptor, s32 vertexColors, u8 updateCallback, u8 updateCallback2, u8 expireCallback,
    u8 arg5, u8 flipFlags, s32 arg7, s32 arg8, s32 payloadSize, u8 arg10, s32 arg11) {
    Game169510Effect *effect;
    u8 *cursor;
    s32 index;
    s32 kind;
    s32 flags;
    s32 count;
    void *allocation;

    flags = *(s32 *)(descriptor + 0x40);
    if (flags & 0x800000) {
        kind = 0x56;
    } else if (flags & 0x02000000) {
        kind = 0x49;
    } else {
        kind = 0x1C;
    }
    if (flags & 0x80000000) {
        count = 2;
    } else {
        count = 1;
    }
    allocation = func_15167A68(kind, arg11, payloadSize + 0x110, 1, arg10, count);
    effect = allocation;
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect->descriptor, (void *)descriptor, 0x58);
    effect->type = updateCallback;
    effect->variant = updateCallback2;
    effect->flag72 = expireCallback;
    effect->flag73 = arg5;
    effect->flag74 = 0;
    func_100226F0(effect->data, 0x10);
    cursor = effect->transform;
    effectQuadSetTexCoords(cursor, effect->descriptor[0], flipFlags);
    effectQuadSetVertexColors(cursor, (void *)vertexColors);
    effect->active = 1;
    effect->state = 0;
    effect->scale = D_800A5184;
    effect->field98 = 0;
    effect->flag95 = 0;
    effect->flag94 = 0;
    effect->field90 = 0;
    effect->resource = arg7;
    effect->fieldB8 = arg8;
    effect->flagA0 = 0;
    index = 0;
    cursor = (u8 *)effect;
    do {
        index++;
        cursor += 4;
        *(s32 *)(cursor + 0xA0) = 0;
    } while (index < 4);
    effect->resourceState = 0;
    if (arg7 != 0) {
        index = 0;
        cursor = (u8 *)effect;
        if (maxPlayerIndex >= 0) {
            do {
                *(s32 *)(cursor + 0xA4) = effectAttachmentViewBufferCreate(arg7);
                index++;
                cursor += 4;
            } while (maxPlayerIndex >= index);
        }
        effect->resourceState = effectAttachmentSharedCreate();
    }
    return effect;
}

void *func_1513D4B8(s32 descriptor, s32 vertexColors, u8 updateCallback, u8 updateCallback2, u8 expireCallback, u8 arg5, u8 flipFlags, s32 payloadSize, u8 arg8, s32 arg9) {
    return effectQuadCreate(descriptor, vertexColors, updateCallback, updateCallback2, expireCallback, arg5, flipFlags, 0, 0, payloadSize, arg8, arg9);
}

void *effectQuadCreateDefaultColors(void *descriptor, u8 updateCallback, u8 updateCallback2, u8 expireCallback, u8 arg4, u8 flipFlags, s32 payloadSize, u8 arg7, s32 arg8) {
    return effectQuadCreate((s32)descriptor, (s32)&defaultVertexColors, updateCallback, updateCallback2, expireCallback, arg4, flipFlags,
                  0, 0, payloadSize, arg7, arg8);
}
s32 func_1513D6FC(void *, s16, f32, f32, s32, s32, s32);

void *func_1513D594(s32 descriptor, s32 vertexColors, u8 updateCallback, u8 updateCallback2, u8 expireCallback,
                    u8 flipFlags, s16 arg6, f32 arg7, f32 arg8, s32 arg9,
                    s32 arg10, s32 arg11, s32 arg12, u8 arg13, s32 payloadSize,
                    u8 arg15, s32 arg16) {
    void *effect;

    if (vertexColors == 0) {
        vertexColors = (s32)&defaultVertexColors;
    }
    effect = effectQuadCreate(descriptor, vertexColors, updateCallback, updateCallback2, expireCallback, 0xC, flipFlags,
                            arg11, arg12, payloadSize + 0x18, arg15, arg16);
    if ((effect != 0) &&
        (func_1513D6FC((u8 *)effect + 0x110, arg6, arg7, arg8,
                       arg9, arg10, arg13) == 0)) {
        effectNodeDestroy((void *)effect);
        return 0;
    }
    return (void *)effect;
}
void *func_1513D668(s32 descriptor, s32 vertexColors, u8 updateCallback, u8 updateCallback2, u8 expireCallback, u8 flipFlags, s16 arg6, f32 arg7, f32 arg8, s32 arg9, s32 arg10, u8 arg11, s32 payloadSize, u8 arg13, s32 arg14) {
    return func_1513D594(descriptor, vertexColors, updateCallback, updateCallback2, (s32)expireCallback, (s32)flipFlags, (s32)arg6,
                         arg7, arg8, arg9, arg10, 0, 0, (s32)arg11, payloadSize, (s32)arg13, arg14);
}
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
s32 func_1510E388(s16 **, s16 (*)[3], f32 *, f32 *);
s32 triangleGetBasis(void *, void *, void *, void *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

s32 func_1513D6FC(void *arg0, s16 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 slopeX;
    f32 slopeZ;
    f32 sinA;
    f32 cosA;
    f32 ax;
    f32 x = arg3;
    f32 az;
    f32 z;
    f32 zy;
    f32 pad94[2];
    f32 zs;
    f32 xy;
    f32 xs;
    f32 zy2;
    f32 pad80;
    f32 s;
    f32 c;
    Vec3f right;
    Vec3f forward;
    Vec3f up;
    f32 length;
    f32 inverse;

    if ((u8)arg6 != 0) {
        f32 *out = arg0;

        sinA = byteAngleSin(arg1 - 0x40);
        cosA = byteAngleSin(arg1);
        ax = arg2 * cosA;
        az = arg3 * cosA;
        if (func_1510E388((s16 **)arg4, (s16 (*)[3])arg5, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        z = az; // FAKE: copy of az into the working z after the func_1510E388 call; z keeps f14 and x f16 (using az directly swaps them)
        zy = z * slopeZ;
        zs = fabsf(z) / sqrtf(z * z + zy * zy); // FAKE: dead; the z arm reuses its |z| and length as uopt PRE temps, and cfe's fabsf temp numbers before the x arm
        x *= sinA;
        if (x) {
            xy = x * slopeX;
            xs = fabsf(x) / sqrtf(x * x + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z) {
            zy2 = zy;
            zs = fabsf(z) / sqrtf(z * z + zy * zy);
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[0] = xs * x;
        out[1] = xs * xy + zs * zy2 + 0.5f;
        out[2] = zs * z;
        z = -(arg2 * sinA);
        zy = z * slopeZ;
        zs = fabsf(z) / sqrtf(z * z + zy * zy); // FAKE: dead; the z arm reuses its |z| and length as uopt PRE temps, and cfe's fabsf temp numbers before the x arm
        if (ax) {
            xy = ax * slopeX;
            xs = fabsf(ax) / sqrtf(ax * ax + xy * xy);
        } else {
            xy = 0.0f;
            xs = 0.0f;
        }
        if (z) {
            zy2 = zy;
            zs = fabsf(z) / sqrtf(z * z + zy * zy);
        } else {
            zs = 0.0f;
            zy2 = 0.0f;
        }
        out[3] = xs * ax;
        out[4] = xs * xy + zs * zy2 + 0.5f;
        out[5] = zs * z;
    } else {
        f32 *out = arg0;

        s = byteAngleSin(arg1 - 0x40);
        c = byteAngleSin(arg1);
        if (triangleGetBasis((void *)arg5, &right, &forward, &up) == 0) {
            return 0;
        }
        if (vec3Normalize(&right.x, &right.x, &length, &inverse) == 0) {
            return 0;
        }
        if (vec3Normalize(&forward.x, &forward.x, &length, &inverse) == 0) {
            return 0;
        }
        {
            f32 widthCos = arg2 * c;
            f32 widthSin = arg2 * s;
            f32 heightSin = -arg3 * s;

            out[0] = widthCos * right.x + widthSin * forward.x;
            out[1] = widthCos * right.y + widthSin * forward.y;
            out[2] = widthCos * right.z + widthSin * forward.z;
            out[3] = heightSin * right.x + arg3 * c * forward.x;
            out[4] = heightSin * right.y + arg3 * c * forward.y;
            out[5] = heightSin * right.z + arg3 * c * forward.z;
        }
        return 1;
    }
    return 1;
}
typedef struct R169510Motion {
    u8 pad0[8];
    f32 velocity[3];
    f32 spin[3];
    f32 growth[3];
    f32 gravity;
} R169510Motion;

typedef struct R169510Quad {
    u8 pad0[0x10];
    s32 active;
    u8 pad14[4];
    u8 texture;
    u8 pad19;
    u16 modes;
    u8 pad1C[4];
    s32 frame;
    u8 pad24[4];
    u8 red;
    u8 green;
    u8 blue;
    u8 intensity;
    u8 pad2C[8];
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 alpha;
    u8 blend;
    u8 colorMode;
    u8 alphaMode;
    s16 *viewports;
    u8 viewportMask;
    u8 pad65[3];
    s32 transformMode;
    u8 pad6C[7];
    u8 vertexSource;
    u8 pad74[0x28];
    u8 transform[0x64];
    s32 buffers[4];
    R169510Motion motion;
} R169510Quad;

extern void *(*quadVertexGenerators[])(R169510Quad *, s16);

Gfx *effectDrawGeneratedQuad(Gfx *gdl, R169510Quad *owner, s16 viewport) {
    s32 mode;
    u8 changed;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    u8 renderMode;
    u8 combineMode;
    s16 savedFlags;
    s32 geometry;
    void *vertices;
    s32 renderFlags;

    if (owner->active & 1) {
        changed = 1;
        if ((owner->flags & 8) && !(owner->viewportMask & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        renderMode = owner->modes & 0xFF;
        combineMode = (owner->modes & 0xFF00) >> 8;
        savedFlags = owner->flags & 0xC000;
        if ((owner->flags & 0x01000000) && owner->viewports != NULL &&
            !(owner->viewports[1] & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        vertices = quadVertexGenerators[owner->vertexSource](owner, viewport);
        if (vertices == NULL) {
            if (owner->buffers[viewport] != 0) {
                func_100043B4((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        gdl = (Gfx *)func_151462C8((s32)gdl, owner->transform, 0, 0, 0,
                                  viewport, owner->position, 2, (owner->flags & 0x04000000) ? owner->transformMode : 0);
        effectResolvePrimColor(&red, &green, &blue, &alpha, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x40000) ? owner->colorMode : 4);
        effectResolveEnvColor(&red2, &green2, &blue2, &alpha2, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x80000) ? owner->alphaMode : 5);
        geometry = 0;
        if (savedFlags & 0x4000) {
            geometry = 0x200;
        }
        if (savedFlags & 0x8000) {
            geometry |= 0x400;
        }
        if (owner->flags & 0x100000) {
            geometry |= 0x20000;
        }
        gdl = effectGfxSetGeometryMode(gdl, geometry | 1, 0x600);
        if (owner->texture != 255) {
            gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)&effectTextureDescriptors[owner->texture],
                                     owner->frame, (owner->flags & 0x200000) ? 0 : 2, 0, 0, owner->texture, 0, 0,
                                     &changed, (owner->flags & 0x40000000) ? 0x3E : 3);
        textured:; // FAKE: no-code label block keeps gdl's post-call reload (lw a0,0x90(sp)) out of as1's store forwarding
        }
        gdl = effectGfxSetEnvColor(gdl, red2, green2, blue2, alpha2, &changed);
        gdl = effectGfxSetPrimColor(gdl, 0xF2, 0, red, green, blue, alpha, &changed);
        gdl = effectGfxSetCombine(gdl, combineMode, &changed);
        mode = (owner->flags & 0x20000000) ? 0x100000 : 0;
        renderFlags = mode | 0x80000;
        gdl = effectGfxSetOtherMode(gdl, ((owner->texture == 255) ? 0 : textureLutMode) | renderFlags | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[renderMode][0] | renderModePresets[renderMode][1], &changed);
        gSPVertex(gdl++, vertices, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 0, 2, 3, 0);
    }
    return gdl;
}
extern void (*effectGeneratedQuadMessageHooks[])(void *, s32, u8);

void effectGeneratedQuadHandleMessage(void *effect, s32 message, u8 event) {
    s32 index;

    if (!(*(s32 *)((u8 *)effect + 0x58) & 0x400000)) {
        index = 0;
    } else {
        switch (*(u8 *)((u8 *)effect + 0x19)) {
        case 12:
            index = 10;
            break;
        case 11:
            index = 9;
            break;
        case 0:
        case 2:
            index = 0;
            break;
        case 1:
            index = 1;
            break;
        case 5:
            index = 2;
            break;
        case 6:
            index = 3;
            break;
        case 3:
            index = 4;
            break;
        case 7:
            index = 5;
            break;
        case 8:
            index = 6;
            break;
        case 9:
            index = 7;
            break;
        case 4:
            index = 8;
            break;
        default:
            index = 0;
            break;
        }
    }
    effectGeneratedQuadMessageHooks[index](effect, message, event);
}
void func_1513E070(s32 effect, s32 message, s32 event) {
}

void effectGeneratedQuadHandleOwnerMessage(void *effect, void *message, u8 event) {
    u8 *state;

    state = (u8 *)effect + 0x110;
    if (event == 0x1A) {
        if ((*(s32 *)message == *(s32 *)state) ||
            (*(u8 *)((u8 *)message + 4) == *(u8 *)(state + 4))) {
            effectNodeDestroy(effect);
        }
        return;
    }
    if (event != 0x2D) {
        return;
    }
    if (*(s32 *)message == *(s32 *)state) {
        *(s32 *)state = *(s32 *)((u8 *)message + 4);
        *(u8 *)(state + 4) = *(u8 *)((u8 *)message + 9);
    } else if (*(s32 *)((u8 *)message + 4) == *(s32 *)state) {
        *(s32 *)state = *(s32 *)message;
        *(u8 *)(state + 4) = *(u8 *)((u8 *)message + 8);
    }
}
void func_1513E134(void) {
}
/* Call context: byteAngleSin: unique active project prototype */

void *effectSetQuadVertices(void *effect, f32 x, f32 y, f32 z, f32 width, f32 depth, u8 angle) {
    f32 sine;
    f32 cosine;
    f32 widthSin, depthCos, depthSin, widthCos;
    Vtx *vtx;

    cosine = byteAngleSin(angle - 0x40);
    sine = byteAngleSin(angle);
    vtx = (Vtx *)((Game169510DrawOwner *)effect)->vertices;
    widthSin = width * sine;
    widthCos = width * cosine;
    depthCos = depth * cosine;
    depthSin = depth * sine;
    vtx[0].v.ob[0] = x + widthSin - depthCos;
    vtx[0].v.ob[1] = y;
    vtx[0].v.ob[2] = z + depthSin + widthCos;
    vtx[1].v.ob[0] = x - widthSin - depthCos;
    vtx[1].v.ob[1] = y;
    vtx[1].v.ob[2] = z + depthSin - widthCos;
    vtx[2].v.ob[0] = x - widthSin + depthCos;
    vtx[2].v.ob[1] = y;
    vtx[2].v.ob[2] = z - depthSin - widthCos;
    vtx[3].v.ob[0] = x + widthSin + depthCos;
    vtx[3].v.ob[1] = y;
    vtx[3].v.ob[2] = z - depthSin + widthCos;
}
void func_1513E2A4(void) {

}
#pragma GLOBAL_ASM("asm/nonmatchings/game_169510/func_1513E2AC.s")
extern f32 frameDelta;

s32 effectIntegrateMotion(R169510Quad *quad) {
    R169510Motion *motion;

    motion = &quad->motion;
    if (quad->flags & 0x20) {
        motion->velocity[1] += motion->gravity * frameDelta;
    }
    if (quad->flags & 0x40) {
        quad->position[0] += motion->velocity[0] * frameDelta;
        quad->position[1] += motion->velocity[1] * frameDelta;
        quad->position[2] += motion->velocity[2] * frameDelta;
    }
    if (quad->flags & 0x80) {
        quad->rotation[0] += motion->spin[0] * frameDelta;
        quad->rotation[1] += motion->spin[1] * frameDelta;
        quad->rotation[2] += motion->spin[2] * frameDelta;
    }
    if (quad->flags & 0x100) {
        quad->scale[0] += motion->growth[0] * frameDelta;
        quad->scale[1] += motion->growth[1] * frameDelta;
        quad->scale[2] += motion->growth[2] * frameDelta;
    }
    quad->blend = 0xFF;
    return 1;
}
typedef struct Game169510ScaledOwner {
    u8 unknown0[0x2C];
    f32 width, height;
    f32 x, y, z;
    f32 rx, ry, rz;
    f32 sx, sy, sz;
    u8 unknown58[0x68];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game169510ScaledOwner;

typedef struct Game169510ScaledVertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game169510ScaledVertex;

void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
void func_150A8050(void *, f32, f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void *effectQuadVerticesRotatedScaled(Game169510ScaledOwner *owner, s16 viewport) {
    f32 matrix[4][4];
    s16 index;
    Game169510ScaledVertex *vertices;
    void *result;
    f32 coords[4][3];

    {
        u8 fresh;

        doubleBufferAcquire(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                func_10022EC0(owner->buffers[viewport], owner->templateData, 0x40);
                func_10022EC0(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = owner->width;
    coords[0][1] = owner->height;
    coords[1][0] = -owner->width;
    coords[1][1] = owner->height;
    coords[2][0] = -owner->width;
    coords[2][1] = -owner->height;
    coords[3][0] = owner->width;
    coords[3][1] = -owner->height;
    func_150A8050(matrix, owner->rx, owner->ry, owner->rz);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    matrix[0][0] *= owner->sx;
    matrix[0][1] *= owner->sx;
    matrix[0][2] *= owner->sx;
    matrix[1][0] *= owner->sy;
    matrix[1][1] *= owner->sy;
    matrix[1][2] *= owner->sy;
    matrix[2][0] *= owner->sz;
    matrix[2][1] *= owner->sz;
    matrix[2][2] *= owner->sz;
    for (index = 0; index < 4; index++) {
        f32 *point = coords[index];
        matrixTransformPoint(matrix, point[0], point[1], 0.0f, &point[0], &point[1], &point[2]);
        vertices->x = (s32)point[0];
        vertices->y = (s32)point[1];
        vertices->z = (s32)point[2];
        vertices->flag = 0;
        vertices++;
    }
    return result;
}

extern f32 cameraAngleSine[], cameraAngleCosine[];

void *effectQuadVerticesYawBillboard(Game169510ScaledOwner *owner, u8 flip, s16 viewport) {
    Game169510ScaledVertex *vertices;
    Game169510ScaledVertex *result;
    s16 coords[4][3];
    f32 heightDelta, heightScale, directionZ, directionX;
    u8 fresh;

    doubleBufferAcquire(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[viewport], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return 0;
    }
    directionZ = cameraAngleSine[viewport] * owner->width;
    directionX = cameraAngleCosine[viewport] * owner->width;
    heightScale = owner->sy * owner->height;
    heightDelta = owner->height - heightScale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    coords[3][0] = coords[0][0] = owner->x + directionX;
    coords[1][1] = coords[0][1] = owner->y - heightScale;
    coords[3][2] = coords[0][2] = owner->z - directionZ;
    coords[2][0] = coords[1][0] = owner->x - directionX;
    coords[3][1] = coords[2][1] = owner->y + heightDelta;
    coords[2][2] = coords[1][2] = owner->z + directionZ;
    if (flip) {
        vertices[0].x = coords[1][0];
        vertices[0].y = coords[1][1];
        vertices[0].z = coords[1][2];
        vertices[1].x = coords[2][0];
        vertices[1].y = coords[2][1];
        vertices[1].z = coords[2][2];
        vertices[2].x = coords[3][0];
        vertices[2].y = coords[3][1];
        vertices[2].z = coords[3][2];
        vertices[3].x = coords[0][0];
        vertices[3].y = coords[0][1];
        vertices[3].z = coords[0][2];
    } else {
        vertices[0].x = coords[0][0];
        vertices[0].y = coords[0][1];
        vertices[0].z = coords[0][2];
        vertices[1].x = coords[1][0];
        vertices[1].y = coords[1][1];
        vertices[1].z = coords[1][2];
        vertices[2].x = coords[2][0];
        vertices[2].y = coords[2][1];
        vertices[2].z = coords[2][2];
        vertices[3].x = coords[3][0];
        vertices[3].y = coords[3][1];
        vertices[3].z = coords[3][2];
    }
    return result;
}

void effectQuadVerticesYawBillboardNormal(void *owner, s16 viewport) {
    effectQuadVerticesYawBillboard(owner, 0, viewport);
}
void *effectQuadVerticesYawBillboardFlipped(void *owner, s16 viewport) {
    return effectQuadVerticesYawBillboard(owner, 1, viewport);
}
void *effectQuadVerticesRotated(Game169510ScaledOwner *owner, s16 viewport) {
    Game169510ScaledVertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 corners[4][2];
    f32 points[4][3];
    u8 fresh;

    doubleBufferAcquire(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[viewport], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return 0;
    }
    func_150A8050(matrix, owner->rx, owner->ry, owner->rz);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    corners[0][0] = owner->width;
    corners[0][1] = owner->height;
    corners[1][0] = -owner->width;
    corners[1][1] = owner->height;
    corners[2][0] = -owner->width;
    corners[2][1] = -owner->height;
    corners[3][0] = owner->width;
    corners[3][1] = -owner->height;
    matrixTransformPoint(matrix, corners[0][0], corners[0][1], 0.0f, &points[0][0], &points[0][1], &points[0][2]);
    matrixTransformPoint(matrix, corners[1][0], corners[1][1], 0.0f, &points[1][0], &points[1][1], &points[1][2]);
    matrixTransformPoint(matrix, corners[2][0], corners[2][1], 0.0f, &points[2][0], &points[2][1], &points[2][2]);
    matrixTransformPoint(matrix, corners[3][0], corners[3][1], 0.0f, &points[3][0], &points[3][1], &points[3][2]);
    vertices->x = (s32)points[0][0];
    vertices->y = (s32)points[0][1];
    vertices->z = (s32)points[0][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[1][0];
    vertices->y = (s32)points[1][1];
    vertices->z = (s32)points[1][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[2][0];
    vertices->y = (s32)points[2][1];
    vertices->z = (s32)points[2][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[3][0];
    vertices->y = (s32)points[3][1];
    vertices->z = (s32)points[3][2];
    vertices->flag = 0;
    return result;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern f32 D_800A51BC, D_800A51C0;
extern f32 frameDeltaInverse;

void *effectQuadVerticesYawBillboardBanked(Game169510ScaledOwner *owner, s16 arg1) {
    Game169510ScaledVertex *vertices;
    void *result;
    f32 directionZ, directionX;
    f32 lower, upper;
    f32 sine, cosine;
    f32 lateralSpeed, widthCosine, widthSine;
    f32 upperSine, upperCosine, lowerSine, lowerCosine;
    f32 offset, angle;
    u8 fresh;

    doubleBufferAcquire(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[arg1], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    directionZ = cameraAngleSine[arg1];
    directionX = cameraAngleCosine[arg1];
    lower = -(owner->sy * owner->height);
    upper = owner->height + lower;
    lateralSpeed = ((owner->rx - owner->x) * directionX -
                    directionZ * (owner->rz - owner->z)) * frameDeltaInverse;
    cosine = -1.0f;
    if (lateralSpeed < 0.0f) {
        cosine = 1.0f;
        lateralSpeed = -lateralSpeed;
    }
    angle = sqrtf(lateralSpeed) * owner->sx;
    if (D_800A51BC < angle) {
        angle = D_800A51C0;
    }
    angle *= cosine;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCosine = owner->width * cosine;
    widthSine = owner->width * sine;
    upperSine = upper * sine;
    upperCosine = upper * cosine;
    lowerSine = lower * sine;
    lowerCosine = lower * cosine;
    offset = widthCosine - lowerSine;
    vertices[0].x = (s32)(owner->x + offset * directionX);
    vertices[0].y = (s32)(owner->y + lowerCosine + widthSine);
    vertices[0].z = (s32)(owner->z - offset * directionZ);
    vertices[0].flag = 0;
    offset = -(widthCosine + lowerSine);
    vertices[1].x = (s32)(owner->x + offset * directionX);
    vertices[1].y = (s32)((owner->y + lowerCosine) - widthSine);
    vertices[1].z = (s32)(owner->z - offset * directionZ);
    vertices[1].flag = 0;
    offset = -(widthCosine + upperSine);
    vertices[2].x = (s32)(owner->x + offset * directionX);
    vertices[2].y = (s32)((owner->y + upperCosine) - widthSine);
    vertices[2].z = (s32)(owner->z - offset * directionZ);
    vertices[2].flag = 0;
    offset = widthCosine - upperSine;
    vertices[3].x = (s32)(owner->x + offset * directionX);
    vertices[3].y = (s32)(owner->y + upperCosine + widthSine);
    vertices[3].z = (s32)(owner->z - offset * directionZ);
    vertices[3].flag = 0;
    return result;
}

s32 effectQuadVerticesFromAxes(s32, s32, s32, s16);

void effectQuadVerticesFromPayloadAxes(s32 effectAddr, s16 viewport) {
    effectQuadVerticesFromAxes(effectAddr, effectAddr + 0x110, effectAddr + 0x11C, viewport);
}
s16 effectGfxCombineKey(u8, s32);
extern u8 combineModeTable[];
extern s16 effectCachedCombineKey;


Gfx *effectGfxSetCombine(Gfx *gdl, u8 combineMode, u8 *syncFlag) {
    s32 combineKey;
    u8 *combine;

    combineKey = effectGfxCombineKey(combineMode, 0);
    if (combineKey != effectCachedCombineKey) {
        if (*syncFlag == 1) {
            gDPPipeSync(gdl++);
            *syncFlag = 0;
        }
        combine = &combineModeTable[combineMode * 16];
        gDPSetCombine(gdl++,
            GCCc0w0(combine[0], combine[2], combine[4], combine[6]) | GCCc1w0(combine[8], combine[10]),
            GCCc0w1(combine[1], combine[3], combine[5], combine[7]) | GCCc1w1(combine[9], combine[12], combine[14], combine[11], combine[13], combine[15]));
        effectCachedCombineKey = combineKey;
    }
    return gdl;
}
void effectGeneratedQuadSetCallbacks(void *effect, u8 updateCallback, u8 updateCallback2, u8 expireCallback, u8 arg4) {
    *(s8 *)((u8 *)effect + 0x70) = updateCallback;
    *(s8 *)((u8 *)effect + 0x71) = updateCallback2;
    *(s8 *)((u8 *)effect + 0x72) = expireCallback;
    *(u8 *)((u8 *)effect + 0x73) = arg4;
}
void effectEmbeddedQuadSetCallbacks(void *effect, u8 updateCallback, u8 expireCallback) {
    *(u8 *)((u8 *)effect + 0x80) = updateCallback;
    *(u8 *)((u8 *)effect + 0x81) = expireCallback;
}

s32 effectQuadGrowSize(void *effect) {
    f32 rate;

    rate = *(f32 *)((u8 *)effect + 0x128);
    *(f32 *)((u8 *)effect + 0x2C) = (f32) (*(f32 *)((u8 *)effect + 0x2C) + (rate * frameDelta));
    *(f32 *)((u8 *)effect + 0x30) = (f32) (*(f32 *)((u8 *)effect + 0x30) + (rate * frameDelta));
    return 1;
}

typedef struct Game169510Velocity {
    f32 x, y, z;
    f32 gravity;
    f32 damping;
    f32 rx, ry, rz;
} Game169510Velocity;

s32 effectQuadIntegrateDampedMotion(Game169510ScaledOwner *owner) {
    Game169510Velocity *velocity;
    Vec3f previous;
    u32 ticks;

    velocity = (Game169510Velocity *)((u8 *)owner + 0x110);
    previous = *(Vec3f *)velocity;
    for (ticks = (u32)frameTicks; ticks != 0; ticks--) {
        velocity->x *= velocity->damping;
        velocity->y *= velocity->damping;
        velocity->z *= velocity->damping;
    }
    {
        f32 dx;
        f32 dy;
        f32 dz;

        velocity->y += velocity->gravity * frameDelta;
        dx = (velocity->x - previous.x) * frameDeltaInverse;
        dy = (velocity->y - previous.y) * frameDeltaInverse;
        dz = (velocity->z - previous.z) * frameDeltaInverse;
        owner->x += (previous.x + ((0.5f * dx) * frameDelta)) * frameDelta;
        owner->y += (previous.y + ((0.5f * dy) * frameDelta)) * frameDelta;
        owner->z += (previous.z + ((0.5f * dz) * frameDelta)) * frameDelta;
    }
    owner->rx += velocity->rx * frameDelta;
    owner->ry += velocity->ry * frameDelta;
    owner->rz += velocity->rz * frameDelta;
    return 1;
}

extern void *func_1513FAB4(void *arg0, s32 arg1, f32 *arg2, s16 arg3);

void func_1513FA2C(void *owner, s16 viewport) {
    f32 scale[2];

    scale[0] = 1.0f;
    scale[1] = 1.0f;
    func_1513FAB4(owner, 0, scale, viewport);
}
void func_1513FA70(void *owner, s16 viewport) {
    f32 scale[2];

    scale[0] = 1.0f;
    scale[1] = 1.0f;
    func_1513FAB4(owner, 1, scale, viewport);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_169510/func_1513FAB4.s")
void effectQuadSetTexCoords(void *vertices, u8 texture, u8 flipFlags) {
    typedef struct {
        s16 ob[3];
        u16 flag;
        s16 tc[2];
        u8 cn[4];
    } LocalVtx_t;
    typedef struct {
        LocalVtx_t v;
    } LocalVtx;
    Game169510TextureInfo *info;
    s32 coord;
    u16 w;
    u16 h;

    if (texture == 0xFF) {
        return;
    }
    info = &effectTextureDescriptors[texture];
    w = info->width - 1;
    h = info->height - 1;
    coord = (flipFlags & 1) ? (w << 6) : 0;
    ((LocalVtx *)vertices)[3].v.tc[0] = coord;
    ((LocalVtx *)vertices)[0].v.tc[0] = coord;
    coord = (flipFlags & 1) ? 0 : (w << 6);
    ((LocalVtx *)vertices)[2].v.tc[0] = coord;
    ((LocalVtx *)vertices)[1].v.tc[0] = coord;
    coord = (flipFlags & 2) ? (h << 6) : 0;
    ((LocalVtx *)vertices)[1].v.tc[1] = coord;
    ((LocalVtx *)vertices)[0].v.tc[1] = coord;
    coord = (flipFlags & 2) ? 0 : (h << 6);
    ((LocalVtx *)vertices)[3].v.tc[1] = coord;
    ((LocalVtx *)vertices)[2].v.tc[1] = coord;
}
void effectQuadSetVertexColors(void *vertices, void *colors) {
    *(u16 *)((u8 *)vertices + 6) = *(u16 *)((u8 *)colors + 8);
    vertices = (u8 *)vertices + 0x30;
    colors = (u8 *)colors + 0x1E;
    *(s8 *)((u8 *)vertices + -0x24) = (s8) *(s16 *)((u8 *)colors + -0x1E);
    *(s8 *)((u8 *)vertices + -0x23) = (s8) *(s16 *)((u8 *)colors + -0x1C);
    *(s8 *)((u8 *)vertices + -0x22) = (s8) *(s16 *)((u8 *)colors + -0x1A);
    *(s8 *)((u8 *)vertices + -0x21) = (s8) *(s16 *)((u8 *)colors + -0x18);
    *(u16 *)((u8 *)vertices + -0x2A) = 0U;
    *(u16 *)((u8 *)vertices + -0x1A) = (u16) *(u16 *)((u8 *)colors + -0xC);
    *(s8 *)((u8 *)vertices + -0x14) = (s8) *(s16 *)((u8 *)colors + -0x14);
    *(s8 *)((u8 *)vertices + -0x13) = (s8) *(s16 *)((u8 *)colors + -0x12);
    *(s8 *)((u8 *)vertices + -0x12) = (s8) *(s16 *)((u8 *)colors + -0x10);
    *(s8 *)((u8 *)vertices + -0x11) = (s8) *(s16 *)((u8 *)colors + -0xE);
    *(u16 *)((u8 *)vertices + -0x1A) = 0U;
    *(u16 *)((u8 *)vertices + -0xA) = (u16) *(u16 *)((u8 *)colors + -2);
    *(s8 *)((u8 *)vertices + -4) = (s8) *(s16 *)((u8 *)colors + -0xA);
    *(s8 *)((u8 *)vertices + -3) = (s8) *(s16 *)((u8 *)colors + -8);
    *(s8 *)((u8 *)vertices + -2) = (s8) *(s16 *)((u8 *)colors + -6);
    *(s8 *)((u8 *)vertices + -1) = (s8) *(s16 *)((u8 *)colors + -4);
    *(u16 *)((u8 *)vertices + -0xA) = 0U;
    *(u16 *)((u8 *)vertices + 6) = (u16) *(u16 *)((u8 *)colors + 8);
    *(s8 *)((u8 *)vertices + 0xC) = (s8) *(s16 *)colors;
    *(s8 *)((u8 *)vertices + 0xD) = (s8) *(s16 *)((u8 *)colors + 2);
    *(s8 *)((u8 *)vertices + 0xE) = (s8) *(s16 *)((u8 *)colors + 4);
    *(s8 *)((u8 *)vertices + 0xF) = (s8) *(s16 *)((u8 *)colors + 6);
    *(u16 *)((u8 *)vertices + 6) = 0U;
}
typedef struct Game169510RenderOwner {
    u8 pad00[0x2C];
    f32 width, height, x, y, z, rx, ry, rz;
    u8 pad4C[0x74];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game169510RenderOwner;
typedef struct Game169510Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game169510Vertex;
void func_150A8050(void *, f32, f32, f32);

void *func_15140190(Game169510RenderOwner *owner, s16 viewport) {
    Game169510Vertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 coords[4][3];
    u8 index;

    {
        u8 fresh;

        doubleBufferAcquire(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                func_10022EC0(owner->buffers[viewport], owner->templateData, 0x40);
                func_10022EC0(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = owner->width;
    coords[0][1] = owner->height;
    coords[0][2] = 0.0f;
    coords[1][0] = -owner->width;
    coords[1][1] = owner->height;
    coords[1][2] = 0.0f;
    coords[2][0] = -owner->width;
    coords[2][1] = -owner->height;
    coords[2][2] = 0.0f;
    coords[3][0] = owner->width;
    coords[3][1] = -owner->height;
    coords[3][2] = 0.0f;
    func_150A8050(matrix, owner->rx, owner->ry, owner->rz);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    for (index = 0; index < 4; index++) {
        f32 *point = coords[index];
        matrixTransformPoint(matrix, point[0], point[1], 0.0f, &point[0], &point[1], &point[2]);
        vertices->x = (s32)point[0];
        vertices->y = (s32)point[1];
        vertices->z = (s32)point[2];
        vertices->flag = 0;
        vertices++;
    }
    return result;
}
void effectBroadcastMessage(void *arg0, s32 arg1, s32 arg2, u8 arg3);
extern u8 effectGeneratedQuadKinds;

void effectBroadcastGeneratedQuadMessage(void *arg0, u8 arg1) {
    effectBroadcastMessage(&effectGeneratedQuadKinds, 4, (s32) arg0, arg1);
}
extern u8 D_800A5178;

void func_151403DC(s32 arg0, u8 arg1) {
    effectBroadcastMessage(&D_800A5178, 3, arg0, arg1);
}
s32 effectQuadVerticesFromAxes(s32 owner, s32 axisA, s32 axisB, s16 viewport) {
    Game169510Vertex *vertices;
    Game169510Vertex *result;
    f32 ax, ay, az, bx, by, bz;

    {
        u8 fresh;

        doubleBufferAcquire((u8 *)owner + 0x100, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                func_10022EC0(*(u8 **)((u8 *)owner + viewport * 4 + 0x100), (u8 *)owner + 0xC0, 0x40);
                func_10022EC0(*(u8 **)((u8 *)owner + viewport * 4 + 0x100) + 0x40, (u8 *)owner + 0xC0, 0x40);
            }
        } else {
            return 0;
        }
    }
    ax = ((f32 *)axisA)[0] * ((Game169510RenderOwner *)owner)->width;
    ay = ((f32 *)axisA)[1] * ((Game169510RenderOwner *)owner)->width;
    az = ((f32 *)axisA)[2] * ((Game169510RenderOwner *)owner)->width;
    bx = ((f32 *)axisB)[0] * ((Game169510RenderOwner *)owner)->height;
    by = ((f32 *)axisB)[1] * ((Game169510RenderOwner *)owner)->height;
    bz = ((f32 *)axisB)[2] * ((Game169510RenderOwner *)owner)->height;
    vertices[0].x = (s32)(((Game169510RenderOwner *)owner)->x + ax + bx);
    vertices[0].y = (s32)(((Game169510RenderOwner *)owner)->y + ay + by);
    vertices[0].z = (s32)(((Game169510RenderOwner *)owner)->z + az + bz);
    vertices[0].flag = 0;
    vertices[1].x = (s32)(((Game169510RenderOwner *)owner)->x - ax + bx);
    vertices[1].y = (s32)(((Game169510RenderOwner *)owner)->y - ay + by);
    vertices[1].z = (s32)(((Game169510RenderOwner *)owner)->z - az + bz);
    vertices[1].flag = 0;
    vertices[2].x = (s32)(((Game169510RenderOwner *)owner)->x - ax - bx);
    vertices[2].y = (s32)(((Game169510RenderOwner *)owner)->y - ay - by);
    vertices[2].z = (s32)(((Game169510RenderOwner *)owner)->z - az - bz);
    vertices[2].flag = 0;
    vertices[3].x = (s32)(((Game169510RenderOwner *)owner)->x + ax - bx);
    vertices[3].y = (s32)(((Game169510RenderOwner *)owner)->y + ay - by);
    vertices[3].z = (s32)(((Game169510RenderOwner *)owner)->z + az - bz);
    vertices[3].flag = 0;
    return (s32)result;
}
typedef struct Game169510Node {
    u8 pad00[4];
    struct Game169510Node *prev;
    struct Game169510Node *next;
    u8 pad0C[0xC];
    u8 field18;
    u8 pad19[7];
    s32 field20;
    u8 pad24[0xEC]; /* 0x110 bytes like Game169510Effect: effectListSortByDrawKey's stack sentinel spans sp+0x28..0x138 */
} Game169510Node;

extern Game169510Node *effectListHeads[];

s32 effectListSortByDrawKey(s32 passThrough, s32 slotIndex, s32 groupIndex, s16 skip) {
    Game169510Node head;
    Game169510Node **slot;
    Game169510Node *it;
    Game169510Node *node;
    Game169510Node *next;
    Game169510Node *prev;
    s32 key;
    s32 other;

    if (skip != 0) {
        return passThrough;
    }
    slot = (Game169510Node **)((u8 *)effectListHeads + groupIndex * 0x1A0 + slotIndex * 4);
    it = *slot;
    head.field18 = 0;
    head.field20 = 0;
    head.next = it;
    it->prev = &head;
    if (it != NULL) {
        for (node = it->next; node != NULL; node = next) {
            prev = node->prev;
            next = node->next;
            key = (node->field18 << 8) + (node->field20 >> 16);
            for (it = prev; it != NULL; it = it->prev) {
                other = (it->field18 << 8) + (it->field20 >> 16);
                if (key >= other) {
                    if (it != prev) {
                        prev->next = node->next;
                        if (node->next != NULL) {
                            node->next->prev = node->prev;
                        }
                        node->next = it->next;
                        if (node->next != NULL) {
                            node->next->prev = node;
                        }
                        node->prev = it;
                        it->next = node;
                    }
                    break;
                }
            }
        }
    }
    *slot = head.next;
    head.next->prev = NULL;
    return passThrough;
}

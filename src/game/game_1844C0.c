#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_1844C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151572D0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Raw identity-matrix entry reads only a0. Legacy callers also forward
 * an unused a1, so retain an unspecified argument list for those calls. */
void func_150A7BC0();

void *func_10022EC0(void *, const void *, u32);
/* Raw callee forwards full-width a0 and stores full-width a1. */
s32 func_1503F62C(s32, s32, u32 **, u8 *, void **, u32 *, Game6C960Actor **);
void *func_1515D480(s32);
extern s32 maxPlayerIndex;
extern s32 frameTicks;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern u8 drawBufferIndex;

typedef struct Game1844C0Mask {
    s16 pad0;
    s16 bits;
} Game1844C0Mask;

/* The 0x58-byte effect payload the constructors copy to node +0x10. */
typedef struct Game1844C0Payload {
    /* 0x00 */ u8 flags;
    /* 0x01 */ s8 updateCallbackA;
    /* 0x02 */ s8 updateCallbackB;
    /* 0x03 */ s8 preCallback;
    /* 0x04 */ s8 postCallback;
    /* 0x05 */ u8 pad5;
    /* 0x06 */ s16 lifetime;
    /* 0x08 */ s32 handle;
    /* 0x0C */ s32 field_C;
    /* 0x10 */ s32 state;
    /* 0x14 */ s32 geometry0;
    /* 0x18 */ s32 geometry1;
    /* 0x1C */ s32 presetIndex;
    /* 0x20 */ u8 pad20[3];
    /* 0x23 */ u8 combine;
    /* 0x24 */ s32 flags34;
    /* 0x28 */ s32 flags38;
    /* 0x2C */ s8 colorMode0;
    /* 0x2D */ s8 colorMode1;
    /* 0x2E */ u8 pad2E[2];
    /* 0x30 */ u8 color1[4];
    /* 0x34 */ u8 color0[4];
    /* 0x38 */ u8 pad38[4];
    /* 0x3C */ s32 owner;
    /* 0x40 */ u8 generation;
    /* 0x41 */ u8 attachmentMode;
    /* 0x42 */ u8 pad42[2];
    /* 0x44 */ Vec3f position;
    /* 0x50 */ Game1844C0Mask *mask;
    /* 0x54 */ s16 field_54;
    /* 0x56 */ s16 field_56;
} Game1844C0Payload;

/* Per-view state the constructor builds when viewMode is nonzero. */
typedef struct Game1844C0Attachment {
    s32 viewMode;
    s8 field_4;
    u8 pad5[3];
    void *views[4];
    void *shared;
} Game1844C0Attachment;

/* Motion extension copied to node +0x120 by func_15157898. */
typedef struct Game1844C0Motion {
    f32 value00;
    f32 value04;
    f32 value08;
    u8 unknown0C[4];
    Vec3f velocity10;
    f32 rate1C;
    f32 rate20;
    f32 rate24;
    f32 acceleration28;
    f32 damping2C;
    u8 flags30;
} Game1844C0Motion;

/* Orientation extension: rotation angles and two matrix scales. */
typedef struct Game1844C0Orient {
    f32 rotation[3];
    f32 scale;
    f32 scaleB;
} Game1844C0Orient;

/* The effect node: 0x158 bytes reserved by effectModelSpawn (extraSize on top of 0x120). */
typedef struct Game1844C0Effect {
    /* 0x000 */ u8 header[0x10];
    /* 0x010 */ Game1844C0Payload payload;
    /* 0x068 */ Game6C960Actor *actor;
    /* 0x06C */ u32 *lists;
    /* 0x070 */ u8 listCount;
    /* 0x071 */ u8 pad71[3];
    /* 0x074 */ void *segment4;
    /* 0x078 */ u32 field_78;
    /* 0x07C */ f32 matrix[2][16];
    /* 0x0FC */ Game1844C0Attachment attachment;
    /* 0x118 */ s32 field_118;
    /* 0x11C */ u8 pad11C[4];
    /* 0x120 */ union {
        Game1844C0Motion motion;
        Game1844C0Orient orient;
    } ext;
} Game1844C0Effect;

s32 effectModelSpawn(s32 payload, s32 animation, f32 animationSpeed, s32 viewMode, s32 arg4, s32 extraSize, u8 arg6, s32 arg7) {
    s32 type;
    s32 i;
    s32 flags;
    Game1844C0Effect *effect;

    flags = *(u8 *)payload;
    type = 0x36;
    if (flags & 0x80) {
        type = 0x5B;
    } else if (flags & 0x10) {
        type = 0x4C;
    }
    effect = func_15167A68(type, arg7, extraSize + 0x120, 1, arg6, 1U);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(&effect->payload, (u8 *)payload, 0x58);
    func_1503F62C(effect->payload.handle, effect->payload.field_C, &effect->lists, &effect->listCount, &effect->segment4, &effect->field_78, &effect->actor);
    func_150A7BC0(effect->matrix[0]);
    func_150A7BC0(effect->matrix[1]);
    effect->actor->matrix0 = effect->matrix[0];
    effect->actor->matrix1 = effect->matrix[1];
    func_1503F5B8(effect->actor, 1, animation, animationSpeed, 0.0f, 0);
    effect->attachment.viewMode = viewMode;
    effect->field_118 = arg4;
    effect->attachment.field_4 = 0;
    for (i = 0; i < 4; i++) {
        effect->attachment.views[i] = 0;
    }
    effect->attachment.shared = 0;
    if (viewMode != 0) {
        for (i = 0; i <= maxPlayerIndex; i++) {
            effect->attachment.views[i] = func_1515D480(viewMode);
        }
        effect->attachment.shared = func_1515D440();
    }
    return (s32)effect;
}
void func_100043B4(void *, s32);

void effectReleaseViewBuffers(Game1844C0Effect *effect) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (((s32 *)effect->attachment.views)[i] != 0) { // FAKE: s32 view of the pointer array: the integer test keeps the loaded word in one temp ($v0) shared by the test and the call argument; a pointer test loads straight into $a0
            func_100043B4((void *)((s32 *)effect->attachment.views)[i], 4);
        }
    }
    if ((s32)effect->attachment.shared != 0) { // FAKE: s32 view of the shared-buffer pointer, same temp ($v0) steer as the view loop above
        func_100043B4((void *)(s32)effect->attachment.shared, 4);
    }
}
extern void displayListRelease(s32 arg0);

void effectModelDestroy(Game1844C0Effect *effect) {
    effectReleaseViewBuffers(effect);
    displayListRelease(effect->payload.handle);
    func_1503F7B8(effect->actor);
    effectNodeDestroyDefault(effect);
}
void effectModelDestroyFree(Game1844C0Effect *effect) {
    effectReleaseViewBuffers(effect);
    displayListRelease(effect->payload.handle);
    func_1503F7B8(effect->actor);
    effectNodeFree(effect);
}
extern s32 (*D_8008AD90[])(u8 *);
extern s32 (*D_8008ADA0[])(u8 *);
void func_1503F4B0(void *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151572D0 CURRENT (2291) */
void func_151572D0(u8 *arg0) {
    u8 stopped = 0;
    s8 index;
    s16 count;
    s32 product;
    s32 callback_result;

    if (*(u8 *)(arg0 + 0x10) & 1) {
        *(s16 *)(arg0 + 0x16) = (s16)((u32)(s32)*(s16 *)(arg0 + 0x16) - (u32)frameTicks);
        if (*(s16 *)(arg0 + 0x16) < 0) {
            stopped = 1;
        }
    }
    if (stopped == 0) {
        index = *(s8 *)(arg0 + 0x11);
        if (index != -1) {
            callback_result = D_8008AD90[index](arg0);
            if (callback_result == 0) {
                stopped = 1;
            }
        }
        index = *(s8 *)(arg0 + 0x12);
        if (index != -1) {
            callback_result = D_8008ADA0[index](arg0);
            if (callback_result == 0) {
                stopped = 1;
            }
        }
    }
    if (stopped == 0) {
        func_1503F4B0(*(void **)(arg0 + 0x68));
    }
    if (stopped == 0 && (*(u8 *)(arg0 + 0x10) & 0x20)) {
        count = *(s16 *)(arg0 + 0x16);
        if (count < *(s16 *)(arg0 + 0x64)) {
            product = count * *(s16 *)(arg0 + 0x66);
            if (product < *(u8 *)(arg0 + 0x43)) {
                *(u8 *)(arg0 + 0x43) = product;
            }
        }
    }
    if (stopped != 0) {
        effectNodeDestroy(arg0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151572D0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1844C0/func_151572D0.s")

typedef Gfx *(*Game1844C0PreCallback)(Gfx *, Game1844C0Effect *, s16, u8 *, u8 *);
typedef Gfx *(*Game1844C0PostCallback)(Gfx *, Game1844C0Effect *, s16, u8 *);
typedef struct Game1844C0RenderPreset {
    s32 first, second;
} Game1844C0RenderPreset;
extern Game1844C0PreCallback D_8008ADBC[];
extern Game1844C0PostCallback D_8008ADCC[];
extern Game1844C0RenderPreset renderModePresets[];
extern u8 D_80083740[];
extern u8 D_800838C0[];
extern u8 D_80083A40[];
extern u8 D_80083BC0[];
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 func_151462C8(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Gfx *effectModelRender(Gfx *gdl, Game1844C0Effect *effect, s16 view) {
    s32 attached;
    u8 sync;
    s16 red0;
    s16 green0;
    s16 blue0;
    s16 alpha0;
    s16 red1;
    s16 green1;
    s16 blue1;
    s16 alpha1;

    sync = 1;
    if (effect->payload.preCallback != -1) {
        u8 proceed;
        gdl = D_8008ADBC[effect->payload.preCallback](gdl, effect, view, &sync, &proceed);
        if (proceed == 0) {
            return gdl;
        }
    }
    if ((effect->payload.flags & 8) && effect->payload.mask != NULL && !(effect->payload.mask->bits & (1 << view))) {
        return gdl;
    }
    gdl = effectGfxSetGeometryMode(gdl, effect->payload.geometry0, effect->payload.geometry1);
    func_151441A4(&red0, &green0, &blue0, &alpha0,
        effect->payload.color1[0], effect->payload.color1[1], effect->payload.color1[2], effect->payload.color1[3],
        effect->payload.color0[0], effect->payload.color0[1], effect->payload.color0[2], effect->payload.color0[3],
        255, effect->payload.colorMode0);
    func_151442FC(&red1, &green1, &blue1, &alpha1,
        effect->payload.color1[0], effect->payload.color1[1], effect->payload.color1[2], effect->payload.color1[3],
        effect->payload.color0[0], effect->payload.color0[1], effect->payload.color0[2], effect->payload.color0[3],
        255, effect->payload.colorMode1);
    gdl = effectGfxSetEnvColor(gdl, red1, green1, blue1, alpha1, &sync);
    gdl = effectGfxSetPrimColor(gdl, 0, 0, red0, green0, blue0, alpha0, &sync);
    gdl = effectGfxSetCombine(gdl, effect->payload.combine, &sync);
    gdl = effectGfxSetOtherMode(gdl, effect->payload.state | 0x80000 | 0x2000 | 0xC00 | effect->payload.flags34 | effect->payload.flags38,
                        renderModePresets[effect->payload.presetIndex].first | renderModePresets[effect->payload.presetIndex].second, &sync);
    if (effect->payload.flags & 2) {
        if (effect->payload.flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        gdl = (Gfx *)func_151462C8((s32)gdl, &effect->attachment, effect->payload.attachmentMode,
            effect->payload.owner, effect->payload.generation, view, &effect->payload.position, attached, 0);
    }
    gDPPipeSync(gdl++);
    gDPSetFogColor(gdl++, 0, 0, 0, 255);
    gSPSegment(gdl++, 3, *(u32 *)((u8 *)effect->actor + drawBufferIndex * 4 + 0x3E8));
    gSPSegment(gdl++, 1, effect->segment4);
    if (effect->payload.color1[3] < 0xFF || effect->payload.color0[3] < 0xFF) {
        gSPSegment(gdl++, 8, (effect->payload.flags & 0x40) ? D_80083A40 : D_80083740);
    } else {
        gSPSegment(gdl++, 8, (effect->payload.flags & 0x40) ? D_80083BC0 : D_800838C0);
    }
    {
        s32 i;
        for (i = 0; i < effect->listCount; i++) {
            gSPDisplayList(gdl++, effect->lists[i]);
        }
    }
    if (effect->payload.postCallback != -1) {
        gdl = D_8008ADCC[effect->payload.postCallback](gdl, effect, view, &sync);
    }
    return gdl;
}

s32 func_15157860(Game1844C0Effect *effect) {
    func_150A7BC0(effect->matrix[drawBufferIndex], effect);
    return 1;
}
void effectBroadcastMessage(void *arg0, s32 arg1, s32 arg2, u8 arg3);
extern u8 D_800A6060;

s32 func_15157898(s32 payload, s32 motion, s32 animation, f32 animationSpeed, s32 viewMode,
                  s32 arg5, s32 extraSize, u8 arg7, s32 arg8) {
    s32 effect;

    effect = effectModelSpawn(payload, animation, animationSpeed, viewMode, arg5, extraSize + 0x38,
                           arg7, arg8);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0((void *)(effect + 0x120), (void *)motion, 0x38);
    return effect;
}
/* Call context: func_150A8050: unique active project prototype */
void func_150A8050(void *, f32, f32, f32);

s32 func_15157918(Game1844C0Effect *effect) {
    Game1844C0Orient *orient;

    orient = &effect->ext.orient;
    func_150A8050(effect->matrix[drawBufferIndex], orient->rotation[0], orient->rotation[1], orient->rotation[2]);
    effect->matrix[drawBufferIndex][12] = effect->payload.position.x;
    effect->matrix[drawBufferIndex][13] = effect->payload.position.y;
    effect->matrix[drawBufferIndex][14] = effect->payload.position.z;
    effect->matrix[drawBufferIndex][0] *= orient->scale;
    effect->matrix[drawBufferIndex][1] *= orient->scale;
    effect->matrix[drawBufferIndex][2] *= orient->scale;
    effect->matrix[drawBufferIndex][4] *= orient->scale;
    effect->matrix[drawBufferIndex][5] *= orient->scale;
    effect->matrix[drawBufferIndex][6] *= orient->scale;
    effect->matrix[drawBufferIndex][8] *= orient->scale;
    effect->matrix[drawBufferIndex][9] *= orient->scale;
    effect->matrix[drawBufferIndex][10] *= orient->scale;
    return 1;
}
/* Slot 0 of D_8008AD90 receives the live effect node. The selected constructor
 * paths reserve 0x158 bytes and copy 0x38 bytes at +0x120. The local
 * vector is the actual 12-byte velocity snapshot. Timing globals and the
 * live node remain stable apart from these writes during normal execution,
 * with matching nontrapping binary32 operations.
 */

s32 func_15157AA8(Game1844C0Effect *effect) {
    Game1844C0Motion *motion;
    Vec3f initialVelocity;
    u32 remaining;
    f32 accelerationX;
    f32 accelerationY;
    f32 accelerationZ;

    motion = &effect->ext.motion;
    if (motion->flags30 & 1U) {
        initialVelocity = motion->velocity10;
        if (motion->flags30 & 8U) {
            remaining = (u32)frameTicks;
            if (remaining != 0U) {
                do {
                    motion->velocity10.x = motion->velocity10.x * motion->damping2C;
                    motion->velocity10.z = motion->velocity10.z * motion->damping2C;
                    remaining -= 1U;
                } while (remaining != 0U);
            }
        }
        if (motion->flags30 & 4U) {
            motion->velocity10.y = motion->velocity10.y + motion->acceleration28 * frameDelta;
            accelerationY = motion->acceleration28;
        } else {
            accelerationY = 0.0f;
        }
        accelerationX = (motion->velocity10.x - initialVelocity.x) * frameDeltaInverse;
        accelerationZ = (motion->velocity10.z - initialVelocity.z) * frameDeltaInverse;
        effect->payload.position.x = effect->payload.position.x + (initialVelocity.x + (0.5f * accelerationX) * frameDelta) * frameDelta;
        effect->payload.position.y = effect->payload.position.y + (initialVelocity.y + (0.5f * accelerationY) * frameDelta) * frameDelta;
        effect->payload.position.z = effect->payload.position.z + (initialVelocity.z + (0.5f * accelerationZ) * frameDelta) * frameDelta;
    }
    if (motion->flags30 & 2U) {
        motion->value00 = motion->value00 + motion->rate1C * frameDelta;
        motion->value04 = motion->value04 + motion->rate20 * frameDelta;
        motion->value08 = motion->value08 + motion->rate24 * frameDelta;
    }
    return 1;
}
void effectOwnerLinkMessage(void *, u8, s32 *, u8 *, void *);

void func_15157D88(Game1844C0Effect *effect, void *target, u8 arg2) {
    effectOwnerLinkMessage(target, arg2, &effect->payload.owner, &effect->payload.generation, effect);
}
s32 func_15157DC8(Game1844C0Effect *effect) {
    func_15157DEC((u8 *)effect, (u8 *)effect->ext.orient.rotation);
    return 1;
}
void func_15157DEC(u8 *arg0, u8 *arg1) {
    Game1844C0Effect *effect;
    Game1844C0Orient *orient;

    effect = (Game1844C0Effect *)arg0;
    orient = (Game1844C0Orient *)arg1;
    func_150A8050(effect->matrix[drawBufferIndex], orient->rotation[0], orient->rotation[1], orient->rotation[2]);
    effect->matrix[drawBufferIndex][12] = effect->payload.position.x;
    effect->matrix[drawBufferIndex][13] = effect->payload.position.y;
    effect->matrix[drawBufferIndex][14] = effect->payload.position.z;
    effect->matrix[drawBufferIndex][0] *= orient->scale;
    effect->matrix[drawBufferIndex][1] *= orient->scale;
    effect->matrix[drawBufferIndex][2] *= orient->scale;
    effect->matrix[drawBufferIndex][4] *= orient->scaleB;
    effect->matrix[drawBufferIndex][5] *= orient->scaleB;
    effect->matrix[drawBufferIndex][6] *= orient->scaleB;
    effect->matrix[drawBufferIndex][8] *= orient->scale;
    effect->matrix[drawBufferIndex][9] *= orient->scale;
    effect->matrix[drawBufferIndex][10] *= orient->scale;
}

extern u8 D_80089470;
extern u8 D_800DCC10[][0x40];

Gfx *func_15157F80(Gfx *gdl, s32 unused1, s32 view, s32 unused3, u8 *sync) {
    gSPMatrix(gdl++, &D_80089470, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPMatrix(gdl++, D_800DCC10[view], G_MTX_LOAD | G_MTX_PROJECTION);
    *sync = 1;
    return gdl;
}
extern u8 *viewFixedMatrices[];

Gfx *func_15157FE8(Gfx *gdl, s32 unused1, s32 view, s32 unused3) {
    gSPMatrix(gdl++, &renderViews[view].matrices[drawBufferIndex], G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(gdl++, viewFixedMatrices[drawBufferIndex] + (view << 6), G_MTX_PROJECTION);
    return gdl;
}
void func_15158078(s32 arg0, u8 arg1) {
    effectBroadcastMessage(&D_800A6060, 3, arg0, arg1);
}

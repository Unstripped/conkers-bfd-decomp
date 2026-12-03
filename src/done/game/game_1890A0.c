#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1890A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game1890A0State {
    u8 pad0[0x2F4];
    s32 field2F4;
} Game1890A0State;

typedef struct Game1890A0Node {
    u8 pad0[0x10];
    u8 *field10;
} Game1890A0Node;

s32 effectListFindByKind();

Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
extern s32 effectTextureDescriptors[][3];
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_1515BBF0(Gfx *gfx, u8 *effect, s32 unused) {
    Gfx *gdl;
    u8 state;
    s16 primR, primG, primB, primA;
    s16 envR, envG, envB, envA;
    s32 flags;

    state = 1;
    effectResolvePrimColor(&primR, &primG, &primB, &primA, effect[0x20], effect[0x21], effect[0x22], effect[0x23],
        effect[0x24], effect[0x25], effect[0x26], effect[0x27], effect[0x28], effect[0x29]);
    effectResolveEnvColor(&envR, &envG, &envB, &envA, effect[0x20], effect[0x21], effect[0x22], effect[0x23],
        effect[0x24], effect[0x25], effect[0x26], effect[0x27], effect[0x28], effect[0x2A]);
    gdl = effectGfxSetEnvColor(effectGfxSetGeometryMode(gfx, *(s32 *)(effect + 0x30), *(s32 *)(effect + 0x34)),
        envR, envG, envB, envA, &state);
    gdl = effectGfxSetPrimColor(gdl, 0, 0, primR, primG, primB, primA, &state);
    gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)effectTextureDescriptors[effect[0x10]],
        *(s32 *)(effect + 0x18), 0, 0, 0, effect[0x10], 0, 0, &state, 3);
    gdl = effectGfxSetCombine(gdl, effect[0x2C], &state);
    if (effect[0x11] & 2) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    gdl = effectGfxSetOtherMode(gdl, flags | 0x80000 | textureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
        renderModePresets[effect[0x2B]][0] | renderModePresets[effect[0x2B]][1], &state);
    gSPVertex(gdl++, effect + 0x50, 4, 0);
    gSP1Triangle(gdl++, 0, 1, 2, 0);
    gSP1Triangle(gdl++, 0, 2, 3, 0);
    return gdl;
}
void func_1515BE48(void) {

}
void *func_10022EC0(void *, const void *, u32);

typedef struct Game1890A0Link {
    struct127 *owner;
    u8 ownerId;
    u8 flags;
    s16 timer;
} Game1890A0Link;

typedef struct Game1890A0Effect {
    u8 pad0[8];
    struct Game1890A0Effect *next;
    u8 padC[4];
    s32 field10;
    s32 field14;
    Game1890A0Link link;
    Vec3f position;
    Vec3f previous;
    Vec3f velocity;
    s32 field44;
    s32 field48;
} Game1890A0Effect;

Game1890A0Effect *effectOwnerTrackerCreate(Game1890A0Link *link, s32 extraSize, u8 arg2, s32 row) {
    Game1890A0Effect *effect;

    if (link->owner == 0) {
        return 0;
    }
    effect = func_15167A68(0x32, row, extraSize + 0x50, 1, arg2, 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(&effect->link, link, 8);
    effect->position.x = link->owner->x_position;
    effect->position.y = link->owner->y_position;
    effect->position.z = link->owner->z_position;
    effect->previous.x = link->owner->x_position;
    effect->previous.y = link->owner->y_position;
    effect->previous.z = link->owner->z_position;
    effect->field44 = 0;
    effect->field48 = -1;
    effect->field10 = 1;
    effect->field14 = 0;
    effect->velocity.x = 0.0f;
    effect->velocity.y = 0.0f;
    effect->velocity.z = 0.0f;
    return effect;
}
/* Call context: actorRemoveEffectsByObject: unique active project prototype */
/* Call context: effectNodeDestroyDefault: unique active project prototype */

void effectOwnerTrackerDestroy(Game1890A0Effect *effect) {
    actorRemoveEffectsByObject(effect, effect->link.owner);
    effectNodeDestroyDefault(effect);
}
void effectOwnerTrackerFree(Game1890A0Effect *effect) {
    actorRemoveEffectsByObject(effect, effect->link.owner);
    effectNodeFree(effect);
}
extern f32 frameDeltaInverse;
extern s32 frameTicks;

void effectOwnerTrackerUpdate(Game1890A0Effect *effect) {
    s32 expired;
    struct127 *owner;

    expired = 0;
    if (effect->link.flags & 1) {
        effect->link.timer -= frameTicks;
        if (effect->link.timer < 0) {
            expired = 1;
        }
    }
    owner = effect->link.owner;
    if ((owner->interaction_state == 0) || (owner->unique_id != effect->link.ownerId)) {
        expired = 1;
    }
    if (expired == 0) {
        effect->previous = effect->position;
        owner = effect->link.owner;
        effect->position.x = owner->x_position;
        effect->position.y = owner->y_position;
        effect->position.z = owner->z_position;
        effect->velocity.x = (effect->previous.x - effect->position.x) * frameDeltaInverse;
        effect->velocity.y = (effect->previous.y - effect->position.y) * frameDeltaInverse;
        effect->velocity.z = (effect->previous.z - effect->position.z) * frameDeltaInverse;
    }
    if (expired != 0) {
        effectNodeDestroy(effect);
    }
}
void effectOwnerLinkMessage(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void effectOwnerTrackerMessage(s32 effect, s32 arg1, u8 message) {
    effectOwnerLinkMessage(arg1, message, effect + 0x18, effect + 0x1C, effect);
}
s32 func_1515C0F8(Game1890A0State *owner, u8 **outVelocity) {
    Game1890A0Node *node;
    u8 *data;

    if (owner == 0) {
        return 0;
    }
    if (effectListFindByKind(owner->field2F4, 0x16, &node) != 0) {
        data = node->field10;
        *outVelocity = data + 0x38;
        return 1;
    }
    return 0;
}
extern u8 effectListHeads[];

void effectOwnerTrackerResetAll(void) {
    Game1890A0Effect *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = *(Game1890A0Effect **)(effectListHeads + i * 0x1A0 + 0xC8); node != 0; node = node->next) {
            node->field44 = 0;
            node->field48 = -1;
        }
    }
}
void func_1515C1A0(void *object, void *outPosition, f32 *upper, f32 *lower) {
    struct127 *actor = object;
    Vec3f *position = outPosition;

    if (actor->id < 0xBB && actor->id != 0xFF) {
        *upper = actor->unkD2;
        *lower = actor->unkD4;
        position->x = actor->x_position;
        position->y = actor->y_position + actor->unkD6;
        position->z = actor->z_position;
        return;
    }
    *upper = 1.0f;
    *lower = 1.0f;
    position->x = actor->x_position;
    position->y = actor->y_position;
    position->z = actor->z_position;
}
void func_1515C244(void *object, void *outPosition, f32 *upper, f32 *lower) {
    struct127 *actor = object;
    Vec3f *position = outPosition;

    if (actor->id < 0xBB && actor->id != 0xFF) {
        *upper = actor->unkE4;
        *lower = actor->unkE6;
        position->x = actor->x_position;
        position->y = actor->y_position + (s16)actor->unkE8;
        position->z = actor->z_position;
        return;
    }
    *upper = 1.0f;
    *lower = 1.0f;
    position->x = actor->x_position;
    position->y = actor->y_position;
    position->z = actor->z_position;
}

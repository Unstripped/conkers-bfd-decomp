#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_182C30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 *
 * TODO: Implement these source-unit functions:
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game182C30Effect {
    u8 pad0[0xE];
    s16 fieldE;
    s8 field10;
    u8 field11;
    u8 field12;
    u8 pad13;
    struct Game18A8F0ListNode *field14;
    u8 pad18[0x80];
    f32 field98;
} Game182C30Effect;

s32 displayListAcquire(s32); /* extern */

Game182C30Effect *func_15155780(s32 actorIndex, s32 arg1) {
    Game182C30Effect *effect;

    effect = func_15167A68(0x50, 0, 0xA0, 1, arg1, 1);
    if (effect == 0) {
        return effect;
    }
    effect->field10 = actorIndex;
    effect->field11 = 0;
    effect->field14 = 0;
    effect->field98 = 0.0f;
    displayListAcquire(0xA6);
    return effect;
}
void *func_15155FD4(s32);
extern u8 D_800CC37D[];

void func_151557FC(s32 actorIndex, s32 duration, f32 heightOffset) {
    Game182C30Effect *effect;

    effect = func_15155FD4(actorIndex);
    if (effect == 0) {
        effect = func_15155780(actorIndex, 0xFF);
    }
    if (effect != 0) {
        effect->field98 = heightOffset;
        if (D_800CC37D[actorIndex * 0x32C] != 0) {
            effect->fieldE = 0;
            effect->field11 = 0;
            return;
        }
        effect->field11 = 3;
        effect->fieldE = (s16)duration;
    }
}
void func_10010F30(s32, s32, s32, s32, s32);
void *lightCreate(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
extern s32 frameTicks;
extern u8 actors[];
extern u8 D_800D2E68;

void func_1515589C(Game182C30Effect *effect) {
    u32 index;
    u8 *actor;
    u8 *owner;
    s32 kind;
    s32 timer;

    actor = actors + (u8)effect->field10 * 0x32C;
    index = (u8)effect->field10;
    switch (effect->field11) {
    case 0:
        owner = *(u8 **)(actors + index * 0x32C + 0x31C);
        if (owner != NULL) {
            kind = owner[0x75];
        } else {
            kind = 0;
        }
        if (!(kind & 0x80) && kind != 0x2A && kind != 0x2B && (kind != 0x42 || !(D_800D2E68 & 4)) &&
            kind != 0x2C && owner[0x197] == 0 && kind != 0 && kind != 0x1F && actor[0xAD] == 0) {
            effect->field11 = 1;
            effect->fieldE = 0x78;
            func_10010F30(0x1EB, 0x7FFF, 0x40, 0, 0);
        } else if (effect->field14 != NULL) {
            lightListRemove(effect->field14);
            effect->field14 = NULL;
        }
        break;
    case 1:
        timer = effect->fieldE;
        timer -= frameTicks;
        if (timer <= 0 || (*(u8 **)(actors + index * 0x32C + 0x31C))[0x75] == 0) {
            effect->field11 = 2;
            timer = 0;
        }
        effect->fieldE = timer;
        effect->field12 += frameTicks * 2;
        if (effect->field14 != NULL) {
            f32 height;

            if ((*(u8 **)(actors + index * 0x32C + 0x31C))[0x75] == 5) {
                height = 85.0f;
            } else {
                height = 0.0f;
            }
            *(s16 *)((u8 *)effect->field14 + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)((u8 *)effect->field14 + 0x10) =
                (*(f32 *)(actor + 0x18) + 160.0f + effect->field98 + height) + func_15048A40(effect->field12) * 15.0f;
            *(s16 *)((u8 *)effect->field14 + 0x12) = *(f32 *)(actor + 0x1C);
        } else {
            effect->field14 = lightCreate(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    case 2:
        if ((*(u8 **)(actors + index * 0x32C + 0x31C))[0x75] == 0) {
            effect->field11 = 0;
        }
        if (effect->field14 != NULL) {
            lightListRemove(effect->field14);
            effect->field14 = NULL;
        }
        break;
    case 3:
        timer = effect->fieldE;
        timer -= frameTicks;
        if (timer <= 0) {
            effect->field11 = 2;
            effect->fieldE = 0;
            break;
        }
        effect->fieldE = timer;
        effect->field12 += frameTicks * 2;
        if (effect->field14 != NULL) {
            *(s16 *)((u8 *)effect->field14 + 0xE) = *(f32 *)(actor + 0x14);
            *(s16 *)((u8 *)effect->field14 + 0x10) =
                (*(f32 *)(actor + 0x18) + 160.0f) + func_15048A40(effect->field12) * 15.0f;
            *(s16 *)((u8 *)effect->field14 + 0x12) = *(f32 *)(actor + 0x1C);
        } else {
            effect->field14 = lightCreate(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    }
}
void *func_15096934(void *);
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 drawBufferIndex;
extern s32 *D_800E03E0;

Gfx *func_15155CFC(Gfx *gdl, Game182C30Effect *effect, s16 viewIndex) {
    u8 state;
    f32 scale;
    f32 angle;
    u8 index;
    f32 height;

    state = effect->field11;
    index = effect->field10;
    if (state == 1 || state == 3) {
        if ((*(u8 **)(actors + index * 0x32C + 0x31C))[0x75] == 5) {
            height = 85.0f;
        } else {
            height = 0.0f;
        }
        scale = 2.25f; // FAKE: constant local keeps the lui-built 2.25f in one register (inline 2.25f scores 42)
        angle = cameras[viewIndex].viewYawDegrees;
        gdl = func_15096934(gdl);
        func_15043D90((s32)((u8 *)effect + (drawBufferIndex << 6) + 0x18),
            0.0f, angle, 0.0f, scale, scale, scale,
            *(f32 *)(actors + index * 0x32C + 0x14),
            (*(f32 *)(actors + index * 0x32C + 0x18) + 160.0f + height + effect->field98) + func_15048A40(effect->field12) * 15.0f,
            *(f32 *)(actors + index * 0x32C + 0x1C));
        gSPMatrix(gdl++, (u8 *)effect + (drawBufferIndex << 6) + 0x18, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPClearGeometryMode(gdl++, G_ZBUFFER);
        gSPDisplayList(gdl++, *D_800E03E0);
        gSPSetGeometryMode(gdl++, G_ZBUFFER);
    }
    return gdl;
}

extern void displayListRelease(s32 arg0);

void func_15155EF8(void *effect) {
    void *self;

    self = effect;
    if (*(void **)((u8 *)self + 0x14) != 0) {
        lightListRemove(*(void **)((u8 *)self + 0x14));
    }
    effectNodeDestroyDefault(self);
    displayListRelease(0xA6);
}
/* Call context: func_15155FD4: unique active project prototype */
void * func_15155FD4(s32);
extern u8 currentActorIndex;

void func_15155F3C(void) {
    Game182C30Effect *effect;

    effect = func_15155FD4(currentActorIndex);
    if (effect != 0) {
        if (effect->field11 == 2) {
            effect->field11 = 0;
            return;
        }
        if (effect->field11 == 3) {
            effect->field11 = 2;
        }
    }
}
void *func_15155FD4(s32);                           /* extern */

void func_15155F90(void) {
    void *effect;

    effect = func_15155FD4(currentActorIndex);
    if ((effect != 0) && (*(u8 *)((u8 *)effect + 0x11) == 3)) {
        *(u8 *)((u8 *)effect + 0x11) = 1U;
    }
}
typedef struct Game182C30Node {
    u8 pad_0[8];
    struct Game182C30Node *next;
    u8 pad_C[4];
    u8 field_10;
} Game182C30Node;

typedef struct {
    u8 pad_0[0x140];
    Game182C30Node *field_140;
    u8 pad_144[0x5C];
} Game182C30Block;

extern Game182C30Block effectListHeads;

void *func_15155FD4(s32 actorIndex) {
    Game182C30Node *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = (&effectListHeads)[i].field_140; node != 0; node = node->next) {
            if (actorIndex == node->field_10) {
                return node;
            }
        }
    }
    return 0;
}

void func_15156028(u8 *effect, u8 **payload, u8 message) {
    if (message == 0) {
        s32 index = (payload[0] - actors) / 0x32C;

        if (index >= 0 && index < 25 && index == effect[0x10]) {
            effectNodeDestroy(effect);
        }
    } else if (message == 0x2D) {
        s32 first = (payload[0] - actors) / 0x32C;
        s32 second = (payload[1] - actors) / 0x32C;

        if (first >= 0 && first < 25 && second >= 0 && second < 25) {
            if (first == effect[0x10]) {
                effect[0x10] = second;
            } else if (second == effect[0x10]) {
                effect[0x10] = first;
            }
        }
    }
}

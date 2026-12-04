#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/characterflamethrower.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_characterflamethrower.md
 *
 * TODO: Implement these source-unit functions:
 * - displayListFindTextureTileSize
 * - func_15195AA8
 * - textureScrollControlBindDisplayList
 * - textureScrollControlsUpdate
 * - func_15196748
 * - func_15196B4C
 * - characterFlamethrowerJetSpawnFlameSprites
 * - jetKeepAliveMoveTouchedEffects
 * - characterFlamethrowerUpdate
 * - characterFlamethrowerShapeTrail
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_800A8AA4;
extern struct CharacterFlamethrowerListNode *bindingListFirst;
extern struct CharacterFlamethrowerListNode *bindingListLast;
extern struct CharacterFlamethrowerListNode *panelListFirst;
extern struct CharacterFlamethrowerListNode *panelListLast;
extern s32 nextAutoPanelKey;

struct CharacterFlamethrowerActor;
void characterFlamethrowerHitAlongTrail(struct CharacterFlamethrowerActor *arg0, f32 arg1, s32 arg2);
void func_10010F30(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void (*jetDestroyHooks[])(void *);
extern void (*jetDestroyHooks2[])(void *);
extern void (*flameFinishCallbacks[])(void *);
extern void (*flameFinishHooks[])(void);
void characterFlamethrowerFinish(void *arg0);
void func_100111C8(u16 arg0);
struct CharacterFlamethrowerPanel;
struct CharacterFlamethrowerPanel *textureScrollControlBindDisplayList(s32, s32, s32, s32, s32, s32, s32);

typedef struct CharacterFlamethrowerDispatch {
    char pad0[0x18];
    struct CharacterFlamethrowerBinding *bindings;
    s32 unk1C;
} CharacterFlamethrowerDispatch;

typedef struct CharacterFlamethrowerIdentity {
    char pad0[0x3B];
    u8 uniqueId;
    char pad3C[0x3A];
    u16 unk76;
    char pad78[0xC];
    u16 unk84;
} CharacterFlamethrowerIdentity;

typedef struct CharacterFlamethrowerSlot {
    char pad0[0x14];
    u8 active;
} CharacterFlamethrowerSlot;

typedef struct CharacterFlamethrowerState {
    CharacterFlamethrowerIdentity *identity;
    u8 generation;
    char pad5[0x1];
    u8 flags6;
    char pad7[0x19];
    f32 gravity;
    char pad24[0x8];
    f32 width;
    f32 size_rate;
    char pad34[2];
    s8 finishCallback;
    char pad37;
    s8 callback38;
    s8 finishHook;
    u8 alpha3A;
    char pad3B[0xD];
    s8 callback48;
    char pad49[0x1D];
    u16 jetSound;
    char pad68[0xC8];
    u16 flameSound;
    char pad132[0x12];
    f32 texture144;
    void *lightNode;
    f32 spacing;
    u8 flags150;
    char pad151[7];
    s32 unk158;
    s32 unk15C;
} CharacterFlamethrowerState;

typedef struct CharacterFlamethrowerActor {
    char pad0[0x10];
    f32 position[3];
    char pad1C[0x2];
    u16 flags1E;
    char pad20[0x5];
    u8 point_capacity;
    char pad26[0x6];
    s8 pointCount;
    s8 point_index;
    s8 point_end;
    char pad2F[0x1];
    s8 unk30;
    char pad31[0xA];
    u8 uniqueId;
    char pad3C[0x18];
    Vec3f last_position;
    char pad60[0x34];
    void *points;
    CharacterFlamethrowerState *state;
} CharacterFlamethrowerActor;

typedef struct CharacterFlamethrowerContext {
    char pad0[0x38];
    CharacterFlamethrowerActor *actor;
} CharacterFlamethrowerContext;

typedef struct CharacterFlamethrowerControl {
    char pad0[0x12];
    char scrollSpeedX;
    char scrollSpeedY;
} CharacterFlamethrowerControl;

typedef struct CharacterFlamethrowerLocal {
    CharacterFlamethrowerActor *actor;
    u8 uniqueId;
} CharacterFlamethrowerLocal;

void func_15147D64(void *arg0, s32 arg1, CharacterFlamethrowerActor *arg2);

void lightFlamethrowerClearOwnerLight(CharacterFlamethrowerContext *arg0);

typedef struct CharacterFlamethrowerListNode {
    struct CharacterFlamethrowerListNode *next;
    struct CharacterFlamethrowerListNode *previous;
} CharacterFlamethrowerListNode;

void *func_10003C40(s32, s32, s32, s32); /* extern */

CharacterFlamethrowerListNode *func_151957B0(
    s32 size,
    CharacterFlamethrowerListNode **tailRef,
    CharacterFlamethrowerListNode **headRef
) {
    CharacterFlamethrowerListNode *node;
    CharacterFlamethrowerListNode *head;

    node = func_10003C40(size, 1, 0, 0);
    if (node != 0) {
        node->previous = 0;
        head = *headRef;
        if (head != 0) {
            node->next = head;
            (*headRef)->previous = node;
            *headRef = node;
        } else {
            node->next = 0;
            *headRef = node;
            *tailRef = node;
        }
    }
    return node;
}

void func_15195824(void) {
}
CharacterFlamethrowerListNode *func_151957B0(s32, CharacterFlamethrowerListNode **, CharacterFlamethrowerListNode **);
void textureScrollControlsReset(void) {
    bindingListFirst = bindingListLast = 0;
    panelListFirst = panelListLast = 0;
    nextAutoPanelKey = -2;
}
extern u32 textureResourceAddresses[];

#define CfCmdOp(i) (*(s8 *)((i) + (Gfx *)commands))
s32 displayListFindTextureTileSize(s32 commands, s32 texture, s32 occurrence, s32 *count) {
    s32 index;
    s32 scan;
    s8 tile;
    s8 next;

    *count = 0;
    index = -1;
    for (;;) {
        index++;
        while (CfCmdOp(index) != -3 && CfCmdOp(index) != -0x21) {
            index++;
        }
        if (CfCmdOp(index) == -0x21) {
            return -1;
        }
        if ((*(index + (Gfx *)commands)).words.w1 == textureResourceAddresses[texture] || texture == 0) {
            if (occurrence-- < 1) {
                tile = CfCmdOp(index);
                if (tile != -0xE) {
                    do {
                        index++;
                        tile = CfCmdOp(index);
                    } while (tile != -0xE);
                }
                scan = index;
                do {
                    scan++;
                    (*count)++;
                    tile = CfCmdOp(scan);
                    scan++;
                    next = CfCmdOp(scan);
                } while (tile == -0xB && next == -0xE);
                return index;
            }
        }
    }
}
#undef CfCmdOp
typedef struct CharacterFlamethrowerPanel {
    CharacterFlamethrowerListNode links;
    s16 identity;
    s16 width;
    s16 height;
    u16 position[2];
    u8 scrollSpeedX;
    u8 scrollSpeedY;
    u8 active;
    u8 pad15[3];
    struct CharacterFlamethrowerBinding *bindings;
    s16 first[5];
    s16 second[5];
    u8 pad30[0xC];
} CharacterFlamethrowerPanel;

CharacterFlamethrowerPanel *textureScrollControlCreate(s32 identity, s32 dimensions, s32 position, s32 doubled) {
    CharacterFlamethrowerPanel *node;
    CharacterFlamethrowerPanel *result;
    register s32 scaled_width;
    register s32 scaled_height;
    s32 index;

    node = (CharacterFlamethrowerPanel *)func_151957B0(sizeof(CharacterFlamethrowerPanel), &panelListFirst, &panelListLast);
    result = node;
    if (node != 0) {
        node->bindings = 0;
        for (index = 0; index < 5; index++) {
            node->first[index] = -1;
        }
        for (index = 0; index < 5; index++) {
            node->second[index] = -1;
        }
        node->identity = identity;
        scaled_width = ((dimensions >> 12) & 0xFFF) + 2;
        scaled_height = (dimensions & 0xFFF) + 2;
        if (doubled != 0) {
            scaled_width *= 2;
            scaled_height *= 2;
        }
        node->position[0] = (position >> 12) & 0xFFF;
        node->position[1] = position & 0xFFF;
        node->width = scaled_width;
        node->height = scaled_height;
        node->position[0] *= 8;
        node->position[1] *= 8;
        node->active = 1;
    }
    return result;
}
s16 func_15195A84(s16 index, s32 panel, s32 dimensions, s32 doubled) {
    return index;
}
s32 displayListFindTextureTileSize(s32, s32, s32, s32 *);

s32 func_15195AA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 dimensions;
    s32 position;
    s32 index;
    s32 count;
    s32 occurrence;
    s32 slot;
    s32 first;
    CharacterFlamethrowerPanel *panel;

    occurrence = arg3;
    panel = 0;
    if (arg0 == 0) {
        return 0;
    }
    if (arg3 == -1) {
        occurrence = 0;
    }
    do {
        index = displayListFindTextureTileSize(arg0, arg1, occurrence, &count);
        if (arg4 != 0) {
        } // FAKE: empty read of arg4 so uopt gives it a register with entry lw / exit sw of its home
        if (index == -1) {
            arg3 = 0;
        } else {
            if (arg1 == 0) {
                arg1 = nextAutoPanelKey;
            }
            dimensions = ((Gfx *)arg0)[index].words.w1;
            position = ((Gfx *)arg0)[index].words.w0;
            panel = (CharacterFlamethrowerPanel *)panelListFirst;
            while (panel != 0 && panel->identity != 0) {
                panel = (CharacterFlamethrowerPanel *)panel->links.previous;
            }
            if (panel == 0) {
                panel = textureScrollControlCreate(arg1, dimensions, position, arg2);
                if (panel != 0) {
                    arg4 = 0;
                    panel->scrollSpeedX = arg6;
                    panel->scrollSpeedY = arg7;
                } else {
                    return 0;
                }
            } else {
                index = func_15195A84((s16)index, (s32)panel, dimensions, arg2);
                arg4 = 0;
            }
            if (panel->active < count) {
                panel->active = count;
            }
            if (arg5 == 0) {
                first = 0;
                while (first < 5 && panel->first[first] != -1) {
                    first++;
                }
                if (first < 5) {
                    panel->first[first] = index;
                    panel->pad30[first] = count;
                }
            } else {
                slot = 0;
                while (slot < 5 && panel->second[slot] != -1) {
                    slot++;
                }
                if (slot < 5) {
                    panel->second[slot] = index;
                    panel->pad30[slot + 5] = count;
                }
            }
            occurrence++;
        }
    } while (arg3 == -1);
    slot = nextAutoPanelKey; // FAKE: dead loop counter holds the key so the tail needs no CSE temp word (frame 0x60 with 8 locals)
    if (arg1 == slot) {
        nextAutoPanelKey = slot - 1;
    }
    return (s32)panel;
}
typedef struct CharacterFlamethrowerBinding {
    CharacterFlamethrowerListNode links;
    s32 identity;
    u16 kind;
    u8 flags;
    u8 padF;
    struct CharacterFlamethrowerBinding *next;
} CharacterFlamethrowerBinding;

void textureScrollControlAddBinding(CharacterFlamethrowerDispatch *owner, s32 identity, s32 kind, s32 flags) {
    CharacterFlamethrowerBinding *tail;
    CharacterFlamethrowerBinding *node;

    node = owner->bindings;
    if (node != 0) {
        tail = node;
        do {
            if (identity == tail->identity && kind == tail->kind) {
                return;
            }
            node = tail->next;
            if (node != 0) {
                tail = node;
                node = node->next;
            }
        } while (node != 0);
        node = (CharacterFlamethrowerBinding *)func_151957B0(sizeof(CharacterFlamethrowerBinding), &bindingListFirst, &bindingListLast);
        tail->next = node;
    } else {
        node = (CharacterFlamethrowerBinding *)func_151957B0(sizeof(CharacterFlamethrowerBinding), &bindingListFirst, &bindingListLast);
        owner->bindings = node;
    }
    node->identity = identity;
    node->kind = kind;
    node->flags = flags;
    node->next = 0;
}
extern u8 gamePaused;

CharacterFlamethrowerPanel *textureScrollControlBindDisplayList(s32 commands, s32 texture, s32 doubled, s32 occurrenceArg, s32 forceNew, s32 scrollSpeedX, s32 scrollSpeedY) {
    s32 dimensions;
    s32 index;
    s32 position;
    s32 count;
    s32 occurrence;
    s32 key;
    CharacterFlamethrowerPanel *panel;

    occurrence = occurrenceArg;
    if (commands == 0) {
        return 0;
    }
    if (gamePaused != 0) {
        return 0;
    }
    if (occurrenceArg == -1) {
        occurrence = 0;
    }
    do {
        index = displayListFindTextureTileSize(commands, texture, occurrence, &count);
        if (index == -1) {
            occurrenceArg = 0;
        } else {
            if (texture == 0) {
                texture = nextAutoPanelKey;
            }
            if (forceNew != 0) {
                key = -1;
            } else {
                key = texture;
            }
            panel = (CharacterFlamethrowerPanel *)panelListFirst;
            while (panel != 0 && key != panel->identity) {
                panel = (CharacterFlamethrowerPanel *)panel->links.previous;
            }
            dimensions = ((Gfx *)commands)[index].words.w1;
            position = ((Gfx *)commands)[index].words.w0;
            if (panel == 0) {
                panel = textureScrollControlCreate(texture, dimensions, position, doubled);
                if (panel != 0) {
                    forceNew = 0;
                    panel->scrollSpeedX = scrollSpeedX;
                    panel->scrollSpeedY = scrollSpeedY;
                } else {
                    return 0;
                }
            } else {
                index = func_15195A84((s16)index, (s32)panel, dimensions, doubled);
                forceNew = 0;
            }
            if (panel->active < count) {
                panel->active = count;
            }
            textureScrollControlAddBinding((CharacterFlamethrowerDispatch *)panel, commands, index, count);
            occurrence++;
        }
    } while (occurrenceArg == -1);
    if (texture == nextAutoPanelKey) {
        nextAutoPanelKey--;
    }
    return panel;
}


CharacterFlamethrowerPanel *func_15195FB0(
    CharacterFlamethrowerDispatch *owner,
    s32 texture,
    s32 doubled,
    s32 occurrence,
    s32 forceNew,
    s32 scrollSpeedX,
    s32 scrollSpeedY
) {
    return textureScrollControlBindDisplayList(owner->unk1C, texture, doubled, occurrence, forceNew, scrollSpeedX, scrollSpeedY);
}

extern s32 frameTicks;

void textureScrollControlsUpdate(s32 listA, s32 listB) {
    s32 index;
    u32 commands[8];
    CharacterFlamethrowerPanel *panel;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 tileX;
    s32 tileY;
    s32 count;
    s32 slot;
    s32 offset;
    CharacterFlamethrowerBinding *binding;

    panel = (CharacterFlamethrowerPanel *)panelListFirst;
    if (panel != 0) {
        do {
            width = panel->width;
            height = panel->height;
            x = panel->position[0];
            y = panel->position[1];
            tileX = x / 8 + 2;
            tileY = y / 8 + 2;
            if (tileX >= width) {
                tileX -= width;
            }
            if (tileY >= height) {
                tileY -= height;
            }
            for (count = 0; count < 8 && count < panel->active; count++) {
                commands[count] = ((tileX & 0xFFF) << 12) | 0xF2000000 | (tileY & 0xFFF);
                tileX /= 2;
                tileY /= 2;
            }
            width *= 8;
            height *= 8;
            if (gamePaused == 0) {
                x += (s8)panel->scrollSpeedX * frameTicks;
                y += (s8)panel->scrollSpeedY * frameTicks;
            }
            if (x < 0) x += width;
            else if (x >= width) x -= width;
            if (y < 0) y += height;
            else if (y >= height) y -= height;
            panel->position[0] = x;
            panel->position[1] = y;
            for (slot = 0; slot < 5 && panel->first[slot] != -1; slot++) {
                index = panel->first[slot];
                count = 0;
                if (panel->pad30[slot] > 0) {
                    do {
                        offset = index + count * 2;
                        ((Gfx *)listA)[offset].words.w0 = commands[count];
                        count++;
                    } while (count < panel->pad30[slot]);
                }
            }
            for (slot = 0; slot < 5 && panel->second[slot] != -1; slot++) {
                index = panel->second[slot];
                count = 0;
                if (panel->pad30[slot + 5] > 0) {
                    do {
                        offset = index + count * 2;
                        ((Gfx *)listB)[offset].words.w0 = commands[count];
                        count++;
                    } while (count < panel->pad30[slot + 5]);
                }
            }
            binding = panel->bindings;
            if (binding != 0) {
                do {
                    index = binding->kind;
                    for (count = 0; count < binding->flags; count++) {
                        offset = index + count * 2;
                        ((Gfx *)binding->identity)[offset].words.w0 = commands[count];
                    }
                    binding = binding->next ? binding->next : 0;
                } while (binding != 0);
            }
            panel = (CharacterFlamethrowerPanel *)panel->links.previous;
        } while (panel != 0);
    }
}

void textureScrollControlSetSpeed(CharacterFlamethrowerControl *control, s32 scrollSpeedX, s32 scrollSpeedY) {
    if (control != 0) {
        control->scrollSpeedX = scrollSpeedX;
        control->scrollSpeedY = scrollSpeedY;
    }
}
void characterFlamethrowerJetDestroy(void *effect) {
    void *state;
    s8 hookIndexA;
    s8 hookIndexB;

    state = *(void **)((u8 *)effect + 0x98);
    hookIndexA = *(s8 *)((u8 *)state + 0x65);
    if (hookIndexA != -1) {
        jetDestroyHooks2[hookIndexA](effect);
    }
    hookIndexB = *(s8 *)((u8 *)state + 0x62);
    if (hookIndexB != -1) {
        jetDestroyHooks[hookIndexB](effect);
    }
    func_151478F4(effect);
}
void characterFlamethrowerJetDestroyFree(void *effect) {
    void *state;
    s8 hookIndexA;
    s8 hookIndexB;

    state = *(void **)((u8 *)effect + 0x98);
    hookIndexA = *(s8 *)((u8 *)state + 0x65);
    if (hookIndexA != -1) {
        jetDestroyHooks2[hookIndexA](effect);
    }
    hookIndexB = *(s8 *)((u8 *)state + 0x62);
    if (hookIndexB != -1) {
        jetDestroyHooks[hookIndexB](effect);
    }
    func_15147928(effect);
}
typedef struct CharacterFlamethrowerJetTemplate {
    s16 lifetime;
    f32 gravity;
    f32 pointRate;
    u8 shade;
    s32 id;
    u8 boneIndex;
    Vec3f baseOffset;
    Vec3f tipOffset;
    s8 velocityScaleIndex;
    u8 lifeDecay;
    u8 pointLife;
    u8 pointDelay;
    f32 spinRate;
    f32 baseSpin;
    s8 spawnHookIndex;
    s8 keepAliveHookIndex;
    s8 destroyHookIndex;
    s8 soundIndex;
    s8 updateHookIndex;
    s8 destroyHookIndex2;
    s8 updateHookIndex2;
    u16 kind;
    u8 flameStyleIndex;
    u8 flameSpawnLife;
    f32 flameRate;
    u8 burstPresetIndex;
    f32 burstRate;
    u8 emissionPresetIndex;
    f32 emissionRate;
    u8 oldestFadeCount;
    u8 oldestFadeStep;
    u8 newestFadeCount;
    u8 newestFadeStep;
} CharacterFlamethrowerJetTemplate;

typedef struct CharacterFlamethrowerJet {
    void *owner;
    u8 ownerUniqueId;
    u8 boneIndex;
    s8 flags;
    s8 velocityScaleIndex;
    Vec3f baseOffset;
    Vec3f tipOffset;
    Vec3f worldPosition;
    Vec3f worldTipPosition;
    f32 velocityScale;
    f32 carryTime;
    f32 gravity;
    f32 targetVelocityScale;
    f32 pointRate;
    f32 pendingPoints;
    u8 textureOffset;
    u8 shade;
    u8 lifeDecay;
    u8 pointLife;
    u8 pointDelay;
    f32 spinRate;
    f32 baseSpin;
    s8 spawnHookIndex;
    s8 keepAliveHookIndex;
    s8 destroyHookIndex;
    s8 soundIndex;
    s8 updateHookIndex;
    s8 destroyHookIndex2;
    s16 sound;
    s8 updateHookIndex2;
    u8 flameStyleIndex;
    u8 flameSpawnLife;
    f32 flameRate;
    f32 pendingFlames;
    u8 burstPresetIndex;
    f32 burstRate;
    f32 pendingBursts;
    u8 emissionPresetIndex;
    f32 emissionRate;
    f32 pendingEmissions;
    u8 oldestFadeCount;
    u8 oldestFadeStep;
    u8 newestFadeCount;
    u8 newestFadeStep;
} CharacterFlamethrowerJet;

typedef struct CharacterFlamethrowerJetSpawn {
    f32 position[3];
    s16 lifetime;
    u16 kind;
    s32 flags;
    u8 mode;
    u8 id;
} CharacterFlamethrowerJetSpawn;

extern CharacterFlamethrowerJetTemplate characterFlamethrowerJetTemplates[];
extern f32 (*jetVelocityScaleFns[])(void *, s32);
extern void (*jetSpawnHooks[])(void *);
extern s16 (*jetSoundFns[])(void);
void matrixTransformOffset(f32 *, f32 *, s32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

void *characterFlamethrowerJetCreate(void *owner, s32 templateIndex, u8 option, s32 extra) {
    s8 kind;
    CharacterFlamethrowerJetSpawn spawn;
    CharacterFlamethrowerJet local;
    void *result;
    s32 matrix;
    CharacterFlamethrowerJetTemplate *entry;
    CharacterFlamethrowerJet *jet;

    if (owner == NULL) {
        return NULL;
    }
    if (*(s32 *)((u8 *)owner + 0x1D4) == 0) {
        return NULL;
    }
    local.owner = owner;
    entry = &characterFlamethrowerJetTemplates[templateIndex];
    local.ownerUniqueId = *(u8 *)((u8 *)owner + 0x3B);
    local.flags = 2;
    local.textureOffset = 0;
    local.pendingPoints = 0.0f;
    local.pendingFlames = 0.0f;
    local.pendingBursts = 0.0f;
    local.pendingEmissions = 0.0f;
    local.spawnHookIndex = entry->spawnHookIndex;
    local.keepAliveHookIndex = entry->keepAliveHookIndex;
    local.destroyHookIndex = entry->destroyHookIndex;
    spawn.lifetime = entry->lifetime;
    local.gravity = entry->gravity;
    local.pointRate = entry->pointRate;
    local.shade = entry->shade;
    spawn.id = entry->id;
    local.boneIndex = entry->boneIndex;
    local.baseOffset = entry->baseOffset;
    local.tipOffset = entry->tipOffset;
    local.velocityScaleIndex = entry->velocityScaleIndex;
    local.lifeDecay = entry->lifeDecay;
    local.pointLife = entry->pointLife;
    local.pointDelay = entry->pointDelay;
    spawn.kind = entry->kind;
    local.flameSpawnLife = entry->flameSpawnLife;
    local.burstPresetIndex = entry->burstPresetIndex;
    local.emissionPresetIndex = entry->emissionPresetIndex;
    local.soundIndex = entry->soundIndex;
    local.spinRate = entry->spinRate;
    local.baseSpin = entry->baseSpin;
    local.flameRate = entry->flameRate;
    local.burstRate = entry->burstRate;
    local.emissionRate = entry->emissionRate;
    local.updateHookIndex = entry->updateHookIndex;
    local.destroyHookIndex2 = entry->destroyHookIndex2;
    local.updateHookIndex2 = entry->updateHookIndex2;
    local.flameStyleIndex = entry->flameStyleIndex;
    local.oldestFadeCount = entry->oldestFadeCount;
    local.oldestFadeStep = entry->oldestFadeStep;
    local.newestFadeCount = entry->newestFadeCount;
    local.newestFadeStep = entry->newestFadeStep;
    if (local.soundIndex != -1) {
        local.sound = jetSoundFns[local.soundIndex]();
    } else {
        local.sound = 0;
    }
    matrix = *(s32 *)((u8 *)local.owner + 0x1D4) + (local.boneIndex << 6);
    matrixTransformOffset(&local.baseOffset.x, &local.worldPosition.x, matrix);
    matrixTransformOffset(&local.tipOffset.x, &local.worldTipPosition.x, matrix);
    spawn.flags = 3;
    spawn.position[0] = local.worldPosition.x;
    spawn.position[1] = local.worldPosition.y;
    spawn.position[2] = local.worldPosition.z;
    local.carryTime = 0.0f;
    result = func_15147A80(&spawn, (void *)0x90, 0x24, 2, 2, 2, 0, 0, 0,
                           option, extra);
    if (result != NULL) {
        jet = *(CharacterFlamethrowerJet **)((u8 *)result + 0x98);
        func_10022EC0(*(CharacterFlamethrowerJet **)((u8 *)result + 0x98),
                      &local, 0x90);
        kind = jet->velocityScaleIndex;
        if (kind != -1) {
            jet->velocityScale = jetVelocityScaleFns[kind](result, kind);
        } else {
            jet->velocityScale = 0.0f;
        }
        if (local.spawnHookIndex != -1) {
            jetSpawnHooks[local.spawnHookIndex](result);
        }
    }
    return result;
}

extern f32 frameDelta;

#ifdef NON_MATCHING
typedef struct D3YMidPoint {
    Vec3f position;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 spin;
    s16 life;
    s8 delay;
    u8 alpha;
    u8 unk20;
    u8 emitted;
    u8 pad22[2];
} D3YMidPoint;

typedef struct D3YMidJet {
    char pad0[6];
    u8 flags;
    char pad7[0x39];
    f32 gravity;
    char pad44[0xE];
    u8 lifeDecay;
    char pad53[5];
    f32 spinRate;
    char pad5C[5];
    s8 keepAliveHookIndex;
    char pad62[2];
    s8 update64;
    char pad65[3];
    s8 update68;
    char pad69;
    u8 flameSpawnLife;
    char pad6B[0x21];
    u8 oldestFadeCount;
    u8 oldestFadeStep;
    u8 newestFadeCount;
    u8 newestFadeStep;
} D3YMidJet;

extern void (*jetUpdateHooks[])(void *);
extern void (*jetUpdateHooks2[])(void *);
extern s32 (*jetKeepAliveHooks[])(void *);
void characterFlamethrowerJetSpawnFlameSprites(CharacterFlamethrowerActor *arg0, s32 arg1);

s32 func_15196748(CharacterFlamethrowerActor *arg0) {
    D3YMidJet *jet;
    D3YMidPoint *points;
    s32 index;
    s16 count;
    u8 step3;
    s32 step;

    jet = (D3YMidJet *)arg0->state;
    points = (D3YMidPoint *)arg0->points;
    if (arg0->pointCount < 2 && (jet->flags & 1)) {
        return 0;
    }
    index = arg0->point_end;
    if (index != arg0->point_index) {
        do {
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            points[index].vy += jet->gravity * frameDelta;
            points[index].position.x += points[index].vx * frameDelta;
            points[index].position.y += points[index].vy * frameDelta;
            points[index].position.z += points[index].vz * frameDelta;
            points[index].alpha = 0xFF;
            if (points[index].delay > 0) {
                points[index].delay -= frameTicks;
            } else {
                points[index].life -= jet->lifeDecay * frameTicks;
            }
            if (points[index].life < jet->flameSpawnLife && points[index].emitted == 0) {
                characterFlamethrowerJetSpawnFlameSprites(arg0, index);
            }
            points[index].spin += jet->spinRate * frameDelta;
            if (points[index].life < 0) {
                jet->flags &= ~2;
                while (index != arg0->point_index) {
                    arg0->point_index++;
                    if (arg0->point_index == arg0->point_capacity) {
                        arg0->point_index = 0;
                    }
                    arg0->pointCount--;
                }
                points[arg0->point_index].life = 0;
            }
        } while (index != arg0->point_index);
    }
    index = arg0->point_index;
    step = jet->flags; // FAKE: step doubles as the flags temp so the PRE'd flags load shares v1 with the loop-2 step
    if (step & 2) {
        step = 0;
        count = jet->oldestFadeCount;
        do {
            points[index].alpha = step;
            index++;
            { typedef int D3YT; } // FAKE: as1 block boundary after index++ (loop-2 sll/addiu order)
            step += jet->oldestFadeStep;
            step &= 0xFF;
            if (index == arg0->point_capacity) {
                index = 0;
            }
        } while (--count != 0 && index != arg0->point_end);
        step = jet->flags;
    }
    if (step & 4) {
        step3 = 0;
        count = jet->newestFadeCount;
        index = arg0->point_end - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        do {
            points[index].alpha = (points[index].alpha * step3) >> 8;
            index--;
            step3 += jet->newestFadeStep;
            do {} while (0); // FAKE: whole-file ugen side effect (Q1661): keeps characterFlamethrowerJetDraw's vtx reloads with the scope above
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
        } while (--count != 0 && index != arg0->point_end);
    }
    if (jet->update64 != -1) {
        jetUpdateHooks[jet->update64](arg0);
    }
    if (jet->update68 != -1) {
        jetUpdateHooks2[jet->update68](arg0);
    }
    if (jet->keepAliveHookIndex != -1) {
        if (jetKeepAliveHooks[jet->keepAliveHookIndex](arg0) == 0) {
            return 0;
        }
    }
    if (arg0->pointCount > 0) {
        arg0->last_position = points[arg0->point_index].position;
    } else {
        arg0->last_position.x = 0.0f;
        arg0->last_position.y = 0.0f;
        arg0->last_position.z = 0.0f;
    }
    return 1;
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/effects/characterflamethrower/func_15196748.s")
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/effects/characterflamethrower/func_15196B4C.s")
typedef struct CharacterFlamethrowerBeamCamera {
    u8 unknown0[0x2F8];
    Vec3f position;
    u8 unknown304[0x69C];
} CharacterFlamethrowerBeamCamera;
extern CharacterFlamethrowerBeamCamera *cameras;
typedef struct CharacterFlamethrowerRibbonNode {
    Vec3f position;
    u8 padC[0xC];
    f32 width;
    s16 intensity;
    u8 pad1E;
    u8 alpha;
    u8 texture;
    u8 pad21[3];
} CharacterFlamethrowerRibbonNode;

typedef struct CharacterFlamethrowerRibbonStyle {
    u8 pad0[0x51];
    u8 shade;
    u8 pad52[0xA];
    f32 width;
} CharacterFlamethrowerRibbonStyle;

typedef struct CharacterFlamethrowerTexel {
    s32 texel;
    u16 width;
    u16 height;
    u8 field8;
    u8 field9;
    u8 format;
} CharacterFlamethrowerTexel;

typedef struct CharacterFlamethrowerTexture {
    s32 *image;
    u8 format;
    u16 width;
    u16 height;
    u8 field8;
    u8 field9;
} CharacterFlamethrowerTexture;

void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 effectGfxSetTexture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern CharacterFlamethrowerTexel jetRibbonTexture;
extern s32 textureLutMode;

Gfx *characterFlamethrowerJetDraw(u8 *actor, Gfx *gdl, s16 cameraIndex) {
    Vtx_t *vtx;
    CharacterFlamethrowerRibbonNode *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    CharacterFlamethrowerRibbonStyle *settings;
    Vec3f *camera;
    f32 length;
    s32 tc;
    Vec3f normal;
    s32 index;
    u8 curTexture;
    u8 nextTexture;
    u8 flag;
    u8 alpha;
    f32 width;
    s32 previous;

    if (*(s8 *)(actor + 0x2C) >= 2) {
        doubleBufferAcquire(actor + 0x84, cameraIndex, (actor[0x25] * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &cameras[cameraIndex].position;
            settings = *(CharacterFlamethrowerRibbonStyle **)(actor + 0x98);
            records = *(CharacterFlamethrowerRibbonNode **)(actor + 0x94);
            flag = 1;
            {
                CharacterFlamethrowerTexture texture;
                s32 texel;

                texel = jetRibbonTexture.texel;
                texture.image = &texel;
                texture.format = jetRibbonTexture.format;
                texture.width = jetRibbonTexture.width;
                texture.height = jetRibbonTexture.height;
                texture.field8 = jetRibbonTexture.field8;
                texture.field9 = jetRibbonTexture.field9;
                gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)&texture, 0, 0, 0x100, 0x100, 0, 4, 0, &flag, 3);
            }
            gdl = effectGfxSetEnvColor(gdl, settings->shade, settings->shade, settings->shade, 0xFF, &flag);
            gdl = effectGfxSetGeometryMode(gdl, 1, 0x160600);
            gdl = effectGfxSetCombine(gdl, 0xB, &flag);
            gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (*(u16 *)(actor + 0x1E) & 2) {
                index = *(s8 *)(actor + 0x2E) - 1;
                if (index < 0) {
                    index = actor[0x25] - 1;
                }
                cur = *(Vec3f *)(actor + 0x10);
                next = records[index].position;
                curTexture = nextTexture = records[index].texture;
                width = settings->width;
            } else {
                previous = *(s8 *)(actor + 0x2E) - 1;
                if (previous < 0) {
                    previous = actor[0x25] - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = actor[0x25] - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                curTexture = records[previous].texture;
                nextTexture = records[index].texture;
                width = records[index].width;
            }
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            if (length == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = width / length;

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            tc = (curTexture + 0x100) << 6;
            alpha = (records[index].intensity * records[index].alpha) >> 8;
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x47C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x4000;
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
                length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                if (length == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = records[index].width / length;

                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                tc = (nextTexture + 0x100) << 6;
                alpha = (records[index].intensity * records[index].alpha) >> 8;
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x47C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x4000;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                curTexture = nextTexture;
                previous = index;
                index--;
                if (index < 0) {
                    index = actor[0x25] - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                nextTexture = records[index].texture;
            } while (previous != *(s8 *)(actor + 0x2D));
        }
    }
    return gdl;
}
f32 func_151979F8(s32 unused) {
    return D_800A8AA4;
}
extern s32 jetPowerTunableName;
extern s32 characterFlamethrowerSourcePath;
extern f32 D_800A8AA8;

f32 func_15197A0C(s32 unused) {
    return (f32)tunableParamMidpoint(0xA, &jetPowerTunableName, 1, 0x1F4, &characterFlamethrowerSourcePath, 0x8CC) * D_800A8AA8;
}

extern f32 D_800A8AAC;

f32 func_15197A68(s32 unused) {
    return D_800A8AAC;
}

void func_15197A7C(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerLocal payload;

    if (actor != 0) {
        payload.actor = actor;
        payload.uniqueId = actor->uniqueId;
        func_15147D64(&payload, 8, actor);
    }
}

s32 effectBeamIntegrateMotion(void *effect) {
    f32 damp1;
    f32 grav;
    f32 damp2;

    damp1 = *(f32 *)((u8 *)effect + 0x15C);
    grav = *(f32 *)((u8 *)effect + 0x158);
    damp2 = *(f32 *)((u8 *)effect + 0x160);
    *(f32 *)((u8 *)effect + 0x140) *= damp1;
    *(f32 *)((u8 *)effect + 0x144) += grav * frameDelta;
    *(f32 *)((u8 *)effect + 0x148) *= damp1;
    *(f32 *)((u8 *)effect + 0x14C) *= damp2;
    *(f32 *)((u8 *)effect + 0x150) += grav * frameDelta;
    *(f32 *)((u8 *)effect + 0x154) *= damp2;
    *(f32 *)((u8 *)effect + 0x34) += *(f32 *)((u8 *)effect + 0x140) * frameDelta;
    *(f32 *)((u8 *)effect + 0x38) += *(f32 *)((u8 *)effect + 0x144) * frameDelta;
    *(f32 *)((u8 *)effect + 0x3C) += *(f32 *)((u8 *)effect + 0x148) * frameDelta;
    *(f32 *)((u8 *)effect + 0x40) += *(f32 *)((u8 *)effect + 0x14C) * frameDelta;
    *(f32 *)((u8 *)effect + 0x44) += *(f32 *)((u8 *)effect + 0x150) * frameDelta;
    *(f32 *)((u8 *)effect + 0x48) += *(f32 *)((u8 *)effect + 0x154) * frameDelta;
    return 1;
}
s32 effectQuadDampSizeFadeOut(void *effect) {
    f32 first;
    f32 second;
    f32 damping;

    second = *(f32 *)((u8 *)effect + 0x30);
    damping = *(f32 *)((u8 *)effect + 0x164);
    first = *(f32 *)((u8 *)effect + 0x2C);
    *(f32 *)((u8 *)effect + 0x30) = (f32) (second - (second * damping));
    *(f32 *)((u8 *)effect + 0x2C) = (f32) (first - (first * damping));
    if (*(s16 *)((u8 *)effect + 0x1C) < *(s16 *)((u8 *)effect + 0x168)) {
        *(s8 *)((u8 *)effect + 0x5C) = (s8) (*(s16 *)((u8 *)effect + 0x16A) * *(s16 *)((u8 *)effect + 0x1C));
    }
    return 1;
}
typedef struct CharacterFlamethrowerBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} CharacterFlamethrowerBeamVertex;

typedef struct CharacterFlamethrowerBeam {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} CharacterFlamethrowerBeam;



void *effectQuadVerticesBeam(CharacterFlamethrowerBeam *beam, s16 cameraIndex) {
    CharacterFlamethrowerBeamVertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

    doubleBufferAcquire(beam->buffers, cameraIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(beam->buffers[cameraIndex], beam->vertexTemplate, 0x40);
            func_10022EC0(beam->buffers[cameraIndex] + 0x40, beam->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    progress = beam->progress;
    dx = beam->end.x - beam->start.x;
    dy = beam->end.y - beam->start.y;
    dz = beam->end.z - beam->start.z;
    tip.x = beam->start.x + dx * progress;
    tip.y = beam->start.y + dy * progress;
    tip.z = beam->start.z + dz * progress;
    eye = &cameras[cameraIndex].position;
    dx = tip.x - beam->start.x;
    dy = tip.y - beam->start.y;
    dz = tip.z - beam->start.z;
    vx = beam->start.x - eye->x;
    vy = beam->start.y - eye->y;
    vz = beam->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = beam->start.x + nx;
    vertices->y = beam->start.y + ny;
    vertices->z = beam->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = beam->start.x - nx;
    vertices->y = beam->start.y - ny;
    vertices->z = beam->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}
typedef union CharacterFlamethrowerEvent {
    struct {
        CharacterFlamethrowerIdentity *identity;
        u8 generation;
    } removed;
    struct {
        CharacterFlamethrowerIdentity *first;
        CharacterFlamethrowerIdentity *second;
        u8 first_generation;
        u8 second_generation;
    } replaced;
} CharacterFlamethrowerEvent;

void characterFlamethrowerJetRequestFinish(CharacterFlamethrowerActor *);

void characterFlamethrowerJetHandleMessage(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 8) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            characterFlamethrowerJetRequestFinish(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (CharacterFlamethrowerIdentity *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
typedef struct CharacterFlamethrowerFlamePoint {
    Vec3f position;
    Vec3f origin;
    f32 radius;
    u8 pad1C[5];
    u8 emitted;
    u8 pad22[2];
} CharacterFlamethrowerFlamePoint;

typedef struct CharacterFlamethrowerFlameStyle {
    f32 width;
    f32 height;
    s16 life;
    s16 lifeRange;
} CharacterFlamethrowerFlameStyle;

typedef struct CharacterFlamethrowerFlamePacket {
    s8 kind;
    u8 pad1;
    s16 flags;
    s16 life;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 field14;
    f32 field18;
    Vec3f start;
    Vec3f end;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 pad46[0x12];
} CharacterFlamethrowerFlamePacket;

typedef struct CharacterFlamethrowerFlameMotion {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    s16 field1C;
    s16 field1E;
    f32 field20;
    f32 field24;
    u8 pad28[4];
    s16 field2C;
    u8 pad2E[2];
    Vec3f end;
    Vec3f start;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s16 field58;
    s16 field5A;
} CharacterFlamethrowerFlameMotion;

void *effectQuadCreateDefaultColors(void *, u8, u8, u8, u8, u8, s32, u8, s32);
extern CharacterFlamethrowerFlameStyle flameStyles[];
void characterFlamethrowerJetSpawnFlameSprites(CharacterFlamethrowerActor *arg0, s32 arg1) {
    u8 *state;
    CharacterFlamethrowerFlamePoint *points;
    CharacterFlamethrowerFlamePoint *current;
    CharacterFlamethrowerFlameStyle *style;
    CharacterFlamethrowerFlamePacket packet;
    CharacterFlamethrowerFlameMotion motion;
    s32 nextIndex;

    state = (u8 *)arg0->state;
    points = arg0->points;
    *(f32 *)(state + 0x70) += *(f32 *)(state + 0x6C);
    current = (CharacterFlamethrowerFlamePoint *)((u8 *)points + arg1 * 0x24);
    style = &flameStyles[state[0x69]];
    current->emitted = 1;
    nextIndex = arg1 + 1;
    if (arg1 + 1 == arg0->point_capacity) {
        nextIndex = 0;
    }
    if (*(f32 *)(state + 0x70) > 1.0f && nextIndex != arg0->point_end) {
        CharacterFlamethrowerFlamePoint *next;
        u32 rnd;
        u8 angleA;
        u8 angleB;
        f32 cosA;
        f32 sinA;
        f32 cosB;
        f32 sinB;
        f32 radius;
        void *result;

        packet.field8 = 0;
        motion.field20 = 25137.0f;
        motion.field24 = 6733.0f;
        motion.field2C = 0;
        packet.fieldC = (motion.field20 + motion.field24) * 0.5f;
        motion.field48 = *(f32 *)(state + 0x40);
        motion.field58 = 8;
        motion.field5A = 0x20;
        motion.field4C = 0.828f;
        motion.field50 = 0.753f;
        motion.field54 = -0.012f;
        motion.field0 = style->width * 30.090544f;
        motion.field4 = style->width * 18.355232f;
        motion.field1C = 0;
        packet.field14 = (motion.field0 + motion.field4) * 0.5f;
        motion.field8 = packet.field14;
        motion.fieldC = style->height * 3.96174f;
        motion.field10 = style->height * 2.919177f;
        motion.field14 = style->height * 8.116549f;
        motion.field1E = 0;
        packet.scale.x = 1.0f;
        packet.scale.z = 1.0f;
        packet.mode = 0x40000001;
        packet.field44 = 0xFF;
        packet.field45 = 0xFF;
        packet.field18 = (motion.fieldC + motion.field10) * 0.5f;
        motion.field18 = packet.field18;
        packet.scale.y = 0.0f;
        if (randomU32() & 1) {
            packet.kind = 0x13;
        } else {
            packet.kind = 0x14;
        }
        packet.color[0] = 0;
        packet.color[1] = 0;
        packet.color[2] = 0;
        packet.color[3] = 0x68;
        packet.flags = 0x301;
        next = (CharacterFlamethrowerFlamePoint *)((u8 *)points + nextIndex * 0x24);
        motion.end = next->origin;
        motion.start = current->origin;
        do {
            rnd = randomU32();
            angleA = rnd & 0xFF;
            rnd = randomU32();
            angleB = rnd & 0xFF;
            cosA = byteAngleSin(angleA - 0x40);
            sinA = byteAngleSin(angleA);
            cosB = byteAngleSin(angleB - 0x40);
            sinB = byteAngleSin(angleB);
            radius = next->radius * 0.8f;
            packet.life = randomU32() % (style->lifeRange + 1) + style->life;
            packet.start.x = next->position.x + radius * sinB * cosA;
            packet.start.y = next->position.y + -radius * cosB;
            packet.start.z = next->position.z + radius * sinB * sinA;
            packet.end.x = current->position.x + radius * sinB * cosA;
            packet.end.y = current->position.y + -radius * cosB;
            packet.end.z = current->position.z + radius * sinB * sinA;
            result = effectQuadCreateDefaultColors(&packet, 0xA, 0xB, 0, 9, ((randomU32() & 1) ? 1 : 0) | 2, 0x5C, 0xFF, 0);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
            }
            *(f32 *)(state + 0x70) -= 1.0f;
        } while (*(f32 *)(state + 0x70) > 1.0f);
    }
}

typedef struct CharacterFlamethrowerPoint {
    Vec3f position;
    u8 padC[0x18];
} CharacterFlamethrowerPoint;

typedef struct CharacterFlamethrowerCollisionActor {
    s32 active;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x1B];
    u8 generation;
    u8 pad3C[0x29];
    u8 disabled;
    u8 pad66[0x14];
    u16 unk7A;
    u8 pad7C[0x68];
    s16 radius;
    s16 height;
    s16 y_offset;
    u8 padEA[0x242];
} CharacterFlamethrowerCollisionActor;

extern CharacterFlamethrowerCollisionActor actors[];

s32 func_1505D024(void *, s32, u16, s32);
s32 func_1518D1C0(void *, s16, s16, u8, u8, s32, void *);
extern u8 characterFlamethrowerHitLabel;
extern f32 D_800CC2E4;
extern f32 D_800CC2E8;
extern f32 D_800CC2EC;
extern u16 D_800CC34A;
extern s16 D_800CC3B4;
extern s16 D_800CC3B6;
extern s16 D_800CC3B8;

s32 jetKeepAliveHitFirstActor(CharacterFlamethrowerActor *flame) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    s32 index;
    CharacterFlamethrowerCollisionActor *actor;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = flame->state;
    points = flame->points;
    actor = actors;
    index = flame->point_end;
    while (index != flame->point_index) {
        index--;
        if (index < 0) {
            index = flame->point_capacity - 1;
        }
        position = points[index].position;
        radius = actor->radius;
        height = actor->height;
        dx = position.x - actor->x;
        dz = position.z - actor->z;
        ratio = radius / height;
        scale = (1.0f + ratio) * 0.5f;
        dy = position.y - (actor->y + (f32)actor->y_offset);
        dy *= scale;
        distance = dx * dx + dy * dy + dz * dz;
        if (distance < radius * radius) {
            func_1505D024(actors, 0x60006, actor->unk7A, ((s32)state->identity - (s32)actors) / 0x32C);
            func_1518D1C0(actors, 0xB, 0, 1, ((u8 *)flame)[0xC], ((u8 *)flame)[1], &characterFlamethrowerHitLabel);
            while (index != flame->point_index) {
                flame->point_index++;
                if (flame->point_index == flame->point_capacity) {
                    flame->point_index = 0;
                }
                flame->pointCount--;
            }
        }
    }
    return 1;
}

s32 jetKeepAliveStopAtActors(CharacterFlamethrowerActor *flame) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    CharacterFlamethrowerCollisionActor *actor;
    s32 index;
    s32 i;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = flame->state;
    points = flame->points;
    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (actor->active == 0 || actor->disabled != 0 || state->identity->uniqueId == actor->generation) {
            continue;
        }
        index = flame->point_end;
        while (index != flame->point_index) {
            index--;
            if (index < 0) {
                index = flame->point_capacity - 1;
            }
            position = points[index].position;
            radius = actor->radius;
            height = actor->height;
            dx = position.x - actor->x;
            dz = position.z - actor->z;
            ratio = radius / height;
            scale = (1.0f + ratio) * 0.5f;
            dy = position.y - (actor->y + (f32)actor->y_offset);
            dy *= scale;
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < radius * radius + 2500.0f) {
                while (index != flame->point_index) {
                    flame->point_index++;
                    if (flame->point_index == flame->point_capacity) {
                        flame->point_index = 0;
                    }
                    flame->pointCount--;
                }
            }
        }
    }
    return 1;
}

typedef struct CharacterFlamethrowerGroups {
    u8 ids[3];
} CharacterFlamethrowerGroups;

extern CharacterFlamethrowerGroups jetTouchedEffectKinds;
extern u8 effectListHeads[];
extern s8 effectTraversalDepth;
extern void *effectTraversalNext[];
extern u8 effectResourceSlots[];
void effectResourceSlotLoad(u8); // FAKE: callee prototype steer (definition takes s32): li a0,5 instead of reusing the hoisted 5 (Q1674)
s32 collisionNearestGroundBelow(s32, s32, s32, s32 *);

typedef struct D3YSmallPoint {
    Vec3f position;
    u8 padC[0xC];
    f32 radius;
    u8 pad1C[8];
} D3YSmallPoint;

s32 jetKeepAliveMoveTouchedEffects(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerIdentity *owner;
    D3YSmallPoint *points[1]; // FAKE: one-element array keeps points in its stack home (a plain local would win an s-register ahead of the hoisted constants)
    void *head;
    void *node;
    s32 i;
    s32 index;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerGroups groups;
    Vec3f position;

    state = arg0->state;
    points[0] = arg0->points;
    groups = jetTouchedEffectKinds;
    owner = state->identity;
    if (*(void **)((u8 *)owner + 0x31C) == 0) {
        return 0;
    }
    if (*(u8 *)(*(u8 **)((u8 *)owner + 0x31C) + 0x58) != 1) {
        *(u16 *)((u8 *)owner + 0x2F8) &= 0xFEFF;
        return 0;
    }
    for (i = 0; i < 3; i++) {
        head = *(void **)(effectListHeads + groups.ids[i] * 4);
        node = head;
        if (head != NULL) {
            index = arg0->point_end;
            effectTraversalDepth++;
            for (; node != NULL; node = effectTraversalNext[effectTraversalDepth]) {
                effectTraversalNext[effectTraversalDepth] = *(void **)((u8 *)node + 8);
                x = *(f32 *)((u8 *)node + 0x98);
                y = *(f32 *)((u8 *)node + 0x9C);
                z = *(f32 *)((u8 *)node + 0xA0);
                while (index != arg0->point_index) {
                    index--;
                    if (index < 0) {
                        index = arg0->point_capacity - 1;
                    }
                    position = points[0][index].position;
                    radius = points[0][index].radius;
                    dx = position.x - x;
                    dy = position.y - y;
                    dz = position.z - z;
                    if (dx * dx + dy * dy + dz * dz < radius * radius + 900.0f) {
                        effectResourceSlotLoad(5);
                        effectListMove(node, 0x18);
                        *(s8 *)((u8 *)node + 0xED) = 5;
                        *(s32 *)((u8 *)node + 0x94) = *(s32 *)(effectResourceSlots + 0x6C);
                        *(s16 *)((u8 *)node + 0x92) = 9;
                        *(f32 *)((u8 *)node + 0xB8) = 40.0f;
                        *(f32 *)((u8 *)node + 0xA8) = 40.0f;
                        *(f32 *)((u8 *)node + 0xB4) = 0.0f;
                        result = collisionNearestGroundBelow((s32)*(f32 *)((u8 *)node + 0x98), (s32)*(f32 *)((u8 *)node + 0x9C),
                                              (s32)*(f32 *)((u8 *)node + 0xA0), 0);
                        *(s8 *)((u8 *)node + 0x91) = 4;
                        *(f32 *)((u8 *)node + 0xC8) = (f32)result;
                    }
                }
            }
            effectTraversalDepth--;
        }
    }
    return 1;
}
void jetSoundStart(void) {
    func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void jetSoundUpdate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[9] = actor->points;
    u16 sound;

    if (actor->pointCount != 0) {
        sound = state->jetSound;
        if (sound != 0) {
            func_1000F91C(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void jetSoundStop(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    u16 sound;

    if (actor->pointCount != 0) {
        sound = state->jetSound;
        if (sound != 0) {
            func_100111C8(sound);
        }
    }
}

void func_15198D7C(s32 unused) {

}

typedef struct {
    f32 radius, speed, speedRange, size, sizeRange, growth, growthRange;
    s16 life, lifeRange, fade, fadeRange;
} CharacterFlamethrowerBurstPreset;
typedef struct {
    s32 words[7];
    s8 callback, endCallback;
    u8 pad1E[2];
} CharacterFlamethrowerBurstFlags;
typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    u8 pad14[4];
    u8 red, green, blue, alpha;
    u8 pad1C[4];
} CharacterFlamethrowerBurstMotion;
extern CharacterFlamethrowerBurstPreset burstPresets[];
f32 randomUnitFloat(void);

void characterFlamethrowerJetSpawnBurstParticles(CharacterFlamethrowerActor *actor, Vec3f *center) {
    CharacterFlamethrowerBurstFlags flags;
    f32 speed;
    f32 cosine1;
    CharacterFlamethrowerJetSpawn spawn;
    CharacterFlamethrowerBurstMotion motion;
    f32 sine1;
    f32 cosine2;
    f32 z;
    f32 sine2;
    f32 x;
    f32 y;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    CharacterFlamethrowerBurstPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)actor->state;
    preset = &burstPresets[state->burstPresetIndex];
    spawn.kind = 1;
    motion.green = 10;
    motion.blue = 255;
    motion.red = 40;
    motion.alpha = 130;
    *(Vec3f *)spawn.position = *(Vec3f *)actor->position;
    flags.words[0] = 0;
    flags.words[1] = 1;
    flags.words[2] = 0x160600;
    flags.words[3] = 3;
    flags.words[4] = 16;
    flags.words[5] = 128;
    flags.words[6] = 32;
    flags.callback = 0;
    flags.endCallback = 9;
    do {
        speed = randomUnitFloat() * preset->speedRange + preset->speed;
        rnd = randomU32();
        angle1 = rnd & 255;
        rnd = randomU32();
        angle2 = rnd & 255;
        cosine1 = byteAngleSin(angle1 - 64);
        sine1 = byteAngleSin(angle1);
        cosine2 = byteAngleSin(angle2 - 64);
        sine2 = byteAngleSin(angle2);
        x = center->x + preset->radius * sine2 * cosine1;
        y = center->y - preset->radius * cosine2;
        z = center->z + preset->radius * sine2 * sine1;
        spawn.id = randomU32() % (u32)(preset->fadeRange + 1) + preset->fade;
        spawn.lifetime = randomU32() % (u32)(preset->lifeRange + 1) + preset->life;
        motion.size = randomUnitFloat() * preset->sizeRange + preset->size;
        motion.growth = randomUnitFloat() * preset->growthRange + preset->growth;
        motion.velocity.x = (x - actor->position[0]) * speed;
        motion.velocity.y = (y - actor->position[1]) * speed;
        motion.velocity.z = (z - actor->position[2]) * speed;
        func_15147DA0(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0,
                     *((u8 *)actor + 0xC), *((u8 *)actor + 1));
        state->pendingBursts -= 1.0f;
    } while (state->pendingBursts > 1.0f);
}
typedef struct CharacterFlamethrowerEmissionPreset {
    f32 radius;
    f32 speed;
    f32 speed_range;
    s16 acceleration;
    s16 acceleration_range;
    s16 fade;
    s16 fade_range;
    s16 size;
    s16 size_range;
} CharacterFlamethrowerEmissionPreset;

typedef struct CharacterFlamethrowerEmission {
    void *texture;
    char pad4[8]; /* Read only with flags 0x100 or negative size; absent here. */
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
} CharacterFlamethrowerEmission;

extern u8 D_80090514[];
extern CharacterFlamethrowerEmissionPreset emissionPresets[];

void characterFlamethrowerJetSpawnEmissionParticles(CharacterFlamethrowerActor *actor, Vec3f *center) {
    f32 speed;
    CharacterFlamethrowerEmission packet;
    f32 cosine1;
    f32 sine1;
    f32 cosine2;
    f32 sine2;
    f32 x;
    f32 y;
    f32 z;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    CharacterFlamethrowerEmissionPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)actor->state;
    preset = &emissionPresets[state->emissionPresetIndex];
    packet.position[0] = actor->position[0];
    packet.position[1] = actor->position[1];
    packet.position[2] = actor->position[2];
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
    packet.callback = -1;
    packet.flags = 0x12;
    packet.frame = 0;
    packet.frame_rate = 0;
    packet.texture = D_80090514;
    packet.lifetime = 300;
    do {
        speed = randomUnitFloat() * preset->speed_range + preset->speed;
        rnd = randomU32();
        angle1 = rnd & 255;
        rnd = randomU32();
        angle2 = rnd & 255;
        cosine1 = byteAngleSin(angle1 - 64);
        sine1 = byteAngleSin(angle1);
        cosine2 = byteAngleSin(angle2 - 64);
        sine2 = byteAngleSin(angle2);
        x = center->x + preset->radius * sine2 * cosine1;
        y = center->y - preset->radius * cosine2;
        z = center->z + preset->radius * sine2 * sine1;
        packet.velocity_x = (x - actor->position[0]) * speed;
        packet.velocity_y = (y - actor->position[1]) * speed;
        packet.velocity_z = (z - actor->position[2]) * speed;
        packet.acceleration = randomU32() % (u32)(preset->acceleration_range + 1) + preset->acceleration;
        packet.fade = randomU32() % (u32)(preset->fade_range + 1) + preset->fade;
        packet.width = packet.height = randomU32() % (u32)(preset->size_range + 1) + preset->size;
        func_15167D84(&packet, 0, 0, -1, *((u8 *)actor + 0xC), *((u8 *)actor + 1));
        state->pendingEmissions -= 1.0f;
    } while (state->pendingEmissions > 1.0f);
}
void characterFlamethrowerJetRequestFinish(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;

    actor->unk30 = 0;
    actor->flags1E &= 0xFFFD;
    state->flags6 |= 1;
    state->flags6 |= 4;
}
extern u8 flameOwnerUniqueIds;
extern CharacterFlamethrowerSlot *flameOwnerScenePoints[];

void jetOwnerScenePointDeactivate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerIdentity *identity;
    s32 index;
    s32 found;
    u8 *ids;
    s32 uniqueId;

    state = actor->state;
    identity = state->identity;
    index = 0;
    found = 0;
    uniqueId = identity->uniqueId;
    ids = &flameOwnerUniqueIds;
    do {
        if (uniqueId == *ids) {
            found = 1;
        } else {
            index++;
            ids++;
        }
    } while ((found == 0) && (index < 6));
    if (found != 0) {
        flameOwnerScenePoints[index]->active = 0;
    }
}
void jetOwnerScenePointActivate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerIdentity *identity;
    s32 index;
    s32 found;
    u8 *ids;
    s32 uniqueId;

    state = actor->state;
    identity = state->identity;
    index = 0;
    found = 0;
    uniqueId = identity->uniqueId;
    ids = &flameOwnerUniqueIds;
    do {
        if (uniqueId == *ids) {
            found = 1;
        } else {
            index++;
            ids++;
        }
    } while ((found == 0) && (index < 6));
    if (found != 0) {
        flameOwnerScenePoints[index]->active = 1;
    }
}
typedef struct {
    CharacterFlamethrowerIdentity *owner;
    u8 generation, joint, flags, pad07;
    Vec3f first, second;
    u8 pad20[0x14];
    s8 initialize, field35, field36, sound;
    u8 field38, field39, size;
    u8 pad3B[0x11];
} CharacterFlamethrowerSeed;
typedef struct { s32 words[17]; } CharacterFlamethrowerRecord44;
typedef struct { s32 words[15]; } CharacterFlamethrowerRecord3C;
typedef struct {
    s32 kind;
    CharacterFlamethrowerSeed seed;
    u8 red, green, blue, alpha, flags;
    u8 pad55[3];
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
} CharacterFlamethrowerSetup;
typedef struct {
    CharacterFlamethrowerSeed seed;
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
    Vec3f firstPosition, secondPosition;
    f32 field128, field12C;
    u8 pad130[4];
    f32 field134, field138, field13C, size, minimum;
    void *light;
    f32 field14C;
    u8 flags, field151;
    s16 field152;
} CharacterFlamethrowerInitialState;
typedef struct {
    union {
        Vec3f vector;
        f32 values[3];
    } position;
    s16 lifetime;
    u16 kind;
    s32 flags;
    u8 mode, id;
    u8 pad16[6];
} CharacterFlamethrowerFullSpawn;

void matrixTransformOffsets(s32 *, s32 *, s32, s32);
s32 func_1519C09C(s32, f32 *, u8, u8, u8, u8, u8, s32);
extern void (*flameInitHooks[])(void *);
extern s16 (*flameSoundFns[])(void);

void *characterFlamethrowerCreate(s32 extraSize, CharacterFlamethrowerSetup *setup, u8 option, s32 extra) {
    CharacterFlamethrowerActor *result;
    CharacterFlamethrowerFullSpawn spawn;
    CharacterFlamethrowerInitialState initial;
    CharacterFlamethrowerIdentity *owner;
    Vec3f *inputs[2];
    Vec3f *outputs[2];
    CharacterFlamethrowerState *state;

    owner = setup->seed.owner;
    if (*(s32 *)((u8 *)owner + 0x1D4) == 0) {
        return NULL;
    }
    spawn.id = setup->kind;
    spawn.lifetime = 0x12C;
    spawn.kind = 0x12;
    spawn.flags = 0xE;
    spawn.mode = 0;
    initial.seed = setup->seed;
    inputs[0] = &initial.seed.first;
    inputs[1] = &initial.seed.second;
    outputs[0] = &initial.firstPosition;
    outputs[1] = &initial.secondPosition;
    matrixTransformOffsets((s32 *)inputs, (s32 *)outputs,
                   *(s32 *)((u8 *)owner + 0x1D4) + (initial.seed.joint << 6), 2);
    {
        s32 flag8;
        s32 flag4;
        s32 flag2;
        s32 flag32;
        s32 flags;

        spawn.position.vector = initial.firstPosition;
        initial.field128 = 0.0f;
        initial.field12C = 0.0f;
        initial.size = (f32)(u32)initial.seed.size;
        initial.minimum = -16384.0f;
        initial.first = setup->first;
        initial.field134 = 0.0f;
        initial.second = setup->second;
        initial.field138 = 0.0f;
        initial.third = setup->third;
        initial.field13C = 0.0f;
        initial.field14C = 0.0f;
        flags = setup->flags;
        flag8 = (flags & 8) ? 8 : 0;
        flag4 = (flags & 4) ? 4 : 0;
        flag2 = (flags & 2) ? 2 : 0;
        flag32 = (flags & 0x10) ? 0x20 : 0;
        initial.flags = flag32 | flag2 | flag4 | flag8;
        initial.field152 = 0;
        initial.field151 = 0;
        result = func_15147A80(&spawn, (void *)(extraSize + 0x158), 0x28,
                               0xC, 0xC, 0xC, 0, 0, 0, option, extra);
        if (result != NULL) {
            state = result->state;
            func_10022EC0(state, &initial, 0x154);
            if (initial.seed.sound != -1) {
                state->flameSound = flameSoundFns[initial.seed.sound]();
            } else {
                state->flameSound = 0;
            }
            if (initial.seed.initialize != -1) {
                flameInitHooks[initial.seed.initialize](result);
            }
            if (setup->flags & 1) {
                state->lightNode = (void *)func_1519C09C((s32)result, spawn.position.values,
                                   setup->red, setup->green, setup->blue, setup->alpha,
                                   option, extra);
            } else {
                state->lightNode = NULL;
            }
        }
    }
    return result;
}
void func_15199834(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerLocal payload;

    if (actor != 0) {
        payload.actor = actor;
        payload.uniqueId = actor->uniqueId;
        func_15147D64(&payload, 0x26, actor);
    }
}
void characterFlamethrowerHandleMessage(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 0x26) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            effectNodeDestroy(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (CharacterFlamethrowerIdentity *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
void characterFlamethrowerDestroy(void *actor) {
    characterFlamethrowerFinish(actor);
    func_151478F4(actor);
}
void characterFlamethrowerDestroyFree(void *actor) {
    characterFlamethrowerFinish(actor);
    func_15147928(actor);
}
void characterFlamethrowerFinish(void *actor) {
    CharacterFlamethrowerState *state;
    s8 hookIndexA;
    s8 hookIndexB;
    void *attached;

    state = ((CharacterFlamethrowerActor *)actor)->state;
    hookIndexA = state->finishHook;
    if (hookIndexA != -1) {
        flameFinishHooks[hookIndexA]();
    }
    hookIndexB = state->finishCallback;
    if (hookIndexB != -1) {
        flameFinishCallbacks[hookIndexB](actor);
    }
    attached = state->lightNode;
    if (attached != 0) {
        effectNodeDestroy(attached);
    }
    return;
}
typedef struct CharacterFlamethrowerMovingPoint {
    Vec3f position;
    Vec3f velocity;
    f32 size;
    u8 pad1C[4];
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} CharacterFlamethrowerMovingPoint;

typedef struct CharacterFlamethrowerShortPosition {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
} CharacterFlamethrowerShortPosition;

typedef struct CharacterFlamethrowerAttachment {
    u8 pad0[0x14];
    CharacterFlamethrowerShortPosition *position;
} CharacterFlamethrowerAttachment;

extern s32 (*flameKeepAliveHooks[])(CharacterFlamethrowerActor *);
extern void (*flameUpdateHooks[])(CharacterFlamethrowerActor *);
void ballisticStep(Vec3f *, Vec3f *, f32, f32);

s32 characterFlamethrowerAdvancePoints(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerMovingPoint *point;
    s32 index;
    CharacterFlamethrowerState *state;
    u8 *points;
    CharacterFlamethrowerShortPosition *position;
    CharacterFlamethrowerMovingPoint *head;

    state = actor->state;
    points = actor->points;
    state->flags150 &= ~0x10;
    if ((actor->pointCount < 2) && (actor->flags1E & 8)) {
        return 0;
    }
    if ((state->callback48 != -1) && (flameKeepAliveHooks[state->callback48](actor) == 0)) {
        return 0;
    }
    index = actor->point_end;
    if (index != actor->point_index) {
        do {
            index--;
            if (index < 0) {
                index = actor->point_capacity - 1;
            }
            point = (CharacterFlamethrowerMovingPoint *)(index * 0x28 + points);
            ballisticStep(&point->position, &point->velocity, state->gravity, frameDelta);
            point->size += state->size_rate * frameDelta;
        } while (index != actor->point_index);
    }
    {
        CharacterFlamethrowerAttachment *attachment = (CharacterFlamethrowerAttachment *)state->lightNode;
        if ((attachment != 0) && (actor->pointCount >= 2)) {
            s32 idx = actor->point_index;
            position = attachment->position;
            head = (CharacterFlamethrowerMovingPoint *)(idx * 0x28 + points);
            position->x = (s16)(s32)head->position.x;
            position->y = (s16)(s32)head->position.y;
            position->z = (s16)(s32)head->position.z;
        }
    }
    if (state->callback38 != -1) {
        flameUpdateHooks[state->callback38](actor);
    }
    state->flags150 &= ~1;
    if (actor->pointCount > 0) {
        actor->last_position = ((CharacterFlamethrowerMovingPoint *)points)[actor->point_index].position;
    } else {
        actor->last_position.x = 0.0f;
        actor->last_position.y = 0.0f;
        actor->last_position.z = 0.0f;
    }
    return 1;
}
typedef struct FxCf9C34Link {
    char pad0[0x1AA];
    s16 count;
} FxCf9C34Link;

typedef struct FxCf9C34Aux {
    char pad0[0x23D];
    u8 shift;
} FxCf9C34Aux;

typedef struct FxCf9C34Identity {
    s32 unk0;
    char pad4[0x10];
    Vec3f position;
    char pad20[0x1B];
    u8 unk3B;
    char pad3C[0x38];
    u8 flags74;
    char pad75[0x15F];
    u8 *joints;
    char pad1D8[0x140];
    FxCf9C34Aux *aux;
    FxCf9C34Link *link;
} FxCf9C34Identity;

typedef struct FxCf9C34State {
    FxCf9C34Identity *identity;
    u8 generation;
    u8 joint;
    char pad6[2];
    Vec3f anchor08;
    Vec3f anchor14;
    f32 gravity;
    f32 rate;
    char pad28[4];
    f32 value;
    f32 growth;
    char pad34[6];
    u8 alpha;
    char pad3B[0x55];
    Vec3f anchor90;
    f32 fieldA9C;
    f32 fieldAA0;
    s32 fieldA4;
    s32 fieldA8;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 angleRange;
    f32 growthBase;
    f32 growthRange;
    s16 alphaBase;
    s16 alphaRange;
    s16 tintA;
    s16 tintB;
    Vec3f anchorD4;
    f32 fieldE0;
    f32 fieldE4;
    s16 fadeBase;
    s16 fadeRange;
    s16 lifeBaseB;
    s16 lifeRangeB;
    f32 sizeBaseB;
    f32 sizeRangeB;
    f32 scaleBaseB;
    f32 scaleRangeB;
    f32 angleRangeB;
    f32 growthBaseB;
    f32 growthRangeB;
    s16 shortA;
    s16 shortB;
    Vec3f prevA;
    Vec3f prevB;
    f32 prevT;
    f32 accum;
    char pad130[8];
    f32 accumA;
    f32 accumB;
    char pad140[4];
    f32 texture;
    char pad148[8];
    u8 flags150;
    s8 counter;
    s16 timer;
} FxCf9C34State;

typedef struct FxCf9C34Slot {
    Vec3f position;
    Vec3f direction;
    f32 value;
    f32 length;
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} FxCf9C34Slot;

typedef struct FxCf9C34Actor {
    u8 pad0;
    u8 flags01;
    char pad2[0xA];
    u8 flags0C;
    char pad0D[3];
    Vec3f position;
    char pad1C[9];
    u8 capacity;
    char pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    char pad2F[0x65];
    FxCf9C34Slot *points;
    FxCf9C34State *state;
} FxCf9C34Actor;

typedef struct FxCf9C34Motion {
    f32 size;
    Vec3f velocity;
    f32 growth;
    f32 field14;
    u8 red, green, blue, alpha;
    s16 field1C, field1E;
} FxCf9C34Motion;

typedef struct FxCf9C34Packet {
    s32 word0;
    s32 word4;
    s16 kind;
    s16 life;
    s32 wordC;
    s32 word10;
    u8 color[7];
    u8 fade;
    u8 pad1C;
    u8 flags;
    s16 x, y, one;
    f32 unit;
    f32 a, b;
    Vec3f position;
    Vec3f zero;
    Vec3f velocity;
    f32 size;
    s32 word58;
    u8 pad5C[4];
    s8 tail[6];
    u8 pad66[0xA];
} FxCf9C34Packet;

typedef struct FxCf9C34Spawn {
    Vec3f position;
    s16 lifetime;
    u16 kind;
    s32 flags;
    s8 mode;
    u8 id;
    u8 pad16[6];
} FxCf9C34Spawn;

typedef struct FxCf9C34Tail {
    u8 one;
    u8 pad1;
    s16 life;
    u8 flag;
    u8 bit;
    s8 mode;
    u8 pad7[5];
} FxCf9C34Tail;

void actorGetFacingBasis(void *, void *, void *, void *, f32);
s32 func_15146078(void *, void *, void *);
void *func_151D8868(u8 *, s32, u8, s32);

s32 characterFlamethrowerUpdate(FxCf9C34Actor *actor) {
    FxCf9C34State *state;
    FxCf9C34Slot *points;
    FxCf9C34Identity *identity;
    Vec3f pos;
    Vec3f endPos;
    Vec3f vec280;
    Vec3f vec274;

    state = actor->state;
    points = actor->points;
    identity = state->identity;
    if (identity->unk0 == 0 || identity->unk3B != state->generation) {
        return 0;
    }
    if ((identity->flags74 & 0xF) == 0xF) {
        state->flags150 |= 0x10;
    } else {
        state->flags150 &= ~0x10;
    }
    if (identity->joints != 0) {
        Vec3f *in[4];
        Vec3f *out[4];

        in[0] = &state->anchor08;
        in[1] = &state->anchor14;
        in[2] = &state->anchor90;
        in[3] = &state->anchorD4;
        out[0] = &pos;
        out[1] = &endPos;
        out[2] = &vec280;
        out[3] = &vec274;
        matrixTransformOffsets((s32 *)in, (s32 *)out, (s32)identity->joints + (state->joint << 6), 4);
        state->flags150 &= ~1;
    } else {
        Vec3f fwd;
        Vec3f up;

        actorGetFacingBasis(identity, &fwd, &up, 0, 0.0f);
        pos.x = identity->position.x;
        pos.y = identity->position.y + 33.0f;
        pos.z = identity->position.z;
        endPos.x = fwd.x * 0.032f + pos.x;
        endPos.y = fwd.y * 0.032f + pos.y;
        endPos.z = fwd.z * 0.032f + pos.z;
        state->flags150 |= 1;
    }
    actor->position = pos;
    state->accum += state->rate * frameDelta;
    if (state->accum > 1.0f) {
        f32 inv;
        f32 t;
        f32 step;
        Vec3f deltaA;
        Vec3f deltaB;
        Vec3f a;
        Vec3f b;
        f32 da1, da2, da3, db1, db2, db3;

        inv = 1.0f / state->accum;
        t = state->prevT + frameDelta;
        step = t * inv;
        a = state->prevA;
        b = state->prevB;
        deltaA.x = pos.x - state->prevA.x;
        deltaA.y = pos.y - state->prevA.y;
        deltaA.z = pos.z - state->prevA.z;
        deltaB.x = endPos.x - state->prevB.x;
        deltaB.y = endPos.y - state->prevB.y;
        deltaB.z = endPos.z - state->prevB.z;
        da1 = deltaA.x * inv;
        da2 = deltaA.y * inv;
        da3 = deltaA.z * inv;
        db1 = deltaB.x * inv;
        db2 = deltaB.y * inv;
        db3 = deltaB.z * inv;
        do {
            FxCf9C34Slot *slot;

            slot = &points[actor->head];
            slot->position = a;
            slot->direction.x = b.x - a.x;
            slot->direction.y = b.y - a.y;
            slot->direction.z = b.z - a.z;
            slot->value = state->value;
            slot->length = 0.0f;
            slot->alpha = state->alpha;
            slot->texture = state->texture;
            ballisticStep(&slot->position, &slot->direction, state->gravity, t);
            slot->value += state->growth * t;
            actor->head++;
            if (actor->head == actor->capacity) {
                actor->head = 0;
            }
            actor->count++;
            if (actor->head == actor->tail) {
                actor->tail++;
                if (actor->tail == actor->capacity) {
                    actor->tail = 0;
                }
                actor->count--;
            }
            a.x += da1;
            a.y += da2;
            a.z += da3;
            b.x += db1;
            b.y += db2;
            b.z += db3;
            t -= step;
            state->accum -= 1.0f;
        } while (state->accum > 1.0f);
        state->prevA = a;
        state->prevB = b;
        state->prevT = t;
    }
    if (identity->joints != 0 && (identity->flags74 & 0xF) != 0xF) {
        state->accumA += (state->fieldA9C + randomUnitFloat() * state->fieldAA0) * frameDelta;
        if (state->accumA > 1.0f) {
            FxCf9C34Spawn spawn;
            FxCf9C34Motion motion;
            CharacterFlamethrowerBurstFlags flags;
            flags.words[0] = 0;
            flags.words[1] = 0x200005;
            flags.words[2] = 0x1F0600;
            flags.words[3] = 3;
            flags.words[4] = 0x22;
            flags.words[5] = 0x80;
            flags.words[6] = 0x20;
            flags.callback = 0;
            flags.endCallback = 7;
            spawn.kind = 0x15;
            spawn.flags = 1;
            spawn.mode = -1;
            motion.red = 0x68;
            motion.green = 0xA;
            motion.blue = 0xFF;
            motion.field14 = -10000.0f;
            motion.field1C = state->tintA;
            motion.field1E = state->tintB;
            do {
                spawn.id = randomU32() % (u32)(state->fieldA8 + 1) + state->fieldA4;
                spawn.lifetime = randomU32() % (u32)(state->lifeRange + 1) + state->lifeBase;
                motion.size = randomUnitFloat() * state->sizeRange + state->sizeBase;
                {
                    Vec3f dir;
                    Vec3f basisA;
                    Vec3f basisB;
                    f32 sinv, cosv;
                    f32 scale;

                    spawn.position = pos;
                    dir = vec280;
                    dir.x -= spawn.position.x;
                    dir.y -= spawn.position.y;
                    dir.z -= spawn.position.z;
                    if (func_15146078(&dir, &basisA, &basisB) != 0) {
                        scale = randomUnitFloat() * state->scaleRange + state->scaleBase;
                        yawRadiusToXZOffset((s16)(randomU32() & 0xFF), randomUnitFloat() * state->angleRange, &cosv, &sinv);
                        motion.velocity.x = (basisA.x * cosv + basisB.x * sinv + dir.x) * scale;
                        motion.velocity.y = (basisA.y * cosv + basisB.y * sinv + dir.y) * scale;
                        motion.velocity.z = (basisA.z * cosv + basisB.z * sinv + dir.z) * scale;
                        motion.growth = randomUnitFloat() * state->growthRange + state->growthBase;
                        motion.alpha = (u8)(randomUnitFloat() * state->alphaRange + state->alphaBase);
                        func_15147DA0(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0,
                                      actor->flags0C, actor->flags01);
                    }
                }
                state->accumA -= 1.0f;
            } while (state->accumA > 1.0f);
        }
    }
    if (identity->joints != 0 && (identity->flags74 & 0xF) != 0xF) {
        state->accumB += (state->fieldE0 + randomUnitFloat() * state->fieldE4) * frameDelta;
        if (state->accumB > 1.0f) {
            FxCf9C34Packet packet;
            packet.flags = 0x28;
            packet.kind = 0x2203;
            packet.word0 = 0x200005;
            packet.word4 = 0x1F0600;
            packet.wordC = 0;
            packet.word10 = 0;
            packet.color[0] = 0xFF;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.color[4] = 0xFF;
            packet.color[5] = 0xFF;
            packet.color[6] = 0xFF;
            packet.position = pos;
            packet.zero.x = 0.0f;
            packet.zero.y = 0.0f;
            packet.zero.z = 0.0f;
            packet.x = state->shortA;
            packet.y = state->shortB;
            packet.one = 1;
            packet.unit = 1.0f;
            packet.word58 = 0xC207;
            packet.tail[0] = 6;
            packet.tail[1] = 8;
            packet.tail[2] = -1;
            packet.tail[3] = -1;
            packet.tail[4] = -1;
            packet.tail[5] = 0;
            do {
                packet.life = randomU32() % (u32)(state->fadeRange + 1) + state->fadeBase;
                packet.fade = randomU32() % (u32)(state->lifeRangeB + 1) + state->lifeBaseB;
                packet.a = packet.b = randomUnitFloat() * state->sizeRangeB + state->sizeBaseB;
                {
                    Vec3f dir2;
                    Vec3f basisA2;
                    Vec3f basisB2;
                    f32 sin2, cos2;
                    f32 scale2;

                    dir2 = vec274;
                    dir2.x -= packet.position.x;
                    dir2.y -= packet.position.y;
                    dir2.z -= packet.position.z;
                    if (func_15146078(&dir2, &basisA2, &basisB2) != 0) {
                        scale2 = randomUnitFloat() * state->scaleRangeB + state->scaleBaseB;
                        yawRadiusToXZOffset((s16)(randomU32() & 0xFF), randomUnitFloat() * state->angleRangeB, &cos2, &sin2);
                        packet.velocity.x = (basisA2.x * cos2 + basisB2.x * sin2 + dir2.x) * scale2;
                        packet.velocity.y = (basisA2.y * cos2 + basisB2.y * sin2 + dir2.y) * scale2;
                        packet.velocity.z = (basisA2.z * cos2 + basisB2.z * sin2 + dir2.z) * scale2;
                        packet.size = randomUnitFloat() * state->growthRangeB + state->growthBaseB;
                        func_15130280(&packet, 1, 0, 0, actor->flags0C, actor->flags01);
                    }
                }
                state->accumB -= 1.0f;
            } while (state->accumB > 1.0f);
        }
    }
    state->counter += frameTicks;
    if (state->counter >= 0x3D) {
        if (state->identity != 0 && state->identity->link != 0) {
            state->identity->link->count++;
        }
        state->counter = 0;
    }
    if ((state->flags150 & 8) && identity->aux != 0) {
        state->timer -= frameTicks;
        if (state->timer < 0) {
            FxCf9C34Tail tail;

            tail.one = 1;
            tail.life = randomU32() % 0x15U + 0x14;
            tail.bit = 1 << identity->aux->shift;
            tail.flag = randomU32() % 7U + 2;
            tail.mode = -1;
            func_151D8868(&tail.one, 0, actor->flags0C, actor->flags01);
            state->timer = randomU32() % 0x15U + 0x78;
        }
    }
    return 1;
}

typedef struct FxCfA9A4Point {
    Vec3f position;
    Vec3f direction;
    f32 value;
    f32 length;
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} FxCfA9A4Point;

typedef struct FxCfA9A4Target {
    char pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} FxCfA9A4Target;

typedef struct FxCfA9A4State {
    FxCfA9A4Target *target;
    char pad4[0x24];
    f32 limit;
    char pad2C[9];
    s8 callback35;
    char pad36[4];
    u8 alpha3A;
    char pad3B[1];
    f32 fadeFraction;
    f32 scrollRate;
    f32 scrollStep;
    char pad48[4];
    f32 rateBase;
    f32 rateRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 xBase;
    f32 yBase;
    f32 xRange;
    f32 yRange;
    f32 speedBase;
    f32 speedRange;
    f32 angleBase;
    f32 angleRange;
    f32 motionA;
    f32 motionB;
    s16 motionC;
    s16 motionD;
    f32 emitFraction;
    u8 tintBase;
    u8 tintRange;
    char pad8A[2];
    f32 motionE;
    char pad90[0xA4];
    f32 emitAccum;
    char pad138[8];
    f32 alphaScale;
    f32 texture;
    char pad148[4];
    f32 spacing;
    u8 flags150;
} FxCfA9A4State;

typedef struct FxCfA9A4Actor {
    u8 pad0;
    u8 flags01;
    char pad2[0xA];
    u8 flags0C;
    char pad0D[3];
    Vec3f position;
    char pad1C[2];
    u16 flags1E;
    char pad20[5];
    u8 capacity;
    char pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    char pad2F[0x65];
    FxCfA9A4Point *points;
    FxCfA9A4State *state;
} FxCfA9A4Actor;

typedef struct FxCfA9A4Packet {
    s8 kind;
    u8 pad1;
    s16 flags;
    s16 life;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 field14;
    f32 field18;
    Vec3f start;
    Vec3f end;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 pad4C[0xC];
} FxCfA9A4Packet;

typedef struct FxCfA9A4Motion {
    Vec3f a;
    Vec3f b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    s16 g;
    s16 h;
} FxCfA9A4Motion;

f32 wrapFloatRange(f32, f32, f32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_1508B20C(f32, f32, f32, f32);
void *effectQuadCreate(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, s32, void *, void *, void *, f32 *, s32, s32, f32);
extern void (*flameTrailHooks[])(void *);
extern u8 defaultVertexColors[];

s32 characterFlamethrowerShapeTrail(FxCfA9A4Actor *actor) {
    FxCfA9A4State *state;
    FxCfA9A4Point *points;
    FxCfA9A4Point *cur;
    FxCfA9A4Point *prevPt;
    FxCfA9A4Point *headPt;
    FxCfA9A4Point *nextPt;
    f32 hit[3];
    f32 reach;
    f32 fadeLen;
    f32 fadeSpan;
    f32 fadeInv;
    f32 fadeAccum;
    f32 hitDist;
    f32 spawnAccum;
    f32 frac;
    s32 edgeIdx;
    Vec3f edge;
    s32 hitIdx;
    s32 fadeIdx;
    s32 spawnIdx;
    s32 midIdx;
    s32 found;
    s32 nextIdx;
    s32 headIdx;
    f32 randX;
    f32 randZ;
    s32 scrollIdx;
    f32 scrollAccum;
    u8 *result;
    FxCfA9A4Packet packet;
    FxCfA9A4Motion motion;
    FxCfA9A4Target *target;
    s32 callback;
    Vec3f *midPrev;
    FxCfA9A4Point *spawnPrev;
    Vec3f spawnPos;
    f32 ty;
    Vec3f spawnDir;
    f32 tx;
    f32 spawnLen;
    f32 tz;
    f32 dx;
    f32 dy;
    f32 dz;
    FxCfA9A4Point *fadePt;
    f32 randY;
    f32 spawnValue;
    f32 spawnFrac;
    Vec3f jitter;

    state = actor->state;
    points = actor->points;
    reach = state->limit;
    if ((state->flags150 & 4) && (actor->count >= 2)) {
        target = state->target;
        if (actor->flags1E & 2) {
            cur = (FxCfA9A4Point *)&actor->position;
        } else {
            hitIdx = actor->tail - 1;
            if (hitIdx < 0) {
                hitIdx = actor->capacity - 1;
            }
            cur = &points[hitIdx];
        }
        tx = target->x;
        ty = target->y + 48.0f;
        tz = target->z;
        dx = cur->position.x - tx;
        dy = cur->position.y - ty;
        dz = cur->position.z - tz;
        if (func_150AC9C0(tx, ty, tz, dx, dy, dz,
                          0, 0, &hit[0], &hit[1], &hit[2], &hitDist, 0, 0, 0.0f) != 0 && hitDist < reach) {
            reach = hitDist;
        }
    }
    if (actor->count >= 2) {
        edgeIdx = actor->tail;
        state->spacing = 0.0f;
        if (actor->flags1E & 2) {
            prevPt = (FxCfA9A4Point *)&actor->position;
        } else {
            edgeIdx--;
            if (edgeIdx < 0) {
                edgeIdx = actor->capacity - 1;
            }
            prevPt = &points[edgeIdx];
        }
        do {
            FxCfA9A4Point *edgePt;

            edgeIdx--;
            if (edgeIdx < 0) {
                edgeIdx = actor->capacity - 1;
            }
            edgePt = &points[edgeIdx];
            edge.x = edgePt->position.x - prevPt->position.x;
            edge.y = edgePt->position.y - prevPt->position.y;
            edge.z = edgePt->position.z - prevPt->position.z;
            edgePt->length = vec3Length(&edge);
            state->spacing += edgePt->length;
            if (reach < state->spacing) {
                if (edgePt->length != 0) {
                    frac = (state->spacing - reach) / edgePt->length;
                    edgePt->position.x -= edge.x * frac;
                    edgePt->position.y -= edge.y * frac;
                    edgePt->position.z -= edge.z * frac;
                    edgePt->length = edgePt->length * (1.0f - frac);
                }
                if (edgeIdx != actor->head) {
                    do {
                        actor->head++;
                        if (actor->head == actor->capacity) {
                            actor->head = 0;
                        }
                        actor->count--;
                    } while (edgeIdx != actor->head);
                }
                state->spacing = reach;
            }
            prevPt = edgePt;
        } while (edgeIdx != actor->head);
    }
    if (actor->count >= 2) {
        fadeLen = state->spacing * state->fadeFraction;
        fadeSpan = state->spacing - fadeLen;
        fadeInv = 1.0f / fadeSpan;
        fadeAccum = 0.0f;
        fadeIdx = actor->tail;
        do {
            fadeIdx--;
            if (fadeIdx < 0) {
                fadeIdx = actor->capacity - 1;
            }
            fadePt = &points[fadeIdx];
            fadeAccum += fadePt->length;
            if (fadeLen < fadeAccum) {
                f32 fadeT = (fadeSpan - (fadeAccum - fadeLen)) * fadeInv;

                fadePt->alpha = (u8)(u32)(state->alphaScale * fadeT);
            } else {
                fadePt->alpha = state->alpha3A;
            }
        } while (fadeIdx != actor->head);
    }
    if (actor->count >= 2) {
        FxCfA9A4Point *scrollPt;

        state->texture += state->scrollRate * frameDelta;
        state->texture = wrapFloatRange(state->texture, 16383.0f, -16384.0f);
        scrollIdx = actor->tail;
        scrollAccum = 0.0f;
        do {
            scrollIdx--;
            if (scrollIdx < 0) {
                scrollIdx = actor->capacity - 1;
            }
            scrollPt = &points[scrollIdx];
            scrollAccum += scrollPt->length;
            scrollPt->texture = wrapFloatRange(state->texture + scrollAccum * state->scrollStep, 16383.0f, -16384.0f);
        } while (scrollIdx != actor->head);
    }
    if ((actor->count >= 3) && (!(state->flags150 & 0x20) || !(state->flags150 & 0x10)) && (reach <= state->spacing)) {
        state->emitAccum += (state->rateBase + randomUnitFloat() * state->rateRange) * points[actor->head].value * frameDelta;
        if (state->emitAccum > 1.0f) {
            spawnValue = 0.0f;
            headIdx = actor->head;
            nextIdx = headIdx + 1;
            if (nextIdx == actor->capacity) {
                nextIdx = 0;
            }
            spawnAccum = 0.0f;
            found = 0;
            spawnPrev = 0;
            spawnLen = state->spacing * state->emitFraction;
            spawnIdx = actor->tail;
            do {
                FxCfA9A4Point *spawnPt;

                spawnIdx--;
                if (spawnIdx < 0) {
                    spawnIdx = actor->capacity - 1;
                }
                spawnPt = &points[spawnIdx];
                spawnAccum += spawnPt->length;
                if (spawnLen <= spawnAccum) {
                    found = 1;
                    if (spawnPrev != 0 && spawnPt->length != 0) {
                        spawnFrac = (spawnAccum - spawnLen) / spawnPt->length;
                        spawnPos.x = spawnPt->position.x + (spawnPrev->position.x - spawnPt->position.x) * spawnFrac;
                        spawnPos.y = spawnPt->position.y + (spawnPrev->position.y - spawnPt->position.y) * spawnFrac;
                        spawnPos.z = spawnPt->position.z + (spawnPrev->position.z - spawnPt->position.z) * spawnFrac;
                        spawnValue = spawnPt->value + (spawnPrev->value - spawnPt->value) * spawnFrac;
                        spawnDir.x = spawnPt->position.x - spawnPrev->position.x;
                        spawnDir.y = spawnPt->position.y - spawnPrev->position.y;
                        spawnDir.z = spawnPt->position.z - spawnPrev->position.z;
                    } else {
                        spawnPos = spawnPt->position;
                        spawnValue = spawnPt->value;
                        spawnDir.x = 0.0f;
                        spawnDir.y = 0.0f;
                        spawnDir.z = 0.0f;
                    }
                }
                spawnPrev = spawnPt;
            } while (spawnIdx != actor->head && !found);
            packet.field8 = 0;
            packet.fieldC = 0;
            motion.d = state->motionA;
            motion.e = state->motionB;
            motion.f = state->motionE;
            motion.g = state->motionC;
            motion.h = state->motionD;
            packet.flags = 0x2203;
            packet.pad1 = 0;
            packet.color[0] = 0xFF;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.scale.y = 0.0f;
            packet.scale.x = 1.0f;
            packet.scale.z = 1.0f;
            packet.mode = 0x40CC05E1;
            packet.field45 = 0xFF;
            packet.field46 = 0;
            packet.field47 = 7;
            packet.field48 = 0;
            headPt = &points[headIdx];
            nextPt = &points[nextIdx];
            do {
                randX = randomUnitFloat() * state->xRange + state->xBase;
                randY = randomUnitFloat() * state->yRange + state->yBase;
                randZ = randomUnitFloat() * state->speedRange + state->speedBase;
                packet.field14 = 24.222889f * randX;
                packet.field18 = 3.4404585f * randY;
                motion.a.x = nextPt->direction.x * randZ;
                motion.a.y = nextPt->direction.y * randZ;
                motion.a.z = nextPt->direction.z * randZ;
                motion.b.x = headPt->direction.x * randZ;
                motion.b.y = headPt->direction.y * randZ;
                motion.b.z = headPt->direction.z * randZ;
                motion.c = randomUnitFloat() * state->angleRange + state->angleBase;
                if (randomU32() & 1) {
                    packet.kind = 0x13;
                } else {
                    packet.kind = 0x14;
                }
                packet.life = randomU32() % (u32)(state->lifeRange + 1) + state->lifeBase;
                yawPitchRadiusToVector((s16)(randomU32() & 0xFF), (s16)((randomU32() & 0x7F) - 0x3F), spawnValue, &jitter);
                packet.start.x = spawnPos.x + jitter.x;
                packet.start.y = spawnPos.y + jitter.y;
                packet.start.z = spawnPos.z + jitter.z;
                packet.end.x = packet.start.x + spawnDir.x;
                packet.end.y = packet.start.y + spawnDir.y;
                packet.end.z = packet.start.z + spawnDir.z;
                packet.field44 = randomU32() % (u32)(state->tintRange + 1) + state->tintBase;
                {
                    result = (u8 *)effectQuadCreate(&packet, defaultVertexColors, 0x1F, 0x22, 0, 0x1A, ((randomU32() & 1) ? 1 : 0) | 2, 0, 0, 0x2C, actor->flags0C, actor->flags01);
                    if (result != 0) {
                        func_10022EC0(result + 0x110, &motion, 0x2C);
                    }
                }
                state->emitAccum -= 1.0f;
            } while (state->emitAccum > 1.0f);
        }
    }
    callback = state->callback35;
    if (callback != -1) {
        flameTrailHooks[callback](actor);
    }
    if ((state->flags150 & 2) && (actor->count >= 2)) {
        if (actor->flags1E & 2) {
            midPrev = &actor->position;
        } else {
            midIdx = actor->tail - 1;
            if (midIdx < 0) {
                midIdx = actor->capacity - 1;
            }
            midPrev = &points[midIdx].position;
        }
        cur = &points[actor->head];
        func_1508B20C((cur->position.x + midPrev->x) * 0.5f, (cur->position.y + midPrev->y) * 0.5f, (cur->position.z + midPrev->z) * 0.5f, state->spacing * 0.5f);
    }
    return 1;
}


f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 cameraGetPosition(s32);
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern u8 multiplayerActive;
extern u8 viewFloatMatrices[];
extern u8 D_80091064[];
extern s32 renderModePresets[][2];

Gfx *characterFlamethrowerDraw(CharacterFlamethrowerActor *actor, Gfx *gdl, s16 cameraIndex) {
    CharacterFlamethrowerState *state;
    Vec3f next;
    Vec3f cur;
    s32 index;
    CharacterFlamethrowerMovingPoint *records;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    f32 nextWidth;
    f32 curWidth;
    u8 nextAlpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;
    u8 curAlpha;

    if (actor->pointCount < 2) {
        return gdl;
    }
    state = actor->state;
    records = actor->points;
    if ((state->flags150 & 0x20) && (multiplayerActive == 0) && (state->flags150 & 0x10)) {
        return gdl;
    }
    if (state->flags150 & 1) {
        s32 tail;
        CharacterFlamethrowerMovingPoint *first;
        CharacterFlamethrowerMovingPoint *last;

        tail = actor->point_end - 1;
        index = actor->point_index;
        if (tail < 0) {
            tail = actor->point_capacity - 1;
        }
        last = &records[index];
        first = &records[tail];
        {
            f32 dx;
            f32 dy;
            f32 dz;

            dx = first->position.x - last->position.x;
            dy = first->position.y - last->position.y;
            dz = first->position.z - last->position.z;
            if (func_150A6360(&renderViews[cameraIndex], viewFloatMatrices + cameraIndex * 0x40,
                              (last->position.x + first->position.x) * 0.5f,
                              (last->position.y + first->position.y) * 0.5f,
                              (last->position.z + first->position.z) * 0.5f,
                              sqrtf(dx * dx + dz * dz), fabsf(dy) + (state->width + state->width), 20000.0f) == 0) {
                return gdl;
            }
        }
    }
    doubleBufferAcquire((u8 *)actor + 0x84, cameraIndex, (actor->point_capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = (Vec3f *)cameraGetPosition(cameraIndex);
    flag = 1;
    gdl = (Gfx *)effectGfxSetTexture((s32)gdl, (s32)D_80091064, 0, 0, 0, 0, 0x6B, 0, 0, &flag, 3);
    gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
    gdl = effectGfxSetCombine(gdl, 0x4C, &flag);
    gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[3][0] | renderModePresets[3][1], &flag);
    if (actor->flags1E & 2) {
        index = actor->point_end - 1;
        if (index < 0) {
            index = actor->point_capacity - 1;
        }
        cur = *(Vec3f *)actor->position;
        curWidth = state->width;
        curAlpha = state->alpha3A;
        curTexture = state->texture144;
    } else {
        previous = actor->point_end - 1;
        if (previous < 0) {
            previous = actor->point_capacity - 1;
        }
        index = previous - 1;
        if (index < 0) {
            index = actor->point_capacity - 1;
        }
        cur = records[previous].position;
        curWidth = records[previous].size;
        curAlpha = records[previous].alpha;
        curTexture = records[previous].texture;
    }
    next = records[index].position;
    nextWidth = records[index].size;
    nextAlpha = records[index].alpha;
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
        f32 scale = curWidth / sqrtf(lengthSquared);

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
    vtx->tc[1] = 0x47C0;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x4000;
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
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x47C0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x4000;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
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
            index = actor->point_capacity - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        nextWidth = records[index].size;
        nextAlpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != actor->point_index);
    return gdl;
}
void ballisticStep(Vec3f *position, Vec3f *velocity, f32 gravity, f32 dt) {
    Vec3f temp;

    temp = *velocity;
    velocity->y = (f32) (velocity->y + (gravity * dt));
    position->x = (f32) (position->x + (temp.x * dt));
    position->y = (f32) (position->y + ((temp.y * dt) + (0.5f * gravity * dt * dt)));
    position->z = (f32) (position->z + (temp.z * dt));
}
void flameOwnerScenePointDeactivate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerIdentity *identity;
    s32 index;
    s32 found;
    u8 *ids;
    s32 uniqueId;

    state = actor->state;
    identity = state->identity;
    index = 0;
    found = 0;
    uniqueId = identity->uniqueId;
    ids = &flameOwnerUniqueIds;
    do {
        if (uniqueId == *ids) {
            found = 1;
        } else {
            index++;
            ids++;
        }
    } while ((found == 0) && (index < 6));
    if (found != 0) {
        flameOwnerScenePoints[index]->active = 0;
    }
}
void flameOwnerScenePointActivate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerIdentity *identity;
    s32 index;
    s32 found;
    u8 *ids;
    s32 uniqueId;

    state = actor->state;
    identity = state->identity;
    index = 0;
    found = 0;
    uniqueId = identity->uniqueId;
    ids = &flameOwnerUniqueIds;
    do {
        if (uniqueId == *ids) {
            found = 1;
        } else {
            index++;
            ids++;
        }
    } while ((found == 0) && (index < 6));
    if (found != 0) {
        flameOwnerScenePoints[index]->active = 1;
    }
}
void flameSoundStart(void) {
    func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void flameSoundUpdate(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[10] = actor->points;
    u16 sound;

    if (actor->pointCount != 0) {
        sound = state->flameSound;
        if (sound != 0) {
            func_1000F91C(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void flameSoundStop(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    u16 sound = state->flameSound;

    if (sound != 0) {
        func_100111C8(sound);
    }
}
void *func_10022EC0(void *, const void *, u32);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A8AF8;

s32 func_1519C09C(s32 ownerAddr, f32 *source, u8 lightA, u8 lightB, u8 lightC,
                 u8 lightD, u8 option, s32 extra) {
    s32 result;
    GameLightDescriptor descriptor;
    s32 position[3];
    s32 owner;
    f32 values[8];

    values[0] = 35.0f;
    values[1] = 5.0f;
    owner = ownerAddr;
    descriptor.flags = 2;
    descriptor.updateIndex = 2;
    descriptor.lifetime = 0x12C;
    descriptor.typeIndex = 0x22;
    values[2] = 110.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 7.0f;
    values[6] = D_800A8AF8;
    values[7] = 127.0f;
    position[0] = (s32)source[0];
    position[1] = (s32)source[1];
    position[2] = (s32)source[2];
    result = lightEffectCreate(&descriptor, position, lightA, lightB, lightC,
                          lightD, 0xFF, 0, 0x24, option, extra);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
        func_10022EC0((u8 *)result + 0x38, &owner, 4);
    }
    return result;
}
void lightFlamethrowerDestroy(CharacterFlamethrowerContext *context) {
    lightFlamethrowerClearOwnerLight(context);
    lightTypeDestroyDefault(context);
}
void lightFlamethrowerDestroyFree(CharacterFlamethrowerContext *context) {
    lightFlamethrowerClearOwnerLight(context);
    lightTypeDestroyFreeDefault(context);
}
void lightFlamethrowerClearOwnerLight(CharacterFlamethrowerContext *context) {
    void *state = context->actor->state;

    ((CharacterFlamethrowerState *)state)->lightNode = 0;
}
typedef struct CharacterFlamethrowerVelocity {
    Vec3f first;
    Vec3f second;
    f32 gravity;
    f32 damping;
    f32 second_damping;
} CharacterFlamethrowerVelocity;

typedef struct CharacterFlamethrowerMotion {
    u8 pad0[0x34];
    Vec3f position;
    Vec3f second_position;
    u8 pad4C[0xC4];
    CharacterFlamethrowerVelocity motion;
} CharacterFlamethrowerMotion;

extern f32 frameDeltaInverse;

s32 effectBeamIntegrateDampedMotion(CharacterFlamethrowerMotion *motion) {
    f32 time_squared;
    Vec3f first;
    Vec3f second;
    Vec3f first_acceleration;
    Vec3f second_acceleration;
    CharacterFlamethrowerVelocity *velocity;

    velocity = &motion->motion;
    time_squared = frameDelta * frameDelta;
    first = velocity->first;
    second = motion->motion.second;
    motion->motion.first.y += motion->motion.gravity * frameDelta;
    motion->motion.second.y += motion->motion.gravity * frameDelta;
    {
        s32 steps;

        for (steps = frameTicks; steps > 0; steps--) {
            velocity->first.x *= velocity->damping;
            velocity->first.y *= velocity->damping;
            velocity->first.z *= velocity->damping;
            velocity->second.x *= velocity->second_damping;
            velocity->second.y *= velocity->second_damping;
            velocity->second.z *= velocity->second_damping;
        }
    }
    first_acceleration.x = (velocity->first.x - first.x) * frameDeltaInverse;
    first_acceleration.y = (velocity->first.y - first.y) * frameDeltaInverse;
    first_acceleration.z = (velocity->first.z - first.z) * frameDeltaInverse;
    second_acceleration.x = (velocity->second.x - second.x) * frameDeltaInverse;
    second_acceleration.y = (velocity->second.y - second.y) * frameDeltaInverse;
    second_acceleration.z = (velocity->second.z - second.z) * frameDeltaInverse;
    motion->position.x += first.x * frameDelta + 0.5f * first_acceleration.x * time_squared;
    motion->position.y += first.y * frameDelta + 0.5f * first_acceleration.y * time_squared;
    motion->position.z += first.z * frameDelta + 0.5f * first_acceleration.z * time_squared;
    motion->second_position.x += second.x * frameDelta + 0.5f * second_acceleration.x * time_squared;
    motion->second_position.y += second.y * frameDelta + 0.5f * second_acceleration.y * time_squared;
    motion->second_position.z += second.z * frameDelta + 0.5f * second_acceleration.z * time_squared;
    return 1;
}

s32 effectQuadDampSizeFadeOutPerTick(u8 *effect) {
    typedef struct Damping { u8 pad0[0x24]; f32 factor; s16 threshold, multiplier; } Damping;
    Damping *damping = (Damping *)(effect + 0x110);
    s32 i;

    for (i = frameTicks; i > 0; i--) {
        *(f32 *)(effect + 0x2C) -= *(f32 *)(effect + 0x2C) * damping->factor;
        *(f32 *)(effect + 0x30) -= *(f32 *)(effect + 0x30) * damping->factor;
    }
    if (*(s16 *)(effect + 0x1C) < damping->threshold) {
        s32 limit = *(s16 *)(effect + 0x1C) * damping->multiplier;

        if (limit < effect[0x5C]) {
            effect[0x5C] = limit;
        }
    }
    return 1;
}
typedef struct CharacterFlamethrowerRibbon {
    u8 pad00[0x2C];
    f32 width;
    f32 fraction;
    Vec3f start;
    Vec3f end;
} CharacterFlamethrowerRibbon;

typedef struct CharacterFlamethrowerVertex {
    s16 x, y, z;
    u16 flags;
    u8 attributes[8];
} CharacterFlamethrowerVertex;

void segmentClosestPoint(void *, void *, void *, void *, f32 *);

void *effectQuadVerticesBeamFromClosestPoint(CharacterFlamethrowerRibbon *ribbon, s16 cameraIndex) {
    CharacterFlamethrowerVertex *output;
    void *result;
    s32 camera;
    Vec3f direction;
    Vec3f endpoint;
    f32 x, y, z;
    f32 crossX, crossY, crossZ;
    Vec3f closest;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;

    doubleBufferAcquire((u8 *)ribbon + 0x100, cameraIndex, 0x40, (void **)&output, &fresh);
    result = output;
    if (output != NULL) {
        if (fresh != 0) {
            func_10022EC0(*(void **)((u8 *)ribbon + cameraIndex * 4 + 0x100), (u8 *)ribbon + 0xC0, 0x40);
            func_10022EC0(*(u8 **)((u8 *)ribbon + cameraIndex * 4 + 0x100) + 0x40, (u8 *)ribbon + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    camera = cameraGetPosition(cameraIndex);
    direction.x = ribbon->end.x - ribbon->start.x;
    direction.y = ribbon->end.y - ribbon->start.y;
    direction.z = ribbon->end.z - ribbon->start.z;
    endpoint.x = ribbon->start.x + direction.x * ribbon->fraction;
    endpoint.y = ribbon->start.y + direction.y * ribbon->fraction;
    endpoint.z = ribbon->start.z + direction.z * ribbon->fraction;
    direction.x = endpoint.x - ribbon->start.x;
    direction.y = endpoint.y - ribbon->start.y;
    direction.z = endpoint.z - ribbon->start.z;
    segmentClosestPoint(&ribbon->start, &direction, (void *)camera, &closest, &parameter);
    x = closest.x - ((f32 *)camera)[0];
    y = closest.y - ((f32 *)camera)[1];
    z = closest.z - ((f32 *)camera)[2];
    crossX = direction.y * z - y * direction.z;
    crossY = direction.z * x - z * direction.x;
    crossZ = direction.x * y - x * direction.y;
    lengthSquared = crossX * crossX + crossY * crossY + crossZ * crossZ;
    if (lengthSquared != 0.0f) {
        f32 scale;

        scale = ribbon->width / sqrtf(lengthSquared);
        crossX *= scale;
        crossY *= scale;
        crossZ *= scale;
    } else {
        crossX = 0.0f;
        crossY = 0.0f;
        crossZ = 0.0f;
    }
    output->x = (s32)(ribbon->start.x + crossX);
    output->y = (s32)(ribbon->start.y + crossY);
    output->z = (s32)(ribbon->start.z + crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(ribbon->start.x - crossX);
    output->y = (s32)(ribbon->start.y - crossY);
    output->z = (s32)(ribbon->start.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x - crossX);
    output->y = (s32)(endpoint.y - crossY);
    output->z = (s32)(endpoint.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x + crossX);
    output->y = (s32)(endpoint.y + crossY);
    output->z = (s32)(endpoint.z + crossZ);
    output->flags = 0;
    return result;
}
s32 flameKeepAliveWhileOwnerIdMatches(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    CharacterFlamethrowerIdentity *identity = state->identity;
    u16 identityId = identity->unk84;

    if ((identityId != state->unk158) && (identityId != state->unk15C)) {
        return 0;
    }
    return 1;
}
s32 func_1519C948(s32 actorAddr) {
    characterFlamethrowerHitAlongTrail((CharacterFlamethrowerActor *)actorAddr, 0.25f, 0x1C);
    return 0;
}
s32 func_1519C970(s32 actorAddr) {
    characterFlamethrowerHitAlongTrail((CharacterFlamethrowerActor *)actorAddr, 0.5f, 0x1D);
    return 0;
}
s32 func_1519C998(s32 actorAddr) {
    characterFlamethrowerHitAlongTrail((CharacterFlamethrowerActor *)actorAddr, 0.2f, 0x1D);
    return 0;
}
typedef union {
    CharacterFlamethrowerSetup setup;
    struct {
        s32 field000;
        CharacterFlamethrowerIdentity * field004;
        u8 field008;
        s8 field009;
        u8 pad00A[0x2];
        f32 field00C;
        f32 field010;
        f32 field014;
        f32 field018;
        f32 field01C;
        f32 field020;
        f32 field024;
        f32 field028;
        f32 field02C;
        f32 field030;
        f32 field034;
        s8 field038;
        s8 field039;
        s8 field03A;
        s8 field03B;
        s8 field03C;
        s8 field03D;
        u8 field03E;
        u8 pad03F[0x1];
        f32 field040;
        f32 field044;
        f32 field048;
        s8 field04C;
        u8 pad04D[0x3];
        s8 field050;
        u8 field051;
        u8 field052;
        s8 field053;
        s8 field054;
        u8 pad055[0x3];
        f32 field058;
        f32 field05C;
        s16 field060;
        s16 field062;
        f32 field064;
        f32 field068;
        f32 field06C;
        f32 field070;
        f32 field074;
        f32 field078;
        f32 field07C;
        f32 field080;
        f32 field084;
        f32 field088;
        s16 field08C;
        s16 field08E;
        f32 field090;
        s8 field094;
        s8 field095;
        u8 pad096[0x2];
        f32 field098;
        f32 field09C;
        f32 field0A0;
        f32 field0A4;
        f32 field0A8;
        f32 field0AC;
        s32 field0B0;
        s32 field0B4;
        s16 field0B8;
        s16 field0BA;
        f32 field0BC;
        f32 field0C0;
        f32 field0C4;
        f32 field0C8;
        f32 field0CC;
        f32 field0D0;
        f32 field0D4;
        s16 field0D8;
        s16 field0DA;
        s16 field0DC;
        s16 field0DE;
        f32 field0E0;
        f32 field0E4;
        f32 field0E8;
        f32 field0EC;
        f32 field0F0;
        s16 field0F4;
        s16 field0F6;
        s16 field0F8;
        s16 field0FA;
        f32 field0FC;
        f32 field100;
        f32 field104;
        f32 field108;
        f32 field10C;
        f32 field110;
        f32 field114;
        s16 field118;
        s16 field11A;
    } values;
} CharacterFlamethrowerPreset;

void *characterFlamethrowerCreate(s32, CharacterFlamethrowerSetup *, u8, s32);
extern f32 D_800A8B04;
extern f32 D_800A8B08;
extern f32 D_800A8B0C;
extern f32 D_800A8B10;
extern f32 D_800A8B14;
extern f32 D_800A8B18;
extern f32 D_800A8B1C;
extern f32 D_800A8B20;
extern f32 D_800A8B24;
extern f32 D_800A8B28;
extern f32 D_800A8B2C;
extern f32 D_800A8B30;
extern f32 D_800A8B34;
extern f32 D_800A8B38;
extern f32 D_800A8B3C;
extern f32 D_800A8B40;
extern f32 D_800A8B44;
extern f32 D_800A8B48;
extern f32 D_800A8B4C;
extern f32 D_800A8B50;
extern f32 D_800A8B54;
extern f32 D_800A8B58;
extern f32 D_800A8B5C;
extern f32 D_800A8B60;
extern f32 D_800A8B64;
extern f32 D_800A8B68;
extern f32 D_800A8B6C;
extern f32 D_800A8B70;

void effectTimedExpireCreateFlamethrower(void *effect) {
    void *result;
    CharacterFlamethrowerPreset preset;
    CharacterFlamethrowerIdentity *owner;
    CharacterFlamethrowerState *state;
    f32 firstScale;
    f32 secondScale;

    firstScale = 0.1f;
    secondScale = 0.05f;
    owner = *(CharacterFlamethrowerIdentity **)((u8 *)effect + 0x28);
    preset.values.field004 = owner;
    preset.values.field008 = owner->uniqueId;
    preset.values.field010 = -147.0f;
    preset.values.field014 = 54.0f;
    preset.values.field01C = -228.0f;
    preset.values.field020 = 80.0f;
    preset.values.field024 = D_800A8B04;
    preset.values.field028 = D_800A8B08;
    preset.values.field02C = D_800A8B0C;
    preset.values.field040 = D_800A8B10;
    preset.values.field030 = D_800A8B14;
    preset.values.field034 = D_800A8B18;
    preset.values.field044 = -234.0f;
    preset.values.field048 = D_800A8B1C;
    preset.values.field058 = D_800A8B20;
    preset.values.field05C = D_800A8B24;
    preset.values.field064 = D_800A8B28;
    preset.values.field06C = D_800A8B2C;
    preset.values.field068 = D_800A8B30;
    preset.values.field070 = D_800A8B34;
    preset.values.field074 = D_800A8B38;
    preset.values.field078 = D_800A8B3C;
    preset.values.field07C = D_800A8B40;
    preset.values.field080 = D_800A8B44;
    preset.values.field084 = D_800A8B48;
    preset.values.field088 = D_800A8B4C;
    preset.values.field090 = D_800A8B50;
    preset.values.field098 = D_800A8B54;
    preset.values.field0A8 = D_800A8B58;
    preset.values.field0AC = D_800A8B5C;
    preset.values.field0BC = 4.0f;
    preset.values.field0C0 = 6.0f;
    preset.values.field0CC = 50.0f;
    preset.values.field0D0 = D_800A8B60;
    preset.values.field0D4 = D_800A8B64;
    preset.values.field009 = 9;
    preset.values.field0F0 = D_800A8B68;
    preset.values.field03E = 0xC8;
    preset.values.field038 = -1;
    preset.values.field03A = -1;
    preset.values.field000 = 0xF;
    preset.values.field054 = 0xF;
    preset.values.field050 = 0x3C;
    preset.values.field051 = 0xFF;
    preset.values.field052 = 0xEB;
    preset.values.field053 = 0x52;
    preset.values.field060 = 0x14;
    preset.values.field0FC = 134.0f;
    preset.values.field062 = 0xD;
    preset.values.field08C = 0xC;
    preset.values.field08E = 0x15;
    preset.values.field094 = 0x64;
    preset.values.field095 = 0x50;
    preset.values.field0B0 = 4;
    preset.values.field0B4 = 3;
    preset.values.field0B8 = 0x32;
    preset.values.field0BA = 0x15;
    preset.values.field0D8 = 0x50;
    preset.values.field00C = 7.0f;
    preset.values.field018 = 7.0f;
    preset.values.field039 = 0;
    preset.values.field03B = 0;
    preset.values.field03C = 0;
    preset.values.field03D = 0;
    preset.values.field04C = 0;
    preset.values.field09C = 7.0f;
    preset.values.field0A0 = -218.0f;
    preset.values.field0A4 = 150.0f;
    preset.values.field0C4 = firstScale;
    preset.values.field0C8 = firstScale;
    preset.values.field0DA = 0xAF;
    preset.values.field0DC = 0x16;
    preset.values.field0DE = 0xB;
    preset.values.field0E0 = 7.0f;
    preset.values.field0E4 = -218.0f;
    preset.values.field0E8 = 150.0f;
    preset.values.field0EC = secondScale;
    preset.values.field0F4 = 0x3C;
    preset.values.field0F6 = 0x14;
    preset.values.field0F8 = 0x9B;
    preset.values.field0FA = 0x64;
    preset.values.field104 = secondScale;
    preset.values.field118 = 0x17;
    preset.values.field11A = 0xB;
    preset.values.field100 = 120.0f;
    preset.values.field108 = D_800A8B6C;
    preset.values.field10C = 43.0f;
    preset.values.field110 = -0.25f;
    preset.values.field114 = D_800A8B70;
    result = characterFlamethrowerCreate(8, &preset.setup, ((u8 *)effect)[0xC], ((u8 *)effect)[1]);
    if (result != NULL) {
        state = ((CharacterFlamethrowerActor *)result)->state;
        func_10022EC0((u8 *)state + 0x158, (u8 *) effect + 0x30, 8U);
    }
}
void effectTimedTickEndWithOwner(void *effect) {
    void *owner;

    owner = *(void **)((u8 *)effect + 0x28);
    if ((*(s32 *)((u8 *)owner) == 0) || (*(u8 *)((u8 *)owner + 4) == 0xFF) || (*(u8 *)((u8 *)effect + 0x2C) != *(u8 *)((u8 *)owner + 0x3B))) {
        *(s16 *)((u8 *)effect + 0xE) = -1;
        ((u8 *)effect)[0xD] |= 1;
    }
}
typedef struct CharacterFlamethrowerTrailPoint {
    f32 position[3];
    u8 padC[0x10];
    f32 distance;
    u8 pad20[0x8];
} CharacterFlamethrowerTrailPoint;

void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

void characterFlamethrowerHitAlongTrail(CharacterFlamethrowerActor *actor, f32 spacingFraction, s32 effectKind) {
    f32 spacing;
    f32 factor;
    f32 total;
    f32 next;
    u8 *points;
    s32 index;
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerTrailPoint *point;
    CharacterFlamethrowerIdentity *identity;
    f32 *previous;

    state = actor->state;
    points = actor->points;
    previous = actor->position;
    if (actor->pointCount >= 2) {
        f32 interpolated_z;
        total = 0.0f;
        spacing = state->spacing * spacingFraction;
        index = actor->point_end;
        next = 0.0f;
        do {
            f32 distance;
            index--;
            if (index < 0) {
                index = actor->point_capacity - 1;
            }
            point = (CharacterFlamethrowerTrailPoint *)(index * 0x28 + points);
            distance = point->distance;
            total += distance;
            if (next <= total) {
                identity = state->identity;
                factor = (total - next) / distance;
                func_1505D1C4(((previous[0] - point->position[0]) * factor) + point->position[0],
                    ((previous[1] - point->position[1]) * factor) + point->position[1],
                    (interpolated_z = ((previous[2] - point->position[2]) * factor) + point->position[2]), effectKind,
                    ((s32)identity - (s32)actors) / 0x32C,
                    identity->unk76, 0, 0);
                next += spacing;
            }
            previous = point->position;
        } while (index != actor->point_index);
    }
}

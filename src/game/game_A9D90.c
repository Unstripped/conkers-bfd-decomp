#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_A9D90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* The part of the player data record (struct126, types.h) that struct126 does not declare or types differently. */
typedef struct GameA9D90PlayerRecord {
    u8 pad0[0x46];
    s16 field_46;
    u8 pad48[0xD3];
    u8 field_11B;
    u8 pad11C[0xA];
    s16 elapsed;
    u8 pad128[0x82];
    s16 hits;
    u8 field_1AC;
    u8 pad1AD[2];
    s8 field_1AF;
    s8 field_1B0;
    u8 field_1B1;
} GameA9D90PlayerRecord;

#define PLAYER_RECORD(actor) ((GameA9D90PlayerRecord *)(actor)->playerData)

typedef struct GameA9D90Spawn {
    f32 field_0;
    f32 field_4;
    f32 field_8;
    u8 padC[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x58];
    u8 field_6E;
    u8 pad6F[0xD];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 pad88[2];
    u8 field_8A;
} GameA9D90Spawn;

void func_1501C730(s32, s32, s32, s32, s32);
void func_1501D348(s32, s32, s32, u8, s32);
void func_150054C4(u8 *, u32, s16, s32);
void func_15022190(s16, s16, s16, f32);
void func_1504BAF0(struct127 *);
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_15084D70(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);
void func_15085710(s16, s16, s32);
s32 func_150859AC(s32, s32);
void pathProgressPlaceActor(struct127 *);
void func_1509BFB0(s32, ...);
void func_150AEB9C(void *);
void func_150B0348(void *, u8, s32);
void func_150B7B40(void *, s32, s32);
void func_150BBB5C(void *);
s32 func_150BC488(void *);
void func_150BE494(void *, u8, s32);
void func_150BFFE0(void *);
void func_150D85AC(void *);
void func_150E0870(void *, u8, s32);
void *func_150E7994(s16, f32, u8, s32);
void func_150F1D10(u8 *, u8, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(u8 *);
void func_15181D70(s32);
void func_15181DC8(s32);
void func_151A6C90(void *, u8, s32);
void func_151BA518(void *, s32, s32);
void func_151C9740(u8 *, u8, s32);
void func_151CFA4C(void *, s32, s32);
void func_151D22B0(void *, s32, s32);
void actorDestroy(u8 *, s32);
void actorPlaceAtEntry(void *, s32, s32);
s32 actorSpawnFromDescriptor(void *, s32, s32, s32, s32);
void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);
void actorStopActionList(struct127 *, s32);
void effectBroadcastAll(s32, u8);
s32 *findFirstActiveOwnedActor(s32);
void matrixTransformOffset(f32 *, f32 *, s32);
f32 randomUnitFloat(void);
void saveGameOnLevelChange(void);
void screenProjectPoint(s32, f32, f32, f32, s32);
s32 textureResourceLoad(s32, s32 *, s32, s32);

void func_1507CD0C(struct127 *);
void func_1507D4F8(s32);
void func_1507DB44(struct127 *, s32);
void func_1507E1D0(struct127 *, f32 *, f32 *, f32 *);

extern s8 D_80087260;
extern s8 D_8008726C;
extern s8 D_8008FD94;
extern s8 activeSaveSlot;
extern u16 D_8008FDBC;
extern u8 D_80086B80[];
extern s8 savedGameLevel;
extern u8 savedWarpEntry;
extern s8 D_800BE618;
extern u16 playerButtonsPressed[];
extern s16 D_800BE9F2;
extern u8 D_800C35EA;
extern s8 cutsceneViewedOverride;
extern s8 D_800C3671;
extern u16 D_800D18A0;
extern u16 viewWipeClosingMask;
extern u8 viewWipeSize[];
extern u8 D_800D18A8;
extern u8 D_800D18A9;
extern s8 autosavePending;
extern s16 D_800E0AD0[];
extern s8 matchOver;
extern u8 D_D0F;
extern struct127 actors[];
extern u8 *actorDescriptors;
extern u8 *cameras;
extern struct127 *currentActor;
extern s32 currentLevel;
extern u8 *gameFlags;
extern u8 gamePaused;
extern s32 frameTicks;
extern s32 maxPlayerIndex;
extern u8 multiplayerActive;
extern s32 nextLevel;
extern s8 playerActorCount;

void func_1507C8E0(struct127 *actor, s32 timer) {
    actor->playerData->deathState = 2;
    actor->playerData->unk124 = timer;
}

void func_1507C8FC(void) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    struct127 *player;

    if (gamePaused == 0) {
        player = actors;
        for (i = 0; i < playerActorCount; i++, player++) {
            if (player->playerData == NULL) {
                continue;
            }
            if (player->playerData->deathState == 0) {
                PLAYER_RECORD(player)->elapsed = 0;
                continue;
            }
            if (player->playerData->deathState == 1) {
                continue;
            }
            if (i <= maxPlayerIndex) {
                if (multiplayerActive != 0 && (viewWipeClosingMask & (1 << i))) {
                    player->playerData->deathState = 2;
                    player->playerData->unk124 = 60;
                }
                if (player->playerData->deathState == 11) {
                    screenFadeStart(0, 0, 0, 15, 1, i);
                    player->playerData->deathState = 12;
                    continue;
                }
                if (player->playerData->deathState == 12) {
                    if (screenFadeIsOpaque(i) != 0) {
                        func_1507D4F8(i);
                    }
                    continue;
                }
                if (player->playerData->deathState == 2) {
                    if (player->playerData->unk124 > 0) {
                        player->playerData->unk124 -= frameTicks;
                    } else {
                        func_1507CD0C(player);
                    }
                } else if (player->playerData->deathState == 7) {
                    if (player->playerData->unk124 > 0) {
                        player->playerData->unk124 -= frameTicks;
                    } else {
                        player->playerData->deathState = 8;
                        func_1506160C((u8 *)player, 2, 0, 60, 0);
                    }
                }
                PLAYER_RECORD(player)->elapsed += frameTicks;
                if ((playerButtonsPressed[i] & 0x8000) || (multiplayerActive != 0 && player->playerData->unk84 == 0) ||
                    func_150859AC((s16)i, 3) < 2 || (player->playerData->unk84 == 1 && PLAYER_RECORD(player)->elapsed >= 181)) {
                    player->playerData->unk122 = 1;
                }
                if (D_8008FDBC & 0x80) {
                    player->playerData->unk122 = 0;
                }
                func_1507E1D0(player, &x, &y, &z);
                screenProjectPoint(0, x, y, z, i);
                if (player->playerData->unk122 != 0 && player->playerData->deathState == 5) {
                    player->playerData->deathState = 6;
                }
                if (player->playerData->deathState == 9) {
                    func_1507D4F8(i);
                }
            } else if (player->playerData->deathState == 11) {
                func_1507D4F8(i);
                continue;
            } else if (player->playerData->deathState == 2) {
                if (player->playerData->unk124 > 0) {
                    player->playerData->unk124 -= frameTicks;
                } else {
                    player->playerData->deathState = 7;
                }
            } else {
                PLAYER_RECORD(player)->elapsed += frameTicks;
                if (player->unk7 == 0xFF && PLAYER_RECORD(player)->elapsed >= 161) {
                    func_1506160C((u8 *)player, 2, 0, 60, 0);
                }
                if (PLAYER_RECORD(player)->elapsed >= 181 && player->playerData->deathState != 10) {
                    func_1507D4F8(i);
                }
            }
        }
        D_8008FDBC &= ~0x80;
    }
}

void func_1507CD0C(struct127 *actor) {
    s32 playerIndex;

    playerIndex = actor - actors;
    actor->playerData->deathState = 3;
    if (playerIndex <= maxPlayerIndex) {
        func_15181D70(playerIndex);
    }
}

void func_1507CD64(struct127 *actor, s32 cause) {
    s32 slot;
    s32 animation;
    s32 flag;
    s32 mode;
    s32 restart;

    if (actor->playerData != NULL) {
        slot = actor - actors;
        if (slot < playerActorCount) {
            if (actor->playerData->deathState != 0) {
                if (cause != 9) {
                    return;
                }
                if (cause == actor->playerData->unk121) {
                    return;
                }
                restart = 1;
            } else {
                restart = 0;
            }
            actor->playerData->unk121 = cause;
            if (multiplayerActive != 0 && restart == 0) {
                if (slot < 0x10) {
                    D_800E0AD0[slot]++;
                }
                if ((D_8008FDBC & 0x20) && ((u8 *)actor)[0x128] == 0) {
                    func_15085710(1, 0xA, 1);
                }
            }
            {
                struct { void *object; u8 kind; } descriptor;

                descriptor.object = actor;
                descriptor.kind = actor->unique_id;
                effectBroadcastAll((s32)&descriptor, 3);
            }
            D_800D18A9 = 0;
            animation = -1;
            flag = 0;
            mode = 0;
            if (PLAYER_RECORD(actor)->field_1AC != 0) {
                D_800D18A9 = 2;
            }
            switch (cause) {
            case 11:
                animation = 0x2D4;
                break;
            case 12:
                animation = 0x2D6;
                break;
            case 0:
                animation = 0x58;
                break;
            case 1:
                animation = 0x13;
                flag = 1;
                break;
            case 2:
                animation = 7;
                flag = 1;
                break;
            case 3:
                animation = 0x28;
                D_800D18A9 = 1;
                break;
            case 4:
                animation = 0x24;
                mode = 1;
                D_800D18A9 = 1;
                break;
            case 5:
                animation = 0x24;
                mode = 1;
                D_800D18A9 = 3;
                break;
            case 6:
                if (actor->interaction_state == 1 || actor->interaction_state == 0x15 || actor->unk5 == 3 ||
                    actor->linkedActorSlot != 0) {
                    animation = 0x170;
                }
                mode = 1;
                break;
            case 7:
                animation = 0x16F;
                break;
            case 8:
                animation = 0x170;
                mode = 1;
                D_800D18A9 = 3;
                break;
            case 15:
                animation = 0x170;
                mode = 3;
                D_800D18A9 = 3;
                break;
            case 9:
                mode = 2;
                break;
            case 10:
                animation = 0x2F;
                D_800D18A9 = 3;
                break;
            case 14:
                animation = 0x1E;
                mode = 1;
                break;
            case 13:
                animation = 0x2D8;
                mode = 1;
                break;
            case 16:
                animation = 0xF6;
                mode = 1;
                break;
            }
            if (animation != -1) {
                actorStartAnimation(actor, animation, 1.0f, 3.0f, 0.0f, 0.0f, flag);
            }
            actor->health = 0;
            actor->immune = 0xFF;
            actor->stunned = 0xFF;
            actor->disable_run = 0xFF;
            actor->unkF8 |= 0x200;
            actor->unkE4 = 0;
            actor->unkE6 = 0;
            actor->xz_velocity = 0.0f;
            PLAYER_RECORD(actor)->field_46 = 0;
            if (actor->unk13C != 0) {
                struct127 *saved = currentActor;

                currentActor = actor;
                func_1504BAF0(actor);
                currentActor = saved;
            }
            if (mode == 0 || mode == 3) {
                actor->playerData->deathState = 1;
            } else {
                func_1507C8E0(actor, 0);
            }
            if (mode == 2) {
                actor->playerData->deathState = 0xB;
            } else if (mode == 3) {
                func_1507D4F8(slot);
            }
            if (slot == 0 && currentLevel == 4) {
                u32 random;
                f32 scale;

                random = randomU32();
                scale = randomUnitFloat() * 0.1f + 0.3f;
                func_150E7994((random % 3) + 4, scale, 0xFF, 0);
            }
        }
    }
}

void func_1507D158(s32 actorIndex, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 spawnIndex;

    spawnIndex = actors[actorIndex].spawnIndex;
    func_1509BFB0(3, spawnIndex | 0x2000, arg1, arg2, arg3, arg4);
}

void func_1507D1D8(struct127 *actor) {
    s32 value;
    s32 hits;
    s8 entry;
    s8 state;
    s8 actorState;
    s8 mode;
    s32 choice;
    GameA9D90PlayerRecord *record;
    s32 slot;
    union { s32 word; s16 halves[2]; } index; // FAKE: union keeps the s16 slot word in memory (sw store, lh reload of the low half)

    record = PLAYER_RECORD(actor);
    hits = record->hits;
    state = record->field_1B0;
    actorState = ((s8 *)actor)[0x328];
    mode = record->field_1AF;
    if (multiplayerActive != 0) {
        entry = record->field_11B;
    } else {
        entry = -1;
    }
    if (currentLevel == 0x2B) {
        slot = actor - actors;
        index.word = (s16)slot; // FAKE: index word stored through the union
        value = func_150859AC(index.word, 1);
        if (value >= 0x11 && value < 0x21) {
            choice = (randomU32() & 0xF) + 0x11;
            func_15085710(index.halves[1], 0, choice);
            if (choice < 0x1D) {
                actorDescriptors[slot * 0x30 + 4] = 0x9C;
            } else {
                actorDescriptors[slot * 0x30 + 4] = 0x9D;
            }
        }
    }
    slot = actor - actors;
    index.word = slot * 0x30; // FAKE: unrelated value (descriptor offset) reuses the union word
    actorDestroy((u8 *)actor, 0);
    D_800D18A8 = 1;
    actorSpawnFromDescriptor(index.word + actorDescriptors, slot, 0, 0, 0);
    PLAYER_RECORD(actor)->field_1B0 = state;
    PLAYER_RECORD(actor)->field_1AF = mode;
    ((s8 *)actor)[0x328] = actorState;
    if (maxPlayerIndex >= slot) {
        func_150054C4(slot * 0x9A0 + cameras, slot, D_800BE9F2, (s8)entry);
        func_15181DC8(slot);
        screenFadeStart(0, 0, 0, 0, 1, slot);
        screenFadeStart(0, 0, 0, 0x1E, 0, slot);
    } else {
        actorPlaceAtEntry(actor, (s8)entry, 0);
    }
    D_800D18A8 = 0;
    actor->playerData->deathState = 0;
    actor->playerData->unk122 = 0;
    actor->playerData->unk124 = 0;
    actor->playerData->unk1AA = hits;
    actor->health = D_8008726C;
    actor->unk22C |= 0x100;
    actor->playerData->unk75 = 0;
    actor->unk20F = 0xFF;
    actor->pad210 = 0xFF;
    actor->unk211 = 0xFF;
    actor->unk232 = 1;
    actor->unk218 = 0;
    PLAYER_RECORD(actor)->field_11B = (s8)entry;
    if (multiplayerActive != 0) {
        actor->immune = 0x96;
        PLAYER_RECORD(actor)->field_1B1 = actor->immune;
        if (currentLevel == 0x33) {
            func_1507D158(slot, 0x78, 0, 0, 0);
            pathProgressPlaceActor(actor);
        }
    }
}

void func_1507D4F8(s32 playerIndex) {
    struct127 *actor;
    struct127 *actor2;
    union {
        s32 word;
        s16 halves[2];
    } index; // FAKE: union keeps the s16 player index word in memory (sw store, lh reload of the low half)

    if (!(D_8008FDBC & 1)) {
        func_15085710(playerIndex, 4, 1);
    }
    index.word = (s16)playerIndex; // FAKE: index word stored through the union
    if (func_150859AC(index.word, 3) != 0) {
        func_15085710(index.halves[1], 5, D_8008726C);
        actor = (struct127 *)((s32)actors + playerIndex * 0x32C); // FAKE: integer-address actor pointer; &actors[playerIndex] lets uopt drop the playerData reload after the D_8008FD94 store
        actor->unkB2 = 0;
        if (multiplayerActive != 0) {
            if (matchOver == 0) {
                func_1507D1D8(actor);
                return;
            }
            actor->playerData->deathState = 0xA;
            return;
        }
        D_800D18A8 = 1;
        if (!(gameFlags[0x19] & 4) && activeSaveSlot >= 0) {
            func_1501C730(1, 0x22, 0, 0, 0);
            return;
        }
        func_1501C730(2, savedGameLevel, savedWarpEntry, 0, 0);
        return;
    }
    if (multiplayerActive == 0) {
        autosavePending = 1;
        saveGameOnLevelChange();
        D_800D18A8 = 1;
        func_15085710(index.halves[1], 5, D_8008726C);
        func_15085710(index.halves[1], 2, D_80087260);
        func_1501C730(1, 0x18, 0, 0, 0);
    } else {
        D_800D18A0 |= 1U << playerIndex;
    }
    actor2 = (struct127 *)((s32)actors + playerIndex * 0x32C); // FAKE: integer-address actor pointer (same as above)
    if (actor2->playerData->unk84 == 0) {
        D_8008FD94 -= 1;
    }
    actor2->playerData->deathState = 0xA;
    D_800BE618 -= 1;
}

s32 func_1507D754(struct127 *actor) {
    GameA9D90Spawn *spawn;
    s32 *target;

    switch (actor->id) {
    case 0x7F:
        func_150B0348(actor, 0xFF, 1);
        break;
    case 0x10:
    case 0x38:
    case 0x91:
        func_150BFFE0(actor);
        break;
    case 0x3A:
    case 0x3D:
        func_150D85AC(actor);
        break;
    case 0x4A:
        func_150F1D10((u8 *)actor, 0xFF, 1);
        break;
    case 0x47:
        func_151C9740((u8 *)actor, 0xFF, 1);
        break;
    case 0x25:
        if (actor->unk2EC != 0 || currentLevel == 6 || currentLevel == 0x3B) {
            func_151CFA4C(actor, 0xFF, 1);
        }
        return 0;
    case 0x79:
        func_150BE494(actor, 0xFF, 1);
        break;
    case 0x5:
    case 0xAD:
    case 0xAE:
    case 0xAF:
        ((u8 *)actor)[0x328] = 0;
        func_1507DB44(actor, 0);
        func_150AEB9C(actor);
        return 1;
    case 0x53:
        if (multiplayerActive != 0) {
            func_1507CD64(actor, 0xA);
            return 2;
        }
        break;
    case 0x90:
        if (multiplayerActive != 0 && currentLevel == 0x33) {
            func_1507CD64(actor, 8);
            return 2;
        }
        break;
    case 0x28:
    case 0x77:
        spawn = NULL;
        func_151BA518(actor, 0xFF, 1);
        func_15145A50((u8 *)actor);
        if (multiplayerActive != 0) {
            func_1507CD64(actor, 6);
            spawn = placedObjectFindById(actor->playerIndex + 0xB);
        } else {
            if (currentLevel == 0x23) {
                spawn = placedObjectFindById(1);
            }
            target = findFirstActiveOwnedActor((s32)actor);
            if (target != NULL && D_800C35EA != 1) {
                func_15136C3C(target, 1, 1, 1, 1, 0, 0xFF, 1);
            }
        }
        if (spawn != NULL) {
            spawn->field_6E = 0;
            spawn->x = actor->x_position;
            spawn->y = actor->y_position;
            spawn->z = actor->z_position;
            spawn->field_0 = actor->unkB8;
            spawn->field_4 = actor->yawDegrees;
            spawn->field_8 = actor->unkC4;
            spawn->field_8A = 0xFF;
            spawn->field_7C = 0;
            spawn->field_80 = 0;
            spawn->field_84 = 0;
        }
        if (multiplayerActive != 0) {
            return 2;
        }
        break;
    case 0xD:
        func_150B7B40(actor, 0xFF, 1);
        break;
    case 0x20:
        if (actor->y_velocity < -20.0f) {
            func_150BC488(actor);
        } else {
            func_150BBB5C(actor);
        }
        break;
    case 0x4F:
    case 0x83:
        func_151A6C90(actor, 0xFF, 1);
        break;
    case 0x34:
        func_150E0870(actor, 0xFF, 1);
        break;
    case 0x44:
        func_151D22B0(actor, 0xFF, 1);
        break;
    }
    return 0;
}

void func_1507DB34(void) {
}

void func_1507DB3C(void) {
}

void func_1507DB44(struct127 *actor, s32 type) {
    func_1503DE70(actor, type, -1);
}

void func_1507DB64(void) {
}

Gfx *func_1507DB6C(Gfx *arg0, s32 playerIndex) {
    s32 texture;
    s32 size;
    GameRenderView *view;
    s32 right, left, bottom, top;
    s32 scale;

    gSPDisplayList(arg0++, D_80086B80);
    texture = textureResourceLoad((s32)&D_D0F, 0, 3, 0);
    gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
    gDPSetTile(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
    gDPLoadSync(arg0++);
    gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, 0x3FF, 0);
    gDPPipeSync(arg0++);
    gDPSetTile(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
    gDPSetTileSize(arg0++, G_TX_RENDERTILE, 0, 0, 0x7C, 0x7C);
    gDPSetOtherMode(arg0++, 0x002C3F, 0x0F0A4004);
    if (viewWipeClosingMask & (1 << playerIndex)) {
        if (viewWipeSize[playerIndex] >= 4) {
            viewWipeSize[playerIndex] -= 4;
        } else {
            viewWipeClosingMask &= ~(1 << playerIndex);
            func_15181DC8(playerIndex);
            screenFadeStart(0, 0, 0, 120, 0, playerIndex);
            return arg0;
        }
    } else {
        viewWipeSize[playerIndex] += 4;
        if (viewWipeSize[playerIndex] > 60) {
            viewWipeSize[playerIndex] = 60;
        }
    }
    size = viewWipeSize[playerIndex] + 4;
    view = (GameRenderView *)((u8 *)renderViews + playerIndex * 0x180); // FAKE: byte-offset view pointer; &renderViews[arg1] swaps the t7/t8 registers
    left = right = (s32)(view->right + view->left) * 2; // FAKE: operand order (right + left) sets the lwc1 load order
    top = bottom = (s32)(view->bottom + view->top) * 2; // FAKE: operand order (bottom + top) sets the lwc1 load order
    left -= size;
    right += size;
    top -= size;
    bottom += size;
    scale = 0x20000 / (right - left);
    gSPTextureRectangle(arg0++, left, top, right, bottom, 0, 0, 0, scale, scale);
    return arg0;
}

void func_1507DE4C(struct127 *actor) {
    s32 id;

    if (actor->interaction_state == 1) {
        actorStopActionList(actor, 0x44);
        actorStopActionList(actor, 0x23);
        actor->unk9C |= 0xF000;
        actorStopActionList(actor, 0x44);
        actorStopActionList(actor, 0x23);
        return;
    }
    id = actor->id;
    if ((id != 0x5A) && (id != 0x74) && (id != 0x7A)) {
        if ((id == 0x9F) || (id == 0xA0)) {
            actor->unk9C |= 0xF000;
        }
    } else {
        actor->unk9C |= 0xFF8;
    }
}

void func_1507DF10(struct127 *actor, s32 priority) {
    switch (priority) {
    case 9:
        actor->hiddenPartMask |= 0x20;
        actor->unk9C |= 0x78;
        actor->unk2E4 = 1;
        break;
    case 8:
        actor->hiddenPartMask |= 0x40;
        actor->hiddenPartMask &= ~0x200;
        actor->unk9C |= 0xF00;
        actor->unk2E4 = 2;
        break;
    case 6:
    case 7:
        actor->hiddenPartMask |= 0xE;
        actor->hiddenPartMask &= ~0x410;
        actor->unk9C |= 0xEE0000;
        actor->unk2E4 = 4;
        break;
    case 4:
    case 5:
        actor->hiddenPartMask |= 0x80;
        actor->hiddenPartMask &= ~0x500;
        actor->unk2E4 = 8;
    }
}

void func_1507DFE4(s32 entry, s32 unused) {
    s32 savedLevel;
    s16 position[3];
    u8 sp50[12];
    u8 sp4F;
    u8 yaw;
    s32 sp48;
    s32 sp44;
    f32 angle;
    s32 sp3C;
    s32 sp38;

    if (D_800C35EA != 1) {
        func_15084D70(0, entry, 1, position, sp50, &sp4F, &yaw,
                      &sp44, &sp48, 1, &sp38);
        angle = ((f32)(yaw - 0x40) * 1.40625f) + 180.0f;
        if (sp38 == 0) {
            sp3C = 1;
            goto play;
        }
        if (sp38 == 1) {
            sp3C = 3;
play:
            func_15022190(position[0], position[1], position[2], angle);
            savedLevel = currentLevel;
            currentLevel = 0x25;
            D_800C3671 = 1;
            func_1501D348(0x25, sp3C, 0, 0, 0);
            cutsceneViewedOverride = 1;
            currentLevel = savedLevel;
        }
    }
}

s32 func_1507E114(s32 unused) {
    s32 sp5C;
    u8 sp54[8];
    u8 sp48[12];
    s32 sp44;
    u8 sp43;
    u8 sp42;
    u8 sp3C[6];

    if (D_800D18A8 == 0) {
        return 0;
    }
    if ((nextLevel == 0x22) || (nextLevel == 0x18)) {
        return 0;
    }
    nextLevel = savedGameLevel;
    func_15084D70(0, savedWarpEntry, 1, &sp54, &sp48, &sp43, &sp42, &sp44, &sp3C, 1, &sp5C);
    return sp5C + 1;
}

void func_1507E1D0(struct127 *player, f32 *x, f32 *y, f32 *z) {
    if (player->matrices != 0) {
        s32 transform;
        Vec3f input;
        Vec3f output;

        input.x = 0.0f;
        input.y = player->y_scale * 30.0f;
        input.z = 0.0f;
        transform = (s32)player->matrices;
        if (player->interaction_state == 1) {
            transform += 0x300;
        } else if (player->interaction_state == 0x1E) {
            transform += 0xC0;
        }
        matrixTransformOffset(&input.x, &output.x, transform);
        *x = output.x;
        *y = output.y;
        *z = output.z;
    } else {
        *x = player->x_position;
        *y = player->y_position;
        *z = player->z_position;
    }
}

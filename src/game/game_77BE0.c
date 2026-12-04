#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_77BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1504A730
 * - func_1504B0FC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100226F0(void *, s32);
void func_150ED578(void *);
extern s8 playerActorCount;
extern void **playerPadTable;
extern u8 D_800C35EA;
extern s8 currentActorIndex;
extern struct127 actors[];
extern void *currentControllerPad;
extern struct127 *currentActor;
extern s32 D_800CC2BC;
extern s32 currentLevel;
extern u8 D_800CC2B8;
extern s32 frameTicks;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern u16 D_800CC2BA;
extern u8 D_800CC27C;
extern f32 actorFrameDelta;
extern s32 placedObjects;
extern u8 D_800BE9EC;
extern s32 D_800D1548;
extern s32 D_800CC250;
extern u8 D_800BE9A0;
extern u8 multiplayerActive;
extern u8 D_800D35DC;
extern s32 D_800CC280;
extern f32 D_800991A8;
extern f32 D_800991AC;
extern f32 D_800991B0;
extern u16 D_8008FDBC;
extern s16 actorFrameDeltaPercent;
extern void *levelSettings;
extern void (*D_80086004[])(struct127 *);
extern void (*actorKindUpdateHandlers[])();
extern void (*D_8008600C[])(struct127 *);
extern u8 D_800D18A8;
extern u32 *placedObjectActorMasks;
extern u16 actorPlacedObjectIndexPlusOne[];
void func_1508295C(s32, s32, s32);
void actorDestroy(u8 *, s32);
void func_1507D4F8(s32);
s32 func_1504C8BC(struct127 *);
void func_150A11C4(void *);
void func_150A278C(void *);
void func_1507E73C(s32 *);
void func_1504AF10(struct127 *actor, s32 destroying, s32 detach);
void func_15085710(s16, s16, s32);
void func_15061B4C(void);
void dialogueEndIfFinished(void);
typedef struct D9AFPlacedObject {
    u8 pad0[0x4F];
    u8 flags;
    u8 pad50[0x50];
} D9AFPlacedObject;

void func_1504A730(void) {
    s32 i;
    struct127 *actor;
    s32 status;
    u8 idlePad[6];
    f32 maxDelta;
    s32 j;

    D_800BE9EC = 0;
    D_800D1548++;
    D_800CC250 += D_800BE9A0;
    currentActorIndex = 0;
    D_800CC2BC = 0;
    func_1508295C(currentLevel, 0, 0);
    D_800CC2B8 ^= 1;
    j = 0; // FAKE: j (0) live across this loop, stored to D_800CC2BA below, keeps the &D_800CC27C split piece uncoloured (lui t8/lui at, not v0) at the clamp
    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        actor->supportActorSlot = 0;
        actor->unk300 = 0;
        actor->moveFlags &= ~0x11A000;
        currentActorIndex = i;
        if (actor->y_position <= (f32)*(s16 *)&actor->unk38) {
            if (actor->playerIndex == 0xFF) {
                actorDestroy((u8 *)actor, 0);
                continue;
            }
            if (multiplayerActive == 0) {
                func_1507D4F8(i);
                continue;
            }
        }
        if (actor->unk2FA == 0) {
            continue;
        }
        currentActor = actor;
        (*(u16 *)&actor->unk12)++;
        D_800D35DC = i + 1;
        D_800CC2BA = j; // FAKE: see j = 0 above (a literal 0 lets uopt colour &D_800CC27C into v0)
        status = 0;
        if (multiplayerActive != 0) {
            status = func_1504C8BC(actor);
            if (status == 0) {
                continue;
            }
        }
        maxDelta = 2.0f;
        if (i < playerActorCount) {
            *(s8 *)&actor->playerData->unk195 -= frameTicks;
            if (*(s8 *)&actor->playerData->unk195 < 0) {
                actor->playerData->unk195 = 0;
            }
            actor->playerData->unk57 = 0;
            if (i < 4) {
                currentControllerPad = playerPadTable[i];
            } else {
                func_100226F0(idlePad, 6);
                currentControllerPad = idlePad;
            }
        }
        if (actor->camera != NULL) {
            if (D_800991A8 == actor->camera->unk384) {
                D_800CC280 = actor->camera->headingDegrees * D_800991AC;
            } else {
                D_800CC280 = actor->camera->unk384 * D_800991B0;
            }
        } else {
            D_800CC280 = 0;
        }
        if (actor->playerIndex != 0xFF) {
            func_150A11C4(actor);
        } else if (actor->unkF8 & 0x400000) {
            func_150A278C(actor);
        }
        actor->old_x_position = actor->x_position;
        actor->old_y_position = actor->y_position;
        actor->old_z_position = actor->z_position;
        D_800CC27C = ((u32)actor->unk184 >> 28) & 7;
        {
            f32 delta = frameDelta;

            if (multiplayerActive != 0 && (D_8008FDBC & 0x100)) {
                maxDelta = 5.0f;
            }
            if (maxDelta < delta) {
                delta = maxDelta;
            }
            actorFrameDelta = actor->unk48 * delta;
            actorFrameDeltaPercent = actorFrameDelta * 100.0f;
        }
        if (D_800CC27C >= 6) {
            D_800CC27C = 0;
        }
        if (((u8 *)levelSettings)[0x49] != 0) {
            D_80086004[((u8 *)levelSettings)[0x49]](actor);
        }
        if (!(actor->unk25C & 0x200)) {
            if (actorKindUpdateHandlers[actor->interaction_state] != NULL) {
                actorKindUpdateHandlers[actor->interaction_state](actor);
            }
        }
        if (actor->interaction_state != 0) {
            func_1507E73C((s32 *)actor);
            func_1504AF10(actor, 0, 0);
            if (i < playerActorCount && D_800D18A8 == 0) {
                func_15085710(actor->playerIndex, 5, actor->health);
            }
        }
        actor->unk2FF = 1;
        if (status == 2) {
            frameTicks = D_800CC2BA;
            frameDelta = (f32)frameTicks * 0.5f;
            if (frameDelta != 0.0f) {
                frameDeltaInverse = 1.0f / frameDelta;
            } else {
                frameDeltaInverse = 0.0f;
            }
        }
        if (actor->old_x_position != actor->x_position || actor->old_y_position != actor->y_position ||
            actor->old_z_position != actor->z_position) {
            actor->unk300 = 1;
        }
        if (((u8 *)levelSettings)[0x4A] != 0) {
            D_8008600C[((u8 *)levelSettings)[0x4A]](actor);
        }
    }
    for (j = 0; j < playerActorCount; j++) {
        if (actors[j].interaction_state == 0) {
            continue;
        }
        if (actors[j].playerData == NULL) {
            continue;
        }
        if (actors[j].unk137 != 0) {
            if (actorPlacedObjectIndexPlusOne[j] != 0) {
                ((D9AFPlacedObject *)placedObjects)[actorPlacedObjectIndexPlusOne[j] - 1].flags |= 0x84;
                placedObjectActorMasks[actorPlacedObjectIndexPlusOne[j] - 1] |= 1 << j;
            }
            actors[j].playerData->pad56 = 5;
        } else if (actors[j].playerData->pad56 != 0) {
            actors[j].playerData->pad56--;
        }
    }
    func_15061B4C();
    dialogueEndIfFinished();
    currentActor = actors;
    currentActorIndex = 0;
    D_800D35DC = 0;
}
void func_1504ADD0(void) {
    s32 i;
    struct127 *p;
    u8 idlePad[6];

    if (D_800C35EA != 1) {
        for (i = 0; i < 25; i++) {
            p = &actors[i];
            if (p->interaction_state == 0) {
                continue;
            }
            currentActorIndex = i;
            currentActor = p;
            if (i < playerActorCount) {
                if (i < 4) {
                    currentControllerPad = playerPadTable[i];
                } else {
                    func_100226F0(idlePad, 6);
                    currentControllerPad = idlePad;
                }
            }
            switch (p->id) {
            case 0x28:
            case 0x77:
                func_150ED578(p);
                break;
            }
        }
    }
}
s32 func_1504AEF4(s32 selected, s32 *unused) {
    if (selected == 0) {
        return 0;
    }
    return 0;
}
typedef struct Game77BE0Attachment {
    u8 pad0[0x10];
    s16 position[3];
    u8 pad16[0x38];
    s8 owner;
    u8 flags;
    u8 pad50[0x50];
} Game77BE0Attachment;


void func_1504AF10(struct127 *actor, s32 destroying, s32 detach) {
    s32 selected;
    s32 index;
    s32 type;
    Game77BE0Attachment *entry;

    if (actor->attachedObjectRef && ((destroying != 0) || ((actor->attachedObjectRef >> 15) == 0))) {
        selected = actor->attachedObjectRef & 0x7FFF;
        type = (actor->attachedObjectRef >> 12) & 7;
        if (type == 0) {
            type = func_1504AEF4(selected, &index);
            if (type != 0) {
                actor->attachedObjectRef = (type << 12) | index;
            }
        }
        index = actor->attachedObjectRef & 0xFFF;
        if (type == 3) {
            if (detach != 0) {
                ((Game77BE0Attachment *)placedObjects)[index].owner = 0;
                actor->attachedObjectRef = 0;
                return;
            }
            ((Game77BE0Attachment *)placedObjects)[index].owner =
                (actor - actors) + 0x64;
            if (destroying != 0) {
                ((Game77BE0Attachment *)placedObjects)[index].owner = 0;
                return;
            }
            entry = &((Game77BE0Attachment *)placedObjects)[index];
            entry->flags &= 0xFF9F;
            entry = &((Game77BE0Attachment *)placedObjects)[index];
            entry->flags |= 0x20;
            ((Game77BE0Attachment *)placedObjects)[index].position[0] = (s32)actor->x_position;
            ((Game77BE0Attachment *)placedObjects)[index].position[1] = (s32)(actor->y_position + (s16)actor->attachedObjectYOffset);
            ((Game77BE0Attachment *)placedObjects)[index].position[2] = (s32)actor->z_position;
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_77BE0/func_1504B0FC.s")
extern s8 D_80099140[];
extern f32 D_800991D4;

void func_1504BA38(struct127 *actor) {
    u8 i;
    s8 *entry;

    if (actor->heightAboveGround > 10.0f) {
        actor->unkCE = 0;
        return;
    }
    i = actor->unk184 & 0x1F;
    entry = &D_80099140[i * 3];
    if (entry[2] != 0 && actor->unkAA == 0) {
        actor->unkAA = entry[2];
    }
    if (entry[1] == 0) {
        actor->unkCE = entry[0];
        return;
    }
    actor->unkCE = (entry[0] - actor->xz_velocity) * (entry[1] * D_800991D4);
}
void func_1506EBC0(void);
void func_1507490C(void);
extern s32 commandArg;

void func_1504BAF0(struct127 *actor) {
    s16 slot;
    u8 otherId;
    struct127 *other;

    slot = (s16)(actor->unk13C - 0x64);
    if (slot >= 0) {
        other = actors + slot;
        if ((other->unk13D >= 0x64) &&
            ((otherId = other->id, otherId == 0xA8) || (otherId == 0xA9))) {
            commandArg = 3;
            func_1507490C();
        }
    }
    func_1506EBC0();
}
extern void actorStartAnimation(struct127 *arg0, u16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void func_1504BB88(struct127 *actor) {
    s32 flags;

    flags = actor->unk25C;
    if (flags & 0x10) {
        actor->unk83 = 0xFF;
        actor->disable_run = 0xFF;
        if (actor->interaction_state == 1) {
            actorStartAnimation(actor, 0xD6, 1.15f, 3.0f, 0.0f, 0.0f, 0);
        }
        flags = (actor->unk25C &= ~0x10);
    }
    if (flags & 2) {
        if (actor->unk13C != 0) {
            func_1504BAF0(actor);
            flags = actor->unk25C;
        }
        actor->unk25C = flags & ~2;
    }
}
extern u8 frameSteps;

void func_1504BC38(struct127 *actor) {

    if (actor->disable_run != 0 && actor->disable_run < 250) {
        if (frameSteps >= actor->disable_run) actor->disable_run = 0;
        else actor->disable_run = actor->disable_run - frameSteps;
    }
    if (actor->unk228 != 0) {
        s32 timer = actor->unk228;
        if (frameSteps >= actor->unk228) actor->unk228 = 0;
        else actor->unk228 = timer - frameSteps;
    }
    if (actor->unkAE != 0) actor->unkAE = actor->unkAE - 1;
    if (actor->disable_jump != 255) {
        if (frameSteps >= actor->disable_jump) actor->disable_jump = 0;
        else actor->disable_jump = actor->disable_jump - frameSteps;
    }
    if (actor->immune != 255) {
        if (frameSteps >= actor->immune) actor->immune = 0;
        else actor->immune = actor->immune - frameSteps;
    }
    if (actor->playerData->chased > 0) actor->playerData->chased = actor->playerData->chased - frameSteps;
    if (actor->playerData->chasing > 0) actor->playerData->chasing = actor->playerData->chasing - frameSteps;
    if (actor->playerData->unk44 > 0) actor->playerData->unk44 = actor->playerData->unk44 - frameSteps;
    if (actor->unk107 != 0) actor->unk107 = actor->unk107 - 1;
    if (actor->unk1D0 > 0) actor->unk1D0 = actor->unk1D0 - frameSteps;
    if (actor->playerData->unk54 > 0) actor->playerData->unk54 = actor->playerData->unk54 - frameSteps;
    if (actor->playerData->unk55 != 0) actor->playerData->unk55 = actor->playerData->unk55 - 1;
    actor->playerData->unk52 >>= 1;
    if (actor->playerData->aimCooldown != 0) {
        if (frameTicks < actor->playerData->aimCooldown) actor->playerData->aimCooldown = actor->playerData->aimCooldown - frameTicks;
        else actor->playerData->aimCooldown = 0;
    }
    if (actor->playerData->unk1A0 != 0) {
        if (frameTicks < actor->playerData->unk1A0) {
            actor->playerData->unk1A0 = actor->playerData->unk1A0 - frameTicks;
            return;
        }
        actor->playerData->unk1A0 = 0;
    }
}

f32 func_150AD78C(f32);
extern f32 D_800991D8;
extern s16 playerSteerTarget;
extern f32 D_800CC2B4;

void func_1504BE2C(struct127 *arg0, u16 *arg1, f32 *arg2, s8 *arg3) {
    u8 *state;
    u16 type;
    f32 phase;

    phase = (f32)(u32)*((u8 *)arg0->playerData + 0xB) * D_800991D8;
    D_800CC2B4 = 16.0f;
    if (*((u8 *)arg0->playerData + 0x16) != 0) {
        if (*((u8 *)arg0->playerData + 0x16) == 0) {
            actorSetDefaultExpressionZero((struct GameAB760State *)arg0);
            *(s16 *)((u8 *)arg0->playerData + 8) = 0;
        }
    }
    if (*(u16 *)((u8 *)arg0->playerData + 0xE) == 0) {
        *(u16 *)((u8 *)arg0->playerData + 0xE) = 0xA6;
    }
    *((u8 *)arg0->playerData + 0x3C) = 5;
    if ((*arg2 > 4.0f) && (*(u16 *)((u8 *)arg0 + 0x84) == 0xAA)) {
        *((u8 *)arg0->playerData + 0x3C) = 1;
        *(u16 *)((u8 *)arg0->playerData + 0x10) = *arg1;
    }
    if (arg1) {} // FAKE: a use in the call block lets arg1 colour in a1 (save around actorSetDefaultExpressionZero)
    func_150AD78C(phase);
    if (arg1) {} // FAKE: arg1 live across func_150AD78C: ugen stores a1 to its home before the jal
    state = (u8 *)arg0->playerData;
    state[0xB] += 2;
    if (*((u8 *)arg0->playerData + 0x16) != 0) {
        *((u8 *)arg0 + 0xAA) = 0x19;
    } else if (*(u16 *)((u8 *)arg0 + 0x84) == 0xA7) {
        *((u8 *)arg0 + 0xAA) = 0x32;
    } else {
        *((u8 *)arg0 + 0xAA) = 0x20;
    }
    type = *(u16 *)((u8 *)arg0 + 0x84);
    *(f32 *)((u8 *)arg0 + 0x54) *= 0.5f;
    if ((type == 0x2C) || (type == 0xE0)) {
        *arg3 = *((s8 *)currentControllerPad + 3) >> 1;
    } else {
        if (!(randomU32() & 0x3F)) {
            *(s16 *)((u8 *)arg0->playerData + 0x14) = randomU32() % 25000U - 0x30D4;
        }
        playerSteerTarget = *(u16 *)((u8 *)arg0->playerData + 0x14);
        if (*((u8 *)arg0->playerData + 0x16) != 0) {
            playerSteerTarget = playerSteerTarget / 3;
        }
    }
    if ((D_800C35EA == 0) && (*((u8 *)arg0->playerData + 0x16) == 0)) {
        *(s16 *)((u8 *)arg0 + 0x282) = 0x1E;
        *((u8 *)arg0 + 0x276) = 0;
    }
}

void idleUpdate(void);

s32 func_1504C078(void) {
    struct126 *playerData;

    playerData = currentActor->playerData;
    if (playerData->animation.mode != 1) {
        playerData->animation.holdUpdates = 0;
        idleUpdate();
    }
    return 0x3E7;
}

s32 func_1504C0B8(void) {
    if ((currentLevel == 0x1B) || (currentLevel == 0x1E)) {
        return 0x18B;
    }
    return 0x1B;
}
void func_15064A14(struct127 *);
s32 func_15064B94(struct127 *, f32, f32, s32, f32);
extern f32 D_800991DC;
extern f32 D_800991E0;
extern f32 D_800991E4;
extern f32 D_800991E8;
extern f32 D_800991EC;
extern f32 D_800991F0;
extern f32 D_800991F4;
extern f32 D_800991F8;
extern f32 D_800991FC;
extern f32 D_80099200;
extern u8 D_800CC2B1;

void func_1504C0E8(struct127 *actor, s32 forcedAnim, f32 arg2) {
    f32 blend;
    f32 start;
    f32 vel;
    s32 pressed;
    f32 speed;
    s32 anim;
    struct126 *playerData;

    f32 diff;

    if (playerSteerTarget == 0 && (playerData = actor->playerData)->steerAmount >= -29 && playerData->steerAmount < 30) {
        playerData->steerAmount = 0;
    } else {
        playerData = actor->playerData;
        diff = playerSteerTarget - playerData->steerAmount;
        diff = (actorFrameDelta / D_800CC2B4) * diff;
        playerData->steerAmount += (s16)diff;
    }
    playerData = actor->playerData;
    if (playerData->unk6B != 0) {
        return;
    }
    anim = 999;
    if (actor->linkedActorSlot != 0 && actor->stunned == 0) {
        func_15064A14(actor);
        return;
    }
    if (actor->unk81 == 0 && actor->stunned == 0 && actor->in_water == 0) {
        if (actor->unk83 == 0 && playerData->actionState != 3) {
            actor->unk80 = 1;
            actor->unk100 &= 0xF3;
            D_800CC2BC |= 0x80;
            speed = 1.0f;
            start = 0.0f; // ORIG: start keeps its own home 0x38(sp): swc1 ft4,0x38(sp) at 0x1504C228, lwc1 ft1,0x38(sp) at 0x1504C7B0 for the 5th argument (the literal 6th goes straight from ft4 at 0x1504C7C0)
            blend = 4.0f;
            vel = actor->xz_velocity * D_800991DC + arg2 * D_800991E0;
            playerData = actor->playerData;
            if (*(s16 *)((u8 *)playerData + 0x46) > 0 || playerData->unk4E != 0 || actor->unk13C >= 100 || forcedAnim != 0 ||
                (*(u16 *)((u8 *)playerData + 0x32) & 3) || playerData->playerMode != 0 || *((u8 *)playerData + 0x1A) != 0 ||
                (s16)playerData->unk8 > 0 || *((u8 *)playerData + 0x17) != 0) {
                if (func_15064B94(actor, vel, vel, forcedAnim, arg2) != 0) {
                    return;
                }
                playerData = actor->playerData;
            }
            pressed = *(u16 *)currentControllerPad & 0x2000;
            if (pressed == 0 || D_800CC2B1 != 0 || playerData->playerMode != 0 || (playerData->unk4E & 0xF) == 1) {
                if (actor->xz_velocity > 4.0f) {
                    *((u8 *)playerData + 0x37) = 0;
                    playerData = actor->playerData;
                }
                pressed = playerData->unk4E; // FAKE: pressed (the button state) holds the unk4E copy so the copy takes v0 and the load a1 (a separate local takes a1, the load v0)
                if ((playerData->unk4E == 1 || pressed == 0x81) && vel > 1.0f) {
                    arg2 = 10.0f;
                    anim = 0x302;
                    speed = actor->xz_velocity / 7.0f + D_800991E4;
                    if (actor->xz_velocity > 23.0f) {
                        anim = 0x303;
                        speed = actor->xz_velocity / 23.0f + D_800991E8;
                    }
                } else if (playerData->chased > 0 && vel >= 5.0f) {
                    anim = 0x2B;
                    speed = vel / 12.0f;
                } else if (playerData->chasing > 0 && vel >= 5.0f) {
                    anim = 0xDF;
                    speed = vel / 12.0f;
                } else if (actor->groundY != D_800991EC && actor->y_position < actor->groundY &&
                           actor->xz_velocity >= 1.0f && playerData->unk4E == 0) {
                    speed = vel / 18.0f + D_800991F0;
                    anim = 0x8B;
                    actor->unkAA = 0x4B;
                } else if (vel > 14.0f) {
                    anim = (currentLevel != 4) ? 2 : 0x1B2;
                    speed = vel / 23.0f + D_800991F4;
                } else if (vel > 6.0f || (arg2 < 1.0f && actor->xz_velocity > 1.0f)) {
                    anim = 1;
                    speed = vel * 0.125f + D_800991F8;
                } else if (vel > 1.0f) {
                    blend = 15.0f;
                    anim = (actor->id == MODEL_SHC_SOLDIER_VARIANT) ? 1 : 0;
                    speed = vel * 0.125f + D_800991FC;
                } else {
                    anim = func_1504C078();
                }
                if (actor->heightAboveGround > 60.0f && actor->playerData->unk4E == 0) {
                    speed = 0.5f;
                    anim = 0x38;
                    actor->unk100 |= 0x10;
                }
                if (actor->xz_velocity > 18.0f && actor->playerData->actionState != 1 && actor->playerData->actionState != 3 && arg2 == 0.0f &&
                    actor->heightAboveGround == 0.0f && D_800CC27C == 0) {
                    speed = 0.5f;
                    anim = 0x21;
                    blend = 3.0f;
                    actor->disable_run = 8;
                    actor->unk83 = 0x11;
                }
            } else if (pressed != 0) {
                if (actor->xz_velocity < 3.0f) {
                    *((u8 *)playerData + 0x37) = 1;
                }
                if (actor->moveSpeed > D_80099200 && *((u8 *)(playerData = actor->playerData) + 0x37) != 0) {
                    *(s32 *)((u8 *)playerData + 4) = 1;
                    actor->unkAA = 0x28;
                    blend = 5.0f;
                    speed = actor->moveSpeed / 15.0f + 0.5f;
                    anim = func_1504C0B8();
                } else {
                    blend = 6.0f;
                    speed = 1.5f;
                    anim = 0x16;
                }
            }
        }
        if (anim != 999) {
            actorStartAnimation(actor, anim, speed, blend, start, 0.0f, 0);
        }
    } else if (actor->animationIndex.uh == 0x21 && D_800CC2B1 == 0 && actor->moveSpeed == 0.0f &&
               (*(u16 *)currentControllerPad & 0x2000)) {
        actorStartAnimation(actor, 0x16, 1.5f, 6.0f, 0.0f, 0.0f, 0);
    }
}

extern s32 currentButtons;

void func_1504C854(struct127 *actor) {
    s8 temp_v1;
    s8 temp_v1_2;
    struct126 *temp_v0;
    struct126 *temp_v0_2;

    currentButtons = actor->playerData->unk8C;
    temp_v0 = actor->playerData;
    temp_v1 = temp_v0->unk8E;
    if (temp_v1 > 0) {
        temp_v0->unk8E = temp_v1 - frameSteps;
    } else {
        temp_v0->unk8A = 0;
    }
    temp_v0_2 = actor->playerData;
    temp_v1_2 = temp_v0_2->unk8F;
    if (temp_v1_2 > 0) {
        temp_v0_2->unk8F = temp_v1_2 - frameSteps;
        return;
    }
    temp_v0_2->unk8C = 0;
}

s32 func_1504C8BC(struct127 *actor) {
    struct126 *playerData;

    playerData = actor->playerData;
    if (playerData == 0) {
        return 1;
    }
    if (actor->matrices != 0 || currentLevel == 0x33 || actor->interaction_state == 0x25) {
        *((u8 *)playerData + 0x1A8) = 0;
        return 1;
    }
    if ((actor->playerIndex & 1) == D_800CC2B8) {
        if (*((u8 *)playerData + 0x1A8) != 0) {
            D_800CC2BA = frameTicks;
            frameTicks += *((u8 *)actor->playerData + 0x1A8);
            frameDelta = (f32)frameTicks * 0.5f;
            if (frameDelta != 0.0f) {
                frameDeltaInverse = 1.0f / frameDelta;
            } else {
                frameDeltaInverse = 0.0f;
            }
            *((u8 *)actor->playerData + 0x1A8) = 0;
            return 2;
        }
        return 1;
    }
    *((u8 *)playerData + 0x1A8) += frameTicks;
    return 0;
}
void func_1504C9E4(struct127 *actor, s8 target, u8 arg2) {
    s32 diff;
    s32 old;
    s32 step;

    diff = ((actor->unk1D1 - target) & 0xFF);
    if (diff != 0) {
        step = 3;
        if (arg2 == 0x10) {
            step = 6;
        }
        old = diff;
        if (diff >= 0x80) {
            actor->unk1D1 += step;
        } else {
            actor->unk1D1 -= step;
        }
        diff = (actor->unk1D1 - target) & 0xFF;
        if ((old ^ diff) & 0x80) {
            actor->unk1D1 = target;
        }
    }
}

#include "types.h"
#include "game_functions.h"
#include "PR/os_cont.h"

/*
 * Reviewed source unit: src/game/game_90840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150642AC
 * - func_15065A5C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game90840Hit {
    struct127 *actor;
    f32 dist;
    Vec3f hit;
    u8 pad14[0x45];
    u8 type;
    u8 pad5A[0xA];
} Game90840Hit;

/* The part of the player data record (struct126) these functions touch that types.h does not declare. */
typedef struct Game90840Player {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ s16 field_8;
    /* 0x00A */ u8 padA[4];
    /* 0x00E */ u16 field_E;
    /* 0x010 */ u8 pad10[7];
    /* 0x017 */ u8 field_17;
    /* 0x018 */ u8 pad18[2];
    /* 0x01A */ u8 field_1A;
    /* 0x01B */ u8 pad1B[8];
    /* 0x023 */ s8 field_23;
    /* 0x024 */ u8 pad24[4];
    /* 0x028 */ f32 field_28;
    /* 0x02C */ f32 field_2C;
    /* 0x030 */ u8 field_30;
    /* 0x031 */ u8 pad31;
    /* 0x032 */ u16 field_32;
    /* 0x034 */ u8 pad34[8];
    /* 0x03C */ u8 field_3C;
    /* 0x03D */ u8 pad3D[9];
    /* 0x046 */ s16 field_46;
    /* 0x048 */ u8 pad48[4];
    /* 0x04C */ u16 field_4C;
    /* 0x04E */ u8 field_4E;
    /* 0x04F */ u8 pad4F;
    /* 0x050 */ s8 field_50;
    /* 0x051 */ u8 pad51[0x24];
    /* 0x075 */ u8 field_75;
    /* 0x076 */ u8 pad76[2];
    /* 0x078 */ u8 playerMode;
    /* 0x079 */ u8 pad79[2];
    /* 0x07B */ u8 field_7B;
    /* 0x07C */ u8 field_7C;
    /* 0x07D */ u8 pad7D[7];
    /* 0x084 */ u8 field_84;
    /* 0x085 */ u8 pad85[0x10];
    /* 0x095 */ u8 field_95;
    /* 0x096 */ u8 pad96[0x19];
    /* 0x0AF */ u8 soundPending;
    /* 0x0B0 */ Game90840Hit hit;
    /* 0x114 */ u8 pad114[6];
    /* 0x11A */ u8 field_11A;
    /* 0x11B */ u8 pad11B[0x15];
    /* 0x130 */ Vec3f rayDirection;
    /* 0x13C */ Vec3f rayStart;
    /* 0x148 */ u8 pad148[0x24];
    /* 0x16C */ f32 heading;
    /* 0x170 */ f32 pitch;
    /* 0x174 */ u8 pad174[0x21];
    /* 0x195 */ u8 field_195;
    /* 0x196 */ u8 field_196;
    /* 0x197 */ u8 pad197;
    /* 0x198 */ u8 field_198;
    /* 0x199 */ u8 pad199[0x11];
    /* 0x1AA */ s16 count;
    /* 0x1AC */ u8 pad1AC[6];
    /* 0x1B2 */ u8 field_1B2;
    /* 0x1B3 */ u8 pad1B3;
    /* 0x1B4 */ u8 pending;
    /* 0x1B5 */ u8 pad1B5[0xB];
} Game90840Player;

s32 yawFromXZDelta(f32, f32, s32);
extern struct127 actors[];

s16 func_15063390(struct127 *actor) {
    struct127 *target = &actors[actor->unk222];

    return yawFromXZDelta(target->x_position - actor->x_position, actor->z_position - target->z_position, 0);
}
s32 actorStartActionList(void *, s32, f32, s32);
void actorStartAnimation(void *, s32, f32, f32, f32, f32, s32);

void func_15063404(struct127 *actor) {
    struct127 *self;

    self = &actors[actor - actors];
    self->playerData->playerMode = 9;
    actorStartActionList(actor, 0x1D, 1.0f, 0);
    actorStartActionList(actor, 0x1E, 1.0f, 0);
    actor->disable_jump = 0x14;
    actor->disable_run = 0;
    actor->unk83 = 0;
    self->playerData->unk24 = 0x3C;
    self->playerData->actionState = 2;
    actorStartAnimation(actor, 0x7F, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void actorStopActionList(void *, s32);

void func_150634E4(struct127 *actor) {
    struct127 *self;

    self = &actors[actor - actors];
    self->playerData->playerMode = 0;
    self->playerData->actionState = 0;
    actorStopActionList(actor, 0x1D);
    actorStopActionList(actor, 0x1E);
    actor->disable_jump = 0;
    actor->disable_run = 0;
    actor->unk83 = 0;
}
void func_15063570(struct127 *actor) {
    struct127 *self;

    self = &actors[actor - actors];
    self->playerData->playerMode = 0x3B;
    self->playerData->actionState = 2;
    actorStartActionList(actor, 0x89, 1.0f, 0);
    actor->disable_jump = 0x14;
    actor->disable_run = 0;
    actor->unk83 = 0;
    actorStartAnimation(actor, 0x221, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_15063628(struct127 *actor, f32 maxDist) {
    Game90840Player *player = (Game90840Player *)actor->playerData;

    func_15081690(actor, player->rayStart.x, player->rayStart.y, player->rayStart.z,
                  player->rayDirection.x, player->rayDirection.y, player->rayDirection.z,
                  &player->hit, maxDist, 0, 0, 0, -1, 0, 0);
    recordAttackerOnHitActor(actor);
}

void recordAttackerOnHitActor(struct127 *actor) {
    struct127 *hitActor;
    Game90840Player *target;

    hitActor = ((Game90840Player *)actor->playerData)->hit.actor;
    if (hitActor != 0) {
        target = (Game90840Player *)hitActor->playerData;
        if (hitActor->playerData != 0) {
            target->field_195 = 0x1E;
            ((Game90840Player *)hitActor->playerData)->field_196 =
                (s8)(actor - actors);
        }
    }
}

extern s8 D_800CC2B0;
extern u8 currentActorIndex;
extern struct127 *currentActor;
void func_15063628(struct127 *, f32);
void func_15063FA0(struct127 *, s32);
void func_151D57F8(struct127 *, s32);
s32 func_15081E78(struct127 *, void *, s32);
s32 func_10010894(void *);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_150FFCC8(void *, void *, void *, void *, void *);
void func_150FFD84(f32 *, f32 *, u8, s32);

void func_150636F0(void) {
    struct127 *actor;
    s32 index;
    s32 action;
    f32 position[3];
    f32 direction[3];
    f32 side[3];
    f32 up[3];
    Game90840Player *requests;
    void *resource;

    D_800CC2B0 = 0;
    actor = actors;
    index = 0;
    do {
        if ((actor->interaction_state != 0) && (actor->playerData != 0) &&
            (((Game90840Player *)actor->playerData)->pending != 0)) {
            currentActorIndex = index;
            currentActor = actor;
            requests = (Game90840Player *)actor->playerData;
            if (requests->pending & 1) {
                func_15063628(actor, 0.0f);
                requests = (Game90840Player *)actor->playerData;
            }
            if (requests->pending & 4) {
                func_151D57F8(actor, 0);
                requests = (Game90840Player *)actor->playerData;
            }
            if (requests->pending & 8) {
                func_151D57F8(actor, 1);
                requests = (Game90840Player *)actor->playerData;
            }
            if (requests->pending & 2) {
                action = requests->playerMode & ~0x80;
                switch (action) {
                case 0x18:
                case 0x41:
                    func_15063FA0(actor, 6);
                    requests = (Game90840Player *)actor->playerData;
                    requests->count++;
                    resource = actor->camera;
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x14:
                case 0x3F:
                    if (action == 0x14) {
                        func_15063FA0(actor, 2);
                    } else {
                        func_15063FA0(actor, 0x12);
                    }
                    requests = (Game90840Player *)actor->playerData;
                    requests->count++;
                    resource = actor->camera;
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x24:
                    if (func_15081E78(actor, &requests->hit, 7) != 2) {
                        requests = (Game90840Player *)actor->playerData;
                        if (requests->soundPending != 0) {
                            requests->soundPending = 0;
                            if (func_10010894(actor) == 0) {
                                func_10010558((u16)(randomU32() % 3 + 0x53B),
                                             actor, 0x7D00, 0x320, 0xBB8, 0x1E);
                            }
                        }
                    }
                    resource = actor->camera;
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x3B:
                    func_15081E78(actor, &requests->hit, 0x10);
                    func_150FFCC8(actor, position, direction, side, up);
                    func_150FFD84(position, direction, 0xFF, 1);
                    break;
                case 0x23:
                    func_15081E78(actor, &requests->hit, 8);
                    resource = actor->camera;
                    if (resource != 0) {
                        func_1512D2E4(resource, 0);
                    }
                    break;
                }
                requests = (Game90840Player *)actor->playerData;
            }
            requests->pending = 0;
        }
        index++;
        actor++;
    } while (index != 0x19);
}
extern s16 playerSteerTarget;

s16 func_150639BC(struct127 *actor) {
    playerSteerTarget = (actor->unk7A - actor->playerData->steerAmount) - func_15063390(actor);
    if (playerSteerTarget >= 0x3E81) {
        playerSteerTarget = 0x3E80;
    }
    if (playerSteerTarget < -0x3E80) {
        playerSteerTarget = -0x3E80;
    }
    return playerSteerTarget;
}

extern s16 actorFrameDeltaPercent;
extern OSContPad *currentControllerPad;
extern f32 D_800CC2B4;

s32 func_15063A38(struct127 *actor, s32 arg1, s32 arg2) {
    s16 turn;
    u16 lowAngle;
    u16 highAngle;

    if (arg1 & arg2) {
        playerSteerTarget = currentControllerPad->stick_x * 0xC8;
        if (actor->playerData->unk84 != 0) {
            playerSteerTarget = func_150639BC(actor);
        }
        D_800CC2B4 = 12.0f;
        playerSteerTarget = actor->playerData->steerAmount + ((s32) (playerSteerTarget * actorFrameDeltaPercent) / 2000);
        turn = playerSteerTarget;
        if (turn < -0x2328) {
            lowAngle = (actor->unk7A - turn) - 0x2328;
            actor->unk7A = lowAngle;
            actor->movingAngle = lowAngle;
            playerSteerTarget = -0x2328;
            turn = playerSteerTarget;
        }
        if (turn >= 0x2329) {
            highAngle = (actor->unk7A - turn) + 0x2328;
            actor->unk7A = highAngle;
            actor->movingAngle = highAngle;
            playerSteerTarget = 0x2328;
            turn = playerSteerTarget;
        }
        actor->playerData->steerAmount = turn;
        return 1;
    }
    return 0;
}
void *coreNodeFind(void *, s32, s32);
void func_1506AC8C(void *, s32, void *);
void matrixTransformOffset(f32 *, f32 *, s32);

typedef struct Game90840ActionPacket {
    struct127 *actor;
    f32 position[3];
    s32 actorIndex;
} Game90840ActionPacket;

void func_15063B64(struct127 *actor) {
    s32 animation;
    Game90840ActionPacket packet;
    s32 count;

    if ((actor->id == MODEL_TEDIZ_VARIANT_2) || (actor->id == MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT)) {
        animation = 0x64;
    } else {
        animation = 0x2C;
    }
    if (coreNodeFind(actor, animation, 0) != 0) {
        if (actor->matrices != 0) {
            matrixTransformOffset(0, packet.position, (s32)actor->matrices + 0x100);
        } else {
            packet.position[0] = actor->x_position;
            packet.position[1] = actor->y_position;
            packet.position[2] = actor->z_position;
        }
        packet.actorIndex = (actor - actors) + 1;
        packet.actor = actor;
        func_1506AC8C(actor, 0xB, &packet);
        actorStopActionList(actor, animation);
        count = actor->playerData->grenade_count;
        if (count != 0) {
            actor->playerData->grenade_count = count - 1;
        }
        actor->playerData->actionState = 0;
    }
}
struct127 *findLinkedActorById(struct127 *parent, s32 id) {
    s32 index;

    for (index = 0; index < 25; index++) {
        if ((actors[index].interaction_state != 0) &&
            (id == actors[index].id) &&
            (((parent - actors) + 1) == actors[index].linkedActorSlot)) {
            return &actors[index];
        }
    }
    return 0;
}
s32 func_15063E84(struct127 *actor, u16 animation, u16 arg2, s32 arg3, s32 arg4) {
    if ((arg4 & 0x4000) &&
        (actor->heightAboveGround == 0.0f) &&
        (actor->y_velocity <= 0.0f)) {
        if ((((Game90840Player *)actor->playerData)->field_95 == 0) &&
            (actor->animationIndex.uh != animation) &&
            ((actor->playerData->actionState == 0) ||
             (actor->playerData->actionState == 2)) &&
            (actor->playerData->unk27 == 0)) {
            if ((arg3 != 0) && (actor->disable_jump != 0)) {
                return 0x3E7;
            }
            if (arg2 & 1) {
                actor->disable_jump = 0x14;
            }
            if (arg3 != 0) {
                if (actor->playerData->actionState == 2) {
                    return 0x3E7;
                }
                actor->playerData->actionState = 1;
            } else {
                actor->playerData->actionState = 3;
            }
            actor->playerData->playerMode = arg3;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            return animation;
        }
    }
    return 0x3E7;
}

f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 func_150484A0(f32, f32);
void computeDirectionOffset(u16, f32, f32, f32 *, f32 *, f32 *);
void *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32,
                       f32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_80099790;
extern f32 D_80099794;
extern f32 D_80099798;
extern f32 D_8009979C;

void func_15063FA0(struct127 *actor, s32 arg1) {
    f32 horizontal;
    f32 verticalVelocity;
    f32 unusedDirection;
    f32 magnitude;
    Vec3f position;
    f32 horizontalOffset[2];
    f32 height;
    f32 radius;
    f32 radians;
    f32 pitch;
    f32 heading;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;

    magnitude = 300.0f;
    height = 0.0f;
    radius = 0.0f;
    switch (arg1) {
    case 2:
        radius = 27.0f;
        break;
    case 3:
    case 6:
        height = -11.0f;
        magnitude = 500.0f;
        break;
    }
    radians = ((Game90840Player *)actor->playerData)->heading * D_80099790;
    horizontalOffset[0] = func_15047D60(radians) * radius;
    horizontalOffset[1] = func_15047C00(radians) * radius;
    position.x = horizontalOffset[0] + ((Game90840Player *)actor->playerData)->rayStart.x;
    position.y = ((Game90840Player *)actor->playerData)->rayStart.y + height;
    position.z = horizontalOffset[1] + ((Game90840Player *)actor->playerData)->rayStart.z;
    if (((Game90840Player *)actor->playerData)->hit.type == 0) {
        pitch = -((Game90840Player *)actor->playerData)->pitch;
        heading = ((Game90840Player *)actor->playerData)->heading + 90.0f;
    } else {
        deltaX = ((Game90840Player *)actor->playerData)->hit.hit.x - position.x;
        deltaY = ((Game90840Player *)actor->playerData)->hit.hit.y - position.y;
        deltaZ = ((Game90840Player *)actor->playerData)->hit.hit.z - position.z;
        pitch = func_150484A0(deltaY, sqrtf(deltaX * deltaX + deltaZ * deltaZ)) * D_80099794;
        heading = func_150484A0(deltaX, deltaZ) * D_80099798;
    }

    computeDirectionOffset((u16)(s16)(pitch * D_8009979C), magnitude, 0.0f,
                  &horizontal, &verticalVelocity, &unusedDirection);
    verticalVelocity = -verticalVelocity;
    func_1506C460(heading, horizontal, verticalVelocity, 0.0f, 100, arg1,
                  0.0f, 0.5f, &position.x, 1, 1);
}
u8 func_1505DADC(void *, u16 *, s32, s32, s32);

u16 func_150641D8(void *arg0, u16 arg1, u16 arg2, u16 arg3) {
    u16 selected;
    struct127 *actor = arg0;
    u16 output;

    output = 0;
    selected = arg1;
    if (randomU32() & 1) {
        selected = arg2;
    }
    if ((actor->animationIndex.uh == arg1) || (actor->animationIndex.uh == arg2)) {
        if (actor->unk107 < 0x28) {
            return 0x3E7;
        }
        selected = arg3;
    }
    if (actor->animationIndex.uh == arg3) {
        selected = 0x3E7;
    }
    if (func_1505DADC(actor, &output, 0, 0xFE, 0x40) != 0xFF) {
        actor->movingAngle = output;
    }
    actor->unk83 = 0xFF;
    return selected;
}
extern u8 multiplayerActive;
extern s32 commandArg;
extern s32 D_800CC28C;
extern s32 currentLevel;
extern s32 unlockFlags;
extern f32 D_800997D0;
extern f32 D_800997D4;
extern f32 D_800997D8;
extern f32 D_800997DC;
extern f32 D_800997E0;
extern f32 D_800997E4;
void func_15074664(void);
struct127 *findActorById(s32);
void actorPlaySound(s32, void *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);

typedef struct D9YMtx {
    s16 i[4][4];
    u16 f[4][4];
} D9YMtx;

void func_150642AC(struct127 *actor, s32 flags, f32 arg2, s32 arg3, s32 arg4) {
    s32 anim;
    f32 speed;
    f32 startFrame;
    struct127 *other;
    D9YMtx *mtx;
    f32 deltaX;
    f32 deltaZ;
    f32 dist;

    startFrame = 4.0f;
    anim = 0;
    speed = 1.0f;
    if (arg4 != 0) {
        flags &= ~0x4000;
        D_800CC28C &= ~0x4000;
    }
    if (((Game90840Player *)actor->playerData)->field_7B != 0) {
        switch (((Game90840Player *)actor->playerData)->field_7B) {
        case 1: {
            s32 high;
            s32 low;

            high = (s16)((actor->unk2E4 >> 16) & 0xFFFF);
            low = (s16)(actor->unk2E4 & 0xFFFF);
            actor->unk83 = 0xFF;
            actor->disable_run = 0xFF;
            actor->animationIndex.uh = 0;
            ((Game90840Player *)actor->playerData)->field_30 = 0xD;
            ((Game90840Player *)actor->playerData)->field_28 = high;
            ((Game90840Player *)actor->playerData)->field_2C = low;
            anim = 0x96;
            actor->movingAngle = actor->unk2E8 & 0xFFFF;
        } break;
        case 2:
            speed = D_800997D0;
            anim = 0xDD;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            break;
        case 3:
            commandArg = 1;
            func_15074664();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actorStartActionList(actor, 0x17, 1.0f, 0);
                actor->playerData->actionState = 2;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                speed = 3.0f;
                anim = 0x151;
                actor->playerData->actionState = 1;
            }
            break;
        case 4:
            commandArg = 0;
            func_15074664();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actorStopActionList(actor, 0x17);
                actor->playerData->actionState = 0;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                speed = 3.0f;
                anim = 0x14E;
                actor->playerData->actionState = 3;
            }
            break;
        case 5:
            other = findActorById(0x6C);
            actor->unk81 = 1;
            if (other->unk2E4 == 0) {
                actor->fallStartY = actor->y_position;
                anim = 0x38;
                other->unk2E4 = 100;
            }
            if (other->unk2E4 >= 100) {
                if (other->matrices != NULL) {
                    mtx = &((D9YMtx *)other->matrices)[5];
                    actor->y_position = mtx->i[3][1] + 20;
                }
            }
            if (flags & 0x8000) {
                if (other->unk2E4 == 100) {
                    other->unk2E4 = 0x7A;
                    other->unk2E8 = 0x7A;
                    anim = 0x16;
                    actorPlaySound(0x38E, actor);
                }
            }
            break;
        case 6:
        case 8:
            if (flags & 0x4000) {
                if (arg2 <= 0.0f) {
                    speed = 2.0f;
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                    anim = 0x33;
                }
            }
            break;
        case 9:
            anim = 0x22D;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            break;
        case 10:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x19A;
                actor->unk83 = 0xFF;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 12:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x2E7;
                actor->unk83 = 0xFF;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 11:
            deltaX = actor->x_position - D_800997D4;
            deltaZ = actor->z_position - 100.0f;
            dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
            if (dist < 1000.0f) {
                f32 offsetX;
                f32 offsetZ;
                f32 offsetY;

                computeDirectionOffset(yawFromXZDelta(-deltaX, deltaZ, 0), 20.0f, 0.0f,
                                       &offsetX, &offsetZ, &offsetY);
                func_1505A250(offsetX, offsetZ, (1200.0f - dist) * D_800997D8,
                              &actor->unk16C, &actor->unk170);
            }
            break;
        default:
            break;
        }
        ((Game90840Player *)actor->playerData)->field_7B = 0;
    }
    if (((Game90840Player *)actor->playerData)->field_198 == 0 && anim == 0 && (flags & 0x4000) &&
        (((Game90840Player *)actor->playerData)->field_4E & 0xF) != 1 && arg2 <= 0.0f &&
        actor->disable_run != 0xFF) {
        if (actor->unk13C >= 100) {
            if (!(actor->unk25C & 0x20)) {
                anim = 0xD6;
                speed = D_800997DC;
                if (multiplayerActive) {
                    anim = 0x118;
                    speed = 1.0f;
                }
                if (currentLevel == 0x30) {
                    anim = 0x28D;
                }
                actor->unk83 = 0xFF;
                actor->disable_run = 0xFF;
            }
        } else if ((((Game90840Player *)actor->playerData)->field_75 == 0 &&
                    ((Game90840Player *)actor->playerData)->field_7C == 0) ||
                   ((Game90840Player *)actor->playerData)->field_4E == 2) {
            if (currentLevel != 0x2D && currentLevel != 0x2B && currentLevel != 0x30 &&
                currentLevel != 0x34) {
                anim = 0x33;
                if (((Game90840Player *)actor->playerData)->field_8 != 0) {
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                    speed = D_800997E0;
                } else {
                    actor->unk83 = 0xFF;
                    if (!multiplayerActive) {
                        anim = 0x1DC;
                    } else if (unlockFlags & 0x400) {
                        anim = 0x355;
                    } else if (unlockFlags & 0x800) {
                        anim = 0x1DC;
                    } else {
                        anim = 0x354;
                    }
                    speed = D_800997E4;
                    if (((Game90840Player *)actor->playerData)->field_84 == 0 &&
                        ((Game90840Player *)actor->playerData)->field_4E == 0) {
                        actor->disable_run = 0xFF;
                        actor->y_velocity = -4.0f;
                        actor->movingAngle = ((Game90840Player *)actor->playerData)->field_4C;
                        speed = 1.0;
                        anim = 0x46;
                    }
                    actor->unk80 = 1;
                    startFrame = 0.0f;
                }
            }
        }
    }
    if (anim != 0 && anim != 0x3E7 && arg3 == 0) {
        actorStartAnimation(actor, anim & 0xFFFF, speed, startFrame, 0.0f, 0.0f, 0);
    }
}

void func_150649A0(u32 srcIndex, u32 destIndex) {
    struct197 *dest = actors[destIndex].unk2D0;
    struct197 *source = actors[srcIndex].unk2D0;

    if ((dest != 0) && (source != 0)) {
        f32 limit = dest->unk18;

        dest->unk8 = source->unk8;
        if (limit <= dest->unk8) {
            dest->unk8 = limit - 1.0f;
        }
    }
}

void func_15064A14(struct127 *actor) {
    struct127 *parent;
    s32 animation;
    Game90840Player *player;

    parent = &actors[actor->linkedActorSlot - 1];
    animation = 0xF;

    if (parent->id == 0xC) {
        animation = 0x5A;
        if (parent->animationIndex.uh == 0xC) {
            animation = 0x5B;
        } else if (parent->animationIndex.uh == 0xD) {
            animation = 0x5C;
        }
    } else if (parent->id == MODEL_FANGY) {
        animation = 0x8C;
        if (parent->animationIndex.uh == 0xB) {
            animation = 0xA2;
        } else if (parent->animationIndex.uh == 0xD) {
            animation = 0xA3;
        }
    } else if (parent->id == MODEL_BUGGER_LUGS) {
        animation = 0x169;
    } else if (parent->id == 0x8A) {
        s32 active;

        player = (Game90840Player *)actor->playerData;
        if (player != 0 && player->field_1B2 != 0) {
            active = 1;
        } else {
            active = 0;
        }
        if (parent->unk232 == 4) {
            if (active != 0) {
                animation = 0x350;
            } else {
                animation = 0x1A4;
            }
        } else {
            if (active != 0) {
                animation = 0x34F;
            } else {
                animation = 0x1A1;
            }
        }
    }
    actorStartAnimation(actor, animation & 0xFFFF, 1.0f, 6.0f,
                   0.0f, 0.0f, 0);
    func_150649A0(actor->linkedActorSlot - 1, currentActorIndex);
}
s32 func_1504C078(void);
s32 func_1504C0B8(void);
void func_1506E5FC(void);
extern u8 D_800B85A4[];

s32 func_15064B94(struct127 *actor, f32 velocity, f32 arg2, s32 forcedAnim, f32 arg4) {
    s32 anim;
    f32 blend;
    f32 speed;
    Game90840Player *player;

    anim = 0;
    blend = 4.0f;
    player = (Game90840Player *)actor->playerData;
    speed = 1.0f;
    if (player->field_46 > 0) {
        anim = 0x4C;
        speed = velocity / 24.0f;
    } else if (player->field_4E == 2) {
        anim = 5;
        if (player->field_50 > 0) {
            anim = 0x54;
        }
        blend = 2.0f;
    } else if (actor->unk13C >= 100) {
        if (actor->xz_velocity < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            switch (D_800B85A4[currentActor->unk13C * 0x32C]) {
            case 0x8C:
                actor->unkAA = 0x5A;
                anim = 0x1A6;
                speed = velocity / 6.0f + 0.4f;
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x1A7;
                    speed = velocity / 26.0f + 0.5f;
                }
                break;
            case 0x57:
                actor->unkAA = 0x5A;
                anim = 0x116;
                speed = velocity / 6.0f + 0.4f;
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x117;
                    speed = velocity / 26.0f + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x1B1;
                    speed = velocity / 22.0f + 0.4f;
                } else {
                    anim = 0x1B0;
                    speed = velocity * 0.0625f + 0.6f;
                }
                break;
            case 0x13:
                anim = 0x14C;
                speed = velocity / 6.0f;
                break;
            case 0x89:
                anim = 0x1FB;
                speed = velocity / 6.0f;
                break;
            default:
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x2E4;
                    speed = velocity * 0.0625f + 0.5f;
                } else {
                    anim = 0xD7;
                    speed = velocity / 6.0f + 0.4f;
                }
                break;
            }
        }
    } else if (forcedAnim != 0 && player->playerMode == 0) {
        anim = forcedAnim;
        speed = velocity / 15.0f + 0.6f;
    } else if (2.6f < actor->moveSpeed && (player->field_32 & 1)) {
        actor->unkAA = 0x28;
        blend = 5.0f;
        speed = actor->moveSpeed / 15.0f + 0.5f;
        anim = func_1504C0B8();
    } else if (player->playerMode == 0x16) {
        if (actor->moveSpeed >= 1.0f) {
            anim = player->field_1B2 != 0 ? 0x2C6 : 0xE8;
            actor->unkAA = 0x1E;
            speed = velocity * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 9) {
        if (actor->moveSpeed >= 1.0f) {
            if (multiplayerActive == 0) {
                actor->unkAA = 0x37;
            }
            anim = 0x7E;
            if (multiplayerActive == 0) {
                speed = velocity * 0.0625f + 0.6f;
            } else if (actor->moveSpeed >= 20.0f) {
                anim = 0x22C;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x38) {
        if (actor->moveSpeed >= 1.0f) {
            anim = 0x1E1;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x1E2;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x39) {
        if (actor->animationIndex.uh != 0x1EB) {
            if (actor->moveSpeed >= 1.0f) {
                anim = 0x1EC;
                if (actor->moveSpeed >= 20.0f) {
                    anim = 0x1ED;
                    speed = velocity / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (player->playerMode == 0x37) {
        if (actor->animationIndex.uh != 0x1F4) {
            if (actor->moveSpeed >= 1.0f) {
                anim = 0x1F5;
                if (actor->moveSpeed >= 20.0f) {
                    anim = 0x1F6;
                    speed = velocity / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (player->playerMode == 0x3B) {
        if (actor->animationIndex.uh != 0x222 && actor->animationIndex.uh != 0x236) {
            if (actor->moveSpeed >= 1.0f || player->field_23 > 0) {
                anim = 0x223;
                actor->unkAA = 0x37;
                if (actor->moveSpeed >= 20.0f) {
                    anim = 0x224;
                    speed = velocity / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (player->playerMode == 0x12 || player->playerMode == 0x18 || player->playerMode == 0x41) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0xEC;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0xF8;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x24) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0x158;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x159;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x22) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0x15B;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x15C;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x21) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x6E;
            anim = 0x123;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 15.0f) {
                anim = 0x124;
                speed = velocity / 27.0f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x26) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0x178;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x179;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x3A) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0x1FB;
            speed = velocity * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x25) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0xD7;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x2D || player->playerMode == 0x2E) {
        if (actor->moveSpeed >= 1.0f) {
            anim = 0x1B0;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x1B1;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x23) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0x161;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                anim = 0x162;
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x15) {
        if (actor->moveSpeed >= 1.0f) {
            actor->unkAA = 0x50;
            anim = 0xED;
            speed = velocity * 0.0625f + 0.6f;
            if (actor->moveSpeed >= 20.0f) {
                speed = velocity / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->playerMode == 0x19 || player->playerMode == 0x40) {
        if (actor->xz_velocity >= 1.0f) {
            anim = 0x112;
            blend = 8.0f;
            speed = velocity * 0.125f + 0.3f;
            if (actor->xz_velocity >= 18.0f) {
                anim = 0x111;
                speed = velocity / 20.0f + 0.3f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (player->field_1A != 0 && arg2 > 1.0f) {
        anim = 0x6D;
        speed = velocity / 6.5f + 0.3f;
        actor->unkAA = 0x28;
        blend = 8.0f;
    } else if (player->field_8 > 0) {
        if (arg2 < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            anim = player->field_E;
            speed = velocity / 6.0f + 0.3f;
            blend = 16.0f;
        }
    } else if (player->field_17 != 0) {
        blend = 5.0f;
        if (currentControllerPad->button & 0x2000) {
            if (actor->animationIndex.uh != 0x283) {
                actor->xz_velocity *= 0.2f;
                commandArg = 0xFF010604;
                func_1506E5FC();
                speed = 1.0f;
            }
            anim = 0x283;
            actor->disable_run = 3;
            actor->disable_jump = 3;
        } else {
            if (actor->animationIndex.uh == 0x283) {
                commandArg = 0xFF010604;
                func_1506E5FC();
            }
            if (actor->moveSpeed >= 1.0f && actor->disable_run == 0) {
                actor->unkAA = 0x2D;
                speed = actor->xz_velocity / 9.0f;
                anim = 0x4E;
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        }
    } else if ((player->field_32 & 2) && actor->moveSpeed >= 1.0f) {
        player->field_3C = 0x1C;
        actor->unkAA = 0xF;
        speed = arg4 / 5.0f + 0.3f;
        blend = 8.0f;
        anim = 0x64;
        if (randomU32() % 1000 >= 988) {
            anim = (randomU32() & 1) + 0x65;
            speed = 0.65f;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
        }
    }
    if (anim != 0 && anim != 999) {
        actorStartAnimation(actor, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
    }
    return anim;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_90840/func_15065A5C.s")

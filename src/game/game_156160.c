#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_156160.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - cameraProcessCommands
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game156160State {
    u8 pad0[0x23D];
    u8 field_23D;
} Game156160State;

typedef struct Game156160Record {
    u8 pad0[2];
    s16 field_2;
    f32 field_4;
    f32 field_8;
    u8 padC[0x18];
} Game156160Record;

extern s16 D_80089550;
extern Game156160Record D_800DC028[];

typedef struct D11DCameraShot {
    /* 0x00 */ u32 mode;
    /* 0x04 */ s32 viewIndex;
    /* 0x08 */ f32 fovOffset;
    /* 0x0C */ f32 heading;
    /* 0x10 */ s32 transition;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
    /* 0x20 */ f32 angle0;
    /* 0x24 */ f32 angle1;
    /* 0x28 */ f32 angle2;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
} D11DCameraShot;

typedef struct D11DCameraPath {
    /* 0x00 */ s16 unk0[6];
    /* 0x0C */ u8 padC[0xB];
    /* 0x17 */ u8 unk17;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
} D11DCameraPath;

typedef struct D11DCameraCommand {
    /* 0x00 */ s32 type;
    /* 0x04 */ union {
        s32 index;
        f32 *value;
        D11DCameraShot *shot;
        D11DCameraPath *path;
    } arg;
} D11DCameraCommand;

typedef struct D11DCamera {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ s32 flags;
    /* 0x030 */ u8 pad30[0x16C];
    /* 0x19C */ f32 fovOffsetX;
    /* 0x1A0 */ f32 fovOffsetY;
    /* 0x1A4 */ f32 fovOffsetTargetX;
    /* 0x1A8 */ f32 fovOffsetTargetY;
    /* 0x1AC */ u8 pad1AC[0x90];
    /* 0x23C */ u8 snapToTarget;
    /* 0x23D */ u8 playerIndex;
    /* 0x23E */ u8 mode;
    /* 0x23F */ u8 pad23F[0x65];
    /* 0x2A4 */ Vec3f follow;
    /* 0x2B0 */ u8 pad2B0[0xC];
    /* 0x2BC */ Vec3f lookAt;
    /* 0x2C8 */ Vec3f unk2C8;
    /* 0x2D4 */ u8 pad2D4[0xC];
    /* 0x2E0 */ Vec3f unk2E0;
    /* 0x2EC */ Vec3f unk2EC;
    /* 0x2F8 */ Vec3f position;
    /* 0x304 */ Vec3f unk304;
    /* 0x310 */ u8 pad310[0x50];
    /* 0x360 */ f32 unk360;
    /* 0x364 */ f32 unk364;
    /* 0x368 */ s16 unk368;
    /* 0x36A */ u16 pressedButtons;
    /* 0x36C */ u16 *controllerInput;
    /* 0x370 */ u8 pad370[0xC];
    /* 0x37C */ f32 headingDegrees;
    /* 0x380 */ f32 viewYawDegrees;
    /* 0x384 */ u8 pad384[8];
    /* 0x38C */ f32 unk38C;
    /* 0x390 */ u8 pad390[0xC];
    /* 0x39C */ f32 headingRadians;
    /* 0x3A0 */ f32 viewYawRadians;
    /* 0x3A4 */ f32 unk3A4;
    /* 0x3A8 */ f32 unk3A8;
    /* 0x3AC */ u8 pad3AC[0x24];
    /* 0x3D0 */ struct127 *targetActor;
    /* 0x3D4 */ struct126 *playerData;
    /* 0x3D8 */ u8 pad3D8[0x210];
    /* 0x5E8 */ f32 unk5E8;
    /* 0x5EC */ f32 unk5EC;
    /* 0x5F0 */ s32 unk5F0;
    /* 0x5F4 */ u8 pad5F4[4];
    /* 0x5F8 */ s16 unk5F8;
    /* 0x5FA */ u8 pad5FA[2];
    /* 0x5FC */ u16 unk5FC;
    /* 0x5FE */ u8 pad5FE[0x42];
    /* 0x640 */ s32 unk640;
    /* 0x644 */ s32 unk644;
    /* 0x648 */ s32 unk648;
    /* 0x64C */ u8 pad64C[0x24];
    /* 0x670 */ f32 followRate;
    /* 0x674 */ f32 followRateTarget;
    /* 0x678 */ f32 unk678;
    /* 0x67C */ u8 pad67C[0x50];
    /* 0x6CC */ s16 unk6CC;
    /* 0x6CE */ u8 pad6CE[0x2E];
    /* 0x6FC */ s32 unk6FC;
    /* 0x700 */ s16 unk700;
    /* 0x702 */ u8 pad702[2];
    /* 0x704 */ s32 unk704;
    /* 0x708 */ u8 pad708[4];
    /* 0x70C */ s16 unk70C[6];
    /* 0x718 */ s32 unk718;
    /* 0x71C */ s32 unk71C;
    /* 0x720 */ f32 unk720;
    /* 0x724 */ f32 unk724;
    /* 0x728 */ f32 unk728;
    /* 0x72C */ f32 unk72C;
    /* 0x730 */ u8 pad730[4];
    /* 0x734 */ s32 unk734;
    /* 0x738 */ s32 unk738;
    /* 0x73C */ s16 unk73C;
    /* 0x73E */ u8 pad73E[0x36];
    /* 0x774 */ f32 unk774;
    /* 0x778 */ u8 pad778[0x7C];
    /* 0x7F4 */ u16 transitionPhase;
    /* 0x7F6 */ u8 pad7F6[0x2A];
    /* 0x820 */ f32 unk820;
    /* 0x824 */ u8 pad824[0x10];
    /* 0x834 */ u16 unk834;
    /* 0x836 */ u8 pad836[0x16];
    /* 0x84C */ u8 unk84C;
    /* 0x84D */ u8 pad84D[0xA0];
    /* 0x8ED */ u8 unk8ED;
} D11DCamera;

extern struct108 *cameras;
extern u8 *D_800DC010;
extern s32 scenePointTable;
extern s32 D_80089520, D_80089524[], D_80089534[];
extern Vec3f D_80089544;
extern f32 D_800D2DB0;
extern u8 cutsceneState;
extern void *D_800C367C;
extern void *D_800C3678;
extern u8 D_800DBFF4;
extern f32 cutsceneFovOffset;
extern u8 cutsceneWasSkipped;
extern s32 frameTicks;
extern u8 gamePaused;
extern u16 playerButtonsPressed[];
extern void **playerPadTable;
extern u8 actors[];
s32 cameraCommandQueueIsEmpty(void *);
void *cameraDequeueCommand(u8 *);
void cameraQueueCommand(void *, s32, s32);
s32 commandDispatchResult(s32, s32, s32, ...);
void func_15127EB8(struct108 *);
void func_1512D6F0(void *);
void sightDestroyForCamera(void *);
void sightCreateForCameraMode(u8 *, s32);
void func_1512E8E0(void *);
void func_15126138(struct108 *);
void scenePointsUpdate(s32);
void scenePointActorUpdate(void *);
void func_151287E0(void *, f32 *, f32 *);
void func_151283B8(void *);
void func_15127FEC(void *, void *, void *);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 angleDeltaDegrees(f32, f32);
void viewSetFov(s32, f32, f32, f32, f32);
void viewTintLightDirectionUpdate(s32);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(u8 *);

void cameraProcessCommands(D11DCamera *camera) {
    D11DCameraCommand *command;

    camera->unk6CC = 0;
    if (camera->unk734 != 0 && cameraCommandQueueIsEmpty(camera)) {
        if (commandDispatchResult(1, camera->unk734, 6, 0x9000) && camera->unk738 != 0) {
            cameraQueueCommand(camera, 1, (camera->unk734 & 0xFFF) * 0x34 + scenePointTable);
            camera->unk700 = camera->unk734 & 0xFFF;
        } else {
            camera->unk734 = 0;
            camera->unk738 = 0;
        }
    }
    if (cameraCommandQueueIsEmpty(camera)) {
        if (camera->flags & 1) {
            cameraPopState(camera, 0xC);
        }
        return;
    }
    while (!cameraCommandQueueIsEmpty(camera)) {
        command = cameraDequeueCommand((u8 *)camera);
        switch (command->type) {
            case 5:
                camera->mode = camera->playerData->playerMode;
                if (camera->mode == 0) {
                    cameraPopState(camera, 1);
                    camera->playerData->unk198 = 0;
                    camera->playerData->aimMode = 0;
                    camera->unk5F8 = 1;
                    camera->unk5FC = 2;
                    camera->playerData->unk198 = 0;
                    camera->unk73C = 0;
                    func_15127EB8((struct108 *)camera);
                    D_80089524[camera->playerIndex] = 0;
                    D_80089534[camera->playerIndex] = 0;
                } else {
                    D_80089524[camera->playerIndex] = camera->playerData->aimMode;
                    D_80089534[camera->playerIndex] = camera->playerData->unk198;
                }
                func_1512D6F0(camera);
                if (camera->unk84C != 0) {
                    sightDestroyForCamera(camera);
                    camera->unk84C = 0;
                }
                ((struct108 *)D_800DC010)[command->arg.index] = cameras[camera->playerIndex];
                cameraPushState(camera, 0x40000, 0, 0, 0xA);
                camera->unk5F0 |= 4;
                camera->unk3A4 = -1.0f;
                break;
            case 6: {
                f32 heading;

                camera->mode = camera->playerData->playerMode;
                if (D_80089520 != 0) {
                    D_80089520--;
                } else if (camera->flags == 0x40000) {
                    heading = camera->unk3A4;
                    if (D_800D2DB0 != 999.0f) {
                        heading = D_800D2DB0;
                        D_800D2DB0 = 999.0f;
                    }
                    cameraPopState(camera, 0xA);
                    if (cutsceneWasSkipped) {
                        camera->unk820 = 999.0f;
                        camera->unk834 = 0;
                        camera->transitionPhase = 0;
                    }
                    if (camera->unk834 == 0) {
                        cameras[camera->playerIndex] = ((struct108 *)D_800DC010)[command->arg.index];
                        camera->controllerInput = playerPadTable[camera->playerIndex];
                        camera->pressedButtons = playerButtonsPressed[camera->playerIndex];
                        camera->mode = camera->playerData->playerMode;
                        camera->snapToTarget = 1;
                        func_1512E8E0(camera);
                        if (D_80089534[camera->playerIndex] != 0) {
                            camera->pressedButtons |= 0x10;
                            *camera->controllerInput |= 0x10;
                            heading = camera->unk774;
                        } else if (D_80089524[camera->playerIndex] != 0) {
                            if ((camera->mode == 0xC && camera->targetActor->animationIndex.uh != 0x76) ||
                                camera->mode == 0x1B || (*camera->controllerInput & 0x10)) {
                                camera->pressedButtons |= 0x10;
                                *camera->controllerInput |= 0x10;
                                camera->playerData->aimMode = D_80089524[camera->playerIndex];
                                sightCreateForCameraMode((u8 *)camera, camera->mode);
                                heading = camera->unk774;
                            } else {
                                camera->playerData->unk198 = 0;
                                camera->unk73C = 0;
                                D_80089524[camera->playerIndex] = 0;
                                D_80089534[camera->playerIndex] = 0;
                                func_15127EB8((struct108 *)camera);
                            }
                        } else {
                            camera->playerData->unk198 = 0;
                            camera->unk73C = 0;
                            func_15127EB8((struct108 *)camera);
                        }
                        func_15126138((struct108 *)camera);
                        if (camera->unk5F0 & 2) {
                            heading = camera->targetActor->yawDegrees - 180.0f;
                        }
                        camera->headingDegrees = heading;
                        camera->headingRadians = heading * 0.017453292f;
                        camera->unk2E0 = camera->lookAt;
                        camera->unk2EC = camera->position;
                        camera->unk2C8 = camera->lookAt;
                        camera->unk304 = camera->position;
                        scenePointsUpdate(frameTicks);
                        scenePointActorUpdate(&actors[camera->playerIndex * 0x32C]);
                        func_1512E8E0(camera);
                        func_151287E0(camera, NULL, NULL);
                        func_151283B8(camera);
                        func_15126138((struct108 *)camera);
                        camera->unk5F0 |= 4;
                        camera->followRate = 0.0f;
                        camera->unk678 = 0.0f;
                        camera->unk8ED = 1;
                        camera->snapToTarget = 1;
                        camera->followRateTarget = 1.0f;
                    } else {
                        camera->controllerInput = playerPadTable[camera->playerIndex];
                        camera->pressedButtons = playerButtonsPressed[camera->playerIndex];
                        func_15127FEC(camera, D_800C367C, D_800C3678);
                        camera->snapToTarget = 0;
                    }
                }
            } break;
            case 8: {
                D11DCameraShot *shot = command->arg.shot;

                camera->unk3A4 = shot->heading;
            } break;
            case 9:
                camera->unk364 = *command->arg.value;
                break;
            case 10: {
                D11DCameraShot *shot = command->arg.shot;

                camera->unk834 = shot->transition;
                if (shot->heading == 999.0f) {
                    camera->unk820 = camera->targetActor->yawDegrees - 180.0f;
                } else {
                    camera->unk820 = shot->heading;
                }
            } break;
            case 7: {
                D11DCameraShot *shot = command->arg.shot;
                f32 surface;
                Vec3f offset;
                f32 angle;
                f32 blend;

                camera->position.x = shot->x;
                camera->position.y = shot->y;
                camera->position.z = shot->z;
                switch (shot->mode) {
                case 0:
                case 2:
                    camera->follow.x = shot->angle0;
                    camera->follow.y = shot->angle1;
                    camera->follow.z = shot->angle2;
                    camera->fovOffsetX = shot->unk30;
                    camera->fovOffsetY = shot->unk34;
                    camera->fovOffsetTargetX = shot->unk30;
                    camera->fovOffsetTargetY = shot->unk34;
                    camera->lookAt = camera->follow;
                    camera->unk5EC = shot->unk2C;
                    camera->unk3A8 = 0.0f;
                    camera->unk5E8 = 0.0f;
                    camera->unk38C = 0.0f;
                    break;
                default:
                    offset = D_80089544;
                    while (shot->angle0 > 180.0f) {
                        shot->angle0 -= 360.0f;
                    }
                    while (shot->angle1 > 180.0f) {
                        shot->angle1 -= 360.0f;
                    }
                    while (shot->angle2 > 180.0f) {
                        shot->angle2 -= 360.0f;
                    }
                    camera->unk5EC = shot->angle0;
                    angle = shot->angle1 * 0.017453292f;
                    offset.y = func_15047D60(angle) * -offset.z;
                    offset.z = func_15047C00(angle) * offset.z;
                    if (D_800DBFF4) {
                        camera->headingDegrees = shot->angle2;
                        camera->viewYawDegrees = shot->angle2;
                        camera->headingRadians = camera->headingDegrees * 0.017453292f;
                        camera->viewYawRadians = camera->viewYawDegrees * 0.017453292f;
                    } else {
                    } // FAKE: empty else gives uopt PRE a block on the skip edge for the headingDegrees reload (f12 at the join)
                    angle = camera->headingDegrees;
                    blend = 1.0f;
                    angle += angleDeltaDegrees(camera->headingDegrees, shot->angle2) * blend;
                    angle *= 0.017453292f;
                    offset.x = func_15047D60(angle) * offset.z;
                    offset.z = func_15047C00(angle) * offset.z;
                    offset.x += shot->x;
                    offset.y += shot->y;
                    offset.z += shot->z;
                    camera->fovOffsetX = shot->unk2C;
                    camera->fovOffsetY = shot->unk30;
                    camera->fovOffsetTargetX = shot->unk2C;
                    camera->fovOffsetTargetY = shot->unk30;
                    camera->follow.x = offset.x;
                    camera->follow.y = offset.y;
                    camera->follow.z = offset.z;
                    camera->lookAt = camera->follow;
                    camera->unk3A8 = 0.0f;
                    camera->unk5E8 = 0.0f;
                    camera->unk38C = 0.0f;
                    break;
                }
                if ((&cutsceneState)[shot->viewIndex] == 1) {
                    cutsceneFovOffset = shot->fovOffset;
                    viewSetFov(camera->playerIndex, camera->fovOffsetX, camera->fovOffsetY, 1.0f, 0.0f);
                }
                if (D_800DBFF4) {
                    viewTintLightDirectionUpdate(0);
                }
                if (!gamePaused) {
                    func_1510E7A4((s32)&camera->unk644, (s32)&camera->unk648, (s32)&surface, (s32)&camera->unk360,
                                  (s32)&camera->unk640, 0, camera->position.x, camera->position.y,
                                  camera->position.z, camera->position.y, 0, 0, -10000.0f, camera->position.y);
                    func_151236D0((u8 *)camera);
                }
            } break;
            case 1:
                camera->unk6FC = command->arg.path->unk17;
                camera->unk718 = command->arg.path->unk18;
                camera->unk71C = command->arg.path->unk1C;
                camera->unk704 = command->arg.path->unk20;
                camera->unk70C[0] = command->arg.path->unk0[0];
                camera->unk70C[1] = command->arg.path->unk0[1];
                camera->unk70C[2] = command->arg.path->unk0[2];
                camera->unk70C[3] = command->arg.path->unk0[3];
                camera->unk70C[4] = command->arg.path->unk0[4];
                camera->unk70C[5] = command->arg.path->unk0[5];
                camera->unk720 = command->arg.path->unk28;
                camera->unk724 = command->arg.path->unk24;
                camera->unk728 = command->arg.path->unk30;
                camera->unk72C = command->arg.path->unk2C;
                camera->unk6CC = 1;
                break;
        }
    }
}

void func_151298C0(Game156160State *arg0, s32 arg1) {
    if (D_80089550 != 0) {
        D_800DC028[arg0->field_23D].field_2 = 0;
        D_800DC028[arg0->field_23D].field_4 = -1.0f;
        D_800DC028[arg0->field_23D].field_8 = 0.011111111f;
    }
}
void vec3Scale(void *, f32, void *);
void vec3Unit(void *, void *);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1512C150(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15129934(u8 *actor) {
    f32 x;
    f32 direction[3];
    f32 z;
    f32 y;
    f32 distance;
    f32 surface;
    f32 dx;
    f32 dy;
    f32 dz;

    if (D_80089550 != 0 && *(s16 *)(actor + 0x73C) == 0) {
        *(f32 *)(actor + 0x27C) = *(f32 *)(actor + 0x288);
        *(f32 *)(actor + 0x280) = *(f32 *)(actor + 0x28C);
        *(f32 *)(actor + 0x284) = *(f32 *)(actor + 0x290);
        vec3Delta(actor + 0x27C, actor + 0x2BC, direction);
        vec3Unit(direction, direction);
        dx = *(f32 *)(actor + 0x2BC) - *(f32 *)(actor + 0x27C);
        dy = *(f32 *)(actor + 0x2C0) - *(f32 *)(actor + 0x280);
        dz = *(f32 *)(actor + 0x2C4) - *(f32 *)(actor + 0x284);
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        distance -= *(f32 *)(actor + 0x278);
        if (distance < 0.0f) distance = 0.0f;
        vec3Scale(direction, distance, direction);
        x = direction[0] + *(f32 *)(actor + 0x27C);
        if (*(s32 *)(actor + 0x704) & 0xF) y = *(f32 *)(actor + 0x280);
        else y = direction[1] * 1.2f + *(f32 *)(actor + 0x280);
        z = direction[2] + *(f32 *)(actor + 0x284);
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2F8) = x;
            *(f32 *)(actor + 0x304) = x;
            *(f32 *)(actor + 0x3C0) = 0;
        } else {
            springApproach((f32 *)(actor + 0x2F8), x, (f32 *)(actor + 0x3C0),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2FC) = y;
            *(f32 *)(actor + 0x308) = y;
            *(f32 *)(actor + 0x3C4) = 0;
        } else {
            springApproach((f32 *)(actor + 0x2FC), y, (f32 *)(actor + 0x3C4),
                         1.0f, 2.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x300) = z;
            *(f32 *)(actor + 0x30C) = z;
            *(f32 *)(actor + 0x3C8) = 0;
        } else {
            springApproach((f32 *)(actor + 0x300), z, (f32 *)(actor + 0x3C8),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        func_1512C150(actor);
        if (actor[0x23C] != 0 || (*(u32 *)(actor + 0x84) & 0x400000U) != 0 ||
            func_150A3FC4(*(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x300),
                         *(s32 *)(actor + 0x644), actor + 0x648, (f32 *)(actor + 0x35C)) == 0) {
            func_1510E7A4(0, 0, (s32)&surface, (s32)(actor + 0x360), (s32)(actor + 0x640), 0,
                         *(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x2FC), *(f32 *)(actor + 0x300), *(f32 *)(actor + 0x2FC),
                         0, 0, -10000.0f, *(f32 *)(actor + 0x2FC));
            if (*(f32 *)(actor + 0x364) != -10000.0f) *(f32 *)(actor + 0x360) = *(f32 *)(actor + 0x364);
            func_151236D0(actor);
        }
        *(f32 *)(actor + 0x974) = 1.0f;
        *(f32 *)(actor + 0x964) = 1.0f;
        *(f32 *)(actor + 0x97C) = 1.0f;
        *(f32 *)(actor + 0x96C) = 1.0f;
        *(f32 *)(actor + 0x978) = 2.0f;
        *(f32 *)(actor + 0x968) = 2.0f;
        *(f32 *)(actor + 0x980) = 2.0f;
        *(f32 *)(actor + 0x970) = 2.0f;
    }
}

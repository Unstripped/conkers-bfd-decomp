#include "types.h"
#include "game_functions.h"

enum CameraQuery {
    CAMERA_QUERY_MOVE_STATE = 29,
    CAMERA_QUERY_POSE_DISTANCE = 32,
    CAMERA_QUERY_ACTOR_SIDE = 33
};

enum CameraCommand {
    CAMERA_CMD_SET_POSITION = 2,
    CAMERA_CMD_SET_FOCUS = 3,
    CAMERA_CMD_PUSH_STATE = 4,
    CAMERA_CMD_POP_STATE = 5,
    CAMERA_CMD_UPDATE_FLAGS = 6,
    CAMERA_CMD_FIXED_VIEW_START = 10,
    CAMERA_CMD_FIXED_VIEW_END = 11,
    CAMERA_CMD_START_MOVE = 12,
    CAMERA_CMD_NOP = 13,
    CAMERA_CMD_SET_FOCUS_AND_POSITION = 14,
    CAMERA_CMD_SET_FOCUS_ACTOR = 19,
    CAMERA_CMD_SET_FOV_OFFSET = 20,
    CAMERA_CMD_SET_POSE = 21,
    CAMERA_CMD_SNAP_TO_TARGET = 22
};

/*
 * Reviewed source unit: src/game/game_C3E20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_command_controller.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15096A68
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100226F0(void *arg0, s32 arg1);
extern u8 cameraMoveCommands;
extern s32 scriptedCameraActive;

void cameraMoveCommandsReset(void) {
    func_100226F0(&cameraMoveCommands, 0x6C);
    scriptedCameraActive = 0;
}

s32 cameraMoveSlotsBusy(s32 arg0) {
    struct Entry {
        u8 flag;
        u8 rest[0x23];
    };
    s32 i;

    for (i = 0; i < arg0; i++) {
        if (((struct Entry *)&cameraMoveCommands)[i].flag != 0) {
            return 1;
        }
    }
    return 0;
}
typedef struct GameC3E20Command {
    u8 state, actor, pose, unknown3;
    s16 timer;
    u8 unknown6[6];
    s32 flags;
    f32 duration;
    u8 unknown14[0xC];
    f32 finalSpeed;
} GameC3E20Command;

typedef struct GameC3E20Pose {
    s16 x, y, z;
    u8 unknown6[6];
    f32 valueC, value10, value14;
} GameC3E20Pose;

typedef struct GameC3E20Child {
    u8 unknown0[7];
    u8 mode;
    u8 unknown8[0x1C2];
    u8 active;
    u8 unknown1CB[0x91];
    s32 flags;
} GameC3E20Child;

typedef struct GameC3E20Actor {
    u8 unknown0[0x2C0];
    f32 value;
    u8 unknown2C4[0xE0];
    f32 speed;
    u8 unknown3A8[0x28];
    GameC3E20Child *child;
} GameC3E20Actor;

typedef struct GameC3E20Packet {
    s32 enabled, state;
    f32 time;
    u8 unknownC[8];
    f32 x, y, z;
    f32 value20, value24, value28;
} GameC3E20Packet;

void cameraQueueCommand(void *, s32, s32);
extern u8 *cameras;
extern s32 cameraPoses;
extern s32 D_800D2E30[];
extern u8 frameSteps;
extern u8 D_800DBFF4[];
extern f32 D_800D2DB8;
extern GameC3E20Packet D_800C3600;

s32 func_15096A68(s32 arg0) {
    GameC3E20Pose *pose;

    switch (((GameC3E20Command *)&cameraMoveCommands)[arg0].state) {
    case 1: {
        GameC3E20Packet *packet = &D_800C3600;
        GameC3E20Actor *actor;

        actor = (GameC3E20Actor *)(cameras + ((GameC3E20Command *)&cameraMoveCommands)[arg0].actor * 0x9A0);
        pose = (GameC3E20Pose *)cameraPoses;
        pose = &pose[((GameC3E20Command *)&cameraMoveCommands)[arg0].pose & 0xFF]; // FAKE: redundant u8 mask burns one ugen ring temp (as1 deletes the andi)
        D_800D2DB8 = actor->value;
        scriptedCameraActive = 1;
        D_800DBFF4[((GameC3E20Command *)&cameraMoveCommands)[arg0].actor] = 3;
        packet->enabled = 1;
        packet->state = 0;
        packet->x = pose->x;
        packet->y = pose->y;
        packet->z = pose->z;
        packet->value20 = pose->value14;
        packet->value24 = pose->valueC;
        packet->value28 = pose->value10;
        packet->time = 0.0f;
        cameraQueueCommand(actor, 5, 0);
        cameraQueueCommand(actor, 7, (s32)packet);
        if (!(((GameC3E20Command *)&cameraMoveCommands)[arg0].flags & 1)) {
            actor->child->mode = 0;
            actor->child->flags |= 0x200;
        }
        D_800D2E30[arg0] = ((GameC3E20Command *)&cameraMoveCommands)[arg0].duration;
        ((GameC3E20Command *)&cameraMoveCommands)[arg0].state = 2;
    }
        break;
    case 2: {
        GameC3E20Actor *actor;

        actor = (GameC3E20Actor *)(cameras + ((GameC3E20Command *)&cameraMoveCommands)[arg0].actor * 0x9A0);
        ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer -= frameSteps;
        if (actor->child->active == 0) {
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer = 0;
        }
        if (((GameC3E20Command *)&cameraMoveCommands)[arg0].timer <= 0) {
            actor->speed = ((GameC3E20Command *)&cameraMoveCommands)[arg0].finalSpeed;
            if (!(((GameC3E20Command *)&cameraMoveCommands)[arg0].flags & 2)) {
                cameraQueueCommand(actor, 6, 0);
            }
            scriptedCameraActive = 0;
            if (!(((GameC3E20Command *)&cameraMoveCommands)[arg0].flags & 1)) {
                actor->child->flags &= ~0x200;
                actor->child->mode = 0xFF;
            }
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer = 0;
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].state = 0;
            actor->value = D_800D2DB8;
            return 0;
        }
        break;
    }
    }
    return 1;
}

s32 func_15096A68(s32);                             /* extern */
extern u8 cutsceneState;

void cameraMoveUpdateAll(void) {
    s32 i;

    if (cutsceneState != 1) {
        for (i = 0; i < 3; i++) {
            if ((&cameraMoveCommands)[i * 0x24] != 0 && func_15096A68(i) != 0) {
                return;
            }
        }
    }
}
extern s32 maxPlayerIndex;
extern s32 commandWordCount;
extern s8 D_800C365C;
extern s32 D_80089520;
extern f32 D_800D2DB0;
extern u8 actors[];
extern s32 D_800DC310[][26];
s32 findActorIndexBySpawnIndex(s32);
void func_151254F4(void *, s32);
void cameraSetFocusActor(void *, s32);
void func_1512A390(void *);
void func_1512D748(void *, s32, s32);

s32 cameraCommandHandler(s32 arg0, s32 arg1, s32 *arg2) {
    u8 *actor;

    actor = cameras + arg0 * 0x9A0;
    if (maxPlayerIndex < arg0) {
        return 0;
    }
    switch (arg1) {
    case CAMERA_CMD_START_MOVE:
        ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].finalSpeed = *(f32 *)(actor + 0x37C);
        ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].actor = arg0;
        ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].pose = arg2[3];
        ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].timer = arg2[4];
        ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].state = 1;
        if (commandWordCount >= 6) {
            ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].flags = arg2[5];
        } else {
            ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].flags = 0;
        }
        if (commandWordCount >= 7) {
            ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].duration = (f32)arg2[6] * (1.0f / 65536.0f);
        } else {
            ((GameC3E20Command *)&cameraMoveCommands)[arg2[2]].duration = 1.0f;
        }
        if (cameraMoveSlotsBusy(arg2[2]) == 0) {
            func_15096A68(arg2[2]);
        }
        break;
    case CAMERA_CMD_NOP:
        break;
    case CAMERA_CMD_PUSH_STATE:
        cameraPushState(actor, arg2[2], arg2[3], arg2[4], 0x11);
        return 1;
    case CAMERA_CMD_POP_STATE:
        cameraPopState(actor, 0x11);
        return 1;
    case CAMERA_CMD_UPDATE_FLAGS:
        if (arg2[2] != 0) {
            *(s32 *)(actor + 0x84) |= arg2[3];
        } else {
            *(s32 *)(actor + 0x84) &= ~arg2[3];
        }
        return 1;
    case 8:
        if ((*(u8 **)(actor + 0x3D4))[0x120] == 0) {
            *(f32 *)(actor + 0x374) = arg2[2];
            *(f32 *)(actor + 0x34C) = arg2[3];
            *(f32 *)(actor + 0x348) = arg2[3];
        }
        return 1;
    case 7:
        *(s16 *)(actor + 0x1E0) = arg2[2];
        *(s16 *)(actor + 0x1B4) = arg2[3];
        return 1;
    case 9:
        *(s32 *)(actor + 0x134) = arg2[2];
        return 1;
    case CAMERA_CMD_FIXED_VIEW_START: {
        GameC3E20Packet *packet = &D_800C3600;
        GameC3E20Pose *pose = (GameC3E20Pose *)cameraPoses;
        pose = &pose[arg2[2] & 0xFFF];
        scriptedCameraActive = 1;
        D_800DBFF4[arg0] = 3;
        packet->enabled = 1;
        packet->state = 0;
        packet->x = (f32)pose->x;
        packet->y = (f32)pose->y;
        packet->z = (f32)pose->z;
        packet->value20 = pose->value14;
        packet->value24 = pose->valueC;
        packet->value28 = pose->value10;
        packet->time = 0.0f;
        D_800C365C = 0;
        cameraQueueCommand(actor, 5, 0);
        cameraQueueCommand(actor, 7, (s32)packet);
        *(s32 *)(actors + 0x25C) |= 0x200;
    }
        break;
    case CAMERA_CMD_FIXED_VIEW_END:
        cameraQueueCommand(actor, 6, 0);
        scriptedCameraActive = 0;
        *(s32 *)(actors + 0x25C) &= ~0x200;
        break;
    case CAMERA_CMD_SET_FOCUS_AND_POSITION:
        *(f32 *)(actor + 0x2A4) = arg2[2];
        *(f32 *)(actor + 0x2A8) = arg2[3];
        *(f32 *)(actor + 0x2AC) = arg2[4];
        *(f32 *)(actor + 0x2BC) = arg2[2];
        *(f32 *)(actor + 0x2C0) = arg2[3];
        *(f32 *)(actor + 0x2C4) = arg2[4];
        *(f32 *)(actor + 0x2F8) = arg2[5];
        *(f32 *)(actor + 0x2FC) = arg2[6];
        *(f32 *)(actor + 0x300) = arg2[7];
        *(f32 *)(actor + 0x358) = *(f32 *)(actor + 0x2FC);
        func_1512A390(actor);
        break;
    case CAMERA_CMD_SET_POSITION:
        *(f32 *)(actor + 0x2F8) = arg2[2];
        *(f32 *)(actor + 0x2FC) = arg2[3];
        *(f32 *)(actor + 0x300) = arg2[4];
        *(f32 *)(actor + 0x358) = *(f32 *)(actor + 0x2FC);
        func_1512A390(actor);
        break;
    case CAMERA_CMD_SET_FOCUS:
        *(f32 *)(actor + 0x2A4) = arg2[2];
        *(f32 *)(actor + 0x2A8) = arg2[3];
        *(f32 *)(actor + 0x2AC) = arg2[4];
        break;
    case 15:
        *(f32 *)(actor + 0x198) = arg2[2];
        if (commandWordCount == 4) {
            *(f32 *)(actor + 0x194) = arg2[3];
        }
        break;
    case 16:
        *(f32 *)(actor + 0x190) = arg2[2];
        if (commandWordCount == 4) {
            *(f32 *)(actor + 0x18C) = arg2[3];
        }
        break;
    case 17:
        if (commandWordCount == 5 && arg2[4] != 0) {
            func_1512D748(actor, arg2[2], arg2[3]);
            return 1;
        }
        if (D_800DC310[arg0][0] == 5) {
            func_1512D748(actor, arg2[2], arg2[3]);
            return 1;
        }
        return 0;
    case 18:
        func_151254F4(actor, findActorIndexBySpawnIndex(arg2[2] & 0xFFF));
        break;
    case CAMERA_CMD_SET_FOCUS_ACTOR:
        cameraSetFocusActor(actor, findActorIndexBySpawnIndex(arg2[2] & 0xFFF));
        break;
    case CAMERA_CMD_SET_FOV_OFFSET:
        *(f32 *)(actor + 0x1A4) = (f32)arg2[2] * (1.0f / 65536.0f);
        *(f32 *)(actor + 0x1A8) = (f32)arg2[3] * (1.0f / 65536.0f);
        if (commandWordCount == 5 && arg2[4] != 0) {
            *(f32 *)(actor + 0x19C) = *(f32 *)(actor + 0x1A4);
            *(f32 *)(actor + 0x1A0) = *(f32 *)(actor + 0x1A8);
        }
        break;
    case CAMERA_CMD_SET_POSE: {
        GameC3E20Pose *pose = (GameC3E20Pose *)cameraPoses;
        pose = &pose[arg2[2] & 0xFFF];
        pose->x = arg2[3];
        pose->y = arg2[4];
        pose->z = arg2[5];
    }
        break;
    case CAMERA_CMD_SNAP_TO_TARGET:
        actor[0x23C] = 1;
        break;
    case 23:
        *(f32 *)(actor + 0x7C0) = (f32)arg2[2] * (1.0f / 65536.0f);
        break;
    case 24:
        if (commandWordCount == 5) {
            actor[0x78C] = 1;
            *(f32 *)(actor + 0x794) = arg2[2];
            *(f32 *)(actor + 0x790) = arg2[3];
            *(f32 *)(actor + 0x798) = arg2[4];
        } else {
            actor[0x78C] = 0;
        }
        break;
    case 25:
        *(f32 *)(actor + 0x3A4) = (f32)arg2[2] * (1.0f / 65536.0f);
        D_800D2DB0 = *(f32 *)(actor + 0x3A4);
        break;
    case 26:
        func_1512868C(actor);
        break;
    case 27:
        D_80089520 = arg2[2] - 1;
        break;
    default:
        return 0;
    }
    return 0;
}
typedef struct GameC3E20View {
    u8 pad0[0x2A4];
    f32 firstX;
    f32 firstY;
    f32 firstZ;
    u8 pad2B0[0x48];
    f32 secondX;
    f32 secondY;
    f32 secondZ;
    u8 pad304[0x78];
    f32 value37C;
    u8 pad380[0x10];
    f32 value390;
    u8 pad394[8];
    f32 angle;
} GameC3E20View;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 func_150AD900(f32 *, f32 *);
u8 *findActorBySpawnIndex(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 cameraQueryHandler(s32 arg0, s32 arg1, s32 *arg2) {
    GameC3E20View *view;
    s32 result;
    f32 direction[3];
    f32 offset[3];
    f32 angle;
    u8 *actor;
    f32 dx;
    f32 dz;
    GameC3E20Pose *pose;

    view = (GameC3E20View *)(cameras + arg0 * 0x9A0);
    if (maxPlayerIndex < arg0) {
        return 0;
    }
    switch (arg1) {
    case 31:
        return (s32)(view->value390 * 65536.0f);
    case 30:
        return (s32)(view->value37C * 65536.0f);
    case CAMERA_QUERY_MOVE_STATE:
        return (&cameraMoveCommands)[arg2[2] * 0x24];
    case CAMERA_QUERY_POSE_DISTANCE:
        pose = (GameC3E20Pose *)cameraPoses;
        pose = &pose[arg2[2] & 0xFFF];
        dx = view->secondX - pose->x;
        dz = view->secondZ - pose->z;
        return (s32)sqrtf(dx * dx + dz * dz);
    case CAMERA_QUERY_ACTOR_SIDE:
        actor = findActorBySpawnIndex(arg2[2] & 0xFFF);
        if (actor == 0) return -1;
        angle = view->angle + 1.5707964f;
        direction[0] = func_15047D60(angle);
        direction[1] = 0.0f;
        direction[2] = func_15047C00(angle);
        vec3Delta(&view->secondX, actor + 0x14, offset);
        offset[1] = 0.0f;
        if (func_150AD900(direction, offset) >= 0.0f) {
            result = -1;
        } else {
            result = 1;
        }
        return result;
    default:
        goto fail;
    }
fail:
    return 0;
}



void vec3Unit(void *, void *);
extern s32 D_800D2E30[];

void scriptedCameraPullBack(s32 arg0) {
    GameC3E20View *view;
    f32 direction[5];

    view = (GameC3E20View *)(cameras + arg0 * 0x9A0);
    if (scriptedCameraActive != 0) {
        vec3Delta(&view->firstX, &view->secondX, direction + 2);
        vec3Unit(direction + 2, direction + 2);
        view->firstX += direction[2] * -2.5f * (f32)D_800D2E30[arg0];
        view->firstY += direction[3] * -2.0f * (f32)D_800D2E30[arg0];
        view->firstZ += direction[4] * -2.5f * (f32)D_800D2E30[arg0];
        view->secondX += direction[2] * -2.5f * (f32)D_800D2E30[arg0];
        view->secondY += direction[3] * -2.0f * (f32)D_800D2E30[arg0];
        view->secondZ += direction[4] * -2.5f * (f32)D_800D2E30[arg0];
    }
}

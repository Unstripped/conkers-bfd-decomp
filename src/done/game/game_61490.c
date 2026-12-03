#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_61490.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

extern u8 actors[];

GameCommand *func_150341BC(GameCommand *, s32);
GameCommand *func_15034340(GameCommand *, s32);
GameCommand *func_150343B0(GameCommand *, s32);
GameCommand *func_15034420(GameCommand *, s32);
s16 *func_150344A0(s16 *, s32);
void *func_150BE438(void *, s32);
GameCommand *func_150B58F0(GameCommand *, s32);
GameCommand *func_150F1B48(GameCommand *, s32);
s32 func_1503DA3C(s32, s32);
s16 *func_15034860(GameCommand *, struct127 *, s32, s32);

void func_15033FE0(GameCommand *command, s32 actorIndex) {
    struct127 *actor;
    s32 first;
    GameCommand *cursor;

    actor = &((struct127 *)actors)[actorIndex];
    cursor = command;
    if (actor->matrices == 0) {
        command->opcode = 0x1000;
        return;
    }
    if (actor->interaction_state == 1) {
        cursor = func_150341BC(command, actorIndex);
    } else {
        switch (actor->id) {
        case MODEL_BIG_BIG_GUY:
            cursor = func_150D8590(command, actorIndex);
            break;
        case 0x28:
        case 0x77:
            cursor = (GameCommand *)func_150344A0(&command->opcode, actorIndex);
            break;
        case MODEL_HAYBOT:
            cursor = func_150B58F0(command, actorIndex);
            break;
        case MODEL_THE_EXPERIMENT:
            cursor = func_150F1B48(command, actorIndex);
            break;
        case 0x8A:
            cursor = func_15034420(command, actorIndex);
            break;
        case MODEL_BUGGER_LUGS:
            cursor = func_150BE438(command, actorIndex);
            break;
        case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
            cursor = func_15034340(command, actorIndex);
            break;
        case MODEL_TEDIZ:
        case MODEL_TEDIZ_VARIANT_1:
        case MODEL_TEDIZ_VARIANT_3:
        case 0x8D:
            cursor = func_150343B0(command, actorIndex);
            break;
        }
    }
    first = func_1503DA3C(actor->id, 0);
    *func_15034860(cursor, actor, first, func_1503DA3C(actor->id, 1)) = 0x1000;
}
extern f32 D_80097D14;
extern u8 currentActorIndex;

GameCommand *func_150341BC(GameCommand *command, s32 actorIndex) {
    struct127 *actor = &((struct127 *)actors)[actorIndex];
    struct126 *playerData = actor->playerData;

    if (playerData != 0 && !(actor->unk2F8 & 0x80)) {
        s16 scaled = *(f32 *)((u8 *)actor + 0x54) * D_80097D14;
        s32 kind = actor->animationIndex.uh;

        if (kind != 0x42 && kind != 0x14 && kind != 0x76) {
            s32 mode = (playerData->playerMode == 0xA) ? 0 : 4;

            command->opcode = mode + 6;
            command->value = scaled;
        } else {
            command->opcode = 0xA;
            command->value = scaled;
            command++;
            command->opcode = 4;
            command->value = -scaled;
        }
        command++;
    }
    if (actor->unk1D1 != 0) {
        command->opcode = 6;
        command++;
        command[-1].value = actor->unk1D1 * 0xC8;
    }
    if (((struct127 *)actors)[currentActorIndex].playerData != 0 &&
        ((struct127 *)actors)[currentActorIndex].playerData->steerAmount != 0) {
        command->opcode = 8;
        command++;
        command[-1].value = -((struct127 *)actors)[currentActorIndex].playerData->steerAmount;
    }
    return command;
}

GameCommand *func_15034340(GameCommand *command, s32 actorIndex) {
    struct127 *actor;

    actor = &((struct127 *)actors)[actorIndex];
    if (actor->unk1D1 != 0) {
        command->opcode = 6;
        command++;
        command[-1].value = actor->unk1D1 * 0xC8;
    }
    return command;
}
GameCommand *func_150343B0(GameCommand *command, s32 actorIndex) {
    struct127 *actor;

    actor = &((struct127 *)actors)[actorIndex];
    if (actor->unk1D1 != 0) {
        command->opcode = 6;
        command++;
        command[-1].value = actor->unk1D1 * 0xC8;
    }
    return command;
}
extern f32 D_80097D18;

GameCommand *func_15034420(GameCommand *command, s32 actorIndex) {
    s16 part;
    s16 value;

    value = ((struct127 *)actors)[actorIndex].unk2E4 * D_80097D18;
    part = value >> 4;
    value -= part;
    command[0].value = part;
    command[1].value = value;
    command[0].opcode = 0;
    command[1].opcode = 0x18;
    return command + 2;
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AD9B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_periodic_actor_resource_groups.md
 */

s32 dialogueExists(s32);
extern s8 dialogueMessageId;
extern void *dialogueScenePoint;
extern u8 dialogueSeenFlags[];
extern s32 scenePointTable;

void dialogueRequest(struct127 *actor, void *scenePoint, s32 slot, s32 messageId) {
    u8 *playerData;

    if ((actor != 0) && (actor->interaction_state != 0) && (actor->playerIndex != 0xFF)) {
        if ((messageId == 0x2B) || (messageId == 0x2C)) {
            dialogueMessageId = messageId;
            dialogueScenePoint = scenePoint;
            messageId = 0x2A;
        } else {
            if (dialogueExists(messageId) != 0) {
                dialogueMessageId = messageId;
                if (!(dialogueSeenFlags[messageId >> 3] & (1 << (messageId & 7)))) {
                    messageId = 0x1A;
                }
            }
        }
        if (slot == 0) {
            playerData = (u8 *)actor->playerData;
            if (!(playerData[0x74] & 0x80)) {
                playerData[0x74] = messageId;
            }
        } else {
            playerData = (u8 *)actor->playerData;
            if (!(playerData[0x75] & 0x80)) {
                playerData[0x75] = messageId;
                ((u8 *)actor->playerData)[0x7A] =
                    ((s32)scenePoint - scenePointTable) / 52;
            }
        }
    }
}
extern void * D_800CC5EC;

void func_15080620(s32 actorIndex, s32 slot, s32 messageId, s32 arg3) {
    if (messageId != 0) {
        messageId |= 0x80;
    }
    if (slot == 0) {
        *(s8 *)((u8 *)*(u8 **)((u8 *)&D_800CC5EC + (actorIndex * 0x32C)) + 0x74) = messageId;
        return;
    }
    *(s8 *)((u8 *)*(u8 **)((u8 *)&D_800CC5EC + (actorIndex * 0x32C)) + 0x75) = messageId;
}
typedef struct GameAD9B0Nested {
    u8 pad0[0x74];
    u8 modeRequest;
    u8 pointModeRequest;
} GameAD9B0Nested;

typedef struct GameAD9B0Actor {
    u8 pad0[0x31C];
    GameAD9B0Nested *nested;
    u8 pad320[0xC];
} GameAD9B0Actor;

extern GameAD9B0Actor actors[];

void dialogueClearRequests(s32 actorIndex) {
    GameAD9B0Actor *actor;
    GameAD9B0Nested *nested;
    u8 request;
    u8 pointRequest;

    actor = &actors[actorIndex];
    nested = actor->nested;
    request = nested->modeRequest;
    if ((request != 0) && !(request & 0x80)) {
        nested->modeRequest = 0;
    }
    nested = actor->nested;
    pointRequest = nested->pointModeRequest;
    if ((pointRequest != 0) && !(pointRequest & 0x80)) {
        nested->pointModeRequest = 0;
    }
}
void bitsetLocate(s32 bit, s32 *byteIndex, s32 *mask) {
    *mask = 1 << (bit & 7);
    *byteIndex = bit >> 3;
}
extern u8 dialogueExistsFlags[];

s32 dialogueExists(s32 messageId) {
    s32 byteIndex;
    s32 mask;

    bitsetLocate(messageId, &byteIndex, &mask);
    if (dialogueExistsFlags[byteIndex] & mask) {
        return 1;
    }
    return 0;
}
void func_1001263C(s32, s32, s32);
extern u8 dialogueSoundCodeIndex;
extern u8 dialogueSoundCodeCount;
extern u16 *dialogueSoundCodes;

void dialoguePlayNextSoundCode(void) {
    s32 code;

    if (dialogueSoundCodes != 0) {
        if (dialogueSoundCodeIndex != dialogueSoundCodeCount) {
            code = dialogueSoundCodes[dialogueSoundCodeIndex];
            if (code != 0) {
                func_1001263C(code, 0x7FFF, 0x40);
            }
            dialogueSoundCodeIndex++;
        }
    }
}

void dialogueTextCallback(s32 arg0, s32 arg1, s32 event) {
    if (event == 0x20) {
        dialoguePlayNextSoundCode();
    }
}
typedef struct GameAD9B0TextResource {
    void *text;
    u8 pad4[4];
    u16 *codes;
    u32 codeBytes;
} GameAD9B0TextResource;
typedef struct GameAD9B0TextDescriptor {
    u32 flags;
    void *text;
    u8 count;
    u8 pad9[0xF];
    f32 *x, *y, *z;
    s16 field24, field26;
    u8 red, green, blue, field2B;
    void (*callback)(s32, s32, s32);
} GameAD9B0TextDescriptor;

s32 func_10022EEC(void *);
void func_10023A10(void *, void *, s32);
void *func_10003C40(s32, s32, s32, s32);
void *func_1502B6BC(u32 *, s32, s32 *, s32, ...);
void *func_1516A7B0(s32, s32, s32, void (*)(s32, s32, s32), void *, s32);
extern u8 dialogueActive;
extern GameAD9B0TextResource *dialogueResource;
extern GameAD9B0TextResource *dialoguePrefixResource;
extern u8 *dialogueJoinedText;
extern void *dialogueTextEffect;
extern u8 D_800BEAAB, D_800D2E40, D_800D2E68;
extern GameAD9B0TextDescriptor dialogueTextParams;
extern f32 dialogueTextX, dialogueTextY, dialogueTextZ;

void dialogueStart(s32 arg0) {
    void *text;
    s32 prepend;
    s32 firstLength;
    s32 secondLength;

    if (arg0 == 0) {
        if (!(D_800D2E68 & 0x10)) {
            prepend = 1;
        } else {
            prepend = 0;
        }
    } else {
        prepend = 0;
    }
    dialogueResource = func_1502B6BC(0, 0, 0, 3, 0x1A, D_800BEAAB,
                                   (u8)dialogueMessageId);
    if (dialogueResource != 0) {
        dialogueSoundCodeIndex = 0;
        dialogueSoundCodes = dialogueResource->codes;
        dialogueSoundCodeCount = dialogueResource->codeBytes >> 1;
        if (prepend != 0) {
            s32 length;
            s32 total;
            u32 codeBytes;

            dialoguePrefixResource = func_1502B6BC(0, 0, 0, 3, 0x1A, D_800BEAAB, 0x43);
            if (dialogueResource == 0) {
                return;
            }
            firstLength = func_10022EEC(dialoguePrefixResource->text) + 1;
            secondLength = func_10022EEC(dialogueResource->text) + 1;
            length = firstLength + secondLength + 1;
            dialogueJoinedText = func_10003C40(length, 1, 0, 0);
            func_10023A10(dialoguePrefixResource->text,
                         dialogueJoinedText, firstLength);
            dialogueJoinedText[firstLength - 1] = 0xBD;
            func_10023A10(dialogueResource->text,
                         dialogueJoinedText + firstLength, secondLength);
            codeBytes = dialoguePrefixResource->codeBytes >> 1;
            total = dialogueSoundCodeCount + codeBytes;
            dialogueSoundCodes = func_10003C40(total * 2, 1, 0, 0);
            func_10023A10(dialoguePrefixResource->codes,
                         dialogueSoundCodes, codeBytes * 2);
            func_10023A10(dialogueResource->codes,
                         dialogueSoundCodes + codeBytes, dialogueSoundCodeCount * 2);
            dialogueSoundCodeCount = total;
        } else {
            dialoguePrefixResource = NULL;
        }
        dialogueActive = 1;
        if (prepend != 0) {
            text = dialogueJoinedText;
        } else {
            text = dialogueResource->text;
        }
        dialogueTextParams.flags = 0x38013;
        if ((prepend != 0 || arg0 != 0 ||
             !(dialogueSeenFlags[(s32)(u8)dialogueMessageId >> 3] & (1 << ((u8)dialogueMessageId & 7)))) &&
            D_800D2E40 == 0) {
            dialogueTextParams.flags |= 0x60;
        }
        if (arg0 != 0 || (u8)dialogueMessageId == 0x42) {
            dialogueTextParams.flags |= 0x80;
        }
        dialogueTextParams.text = text;
        dialogueTextParams.field26 = 100;
        dialogueTextParams.count = 1;
        dialogueTextParams.field24 = 0;
        dialogueTextParams.field2B = 0;
        dialogueTextParams.x = &dialogueTextX;
        dialogueTextParams.y = &dialogueTextY;
        dialogueTextParams.z = &dialogueTextZ;
        dialogueTextParams.red = 255;
        dialogueTextParams.green = 255;
        dialogueTextParams.blue = 255;
        dialogueTextX = 78.0f;
        dialogueTextY = 48.0f;
        dialogueTextZ = 9.0f;
        dialogueTextEffect = func_1516A7B0(0, 0, 0, dialogueTextCallback, &dialogueTextParams, 0);
        *((u8 *)dialogueTextEffect + 0x14) = 0;
    }
}

void func_10004074(s32);
void func_151F2D6C(s32, s32);
extern s32 currentLevel;

void dialogueEnd(void) {
    dialogueActive = 0;
    func_1516D2E0(dialogueTextEffect);
    func_10004074((s32)dialogueResource);
    if (dialoguePrefixResource != 0) {
        func_10004074((s32)dialoguePrefixResource);
        func_10004074((s32)dialogueJoinedText);
        func_10004074((s32)dialogueSoundCodes);
        dialoguePrefixResource = 0;
    }
    func_151F2D6C(0, 0x5622);
}

void dialogueEndIfFinished(void) {
    if ((dialogueActive != 0) && (*(u8 *)((u8 *)dialogueTextEffect + 0x15) == 0)) {
        dialogueEnd();
        if ((currentLevel != 0x29) && (currentLevel != 0x2E)) {
            dialogueSeenFlags[8] = (u8)(dialogueSeenFlags[8] | 0x10);
        }
        if (dialogueScenePoint != 0) {
            *(u8 *)((u8 *)dialogueScenePoint + 0x14) = 1;
            dialogueScenePoint = 0;
        }
    }
}

s32 dialogueIsIdle(void) {
    if (dialogueActive == 0) {
        return 1;
    }
    return 0;
}

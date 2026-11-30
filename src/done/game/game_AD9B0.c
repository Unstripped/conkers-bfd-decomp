#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AD9B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_periodic_actor_resource_groups.md
 */

s32 func_15080738(s32);
extern s8 D_800D1940;
extern void *D_800D199C;
extern u8 D_800D2E60[];
extern s32 scenePointTable;

void func_15080500(struct127 *actor, void *scenePoint, s32 slot, s32 messageId) {
    u8 *playerData;

    if ((actor != 0) && (actor->interaction_state != 0) && (actor->playerIndex != 0xFF)) {
        if ((messageId == 0x2B) || (messageId == 0x2C)) {
            D_800D1940 = messageId;
            D_800D199C = scenePoint;
            messageId = 0x2A;
        } else {
            if (func_15080738(messageId) != 0) {
                D_800D1940 = messageId;
                if (!(D_800D2E60[messageId >> 3] & (1 << (messageId & 7)))) {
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

void func_150806A8(s32 actorIndex) {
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
void func_15080718(s32 bit, s32 *byteIndex, s32 *mask) {
    *mask = 1 << (bit & 7);
    *byteIndex = bit >> 3;
}
extern u8 D_800BE580[];

s32 func_15080738(s32 messageId) {
    s32 byteIndex;
    s32 mask;

    func_15080718(messageId, &byteIndex, &mask);
    if (D_800BE580[byteIndex] & mask) {
        return 1;
    }
    return 0;
}
void func_1001263C(s32, s32, s32);
extern u8 D_800D1994;
extern u8 D_800D1995;
extern u16 *D_800D1998;

void func_15080784(void) {
    s32 code;

    if (D_800D1998 != 0) {
        if (D_800D1994 != D_800D1995) {
            code = D_800D1998[D_800D1994];
            if (code != 0) {
                func_1001263C(code, 0x7FFF, 0x40);
            }
            D_800D1994++;
        }
    }
}

void func_150807F4(s32 arg0, s32 arg1, s32 event) {
    if (event == 0x20) {
        func_15080784();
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
extern u8 D_800D1941;
extern GameAD9B0TextResource *D_800D1944;
extern GameAD9B0TextResource *D_800D1948;
extern u8 *D_800D194C;
extern void *D_800D1950;
extern u8 D_800BEAAB, D_800D2E40, D_800D2E68;
extern GameAD9B0TextDescriptor D_800D1958;
extern f32 D_800D1988, D_800D198C, D_800D1990;

void func_15080828(s32 arg0) {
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
    D_800D1944 = func_1502B6BC(0, 0, 0, 3, 0x1A, D_800BEAAB,
                                   (u8)D_800D1940);
    if (D_800D1944 != 0) {
        D_800D1994 = 0;
        D_800D1998 = D_800D1944->codes;
        D_800D1995 = D_800D1944->codeBytes >> 1;
        if (prepend != 0) {
            s32 length;
            s32 total;
            u32 codeBytes;

            D_800D1948 = func_1502B6BC(0, 0, 0, 3, 0x1A, D_800BEAAB, 0x43);
            if (D_800D1944 == 0) {
                return;
            }
            firstLength = func_10022EEC(D_800D1948->text) + 1;
            secondLength = func_10022EEC(D_800D1944->text) + 1;
            length = firstLength + secondLength + 1;
            D_800D194C = func_10003C40(length, 1, 0, 0);
            func_10023A10(D_800D1948->text,
                         D_800D194C, firstLength);
            D_800D194C[firstLength - 1] = 0xBD;
            func_10023A10(D_800D1944->text,
                         D_800D194C + firstLength, secondLength);
            codeBytes = D_800D1948->codeBytes >> 1;
            total = D_800D1995 + codeBytes;
            D_800D1998 = func_10003C40(total * 2, 1, 0, 0);
            func_10023A10(D_800D1948->codes,
                         D_800D1998, codeBytes * 2);
            func_10023A10(D_800D1944->codes,
                         D_800D1998 + codeBytes, D_800D1995 * 2);
            D_800D1995 = total;
        } else {
            D_800D1948 = NULL;
        }
        D_800D1941 = 1;
        if (prepend != 0) {
            text = D_800D194C;
        } else {
            text = D_800D1944->text;
        }
        D_800D1958.flags = 0x38013;
        if ((prepend != 0 || arg0 != 0 ||
             !(D_800D2E60[(s32)(u8)D_800D1940 >> 3] & (1 << ((u8)D_800D1940 & 7)))) &&
            D_800D2E40 == 0) {
            D_800D1958.flags |= 0x60;
        }
        if (arg0 != 0 || (u8)D_800D1940 == 0x42) {
            D_800D1958.flags |= 0x80;
        }
        D_800D1958.text = text;
        D_800D1958.field26 = 100;
        D_800D1958.count = 1;
        D_800D1958.field24 = 0;
        D_800D1958.field2B = 0;
        D_800D1958.x = &D_800D1988;
        D_800D1958.y = &D_800D198C;
        D_800D1958.z = &D_800D1990;
        D_800D1958.red = 255;
        D_800D1958.green = 255;
        D_800D1958.blue = 255;
        D_800D1988 = 78.0f;
        D_800D198C = 48.0f;
        D_800D1990 = 9.0f;
        D_800D1950 = func_1516A7B0(0, 0, 0, func_150807F4, &D_800D1958, 0);
        *((u8 *)D_800D1950 + 0x14) = 0;
    }
}

void func_10004074(s32);
void func_151F2D6C(s32, s32);
extern s32 currentLevel;

void func_15080BE8(void) {
    D_800D1941 = 0;
    func_1516D2E0(D_800D1950);
    func_10004074((s32)D_800D1944);
    if (D_800D1948 != 0) {
        func_10004074((s32)D_800D1948);
        func_10004074((s32)D_800D194C);
        func_10004074((s32)D_800D1998);
        D_800D1948 = 0;
    }
    func_151F2D6C(0, 0x5622);
}

void func_15080C64(void) {
    if ((D_800D1941 != 0) && (*(u8 *)((u8 *)D_800D1950 + 0x15) == 0)) {
        func_15080BE8();
        if ((currentLevel != 0x29) && (currentLevel != 0x2E)) {
            D_800D2E60[8] = (u8)(D_800D2E60[8] | 0x10);
        }
        if (D_800D199C != 0) {
            *(u8 *)((u8 *)D_800D199C + 0x14) = 1;
            D_800D199C = 0;
        }
    }
}

s32 func_15080CF4(void) {
    if (D_800D1941 == 0) {
        return 1;
    }
    return 0;
}

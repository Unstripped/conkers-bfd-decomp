#include "types.h"

/*
 * Reviewed source unit: src/game/game_439B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void func_100226F0(void *, s32);
extern s8 dialogueMessageId;
extern s8 dialogueActive;
extern s32 dialogueResource;
extern s32 dialoguePrefixResource;
extern s32 dialogueJoinedText;
extern s32 dialogueTextEffect;
extern u8 dialogueTextParams[];
extern f32 dialogueTextX;
extern f32 dialogueTextY;
extern f32 dialogueTextZ;
extern s8 dialogueSoundCodeIndex;
extern s8 dialogueSoundCodeCount;
extern s32 dialogueSoundCodes;

void dialogueReset(void) {
    dialogueMessageId = 0;
    dialogueActive = 0;
    dialogueResource = 0;
    dialoguePrefixResource = 0;
    dialogueJoinedText = 0;
    dialogueTextEffect = 0;
    func_100226F0(dialogueTextParams, 0x30);
    dialogueTextX = 0.0f;
    dialogueTextY = 0.0f;
    dialogueTextZ = 0.0f;
    dialogueSoundCodeIndex = 0;
    dialogueSoundCodeCount = 0;
    dialogueSoundCodes = 0;
}

void func_100226F0(void *arg0, s32 arg1);
s32 func_1502B020(s32 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);

extern u8 dialogueExistsFlags[8];
extern u8 textResourceIndex;

void dialogueLoadExistsFlags(void) {
    extern u8 dialogueExistsFlags[];
    s32 i;
    s32 byte;
    s32 bit;
    s32 out;

    func_100226F0(dialogueExistsFlags, 8);
    byte = -1;
    for (i = 0; i != 0x43; i++) {
        if ((i & 7) == 0) {
            bit = 1;
            byte++;
        } else {
            bit <<= 1;
        }
        func_1502B020(&out, 3, 0x1A, textResourceIndex, i);
        if (out != 0) {
            dialogueExistsFlags[byte] |= bit;
        }
    }
}

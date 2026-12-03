#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_215960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151E89A0
 * - func_151E966C
 * - func_151EA15C
 * - func_151EB06C
 * - func_151EB96C
 * - func_151EC3E8
 * - func_151EC648
 * - func_151EDF4C
 * - func_151EE184
 * - func_151EEFF0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef void *(*Game215960Dispatch)(void *);
typedef struct Game215960Command Game215960Command;
struct Game215960Command {
    u32 w0;
    u32 w1;
};

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#undef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#undef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

Game215960Command *func_151ED1E0(Game215960Command *);
extern s32 activityCode;
extern s32 D_80000300;
extern s8 humanPlayerCount;
extern Game215960Dispatch D_8008FFF4[];
extern u8 multiplayerActive;
extern u8 connectedControllerMask;
extern s8 loadedTextKind;
extern u8 **textStringTable;
extern u8 menuState;

void *func_151E84B0(void *dl) {
    s32 effect = 0;
    Game215960Dispatch callback;

    activityCode = 0x09000001;
    dl = func_151ED1E0(dl);
    callback = D_8008FFF4[menuState];
    if (callback != 0) {
        dl = callback(dl);
    }
    if (D_80000300 != 0) {
        if ((multiplayerActive != 0) && (humanPlayerCount >= 2)) {
            if ((connectedControllerMask & 0xF) == 0) {
                if (loadedTextKind == 1) {
                    effect = 0x33;
                } else if (loadedTextKind == 2) {
                    effect = 0x16;
                }
            }
        } else if ((connectedControllerMask & 1) == 0) {
            if (loadedTextKind == 1) {
                effect = 0x32;
            } else if (loadedTextKind == 2) {
                effect = 0x15;
            }
        }
    }
    if (effect != 0) {
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, 0xFF);
        hudLayoutQueueAt(0x94, 0xC8, 0x81, (s32)textStringTable[effect]);
    }
    activityCode = 0;
    return dl;
}
typedef s32 (*Game215960Callback)(s32, s32);

extern Game215960Callback D_8008FFC0[];
extern s32 D_80090058;
extern u8 drawBufferIndex;
extern s32 gfxListBuffers[];
extern s32 gfxListCommandLimit;
extern s16 D_800E0C78;

s32 func_151E8620(s32 dl) {
    Game215960Callback callback;
    s32 original;
    s32 result;
    u8 mode;

    mode = menuState;
    original = dl;
    activityCode = 0x09000000;
    callback = D_8008FFC0[mode];
    if (callback != 0) {
        dl = callback(dl, (s32) callback);
    }
    if (menuState != 0) {
        D_80090058 = 0;
        D_800E0C78 = 0;
    }
    activityCode = 0;
    if (gfxListCommandLimit < ((dl - gfxListBuffers[drawBufferIndex]) >> 3)) {
        result = 1;
    } else {
        result = 0;
    }
    if (result != 0) {
        return original;
    }
    return dl;
}
extern f32 uiScaleX;
extern f32 uiScaleY;

Game215960Command *func_151E86E4(Game215960Command *dl, s32 xl, s32 yl, s32 xh, s32 yh, s32 tile, s32 sStart, s32 tStart, s32 dsdx, s32 dtdy) {
    f32 sx;
    f32 sy;

    if (uiScaleX != 1.0f) {
        sx = uiScaleX;
        sy = uiScaleY;
        xl *= sx;
        xh *= sx;
        yl *= sy;
        yh *= sy;
        dsdx /= sx;
        dtdy /= sy;
    }
    { Game215960Command *command = dl++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(xh), 0), 12, 12) | _SHIFTL(MAX((s16)(yh), 0), 0, 12)); command->w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl), 0), 12, 12) | _SHIFTL(MAX((s16)(yl), 0), 0, 12)); { Game215960Command *command = dl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((sStart) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((tStart) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { Game215960Command *command = dl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
    return dl;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151E89A0.s")
s32 func_150859AC(s16, s16);
s32 textureResourceLoad(s32, s32 *, s32, s32);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s8 D_80087268;
extern s8 playerActorCount;
extern u8 D_800ABA90[][4];
extern s16 cachedScores[];
extern s8 D_800E0BB0;
extern s8 D_800E0C00[];
extern u8 D_D14[];
extern u8 D_D16[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151E966C CURRENT (7949) */
Game215960Command *func_151E966C(Game215960Command *arg0, s32 arg1, s32 arg2, s8 arg3, u8 arg4) {
    s8 hidden;
    s32 texture;
    s32 i;
    s32 j;
    s32 score;
    s32 left;
    s32 x;
    s32 spacing;

    hidden = 0;
    if (arg3 != 0) {
        texture = textureResourceLoad((s32)D_D14, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        { Gfx *command = (Gfx *)arg0++; command->words.w0 = 0xFC12FE25; command->words.w1 = 0xFFFFF3F9; }
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
    }
    spacing = 0x124;
    if (D_800E0BB0 > 0) {
        spacing = 0x124 / D_800E0BB0;
    }
    if (arg4 != 0) {
        hidden = 0xF;
        for (i = 0; i < playerActorCount; i++) {
            if (func_150859AC(i, 3) != 0) {
                hidden &= ~(1 << D_800E0C00[i]);
            }
        }
    }
    x = spacing >> 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (arg4 != 0) {
            score = func_150859AC(i, 6);
            cachedScores[i] = score;
        } else {
            score = cachedScores[i];
        }
        if (!(hidden & (1 << i))) {
            j = 0;
            if (i == arg2) {
                score++;
            }
            gDPPipeSync(arg0++);
            gDPSetEnvColor(arg0++, D_800ABA90[i][0], D_800ABA90[i][1], D_800ABA90[i][2], 0xFF);
            for (left = x - D_80087268 * 4; j < D_80087268; j++) {
                if (j == score) {
                    gDPPipeSync(arg0++);
                    gDPSetEnvColor(arg0++, 0x40, 0x40, 0x40, 0x40);
                }
                arg0 = func_151E86E4(arg0, left * 4, arg1, (left + 7) * 4, arg1 + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
                left += 8;
            }
        }
        x += spacing;
    }
    if (hidden != 0) {
        texture = textureResourceLoad((s32)(D_D16 + 1), NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        gDPLoadTextureBlock_4bS(arg0++, texture, G_IM_FMT_CI, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture + 0x800);
        gDPLoadSync(arg0++);
        gDPLoadTLUTCmd(arg0++, 6, 15);
        gDPSetOtherMode(arg0++, 0xAC3F, 0x504244);
        x = spacing >> 1;
        for (i = 0; i < D_800E0BB0; i++) {
            if (hidden & (1 << i)) {
                gDPPipeSync(arg0++);
                gDPSetEnvColor(arg0++, D_800ABA90[i][0], D_800ABA90[i][1], D_800ABA90[i][2], 0xFF);
                arg0 = func_151E86E4(arg0, (x - 8) * 4, arg1 - 0x18, (x + 8) * 4, arg1 + 0x28, 0, 0x600, 0x280, 0x400, 0x400);
            }
            x += spacing;
        }
    }
    gDPPipeSync(arg0++);
    return arg0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151E966C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151E966C.s")
typedef struct {
    f32 amount;
    u8 pad04[4];
    f32 transition;
    u8 pad0C[0x20];
    s8 selection;
    u8 pad2D[0x11];
    s8 mode;
    u8 pad3F[3];
    s8 rules;
    u8 pad43[3];
    s16 scores[4];
} Game215960Menu;

extern Game215960Menu *D_8008FDD4;
extern u16 D_8008FDC0;
extern u8 D_D10[];
extern s8 D_800E0C00[];
extern u8 actors[];
extern char D_800ABAA0[], D_800ABAA4[];
s32 func_150859AC(s16, s16);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

Game215960Command *func_151E9D18(Game215960Command *dl, s32 baseY, s32 update) {
    s32 texture;
    s32 t;
    s32 resource;
    s32 width;
    s32 red;
    s32 blue;
    s32 score;
    s32 y;
    s32 leftS;
    s32 rightS;
    s32 i;
    s32 flags;

    y = baseY - 0x10;
    if ((D_8008FDC0 & 0x4000) || D_8008FDD4->rules == 8) {
        if (D_8008FDD4->rules == 8) {
            resource = (s32)(D_D10 + 2);
        } else {
            resource = (s32)(D_D10 + 1);
        }
        width = 16;
        leftS = 0;
        rightS = 0x200;
    } else {
        resource = (s32)D_D10;
        width = 32;
        leftS = 0x200;
        rightS = 0;
    }
    texture = textureResourceLoad(resource, NULL, 3, 0);
    if (texture == (s32)0x80000000) {
        return dl;
    }
    gDPPipeSync(dl++);
    gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(dl++, 0xC3F, 0x504244);
    gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0xFF);
    t = 0;
    red = 0;
    blue = 0;
    if (update != 0) {
        flags = D_8008FDC0;
        if (flags & 0x6040) {
            red = func_150859AC(0, 6);
            blue = func_150859AC(1, 6);
        } else if (flags & 0x100) {
            u8 *player = actors;


            for (i = 0; i < playerActorCount; i++) {
                score = func_150859AC(i, 3);
                if (score < 0) {
                    score = 0;
                }
                if (player[0x128] == 0) {
                    red += score;
                } else {
                    blue += score;
                }
                player += 0x32C;
            }
        } else {
            t = 0x200;
            for (i = 0; i < playerActorCount; i++) {
                score = D_8008FDD4->scores[i];
                if (score < 0) {
                    score = 0;
                }
                if (D_800E0C00[i] == 0) {
                    red += score;
                } else {
                    blue += score;
                }
            }
        }
        cachedScores[0] = red;
        cachedScores[1] = blue;
    } else {
        red = cachedScores[0];
        blue = cachedScores[1];
    }
    dl = func_151E86E4(dl, 0x108, y, 0x148, y + 0x40, 0, leftS, t, 0x400, 0x400);
    dl = func_151E86E4(dl, 0x318, y, 0x358, y + 0x40, 0, 0, t + rightS, 0x400, 0x400);
    hudLayoutSetPrimaryColor(0xC0, 0xC0, 0xC0, 0xFF);
    hudLayoutQueueAt(0x4F, (y >> 2) + 1, 0x80, (s32)D_800ABAA0, blue);
    hudLayoutQueueAt(0xD3, (y >> 2) + 1, 0x80, (s32)D_800ABAA4, red);
    return dl;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151EA15C.s")
typedef struct GameEADFCPowers { s32 value[7]; } GameEADFCPowers;
extern GameEADFCPowers D_8009009C;
extern s32 D_80090074[];
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

Game215960Command *func_151EADFC(Game215960Command *dl, s32 x, s32 y, s32 number) {
    s32 i;
    s32 digit;
    s32 started;
    s32 texture;
    GameEADFCPowers powers;

    powers = D_8009009C;
    x <<= 2; y <<= 2;
    if (number >= 10000000) {
        number = 9999999;
    }
    started = 0;
    if (number < 0) {
        number = 0;
    }
    for (i = 6; i >= 0; i--) {
        digit = number / powers.value[i];
        number %= powers.value[i];
        if (digit > 0 || started != 0 || i == 0) {
            texture = textureResourceLoad(D_80090074[digit], NULL, 3, 0);
            started = 1;
            if (texture != (s32)0x80000000) {
                gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                dl = func_151E86E4(dl, x, y, x + 0x80, y + 0x80, 0, 0, 0, 0x400, 0x400);
            }
            x += 0x60;
        }
    }
    return dl;
}

typedef struct D8BBSelect {
    u8 pad0[8];
    u8 mode;
    u8 selection;
} D8BBSelect;

extern u8 *gameFlags;
extern s8 activeSaveSlot;
extern u8 gamePaused;
extern u8 pauseRequested;
extern s8 D_8008FEF0;
extern s8 D_800900B8;
extern s16 D_8008FDCC;
extern s32 D_8009005C;
extern struct Game215960Sprite D_80090060;
extern s32 currentLevel;
extern u8 D_800C35EA;
extern s16 D_800C3C9E;
extern s32 *D_800891BC[];
extern void *levelSettings;
extern s32 renderViews;
extern u8 D_80090028[];
extern u8 D_800E0C38[];
extern s16 D_800E0C30;
extern f32 D_800ABADC;
extern f32 D_800ABAE0;
extern f32 D_800ABAE4;
extern u8 D_1647[], D_1648[], D_1653[], D_1654[];
extern u8 D_7D3[], D_7D4[], D_7FC[], D_7F1[], D_7F2[], D_82F[], D_830[], D_80E[], D_891[], D_7F6[];
s8 func_151E564C(void);
Game215960Command *func_151E89A0(Game215960Command *, s32, s32);
s32 func_151EA15C(s32, s32, s16, s32);
Game215960Command *healthSlicesDraw(Game215960Command *, s32);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
void func_151EF954(void *, f32, f32, f32, f32, f32, f32, f32);
struct Game1ED90CObject;
struct Game1ED90CObject *func_151ED90C(s32, s32, s32, f32);
Gfx *func_151EDBDC(Gfx *, struct Game1ED90CObject *, f32, f32, f32);
s32 commandDispatchResult(s32, s32, s32);
void *flagNodeData(s32);
void func_1510D694(s32);
void func_151EDB58(void *);

#define D8BB_SELECT ((D8BBSelect *)levelSettings)
#define D8BB_VIEWS ((f32 *)renderViews)
#define D8BB_OBJ58 (*(struct Game1ED90CObject **)&D_80090058)
#define D8BB_OBJ5C (*(struct Game1ED90CObject **)&D_8009005C)

Game215960Command *func_151EB06C(Game215960Command *arg0) {
    s32 flag;
    s32 value;
    s32 offset;
    s32 hasValue;
    s32 i;
    s32 start;

    flag = ((gameFlags[0x19] & 4) != 0) || (activeSaveSlot < 0);
    if ((multiplayerActive != 0) && (gamePaused == 0) && (pauseRequested == 0)) {
        if ((func_151E564C() == 0) || (D_8008FDD4->rules == 1)) {
            arg0 = func_151E89A0(arg0, 0, 0xFF);
        }
    } else {
        D_800E0C78 = 0;
    }
    if ((gamePaused == 0) || (D_8008FEF0 != 0)) {
        if (D8BB_OBJ58 != 0) {
            func_151EDB58(D8BB_OBJ58);
            func_151EDB58(D8BB_OBJ5C);
            D8BB_OBJ58 = 0;
        }
        D_8008FDCC = 0;
        D_800900B8 = 0;
        return arg0;
    }
    if ((D8BB_SELECT->mode == 4) && (D_800900B8 == 0)) {
        if (currentLevel == 0x13) {
            s32 id = D_800891BC[D8BB_SELECT->selection][2];
            for (i = 0; i != 0x48; i++) {
                if ((id != (s32)D_1647) && (id != (s32)D_1648) && (id != (s32)(D_1648 + 1)) && (id != (s32)D_1653) && (id != (s32)D_1654) && (id != (s32)(D_1654 + 1))) {
                    func_1510D694(id);
                }
                id++;
            }
            start = 0x4E;
        } else {
            start = 0;
        }
        for (i = start; i < 0x168; i++) {
            func_1510D694(D_800891BC[D8BB_SELECT->selection][2] + i);
        }
    }
    {
    void *actor;
    s32 scale;
    s32 remaining;
    {
    s8 *counter = &D_800900B8;
    if (*counter < 5) {
        *counter += 1;
        return arg0;
    }
    D_8008FDCC += 0x20;
    if (D_8008FDCC >= 0x100) {
        D_8008FDCC = 0xFF;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
    *(s32 *)&D_80090060 = (s32)D_891;
    }
    textureResourceLoad((s32)D_7D3, &remaining, 3, 0);
    textureResourceLoad((s32)D_7D4, &remaining, 3, 0);
    textureResourceLoad((s32)D_7FC, &remaining, 3, 0);
    textureResourceLoad((s32)(D_7FC + 1), &remaining, 3, 0);
    textureResourceLoad((s32)D_7F1, &remaining, 3, 0);
    textureResourceLoad((s32)D_7F2, &remaining, 3, 0);
    textureResourceLoad((s32)D_82F, &remaining, 3, 0);
    textureResourceLoad((s32)D_830, &remaining, 3, 0);
    if (multiplayerActive != 0) {
        textureResourceLoad((s32)D_80E, &remaining, 3, 0);
        textureResourceLoad((s32)(D_80E + 1), &remaining, 3, 0);
    }
    if (multiplayerActive == 0) {
        s32 lim;
        s32 count;

        value = func_150859AC(0, 6);
        if (value == 0x7D00) {
            value = 1000000;
        }
        if ((commandDispatchResult(0, 0x5082, 0x1A) != 0) && (commandDispatchResult(0, 0x5083, 0x1A) == 0)) {
            actor = flagNodeData(0x83);
            if (actor != NULL) {
                scale = *(s32 *)((u8 *)actor + 0x64);
                if (scale == 0) {
                    value = 0;
                } else if (scale < 3) {
                    value = value * scale / 3;
                }
            } else {
                value = 0;
            }
        }
        if (D_800C35EA == 1) {
            lim = D_800C3C9E;
            if (lim != -1) {
                if (lim == 0) {
                    value = 0;
                } else {
                    if (lim == 0x7D00) {
                        value = 1000000;
                    } else {
                        value -= lim;
                    }
                }
            }
        }
        if (value > 0) {
            hasValue = 1;
        } else {
            hasValue = 0;
        }
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x3C, 3, 1, 1.0f, 0);
        if (D8BB_OBJ58 == 0) {
            D8BB_OBJ58 = func_151ED90C(0xA4, 0x17, 0, 1.0f);
            D8BB_OBJ5C = func_151ED90C(0xA2, 8, 0, 1.0f);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x220404; }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = 0xFFFFFFFF; }
        arg0 = healthSlicesDraw(arg0, 1);
        func_151EF954(D_800E0C38, -(D8BB_VIEWS[1] * 0.5f), D8BB_VIEWS[1] * 0.5f, -(D8BB_VIEWS[2] * 0.5f), D8BB_VIEWS[2] * 0.5f, 1.0f, D_800ABADC, 1.0f);
        D_800E0C30 = D_8008FDCC;
        if ((D8BB_OBJ58 != 0) && (hasValue != 0)) {
            lim = 10;
            offset = -0x10;
            while (lim < value) {
                lim *= 10;
                offset -= 0x10;
            }
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, D8BB_OBJ58, (f32)offset + -10.0f, -83.0f, D_800ABAE0);
        }
        if ((D8BB_OBJ5C != 0) && (flag != 0)) {
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, D8BB_OBJ5C, 70.0f, 80.0f, D_800ABAE4);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
        { Game215960Command *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x504244; }
        if (flag != 0) {
            count = func_150859AC(0, 3);
            if (count != 0) {
                count -= 1;
            }
            if (count >= 100) {
                count = 99;
            }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
            arg0 = func_151EADFC(arg0, 0xEC, 0x1E, count);
        }
        if (hasValue != 0) {
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
            *(s32 *)&D_80090060 = (s32)D_7F6;
            arg0 = func_151ED430(arg0, &D_80090060, offset + 0xA5, 0xAA, 1, 1, 1.0f, 0);
            arg0 = func_151EADFC(arg0, offset + 0xAD, 0x9B, value);
        }
    } else {
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x12, 3, 1, 1.0f, 0);
        arg0 = (Game215960Command *)func_151EA15C((s32)arg0, 0x85, D_8008FDCC, 1);
    }
    }
    return arg0;
}

s32 func_151EB930(s32 dl) {
    if (D_8008FDCC != 0) {
        dl = func_151EA15C(dl, 0x6A, D_8008FDCC, 0);
    }
    return dl;
}
extern s16 textBlockIndex;
extern s32 menuStateTimer;

s32 func_151EB96C(s32 dl) {
    s32 x;
    s32 firstX;
    s32 count;
    s16 index;
    s16 alpha;
    u8 opacity;
    s32 spacing;
    u8 *text;

    if (textBlockIndex < 0) {
        return dl;
    }
    if (menuStateTimer < 0x168) {
        alpha = menuStateTimer * 4;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    } else {
        alpha = 0x1A9 - menuStateTimer;
        alpha *= 4;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    index = textBlockIndex;
    count = 0;
    opacity = alpha;
    while (textStringTable[index][0] != 0x2A) {
        index++;
        count++;
    }
    if (count >= 0xE) {
        spacing = 0xB;
    } else {
        spacing = 0x11;
    }
    hudLayoutSetPrimaryColor(0xFF, 0, 0, opacity);
    x = (0xD0 - count * spacing) >> 1;
    firstX = x;
    index = textBlockIndex;
    text = textStringTable[index];
    while (text[0] != 0x2A) {
        hudLayoutQueueAt(0x94, x, 1, (s32)text);
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, opacity);
        if (x == firstX) {
            x += 0xC;
        }
        index++;
        text = textStringTable[index];
        x += spacing;
    }
    return dl;
}
void *func_1501A6CC(void *, s32, s32, s32, s32);
void hudLayoutSetScale(f32);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern s32 framebufferWidth;
extern s32 framebufferHeight;
extern u8 D_80090028[];
extern u8 D_800917F8[];
extern u8 D_800917EC[];
extern u8 D_89C[];
extern u8 D_85D[];

/* Sprite descriptor drawn by func_151ED430: format/size are G_IM_FMT_* and G_IM_SIZ_*; field_4 is never accessed. */
typedef struct Game215960Sprite {
    s32 resource;
    s16 field_4;
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} Game215960Sprite;

extern Game215960Sprite D_80090060;
extern f32 D_800ABAE8;

Game215960Command *func_151EBB50(Game215960Command *dl) {
    s32 alpha;

    alpha = 0xFF - ((menuStateTimer - 0xF0) << 3);
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = dl++; command->w0 = 0xEF082C3F; command->w1 = 0x504340; }
    { Game215960Command *command = dl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = 0xFF; }
    dl = func_1501A6CC(dl, 0, 0, framebufferWidth, framebufferHeight);
    if (D_80000300 == 0) {
        return dl;
    }
    { Game215960Command *command = dl++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    if (menuStateTimer < 0xF0) {
        f32 scale;
        alpha = 0xFF - ((menuStateTimer - 0xB4) << 3);
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        scale = (f32)menuStateTimer / 180.0f + 0.75f;
        if (scale > 1.5f) {
            scale = 1.5f;
        }
        hudLayoutSetScale(scale);
        hudLayoutSetPrimaryColor(0xFF, 0, 0, alpha);
        hudLayoutQueueAt(0x94, 0x69, 1, (s32)textStringTable[0x238 / 4]);
        hudLayoutSetScale(1.0f);
    } else if (menuStateTimer < 0x21C) {
        if (menuStateTimer < 0x12C) {
            alpha = (menuStateTimer - 0xF0) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((menuStateTimer - 0x1E0) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha >> 2, 0, 8); }
        dl = func_151ED430(dl, D_800917F8, 0x92, 0x67, 5, 6, 1.0f, 0);
        { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        dl = func_151ED430(dl, D_800917EC, 0x92, 0x1C, 2, 1, 1.0f, 0);
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
        hudLayoutQueueAt(0x94, 0x9D, 1, (s32)textStringTable[0x204 / 4]);
        hudLayoutQueueAt(0x94, 0xAA, 1, (s32)textStringTable[0x208 / 4]);
        hudLayoutQueueAt(0x94, 0xBC, 1, (s32)textStringTable[0x20C / 4]);
        hudLayoutSetScale(D_800ABAE8);
        hudLayoutQueueAt(0x94, 0x2D, 1, (s32)textStringTable[0x210 / 4]);
        hudLayoutQueueAt(0x94, 0x37, 1, (s32)textStringTable[0x214 / 4]);
        hudLayoutQueueAt(0x94, 0x41, 1, (s32)textStringTable[0x218 / 4]);
        hudLayoutQueueAt(0x94, 0x4B, 1, (s32)textStringTable[0x21C / 4]);
        hudLayoutQueueAt(0x94, 0x55, 1, (s32)textStringTable[0x220 / 4]);
        hudLayoutQueueAt(0x94, 0x5F, 1, (s32)textStringTable[0x224 / 4]);
        hudLayoutQueueAt(0x94, 0x69, 1, (s32)textStringTable[0x228 / 4]);
        hudLayoutQueueAt(0x94, 0x73, 1, (s32)textStringTable[0x22C / 4]);
        hudLayoutQueueAt(0x94, 0x7D, 1, (s32)textStringTable[0x230 / 4]);
        hudLayoutQueueAt(0x94, 0x87, 1, (s32)textStringTable[0x234 / 4]);
        hudLayoutSetScale(1.0f);
        { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        D_80090060.resource = (s32)D_89C;
        D_80090060.width = 0x10;
        D_80090060.height = 0x10;
        dl = func_151ED430(dl, &D_80090060, 0xC7, 0xB0, 1, 1, 1.0f, 0);
        D_80090060.width = 0x20;
        D_80090060.height = 0x20;
    } else {
        if (menuStateTimer < 0x258) {
            alpha = (menuStateTimer - 0x21C) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((menuStateTimer - 0x30C) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(alpha, 0, 8); }
        D_80090060.format = G_IM_FMT_I;
        D_80090060.size = G_IM_SIZ_8b;
        D_80090060.resource = (s32)D_85D;
        D_80090060.width = 0x40;
        D_80090060.height = 0x40;
        dl = func_151ED430(dl, &D_80090060, 0x94, 0x69, 3, 1, 1.0f, 0);
        D_80090060.width = 0x20;
        D_80090060.height = 0x20;
        D_80090060.format = G_IM_FMT_RGBA;
        D_80090060.size = G_IM_SIZ_32b;
    }
    return dl;
}


s32 func_151EC178(s32 dl) {
    s32 alpha;

    if (menuStateTimer >= 0x5DD) {
        alpha = menuStateTimer - 0x5DC;
        alpha <<= 3;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
        hudLayoutQueueAt(0xDC, 0x130, 1, (s32)textStringTable[0x1D0 / 4]);
    }
    return dl;
}

/* Raw helper15096934 returns its incoming command pointer plus eight bytes. */
void *func_15096934(void *);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern u8 D_80090028[];
extern u8 D_800917F8[];
extern u8 D_80091804[];
extern u8 D_80091810[];
extern s32 inputReplayIndex;
extern u8 menuPulseAlpha;
extern u8 fadeOverlayAlpha;

Game215960Command *func_151EC1F0(Game215960Command *dl) {
    s32 alpha;

    if (currentLevel == 33) return dl;
    { Game215960Command *command = dl++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    alpha = menuStateTimer;
    if (alpha >= 301) {
        alpha = 428 - alpha;
        alpha *= 2;
        if (alpha < 0) alpha = 0;
    } else {
        alpha = menuStateTimer * 8;
        if (alpha >= 256) alpha = 255;
    }
    if (alpha != 0) {
        { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        dl = func_151ED430(dl, D_800917F8, 146, 99, 5, 6, 1.0f, 0);
    }
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(255, 0, 8); }
    dl = func_151ED430(dl, D_80091804, 146, 203, 5, 2, 1.0f, 0);
    { Game215960Command *command = dl++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0x20, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL(menuPulseAlpha, 0, 8); }
    dl = func_15096934(func_151ED430(dl, D_80091810, 146, 203, 5, 2, 1.0f, 0));
    alpha = 490 - inputReplayIndex;
    if (alpha < 0) alpha = 0;
    else {
        alpha *= 16;
        if (alpha >= 256) alpha = 255;
    }
    alpha = 255 - alpha;
    fadeOverlayAlpha = alpha;
    return dl;
}

typedef struct {
    s32 value;
    u8 id;
    u8 pad05[0xB];
} Game215960MenuOption;

extern s8 D_8008FEF8;
extern s32 D_800900BC[];
extern u8 D_800900D4;
extern u8 saveSlots[];
extern s32 frameTicks;
extern u8 menuFadeAlpha;
void *func_151EC648(void *);
void *func_151EE184(void *);
Game215960Command *func_151EEBE8(Game215960Command *, s32);

Game215960Command *func_151EC3E8(Game215960Command *arg0) {
    s32 selection;
    s32 alpha;
    Game215960Command *command;
    Game215960MenuOption *option;
    u8 *fadeAlpha = &D_800900D4;

    if (1 == D_800C35EA) {
        *fadeAlpha = 0;
        return arg0;
    }
    {
        s32 fade = *fadeAlpha + frameTicks * 4;

        if (fade >= 0x100) {
            fade = 0xFF;
        }
        *fadeAlpha = fade;
        command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028;
    }
    if (1 == D_8008FDD4->mode) {
        return func_151EC648(arg0);
    }
    if (D_8008FDD4->mode == 0) {
        if (1 == D_8008FDD4->selection && D_8008FEF8 != 0) {
            arg0 = func_151EE184(arg0);
        } else {
            alpha = (D_8008FDD4->amount - 0.5f) * 512.0f;
            if (alpha < 0) {
                alpha = -alpha;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            if (*fadeAlpha < alpha) {
                alpha = *fadeAlpha;
            }
            if (1 == D_8008FDD4->selection) {
                alpha = (menuFadeAlpha * alpha) >> 8;
                if (alpha >= 0xFE) {
                    alpha = 0xFF;
                }
            }
            {
            Game215960Sprite *sprite = &D_80090060;
            command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8);
            { Game215960Command *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x504244; }
            sprite->resource = D_800900BC[D_8008FDD4->selection];
            arg0 = func_151ED430(arg0, sprite, 0x94, 0x1E, 3, 1, 1.0f, 0);
            }
        }
        if (D_8008FDD4->transition >= 0.5f) {
            Game215960Menu *menu = D_8008FDD4;
            selection = menu->selection;
            if (D_8008FEF8 && D_8008FEF8) {} // FAKE: deadsweep dead read; its references keep v1 out of selection (target a1)
            if (selection >= 3) {
                option = (Game215960MenuOption *)(saveSlots + selection * 0x10 - 0x28);
                if (option->value != -1) {
                    arg0 = func_151EEBE8(arg0, option->id);
                }
            }
        }
    }
    return arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151EC648.s")
void *func_15096934(void *);
extern u8 D_8009181C[];
extern u8 D_80091828[];

Game215960Command *func_151ED09C(Game215960Command *dl) {
    s32 alpha;

    { Game215960Command *command = dl++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    alpha = menuStateTimer * 4;
    if (alpha >= 256) alpha = 255;
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
    dl = func_151ED430(dl, D_8009181C, 146, 108, 8, 3, 1.0f, 0);
    { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = dl++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0x80, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL((menuPulseAlpha * (alpha + 1)) >> 8, 0, 8); }
    return func_15096934(func_151ED430(dl, D_80091828, 146, 108, 8, 3, 1.0f, 0));
}
void *func_1501A6CC(void *, s32, s32, s32, s32);

Game215960Command *func_151ED1E0(Game215960Command *dl) {
    if (fadeOverlayAlpha == 0) {
        return dl;
    }
    { Game215960Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = dl++; command->w0 = 0xEF082C3F; command->w1 = 0x00504340; }
    { Game215960Command *command = dl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    { Game215960Command *command = dl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(fadeOverlayAlpha, 0, 8); }
    return func_1501A6CC(dl, 0, 0, framebufferWidth, framebufferHeight);
}
extern u8 texelSizeBias[];
extern u8 texelSizeShift[];
extern u8 texelSizeBits[];
extern u8 texelSizeLoadType[];

void *func_151ED29C(Gfx *dl, u8 *sprite, s32 *outBlockSize) {
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;
    s32 size;

    size = *(u16 *)(sprite + 6) * *(u16 *)(sprite + 8) + texelSizeBias[sprite[0xB]];
    size >>= texelSizeShift[sprite[0xB]];
    *outBlockSize = size;
    masks = 1;
    for (i = 2; i < *(u16 *)(sprite + 6); i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < *(u16 *)(sprite + 8); i *= 2) {
        maskt++;
    }
    fmt = sprite[0xA];
    gDPPipeSync(dl++);
    gDPSetTile(dl++, fmt, texelSizeLoadType[sprite[0xB]], 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPSetTile(dl++, fmt, sprite[0xB], ((*(u16 *)(sprite + 6) * texelSizeBits[sprite[0xB]]) + 7) >> 3, 0, G_TX_RENDERTILE, 0,
               G_TX_CLAMP, maskt, G_TX_NOLOD, G_TX_CLAMP, masks, G_TX_NOLOD);
    {
        Gfx *tileSize = dl++;

        tileSize->words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8);
        tileSize->words.w1 = _SHIFTL((*(u16 *)(sprite + 8) - 1) << G_TEXTURE_IMAGE_FRAC, 0, 12) |
                             _SHIFTL((*(u16 *)(sprite + 6) - 1) << G_TEXTURE_IMAGE_FRAC, 12, 12);
    }
    return dl;
}

void *func_151ED29C(Gfx *, u8 *, s32 *);

Game215960Command *func_151ED430(Game215960Command *dl, void *sprite, s32 x, s32 y, s32 columns, s32 rows, f32 heightScale, s32 resourceOffset) {
    s32 column;
    s32 row;
    s32 width;
    s32 height;
    s32 top;
    s32 blockSize;
    s32 resource;
    s32 dsdx;
    s32 dtdy;
    s32 address;
    s32 continued;
    s32 remaining;
    f32 scale;

    continued = 0;
    dl = func_151ED29C((Gfx *)dl, sprite, &blockSize);
    if (resourceOffset < 0) {
        scale = 1.0f;
        resourceOffset = 0;
    } else {
        scale = heightScale;
    }
    resource = ((Game215960Sprite *)sprite)->resource + resourceOffset;
    width = (u32)((Game215960Sprite *)sprite)->width * scale * uiScaleX;
    height = (u32)((Game215960Sprite *)sprite)->height * heightScale * uiScaleY;
    dtdy = 1024.0f / (heightScale * uiScaleY);
    dsdx = 1024.0f / (scale * uiScaleX);
    x = x * uiScaleX;
    y = y * uiScaleY;
    x -= (width * columns) >> 1;
    top = y - ((height * rows) >> 1);
    for (column = 0; column < columns; column++) {
        y = top;
        for (row = 0; row < rows; row++) {
            if (!continued) {
                address = textureResourceLoad(resource, &remaining, 3, 0);
            }
            if (address != (s32)0x80000000) {
                gDPPipeSync(dl++);
                gDPSetTextureImage(dl++, ((Game215960Sprite *)sprite)->format, texelSizeLoadType[((Game215960Sprite *)sprite)->size], 1, address);
                gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, blockSize - 1, 0);
                { Game215960Command *command = dl++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(((x + width) << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)(((y + height) << 2)), 0), 0, 12)); command->w1 = (_SHIFTL((0), 24, 3) | _SHIFTL(MAX((s16)((x << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)((y << 2)), 0), 0, 12)); { Game215960Command *command = dl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((0) - (((s16)((x << 2)) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)((x << 2)) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)((x << 2)) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((0) - ((((y << 2)) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)((y << 2)) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)((y << 2)) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { Game215960Command *command = dl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
            }
            y += height;
            if (remaining > 0x1000) {
                continued = 1;
                if (address != 0) {
                    address += (blockSize << ((Game215960Sprite *)sprite)->size) >> 1;
                }
                remaining -= (blockSize << ((Game215960Sprite *)sprite)->size) >> 1;
            } else {
                continued = 0;
                resource++;
            }
        }
        x += width;
    }
    gDPPipeSync(dl++);
    return dl;
}

typedef struct Game1ED90CObject {
    Game215960Command **original;
    Game215960Command *copies[4];
    u8 count;
    u8 flags;
    u8 pad16[6];
    void *field1C;
    void *field20;
    Game6C960Actor *actor;
    f32 matrices[2][16];
} Game1ED90CObject;

s32 func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
s32 func_1503F62C(s32, s32, Game215960Command ***, u8 *, void **, void **, Game6C960Actor **);
void func_150A7BC0(void *);

Game1ED90CObject *func_151ED90C(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    Game1ED90CObject *object;
    f32 *matrix0;
    f32 *matrix1;
    Game215960Command *src;
    Game215960Command *dst;
    s32 i;
    s32 j;
    s32 size;
    u32 opcode;

    object = (Game1ED90CObject *)func_10003C40(0xA8, 1, 0, 1);
    if (object == NULL) {
        return NULL;
    }
    object->flags = 1;
    if (func_1503F62C(arg0, arg1, &object->original, &object->count, &object->field1C, &object->field20,
                      &object->actor) != 0) {
        func_10004074((s32)object);
        return NULL;
    }
    matrix0 = object->matrices[0];
    func_150A7BC0(matrix0);
    matrix1 = object->matrices[1];
    func_150A7BC0(matrix1);
    object->actor->matrix0 = matrix0;
    object->actor->matrix1 = matrix1;
    func_1503F5B8(object->actor, 1, arg2, arg3, 0.0f, 0);
    for (i = 0; i < object->count; i++) {
        size = 0;
        src = object->original[i];
        do {
            opcode = (src->w0 >> 24) & 0xFF;
            src++;
            size += 8;
        } while (opcode != 0xDF);
        object->copies[i] = (Game215960Command *)func_10003C40(size, 1, 1, 1);
        if (object->copies[i] == NULL) {
            for (j = 0; j < i; j++) {
                func_10004074((s32)object->copies[j]);
            }
            func_10004074((s32)object);
            return NULL;
        }
    }
    for (i = 0; i < object->count; i++) {
        dst = object->copies[i];
        src = object->original[i];
        do {
            dst->w0 = src->w0;
            dst->w1 = src->w1;
            src++;
            opcode = (dst->w0 >> 24) & 0xFF;
            if (opcode == 0xEF) {
                dst->w0 &= 0xFFFEFFFF;
                dst->w1 = 0x5041C8;
            }
            if (opcode == 0xFC) {
                dst->w0 = 0;
            }
            dst++;
        } while (opcode != 0xDF);
    }
    return object;
}
void func_100043B4(void *, s32);

/* Descriptive role: ui_release_model_resources.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_151EDB58(void *uiModel) {
    s32 displayListIndex;
    void *displayListCursor;

    if (uiModel != 0) {
        func_1503F7B8(*(void **)((u8 *)uiModel + 0x24));
        func_100043B4(uiModel, 4);
        displayListIndex = 0;
        displayListCursor = uiModel; // FAKE: hand-incremented walker over the copies; indexing the copies array gives fdiff 1 (measured this pass, Q1683)
        if ((s32) *(u8 *)((u8 *)uiModel + 0x14) > 0) {
            do {
                func_100043B4(*(void **)((u8 *)displayListCursor + 4), 4);
                displayListIndex += 1;
                displayListCursor = (void *)((u8 *)displayListCursor + 4);
            } while (displayListIndex < (s32) *(u8 *)((u8 *)uiModel + 0x14));
        }
    }
}
void func_1503F4B0(void *);
extern u8 D_507[], D_508[], identityMtx[], D_80090110[], D_80090128[], D_800E0C38[];

Gfx *func_151EDBDC(Gfx *dl, Game1ED90CObject *object,
                                f32 x, f32 y, f32 scale) {
    s32 index;
    Gfx *original;
    s32 resource;
    s32 texture;

    original = dl;
    if (uiScaleX != 1.0f) {
        x *= uiScaleX;
        y *= uiScaleY;
        scale *= uiScaleX;
    }
    func_150A7BC0(object->matrices[drawBufferIndex]);
    object->matrices[drawBufferIndex][12] = x;
    object->matrices[drawBufferIndex][13] = y;
    object->matrices[drawBufferIndex][14] = -100.0f;
    object->matrices[drawBufferIndex][0] = scale;
    object->matrices[drawBufferIndex][5] = scale;
    object->matrices[drawBufferIndex][10] = scale;
    func_1503F4B0(object->actor);
    { Gfx *command = dl++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)identityMtx; }
    { Gfx *command = dl++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)D_800E0C38; }
    { Gfx *command = dl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_80090110; }
    { Gfx *command = dl++; command->words.w0 = 0xFC12FE25; command->words.w1 = 0xFFFFFBFD; }
    { Gfx *command = dl++; command->words.w0 = 0xD9000000; command->words.w1 = 0; }
    { Gfx *command = dl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x200404; }
    { Gfx *command = dl++; command->words.w0 = 0xFA000000; command->words.w1 = 0xFFFFFFFF; }
    { Gfx *command = dl++; command->words.w0 = 0xFB000000; command->words.w1 = (D_800E0C30 & 0xFF) | 0xFFFFFF00; }
    { Gfx *command = dl++; command->words.w0 = 0xF8000000; command->words.w1 = 0xFF; }
    { Gfx *command = dl++; command->words.w0 = 0xDB06000C; command->words.w1 = *(u32 *)((u8 *)object->actor + drawBufferIndex * 4 + 0x3E8); }
    { Gfx *command = dl++; command->words.w0 = 0xDB060004; command->words.w1 = (u32)object->field1C; }
    if ((s32)object == D_80090058) {
        if (--object->flags == 0) {
            object->flags = (randomU32() & 0x7F) + 15;
        }
        if (object->flags < 7) resource = (s32)D_507;
        else resource = (s32)D_508;
        texture = textureResourceLoad(resource, 0, 3, 0);
        if (texture == (s32)0x80000000) return original;
        { Gfx *command = dl++; command->words.w0 = 0xDB060018; command->words.w1 = texture; }
        { Gfx *command = dl++; command->words.w0 = 0xDB06001C; command->words.w1 = texture; }
    }
    for (index = 0; index < (s32)object->count; index++) {
        { Gfx *command = dl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)object->copies[index]; }
    }
    { Gfx *command = dl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_80090128; }
    return dl;
}
/* The 0x1A8 owner contains two text banks and thirty 12-byte resources. */
typedef struct {
    Game215960Command *commands;
} Game215960ResourceHeader;

typedef struct {
    Game215960Command *commands;
    Game215960ResourceHeader *allocation;
    void *dependencies;
} Game215960Resource;

typedef struct {
    u8 text[2][0x20];
    Game215960Resource resources[30];
} Game215960ResourceState;

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texture[2];
    u8 color[4];
} Game215960Vertex;

s32 func_10003C40(s32, s32, s32, s32);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(s32, s32, u32, s32, void *); // ORIG: u32 param 3: the target loads li a2,1 at 0x151EE034 instead of sharing the s32 compare's 1
extern Game215960Resource *textEntryKeyModels;
extern Game215960ResourceState *textEntryState;
extern s8 D_800E0C80;
extern s8 D_800E0C81;
extern s8 D_800E0C82;
extern s8 D_800E0C83;
extern s8 D_800E0C84;

/* Descriptive role: ui_text_entry_key_models_load.
 * Loads bank-09 entries 453..482 into thirty 12-byte resource records and
 * initializes text-entry state and model commands. Per-model load results
 * are dereferenced without a local failure check.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
void func_151EDF4C(void) {
    s32 resourceId;
    s32 index;
    Game215960ResourceHeader *resource;
    Game215960Command *command;
    s32 opcode;
    s32 pad[2];

    textEntryKeyModels = 0;
    textEntryState = (Game215960ResourceState *)func_10003C40(0x1A8, 1, 0, 0);
    if (textEntryState != 0) {
        textEntryKeyModels = textEntryState->resources;
        for (resourceId = 0x1C5, index = 0; resourceId != 0x1E3; resourceId++, index++) {
            resource = (Game215960ResourceHeader *)func_1502B6BC(0, 1, 0, 2, 9, resourceId);
            textEntryKeyModels[index].allocation = resource;
            textEntryKeyModels[index].commands = resource->commands;
            func_1510CE60((s32)textEntryKeyModels[index].commands, 0, 1, 0x3E,
                         &textEntryKeyModels[index].dependencies);
            command = textEntryKeyModels[index].commands;
            do {
                opcode = (command->w0 >> 24) & 0xFF;
                if (opcode == 1) {
                    command->w1 += (u32)resource;
                    {
                        Game215960Vertex *vertex = (Game215960Vertex *)(command->w1 | 0x80000000U);

                        vertex->color[0] = 0;
                        vertex->color[1] = 0;
                        vertex->color[2] = 0;
                        vertex->color[3] = 0xFF;
                        vertex++;
                        vertex->color[0] = 0;
                        vertex->color[1] = 0;
                        vertex->color[2] = 0;
                        vertex->color[3] = 0xFF;
                    }
                }
                if (opcode == 0xFC) {
                    command->w0 = 0xFC127E05;
                    command->w1 = 0xFFFFF3F8;
                }
                if (opcode == 0xEF) {
                    command->w0 |= 0x100000;
                    command->w1 = 0x0F0A4000;
                }
                command++;
            } while (opcode != 0xDF);
        }
        D_800E0C80 = 0;
        D_800E0C81 = 0;
        D_800E0C82 = 0;
        D_800E0C83 = 0;
        textEntryState->text[0][0] = 0;
        textEntryState->text[1][0] = 0;
        D_800E0C84 = 0;
    }
}
/* Descriptive role: ui_text_entry_update_and_draw.
 * Updates selection/text, evaluates submitted text against loaded tables,
 * and submits all thirty key display lists with selected-key state.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151EE184.s")
u32 func_1502B7F0(s32 *, s32, s32);
extern u8 D_7FB[], D_887[];
extern u8 menuOpacity;
extern u8 D_800E0C85;
extern s32 D_8009013C;

Game215960Command *func_151EEBE8(Game215960Command *dl, s32 entry) {
    s32 texture;

    gDPPipeSync(dl++);
    gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, menuOpacity);
    texture = textureResourceLoad((s32)D_7FB, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 48, 32, 0, G_TX_CLAMP, G_TX_MIRROR, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
        dl = func_151E86E4(dl, 0x190, 0x100, 0x250, 0x200, 0, 0, 0, 0x400, 0x400);
        dl = func_151E86E4(dl, 0x250, 0x100, 0x310, 0x200, 0, 0x5E0, 0, -0x400, 0x400);
    }
    gDPPipeSync(dl++);
    texture = textureResourceLoad((s32)D_887, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        dl = func_151E86E4(dl, 0x250, 0xBC, 0x290, 0xFC, 0, 0, 0, 0x400, 0x400);
        dl = func_151E86E4(dl, 0x180, 0xBC, 0x1D0, 0xFC, 0, 0x200, 0x200, 0x400, 0x400);
    }
    if (D_800E0C85 != entry + 1) {
        s32 table = 0;
        u16 *entries;

        if ((u32)entry < func_1502B7F0(&table, 1, 0x1D) >> 1) {
            entries = (u16 *)table;
            D_8009013C = entries[entry];
        } else {
            D_8009013C = 0;
        }
        func_10004074(table);
        D_800E0C85 = entry + 1;
    }
    if (D_8009013C != 0) {
        gDPPipeSync(dl++);
        dl = func_151ED430(dl, &D_8009013C, 0x94, 0x60, 1, 2, 1.0f, 0);
    }
    return dl;
}
extern s32 unlockFlags;

void func_151EEFF0(void) {
    unlockFlags = 0;
}

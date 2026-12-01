#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_1AC2F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1517F564
 * - func_1517FB9C
 * - func_15180580
 * - func_15181EE0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1AC2F0Color {
    u8 red;
    u8 green;
    u8 blue;
} Game1AC2F0Color;

extern Game1AC2F0Color screenFadeColor[];
extern u8 screenFadeOverride[];
extern s8 screenFadeOut[];
extern s32 screenFadeDuration[];
extern s32 screenFadeElapsed[];
void screenFadeStart(s32 red, s32 green, s32 blue, s32 duration, s8 fadeOut, s32 playerIndex) {
    Game1AC2F0Color *color;
    s8 *fadeOutFlag;

    fadeOutFlag = &screenFadeOut[playerIndex];
    if ((fadeOut != *fadeOutFlag) || (screenFadeElapsed[playerIndex] < screenFadeDuration[playerIndex]) || (screenFadeOverride[playerIndex] != 0)) {
        color = &screenFadeColor[playerIndex];
        color->green = (u8)green;
        color->blue = (u8)blue;
        color->red = (u8)red;
        screenFadeDuration[playerIndex] = duration;
        screenFadeElapsed[playerIndex] = 0;
        *fadeOutFlag = fadeOut;
        screenFadeOverride[playerIndex] = 0;
    }
}

s32 screenFadeAlpha(s32 playerIndex) {
    s32 intensity;

    if (screenFadeOverride[playerIndex] != 0) {
        intensity = screenFadeOverride[playerIndex];
    } else {
        if (screenFadeDuration[playerIndex] != 0) {
            intensity = (screenFadeElapsed[playerIndex] * 0xFF) / screenFadeDuration[playerIndex];
            intensity = (intensity < 0x100) ? intensity : 0xFF;
        } else {
            intensity = 0xFF;
        }
        if (screenFadeOut[playerIndex] == 0) {
            intensity = 0xFF - intensity;
        }
    }
    return intensity;
}

s32 screenFadeAlpha(s32);

s32 screenFadeIsOpaque(s32 playerIndex) {
    if (screenFadeAlpha(playerIndex) == 0xFF) {
        return 1;
    }
    return 0;
}
extern s32 maxPlayerIndex;
extern f32 D_800DDDC8[];

s32 func_1517EFDC(void) {
    s32 lastIndex;
    s32 player;
    s32 activeIndex;

    lastIndex = maxPlayerIndex;
    activeIndex = -1;
    player = 0;
    if (lastIndex >= 0) {
        do {
            if ((screenFadeAlpha(player) > 0) || (D_800DDDC8[player] > 0.0f)) {
                activeIndex += 1;
            }
            player += 1;
        } while ((lastIndex = maxPlayerIndex) >= player);
    }
    if (activeIndex == lastIndex) {
        return 1;
    }
    return 0;
}
typedef struct Game1AC2F0FillCommand {
    u32 word0;
    u32 word1;
} Game1AC2F0FillCommand;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 screenOverlayFill(s32 list, s32 alpha, s32 red, s32 green, s32 blue, s32 viewport_index) {
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)list; list += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)list; list += sizeof(Game1AC2F0FillCommand); command->word0 = 0xFCFFFFFF; command->word1 = 0xFFFDF6FB; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)list; list += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(0, 0, 8); command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(alpha, 0, 8); }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)list; list += sizeof(Game1AC2F0FillCommand); command->word0 = 0xEF002CFF; command->word1 = 0x00504344; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)list; list += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(((GameRenderView *)((u8 *)renderViews + viewport_index * 0x180))->bottom, 2, 10) | _SHIFTL(((GameRenderView *)((u8 *)renderViews + viewport_index * 0x180))->right, 14, 10); command->word1 = _SHIFTL(((GameRenderView *)((u8 *)renderViews + viewport_index * 0x180))->top, 2, 10) | _SHIFTL(((GameRenderView *)((u8 *)renderViews + viewport_index * 0x180))->left, 14, 10); }
    return list;
}

s32 screenOverlayFill(s32, s32, s32, s32, s32, s32);

s32 screenFadeDraw(s32 list, s32 playerIndex) {
    s32 intensity;
    Game1AC2F0Color *color;

    intensity = screenFadeAlpha(playerIndex);
    if (intensity == 0) {
        return list;
    }
    color = &screenFadeColor[playerIndex];
    return screenOverlayFill(list, intensity, color->red, color->green,
                          color->blue, playerIndex);
}
extern s32 frameTicks;

s32 screenFadeIsDone(s32 playerIndex) {
    if (screenFadeElapsed[playerIndex] >= screenFadeDuration[playerIndex]) {
        return 1;
    }
    return 0;
}
void screenFadeUpdate(s32 playerIndex) {
    if (screenFadeElapsed[playerIndex] != screenFadeDuration[playerIndex]) {
        screenFadeElapsed[playerIndex] += frameTicks;
    }
}
extern Game1AC2F0Color screenTintColor[];
extern s8 screenTintIntensity[];
extern u16 screenTintTimer[];

void screenTintStart(s32 red, s32 green, s32 blue, s32 intensity, s32 duration, s32 playerIndex) {
    Game1AC2F0Color *color = &screenTintColor[playerIndex];

    color->red = red;
    color->green = green;
    color->blue = blue;
    screenTintIntensity[playerIndex] = intensity;
    screenTintTimer[playerIndex] = duration;
}
s32 screenTintDraw(s32 list, s32 playerIndex) {
    s32 intensity;
    u8 *color;
    u8 *intensityEntry = (u8 *)screenTintIntensity + playerIndex;

    if (*(u16 *)((u8 *)screenTintTimer + (playerIndex * 2)) == 0) {
        return list;
    }
    intensity = *intensityEntry;
    if (intensity == 0) {
        return list;
    }
    color = (u8 *)screenTintColor + (playerIndex * 3);
    return screenOverlayFill(list, (s32)intensity, color[0], color[1], color[2], playerIndex);
}
extern s8 screenPulsePhaseRate;
extern s8 screenPulsePhase;
extern s8 screenPulseColorIndex;
extern s8 screenPulseIntensity;
extern s8 screenPulseOscillates;
extern s16 screenPulseTimer;
extern u8 screenPulseColors[][6];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1517F564 CURRENT (3177) */
s32 func_1517F564(s32 arg0) {
    f32 fraction;
    f32 scale;
    f32 red;
    f32 green;
    f32 blue;
    s32 intensity;
    u8 *colors;
    u8 red0;
    u8 green0;
    u8 blue0;

    if ((u16)screenPulseTimer == 0) {
        return arg0;
    }
    if ((u8)screenPulseIntensity == 0) {
        return arg0;
    }
    intensity = (u8)screenPulseIntensity;
    if ((u8)screenPulseOscillates != 0) {
        scale = (func_15048A40((u8)screenPulsePhase, intensity) + 1.0f) * 0.5f;
        intensity = (s32)((f32)(u8)screenPulseIntensity * scale);
        fraction = 0.0f;
    }
    colors = screenPulseColors[(u8)screenPulseColorIndex];
    red0 = colors[0];
    red = (f32)red0 + (f32)(colors[3] - red0) * fraction;
    green0 = colors[1];
    green = (f32)green0 + (f32)(colors[4] - green0) * fraction;
    blue0 = colors[2];
    blue = (f32)blue0 + (f32)(colors[5] - blue0) * fraction;
    return screenOverlayFill(arg0, intensity, (s32)red, (s32)green, (s32)blue, 0);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1517F564 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_1517F564.s")

void screenPulseStart(s32 colorIndex, s32 duration, s32 rate, s32 intensity, s32 pulse) {
    screenPulseTimer = duration;
    screenPulsePhaseRate = rate;
    screenPulsePhase = 0;
    screenPulseColorIndex = colorIndex;
    screenPulseIntensity = intensity;
    screenPulseOscillates = (s8) pulse;
}

void screenTintUpdate(void) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (frameTicks < screenTintTimer[i]) {
            screenTintTimer[i] -= frameTicks;
        } else {
            screenTintTimer[i] = 0;
        }
    }
}
void screenPulseUpdate(void) {
    u32 remaining;
    s32 elapsed;

    if ((u16) screenPulseTimer != 0) {
        elapsed = frameTicks;
        remaining = (u16)screenPulseTimer;
        if (elapsed < (s32)remaining) {
            screenPulseTimer = (u32)(u16) screenPulseTimer - (u32)elapsed;
        } else {
            screenPulseTimer = 0;
        }
        screenPulsePhase = (u32)(u8) screenPulsePhase + ((u32)(u8) screenPulsePhaseRate * (u32)elapsed);
    }
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern u8 viewProjectionMatrix[];
extern u8 projectedScreenOffset[];

void screenProjectPoint(s32 screenSpace, f32 inX, f32 inY, f32 inZ, s32 viewportIndex) {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    GameRenderView *view;
    f32 *output;

    if (screenSpace == 0) {
        func_150A7A00((void *)((u32)viewProjectionMatrix + ((u32)viewportIndex << 6)), inX, inY, inZ, &x, &y, &z, &w);
        if (w == 0.0f) {
            w = 1.0f;
        }
        view = (GameRenderView *)((u8 *)renderViews + (u32)viewportIndex * 0x180U);
        x = (view->field0C * x) / w;
        y = (view->field10 * y) / w;
        x += view->field0C;
        y = view->field10 - y;
        x += view->left;
        y += view->top;
    } else {
        x = inX;
        y = inY;
        view = (GameRenderView *)((u8 *)renderViews + (u32)viewportIndex * 0x180U);
    }
    if (x > 10000.0f) {
        x = 10000.0f;
    } else if (x < -10000.0f) {
        x = -10000.0f;
    }
    if (y > 10000.0f) {
        y = 10000.0f;
    } else if (y < -10000.0f) {
        y = -10000.0f;
    }
    output = (f32 *)(projectedScreenOffset + viewportIndex * 8);
    output[0] = x - view->field0C;
    output[1] = y - view->field10;
}
void *screenFillRectCommand(Game1AC2F0FillCommand *list, s32 x1, s32 y1, s32 x2, s32 y2, s32 viewport_index) {
    s32 left;
    s32 bottom;
    s32 top;
    s32 right;
    s32 clamped;
    GameRenderView *view;

    if (x2 < x1) {
        left = x1;
        x1 = x2;
        x2 = left;
    }
    if (y2 < y1) {
        left = y1;
        y1 = y2;
        y2 = left;
    }
    view = (GameRenderView *)((u8 *)renderViews + viewport_index * 0x180);
    left = (s32)view->left;
    top = (s32)view->top;
    right = (s32)view->right;
    bottom = (s32)view->bottom;
    if ((y1 >= bottom) || (top >= y2) || (x1 >= right) || (left >= x2)) {
        return list;
    }
    clamped = x1 < left ? left : (right < x1 ? right : x1);
    x1 = clamped;
    clamped = y1 < top ? top : (bottom < y1 ? bottom : y1);
    y1 = clamped;
    clamped = x2 < left ? left : (right < x2 ? right : x2);
    x2 = clamped;
    clamped = y2 < top ? top : (bottom < y2 ? bottom : y2);
    { Game1AC2F0FillCommand *command = list++; command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(x2, 14, 10) | _SHIFTL(clamped, 2, 10); command->word1 = _SHIFTL(x1, 14, 10) | _SHIFTL(y1, 2, 10); }
    return list;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_1517FB9C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_15180580.s")
typedef struct Game1AC2F0Mode {
    u8 unknown000[0x120];
    u8 state;
    u8 unknown121[3];
    s16 timer;
} Game1AC2F0Mode;

typedef struct Game1AC2F0Player {
    s32 kind;
    u8 unknown004[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown020[0x130];
    f32 height;
    u8 unknown154[0x80];
    u8 *model;
    u8 unknown1D8[0x144];
    Game1AC2F0Mode *mode;
    u8 unknown320[0xC];
} Game1AC2F0Player;

void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern f32 D_800A7260[];
extern f32 D_800A7270[];
extern u8 levelJustLoaded;
extern Game1AC2F0Player actors[];
extern u8 D_800DDD70[];
extern u8 D_800DDD74[];
extern u16 D_800DDD80[];
extern f32 D_800DDDD8[];
extern u8 D_800DDE20[];
extern u8 D_800DDE3C[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151814FC(void) {
    s32 i;
    Game1AC2F0Player *player;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (D_800DDE20[i] != 0) {

            player = &actors[i];
            D_800DDDC8[i] += D_800DDDD8[i] * frameTicks;
            if (player->mode == NULL) {
                D_800DDDC8[i] = 1.0f;
            } else if (player->mode->state == 3) {
                if (D_800A7260[maxPlayerIndex] <= D_800DDDC8[i]) {
                    D_800DDDC8[i] = D_800A7260[maxPlayerIndex];
                    player->mode->state = 4;
                    D_800DDD70[i] = 30;
                    D_800DDD74[i] = 0;
                }
            } else if (player->mode->state == 4) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= frameTicks) {
                        D_800DDD70[i] -= frameTicks;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] += frameTicks * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    D_800DDDC8[i] = D_800A7260[maxPlayerIndex] + scale * func_15048A40(D_800DDD74[i]);
                } else {
                    D_800DDDC8[i] = D_800A7260[maxPlayerIndex];
                    player->mode->state = 5;
                }
            } else if (player->mode->state == 5) {
                D_800DDDC8[i] = D_800A7260[maxPlayerIndex];
            } else if (player->mode->state == 6) {
                D_800DDDD8[i] = 0.009f;
                if (D_800A7270[maxPlayerIndex] <= D_800DDDC8[i]) {
                    D_800DDDC8[i] = D_800A7270[maxPlayerIndex];
                    player->mode->state = 7;
                    player->mode->timer = 30;
                    D_800DDDD8[i] = 0.0f;
                }
            } else if (player->mode->state == 8) {
                D_800DDDD8[i] = 0.004f;
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDC8[i] = 1.0f;
                    player->mode->state = 9;
                }
            }
        } else if (D_800DDE3C[i] != 0) {
            Game1AC2F0Player *actor;
            f32 x;
            f32 y;
            f32 z;
            f32 prevX;
            f32 prevY;
            f32 rate;
            f32 diff;
            f32 step;
            s32 sign;

            actor = &actors[i];
            D_800DDDC8[i] += D_800DDDD8[i] * frameTicks;
            if (actor->model != NULL) {
                u8 *model;
                f32 height;

                model = actor->model;
                if (actor->kind == 1) {
                    model += 0x300;
                }
                height = actor->height * 40.0f;
                matrixTransformPoint(model, 0.0f, height, 0.0f, &x, &y, &z);
            } else {
                x = actor->x;
                y = actor->y;
                z = actor->z;
            }
            prevX = ((f32 *)(projectedScreenOffset + i * 8))[0];
            prevY = ((f32 *)(projectedScreenOffset + i * 8))[1];
            screenProjectPoint(0, x, y, z, i);
            x = ((f32 *)(projectedScreenOffset + i * 8))[0];
            y = ((f32 *)(projectedScreenOffset + i * 8))[1];
            if (levelJustLoaded != 0) {
                rate = 1.0f;
            } else {
                rate = 0.05f;
            }
            diff = x - prevX;
            step = diff;
            if (fabsf(diff) > 15.0f) {
                sign = (diff < 0) ? -1 : 1;
                step = sign * 15.0f;
                prevX = x - step;
            }
            step *= rate;
            prevX += step;
            diff = y - prevY;
            step = diff;
            if (fabsf(diff) > 11.25f) {
                sign = (diff < 0) ? -1 : 1;
                step = sign * 11.25f;
                prevY = y - step;
            }
            step *= rate;
            prevY += step;
            ((f32 *)(projectedScreenOffset + i * 8))[0] = prevX;
            ((f32 *)(projectedScreenOffset + i * 8))[1] = prevY;
            if (D_800DDE3C[i] == 1) {
                if (D_800DDDC8[i] <= 0.9f) {
                    D_800DDD70[i] = 30;
                    D_800DDDC8[i] = 0.9f;
                    D_800DDDD8[i] = 0.0f;
                    D_800DDE3C[i] = 2;
                }
            } else if (D_800DDE3C[i] == 2) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= frameTicks) {
                        D_800DDD70[i] -= frameTicks;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] -= frameTicks * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    D_800DDDC8[i] = func_15048A40(D_800DDD74[i]) * scale + 0.9f;
                } else {
                    D_800DDDC8[i] = 0.9f;
                    D_800DDE3C[i] = 3;
                    D_800DDD80[i] = 60;
                }
            } else if (D_800DDE3C[i] == 3) {
                if (frameTicks < D_800DDD80[i]) {
                    D_800DDD80[i] -= frameTicks;
                } else {
                    D_800DDE3C[i] = 4;
                    D_800DDDD8[i] = -0.009f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDE3C[i] = 0;
                D_800DDDC8[i] = 0.0f;
            }
        } else if (D_800DDDD8[i] != 0.0f) {
            f32 speed;

            speed = D_800DDDD8[i];
            if (speed > 0.0f) {
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDD8[i] = 0.0f;
                    D_800DDDC8[i] = 1.0f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDDD8[i] = 0.0f;
                D_800DDDC8[i] = 0.0f;
            }
            D_800DDDC8[i] += D_800DDDD8[i] * frameTicks;
        }
    }
}
extern f32 D_800DDDC8[];

s32 func_15181CC8(s32 playerIndex) {
    if (D_800DDDC8[playerIndex] == 0.0f) {
        return 1;
    }
    return 0;
}
typedef struct Game1AC2F0Vector {
    f32 field_0;
    f32 field_4;
} Game1AC2F0Vector;

extern f32 D_800A72AC;
extern f32 D_800DDDD8[];
extern s8 D_800DDE1C[];

void func_15181D00(s32 playerIndex, s32 active) {
    Game1AC2F0Vector *vector;

    if (active == 0) {
        D_800DDDC8[playerIndex] = 0.0f;
    } else {
        D_800DDDD8[playerIndex] = 0.0f;
        vector = (Game1AC2F0Vector *)(projectedScreenOffset + (playerIndex * 8));
        D_800DDDC8[playerIndex] = D_800A72AC;
        vector->field_0 = 0.0f;
        vector->field_4 = 0.0f;
    }
    D_800DDE1C[playerIndex] = active;
}
extern f32 D_800A72B0;
extern f32 D_800DDDD8[];
extern f32 D_800DDDC8[];
extern u8 D_800DDE20[];

void func_15181D70(s32 playerIndex) {
    void *offset;

    D_800DDDD8[playerIndex] = D_800A72B0;
    D_800DDDC8[playerIndex] = 0.0f;
    offset = projectedScreenOffset + (playerIndex * 8);
    *(f32 *)offset = 0.0f;
    *(f32 *)((u8 *)offset + 4) = 0.0f;
    D_800DDE20[playerIndex] = 1;
}
extern f32 D_800DDDD8[];
extern u8 D_800DDE20[];

void func_15181DC8(s32 playerIndex) {
    f32 temp_ft0;
    f32 *pair;

    temp_ft0 = 0.0f;
    D_800DDDD8[playerIndex] = 0;
    D_800DDDC8[playerIndex] = temp_ft0;
    pair = (f32 *)(projectedScreenOffset + playerIndex * 8);
    pair[0] = temp_ft0;
    pair[1] = temp_ft0;
    D_800DDE20[playerIndex] = 0;
}
extern f32 D_800A72B4;
extern u8 multiplayerActive;
extern u8 D_800DDE3C[];

void func_15181E18(s32 playerIndex) {
    Game1AC2F0Color *color;
    void *offset;

    if (multiplayerActive != 0) {
        color = &screenFadeColor[playerIndex];
        color->red = 0;
        color->green = 0;
        color->blue = 0;
        screenFadeDuration[playerIndex] = 0x19;
        screenFadeElapsed[playerIndex] = 0;
        screenFadeOut[playerIndex] = 0;
        screenFadeOverride[playerIndex] = 0;
        return;
    }
    D_800DDE3C[playerIndex] = 1;
    D_800DDDC8[playerIndex] = 1.0f;
    offset = (playerIndex * 8) + projectedScreenOffset;
    *(f32 *)offset = 0.0f;
    *(f32 *)((u8 *)offset + 4) = 0.0f;
    D_800DDDD8[playerIndex] = D_800A72B4;
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_15181EE0 CURRENT (8017) */
typedef struct Game1AC2F0RectView {
    u8 unknown00[4];
    f32 width;
    f32 field08;
    u8 unknown0C[0x18];
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
} Game1AC2F0RectView;

s32 textureResourceLoad(s32, s32 *, s32, s32);
extern s32 D_800902C8;
extern s32 D_800902CC;
extern f32 D_800A72B8;
extern f32 D_800A72BC;
extern f32 D_800A72C0;
extern f32 *D_800DDE18;

Gfx *func_15181EE0(Gfx *gdl) {
    f32 topf;
    s16 left;
    s16 bottom;
    s16 right;
    s32 y1;
    s32 y2;
    s32 dsdx;
    f32 alpha;

    if (D_800DDE18 == NULL) {
        return gdl;
    }
    alpha = *D_800DDE18 * D_800A72B8;
    alpha = (alpha < 0.0f) ? 0.0f : ((alpha > 1.0f) ? 1.0f : alpha);
    if (alpha == 0.0f) {
        return gdl;
    }
    gDPPipeSync(gdl++);
    gDPSetFillColor(gdl++, 0x10001);
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gdl++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetOtherMode(gdl++, 0x302C0F, 4);
    bottom = ((Game1AC2F0RectView *)renderViews)->bottom;
    left = ((Game1AC2F0RectView *)renderViews)->left;
    topf = ((Game1AC2F0RectView *)renderViews)->top;
    right = ((Game1AC2F0RectView *)renderViews)->right;
    y1 = (topf - 30.0f) +
         ((((Game1AC2F0RectView *)renderViews)->field08 * D_800A72BC) + 30.0f) * alpha;
    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left, (s16)topf, right, (s16)y1, 0);
    y2 = (((Game1AC2F0RectView *)renderViews)->bottom + 30.0f) -
         ((((Game1AC2F0RectView *)renderViews)->field08 * (1.0f - D_800A72C0)) + 30.0f) * alpha;
    gdl = screenFillRectCommand((Game1AC2F0FillCommand *)gdl, left, (s16)y2, right, bottom, 0);
    gDPPipeSync(gdl++);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetOtherMode(gdl++, 0x2CFF, 0x5011C4);
    gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFFF3F9);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, textureResourceLoad(D_800902C8, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    dsdx = (128.0f / ((Game1AC2F0RectView *)renderViews)->width) * 1024.0f;
    gSPScisTextureRectangle(gdl++, left << 2, (s16)y1 << 2, right << 2, (s16)(y1 + 30) << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, textureResourceLoad(D_800902CC, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    gSPScisTextureRectangle(gdl++, left << 2, (s16)(y2 - 30) << 2, right << 2, (s16)y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    gSPSetGeometryMode(gdl++, G_ZBUFFER);
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15181EE0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_15181EE0.s")
void *func_10022EC0(void *, const void *, u32);

typedef struct Game1AC2F0FlashPayload {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 player;
    s16 step;
} Game1AC2F0FlashPayload;

typedef struct Game1AC2F0Flash {
    u8 pad0[0xE];
    s16 lifetime;
    u8 pad10[0x18];
    Game1AC2F0FlashPayload payload;
} Game1AC2F0Flash;

void screenFlashSpawn(u8 red, u8 green, u8 blue, u8 alpha, s16 duration,
                   u8 player, u8 arg6, s32 arg7) {
    void *result;
    Game1AC2F0FlashPayload payload;

    if (duration <= 0) {
        return;
    }
    payload.red = red;
    payload.green = green;
    payload.blue = blue;
    payload.alpha = alpha;
    payload.player = player;
    payload.step = alpha / duration;
    result = effectTimedCreate(duration, -1, 0x39, 3, 1, 0, 8, arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &payload, 8);
    }
}

void screenFlashUpdate(Game1AC2F0Flash *flash) {
    flash->payload.alpha = flash->payload.step * flash->lifetime;
}
s32 screenOverlayFill(s32, s32, s32, s32, s32, s32);  /* extern */

s32 screenFlashDraw(s32 list, Game1AC2F0Flash *flash, s16 player) {
    Game1AC2F0FlashPayload *payload;

    payload = &flash->payload;
    if (player == flash->payload.player) {
        list = screenOverlayFill(list, payload->alpha,
                                payload->red,
                                payload->green,
                                payload->blue,
                                payload->player);
    }
    return list;
}

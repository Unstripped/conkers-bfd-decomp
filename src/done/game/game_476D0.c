#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_476D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

s32 func_10003C40(s32, s32, s32, s32);
void func_150006E0(s32);
void func_1501A8C0(s32, s32, s32, s16);
void func_1510B070(s32);
extern s32 maxPlayerIndex;
extern s32 viewportStaging;
extern s32 D_800BE63C;
extern s32 currentLevel;
extern f32 D_800968E0;
extern f32 twoPlayerViewWidthScale;
extern s8 gfxListReinitPending;
extern s8 gfxTaskViewCountPending;
extern s8 D_800BE635;

void func_1501A220(s32 playerLimit, s32 arg1) {
    f32 temp_fv0;
    f32 scaled;
    s32 temp_ft4;
    s32 temp_s1;
    s32 viewCount;
    s32 viewIndex;

    maxPlayerIndex = playerLimit;
    temp_s1 = maxPlayerIndex;
    if (playerLimit == 0) {
        viewCount = 1;
    } else {
        viewCount = temp_s1 + 2;
    }
    renderViews = (GameRenderView *)func_10003C40(viewCount * 0x180, 1, 1, 0);
    viewportStaging = func_10003C40(viewCount * 0x10, 1, 1, 0);
    if (maxPlayerIndex == 1) {
        temp_fv0 = (f32)D_800BE63C - 2.0f;
        scaled = temp_fv0 * D_800968E0;
        temp_ft4 = (s32)scaled;
        twoPlayerViewWidthScale = (f32)(temp_ft4 - (temp_ft4 % 4)) / temp_fv0;
    }
    func_150006E0(currentLevel);
    temp_s1 = maxPlayerIndex;
    viewIndex = 0;
    if (temp_s1 >= 0) {
        do {
            func_1501A8C0(viewIndex, temp_s1, 0x3FF, 0);
            temp_s1 = maxPlayerIndex;
            viewIndex += 1;
        } while (temp_s1 >= viewIndex);
    }
    if (temp_s1 != 0) {
        func_1501A8C0(viewIndex, 0, 0x3FF, 0);
    }
    gfxTaskViewCountPending = 1;
    gfxListReinitPending = 1;
    D_800BE635 = 0;
    func_1510B070(arg1);
}
extern u8 D_8002C930;
extern s32 depthBuffer;
typedef union Game476D0DisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} Game476D0DisplayCommand;

extern Game476D0DisplayCommand *gfxListBuffers[];
extern Game476D0DisplayCommand *gfxListBodyStart[];

void func_1501A39C(void) {
    s32 i;
    Game476D0DisplayCommand *gdl;

    for (i = 0; i < 2; i++) {
        gdl = gfxListBuffers[i];
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xDB060000; command->words.word1 = 0; }
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xDB060000; command->words.word1 = 0; }
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xDE000000; command->words.word1 = (u32)&D_8002C930; }
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xFE000000; command->words.word1 = depthBuffer; }
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xDC080008; command->words.word1 = (u32)&renderViews[0].viewports[i]; }
        gfxListBodyStart[i] = gdl;
    }
}
/* Call context: func_1501AF44: unique active project prototype */
void func_1501AF44(f32 *, f32 *, f32 *, f32 *);
extern s32 framebufferWidth;
extern s32 framebufferHeight;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game476D0DisplayCommand *viewScissorEmit(Game476D0DisplayCommand *gdl, s16 viewIndex, s32 arg2, s32 arg3, s32 bottomLimit, s32 arg5) {
    { Game476D0DisplayCommand *command = gdl++; command->words.word0 = 0xE7000000; command->words.word1 = 0; }
    if (viewIndex == 0xFF) {
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(0) * 4.0f), 0, 12); command->words.word1 = _SHIFTL(arg5, 24, 2) | _SHIFTL((s32)((f32)(framebufferWidth - 2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(framebufferHeight) * 4.0f), 0, 12); }
    } else {
        f32 ulx;
        f32 lrx;
        f32 uly;
        f32 lry;
        u8 *record;

        record = (u8 *)renderViews + viewIndex * 0x180;
        ulx = *(f32 *)(record + 0x2C);
        lrx = *(f32 *)(record + 0x30);
        uly = *(f32 *)(record + 0x24);
        if (bottomLimit != 0) {
            if ((f32)bottomLimit < *(f32 *)(record + 0x28)) {
                lry = (f32)bottomLimit;
            } else {
                lry = *(f32 *)(record + 0x28);
            }
        } else {
            lry = *(f32 *)(record + 0x28);
        }
        func_1501AF44(&ulx, &uly, &lrx, &lry);
        { Game476D0DisplayCommand *command = gdl++; command->words.word0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(ulx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(uly) * 4.0f), 0, 12); command->words.word1 = _SHIFTL(arg5, 24, 2) | _SHIFTL((s32)((f32)(lrx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(lry) * 4.0f), 0, 12); }
    }
    return gdl;
}
extern s32 framebuffers[];
extern u8 drawBufferIndex;

Game476D0DisplayCommand *drawBufferColorImageEmit(Game476D0DisplayCommand *gdl) {
    {
        Game476D0DisplayCommand *command = gdl++;

        command->words.word0 = ((framebufferWidth - 1) & 0xFFF) | 0xFF100000;
        command->words.word1 = framebuffers[drawBufferIndex];
    }
    return gdl;
}

Game476D0DisplayCommand *fillRectEmit(Game476D0DisplayCommand *gdl, s32 ulx, s32 uly, s32 lrx, s32 lry) {
    if (ulx < 3) {
        ulx = 2;
    }
    if (uly <= 0) {
        uly = 0;
    }
    if (lrx >= framebufferWidth - 2) {
        lrx = framebufferWidth - 2;
    }
    if (lry >= framebufferHeight) {
        lry = framebufferHeight;
    }
    { Game476D0DisplayCommand *command = gdl++; command->words.word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(lrx, 14, 10) | _SHIFTL(lry, 2, 10); command->words.word1 = _SHIFTL(ulx, 14, 10) | _SHIFTL(uly, 2, 10); }
    return gdl;
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern u8 viewProjectionMatrix[];

void func_1501A764(s16 viewIndex, f32 arg1, f32 arg2, f32 arg3, f32 *outX,
                   f32 *outY, f32 *outZ) {
    f32 clipX;
    f32 clipY;
    f32 clipZ;
    f32 clipW;
    func_150A7A00(&viewProjectionMatrix[viewIndex << 6], arg1, arg2, arg3,
                   &clipX, &clipY, &clipZ, &clipW);
    clipW = 1.0f / clipW;
    *outX = renderViews[viewIndex].center_x +
            ((renderViews[viewIndex].field0C + 5.0f) * clipX * clipW);
    *outY = renderViews[viewIndex].center_y -
            ((renderViews[viewIndex].field10 + 5.0f) *
             clipY * clipW);
    arg3 = clipZ * clipW;
    *outZ = (arg3 *
             (f32)renderViews[viewIndex].viewports[drawBufferIndex].vp.vscale[2] +
             (f32)renderViews[viewIndex].viewports[drawBufferIndex].vp.vtrans[2]) * 32.0f;
}
s32 func_1501AE94(s32);
void func_1501B0A0(s32, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void viewSetFovPending(s32, f32, f32, f32);
extern s32 viewportLayoutWidths[];
extern s32 viewportLayoutHeights[];
extern f32 D_80082FA8[];
extern f32 D_800968E4;
extern f32 D_800968E8;
extern f32 D_800968EC;
extern f32 D_800968F0;
extern s8 viewPlayerIndex[];
extern s16 viewportCenters[][5][2];

void func_1501A8C0(s32 viewIndex, s32 layout, s32 depthRange, s16 arg3) {
    f32 angle;
    s32 half;
    f32 ratio;
    f32 aspect;
    f32 sine;

    renderViews[viewIndex].width = (f32)viewportLayoutWidths[layout];
    *(f32 *)renderViews[viewIndex].unknown08 = (f32)viewportLayoutHeights[layout];
    if (layout != 0) {
        renderViews[viewIndex].width -= 2.0f;
        *(f32 *)renderViews[viewIndex].unknown08 -= 2.0f;
    }
    renderViews[viewIndex].base_x = D_80082FA8[layout];
    renderViews[viewIndex].base_y = 2.0f;
    if (layout == 1) {
        renderViews[viewIndex].width *= twoPlayerViewWidthScale;
        renderViews[viewIndex].scale_x = D_800968E4 * twoPlayerViewWidthScale;
        renderViews[viewIndex].scale_y = 50.0f;
    } else {
        renderViews[viewIndex].scale_x = D_800968E8;
        renderViews[viewIndex].scale_y = 50.0f;
    }
    renderViews[viewIndex].value_x = renderViews[viewIndex].scale_x;
    renderViews[viewIndex].value_y = renderViews[viewIndex].scale_y;
    *(f32 *)renderViews[viewIndex].unknown60 = renderViews[viewIndex].width / *(f32 *)renderViews[viewIndex].unknown08;
    renderViews[viewIndex].field0C = renderViews[viewIndex].width * 0.5f;
    renderViews[viewIndex].field10 = *(f32 *)renderViews[viewIndex].unknown08 * 0.5f;
    renderViews[viewIndex].center_x = viewportCenters[layout][viewIndex][0];
    renderViews[viewIndex].center_y = viewportCenters[layout][viewIndex][1];
    renderViews[viewIndex].left = renderViews[viewIndex].center_x - renderViews[viewIndex].field0C;
    renderViews[viewIndex].top = renderViews[viewIndex].center_y - renderViews[viewIndex].field10;
    renderViews[viewIndex].right = renderViews[viewIndex].center_x + renderViews[viewIndex].field0C;
    renderViews[viewIndex].bottom = renderViews[viewIndex].center_y + renderViews[viewIndex].field10;
    if (arg3 != 0) {
        func_1501B0A0(viewIndex, layout);
    } else {
        ratio = (f32)viewportLayoutWidths[0] / (f32)viewportLayoutHeights[0];
        aspect = renderViews[viewIndex].width / *(f32 *)renderViews[viewIndex].unknown08;
        renderViews[viewIndex].relativeWidth = (renderViews[viewIndex].width / (f32)viewportLayoutWidths[0]) * (ratio / aspect);
        renderViews[viewIndex].relativeHeight = *(f32 *)renderViews[viewIndex].unknown08 / (f32)viewportLayoutHeights[0];
    }
    half = depthRange >> 1;
    angle = renderViews[viewIndex].scale_x * 0.5f * D_800968EC;
    sine = func_15047D60(angle);
    *(f32 *)renderViews[viewIndex].unknown7C = sine / (func_15047C00(angle) * renderViews[viewIndex].field0C);
    angle = renderViews[viewIndex].scale_y * 0.5f * D_800968F0;
    sine = func_15047D60(angle);
    *(f32 *)(renderViews[viewIndex].unknown7C + 4) = sine / (func_15047C00(angle) * renderViews[viewIndex].field10);
    ((Vp *)viewportStaging)[viewIndex].vp.vscale[0] = 2.0f * (renderViews[viewIndex].width + 10.0f);
    ((Vp *)viewportStaging)[viewIndex].vp.vscale[1] = 2.0f * (*(f32 *)renderViews[viewIndex].unknown08 + 10.0f);
    ((Vp *)viewportStaging)[viewIndex].vp.vscale[2] = half;
    ((Vp *)viewportStaging)[viewIndex].vp.vscale[3] = 0;
    ((Vp *)viewportStaging)[viewIndex].vp.vtrans[0] = renderViews[viewIndex].center_x * 4.0f;
    ((Vp *)viewportStaging)[viewIndex].vp.vtrans[1] = renderViews[viewIndex].center_y * 4.0f;
    ((Vp *)viewportStaging)[viewIndex].vp.vtrans[2] = half;
    ((Vp *)viewportStaging)[viewIndex].vp.vtrans[3] = 0;
    renderViews[viewIndex].viewports[drawBufferIndex] = ((Vp *)viewportStaging)[viewIndex];
    renderViews[viewIndex].viewports[!drawBufferIndex] = renderViews[viewIndex].viewports[drawBufferIndex];
    renderViews[viewIndex].field84 = 1.0f;
    renderViews[viewIndex].unknown00[1] = func_1501AE94(viewIndex);
    func_1501AF44(&renderViews[viewIndex].left, &renderViews[viewIndex].top, &renderViews[viewIndex].right, &renderViews[viewIndex].bottom);
    viewSetFovPending(viewIndex, 0.0f, 0.0f, renderViews[viewIndex].field84);
    viewPlayerIndex[viewIndex] = viewIndex;
}

s32 func_1501AE94(s32 viewIndex) {
    void *view;
    f32 upper_a;
    f32 upper_b;

    upper_a = (f32) framebufferWidth - 2.0f;
    upper_b = (f32) framebufferHeight;
    view = (void *)((s32)renderViews + (viewIndex * 0x180));
    if ((*(f32 *)((u8 *)view + 0x2C) < 2.0f) || (upper_a < *(f32 *)((u8 *)view + 0x30))) {
        return 0;
    }
    if ((*(f32 *)((u8 *)view + 0x24) < 0.0f) || (upper_b < *(f32 *)((u8 *)view + 0x28))) {
        return 0;
    }
    return 1;
}
void func_1501AF44(f32 *left, f32 *top, f32 *right, f32 *bottom) {
    f32 leftValue;
    f32 rightValue;
    f32 topValue;
    f32 bottomValue;
    f32 maxX;
    f32 maxXRight;
    f32 maxY;
    f32 maxYBottom;
    f32 leftClamped;
    f32 rightClamped;
    f32 topClamped;
    f32 bottomClamped;

    leftValue = *left;
    if (leftValue < 2.0f) {
        *left = 2.0f;
    } else {
        maxX = (f32) framebufferWidth - 2.0f;
        if (maxX < leftValue) {
            leftClamped = maxX;
        } else {
            leftClamped = leftValue;
        }
        *left = leftClamped;
    }
    rightValue = *right;
    if (rightValue < 2.0f) {
        *right = 2.0f;
    } else {
        maxXRight = (f32) framebufferWidth - 2.0f;
        if (maxXRight < rightValue) {
            rightClamped = maxXRight;
        } else {
            rightClamped = rightValue;
        }
        *right = rightClamped;
    }
    topValue = *top;
    if (topValue < 0.0f) {
        *top = 0.0f;
    } else {
        maxY = (f32) framebufferHeight;
        if (maxY < topValue) {
            topClamped = maxY;
        } else {
            topClamped = topValue;
        }
        *top = topClamped;
    }
    bottomValue = *bottom;
    if (bottomValue < 0.0f) {
        *bottom = 0.0f;
        return;
    }
    maxYBottom = (f32) framebufferHeight;
    if (maxYBottom < bottomValue) {
        bottomClamped = maxYBottom;
    } else {
        bottomClamped = bottomValue;
    }
    *bottom = bottomClamped;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
void viewSetFov(s32, f32, f32, f32, f32);

void func_1501B0A0(s32 viewIndex, s32 layout) {
    f32 angleX;
    f32 angleY;
    f32 tanX;
    f32 tanY;
    f32 distX;
    f32 distY;
    f32 x;
    f32 y;

    angleX = renderViews[viewIndex].scale_x * 0.008726646f;
    angleY = renderViews[viewIndex].scale_y * 0.008726646f;
    tanX = func_15047D60(angleX) / func_15047C00(angleX);
    tanY = func_15047D60(angleY) / func_15047C00(angleY);
    distX = (f32)viewportLayoutWidths[layout] / (2.0f * tanX);
    distY = (f32)viewportLayoutHeights[layout] / (2.0f * tanY);
    x = func_150484A0(renderViews[viewIndex].field0C, distX) * 114.59155f - renderViews[layout].scale_x;
    y = func_150484A0(renderViews[viewIndex].field10, distY) * 114.59155f - renderViews[layout].scale_y;
    viewSetFov(viewIndex, x, y, 1.0f, 0.0f);
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);

void func_1501B22C(s32 viewIndex) {
    f32 s;
    f32 n;
    f32 c;
    f32 hx;
    GameRenderView *view;
    f32 hy;

    view = &renderViews[viewIndex];
    hx = view->value_x * 0.5f;
    hy = view->value_y * 0.5f;
    c = func_15047C00(-hx * 0.017453292f);
    s = func_15047D60(-hx * 0.017453292f);
    n = -c;
    *(f32 *)((u8 *)view + 0x88) = -n;
    *(f32 *)((u8 *)view + 0x94) = n;
    *(f32 *)((u8 *)view + 0x9C) = s;
    *(f32 *)((u8 *)view + 0x90) = s;
    *(f32 *)((u8 *)view + 0x98) = 0.0f;
    *(f32 *)((u8 *)view + 0x8C) = 0.0f;
    c = func_15047C00(hy * 0.017453292f);
    s = -func_15047D60(hy * 0.017453292f);
    n = -c;
    *(f32 *)((u8 *)view + 0xA0) = 0.0f;
    *(f32 *)((u8 *)view + 0xA4) = n;
    *(f32 *)((u8 *)view + 0xA8) = s;
    *(f32 *)((u8 *)view + 0xAC) = 0.0f;
    *(f32 *)((u8 *)view + 0xB0) = -n;
    *(f32 *)((u8 *)view + 0xB4) = s;
}

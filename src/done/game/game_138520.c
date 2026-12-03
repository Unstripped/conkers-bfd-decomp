#include "types.h"

/*
 * Reviewed source unit: src/game/game_138520.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

void func_151EF954(void *, f32, f32, f32, f32, f32, f32, f32);

extern f32 D_800A2C20;
extern f32 D_800D3670;
extern f32 farClipDistance;
extern f32 nearClipDistance;
extern u8 D_800D9B28[];
extern s32 renderViews;
extern s16 D_800DD2F2;
extern s16 D_800DD2F4;

void func_1510B070(s32 arg0) {
    nearClipDistance = (f32)D_800DD2F2;
    farClipDistance = (f32)D_800DD2F4;
    D_800D3670 = 100.0f - farClipDistance;
    func_151EF954(&D_800D9B28, -*(f32 *)((u8 *)renderViews + 0xC), *(f32 *)((u8 *)renderViews + 0xC),
                  -*(f32 *)((u8 *)renderViews + 0x10), *(f32 *)((u8 *)renderViews + 0x10), 1.0f, D_800A2C20, 1.0f);
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1510B5F8(s32, void *, f32, f32, f32, f32, f32);
extern f32 D_800A2C24, D_800A2C28;
extern f32 cutsceneFovOffset, cutsceneNearClip, cutsceneFarClip;

void viewSetFov(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 nearClip;
    f32 farClip;
    s32 offset;

    offset = arg0 * 0x180;
    *(f32 *)(renderViews + offset + 0x74) =
        *(f32 *)(renderViews + offset + 0x6C) + arg1 + cutsceneFovOffset;
    *(f32 *)(renderViews + offset + 0x78) =
        *(f32 *)(renderViews + offset + 0x70) + arg2 + cutsceneFovOffset;
    {
        f32 angle;
        f32 cosine;
        f32 projection;

        angle = *(f32 *)(renderViews + offset + 0x74) * D_800A2C24;
        cosine = func_15047C00(angle);
        projection = (cosine * *(f32 *)(renderViews + offset + 0xC)) / func_15047D60(angle);
        *(f32 *)(renderViews + offset + 0x1C) = *(f32 *)(renderViews + offset + 0x14) * projection *
                                                *(f32 *)(renderViews + offset + 0x7C) * arg3;
        angle = *(f32 *)(renderViews + offset + 0x78) * D_800A2C28;
        cosine = func_15047C00(angle);
        projection = (cosine * *(f32 *)(renderViews + offset + 0x10)) / func_15047D60(angle);
        *(f32 *)(renderViews + offset + 0x20) = *(f32 *)(renderViews + offset + 0x18) * projection *
                                                *(f32 *)(renderViews + offset + 0x80) * arg3;
    }
    if (cutsceneNearClip != 0.0f) {
        nearClip = cutsceneNearClip;
    } else if (arg4 != 0.0f) {
        nearClip = arg4;
    } else {
        nearClip = nearClipDistance;
    }
    if (cutsceneFarClip != 0.0f) {
        farClip = cutsceneFarClip;
    } else {
        farClip = farClipDistance;
    }
    func_1510B5F8(arg0, (void *)(arg0 * 0x180 + renderViews + 0xB8),
                  *(f32 *)(renderViews + offset + 0x78),
                  *(f32 *)(renderViews + offset + 0x74),
                  nearClip, farClip, arg3);
}
void viewSetFov(s32, f32, f32, f32, f32);
typedef struct {
    f32 scale;
    f32 fovOffsetX;
    f32 fovOffsetY;
} Game138520ViewRequest;

extern Game138520ViewRequest viewFovPending[];
extern s8 viewFovPendingFlag;
extern s32 maxPlayerIndex;

void viewSetFovPending(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    Game138520ViewRequest *request;

    viewSetFov(arg0, arg1, arg2, arg3, 0.0f);
    request = &viewFovPending[arg0];
    request->scale = arg3;
    request->fovOffsetX = arg1;
    request->fovOffsetY = arg2;
    viewFovPendingFlag = 1;
}
void viewApplyPendingFov(void) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (viewFovPending[i].scale != -1.0f) {
            viewSetFov(i, viewFovPending[i].fovOffsetX, viewFovPending[i].fovOffsetY, viewFovPending[i].scale, 0.0f);
            viewFovPending[i].scale = -1.0f;
        }
    }
    viewFovPendingFlag = 0;
}
void func_1510B5F8(s32, void *, f32, f32, f32, f32, f32);
typedef struct {
    f32 nearClip;
    f32 farClip;
} Game138520ClipRequest;

extern Game138520ClipRequest viewClipPending[];
extern s8 viewClipPendingFlag;

void viewSetClipPlanesPending(s32 arg0, f32 arg1, f32 arg2) {
    s32 offset;
    Game138520ClipRequest *request;

    if (arg1 == 0.0f) {
        arg1 = nearClipDistance;
    }
    if (arg2 == 0.0f) {
        arg2 = farClipDistance;
    }
    offset = arg0 * 0x180;
    func_1510B5F8(arg0, (void *)(offset + renderViews + 0xB8), *(f32 *)((u8 *)renderViews + offset + 0x78),
        *(f32 *)((u8 *)renderViews + offset + 0x74), arg1, arg2, *(f32 *)((u8 *)renderViews + offset + 0x84));
    request = &viewClipPending[arg0];
    request->nearClip = arg1;
    request->farClip = arg2;
    viewClipPendingFlag = 1;
}
void viewApplyPendingClipPlanes(void) {
    Game138520ClipRequest *entry;
    s32 offset;
    s32 index;

    for (index = 0; index <= maxPlayerIndex; index++) {
        entry = &viewClipPending[index];
        if (entry->nearClip != -1.0f) {
            offset = index * 0x180;
            func_1510B5F8(index, (void *)(offset + renderViews + 0xB8),
                          *(f32 *)((u8 *)renderViews + offset + 0x78),
                          *(f32 *)((u8 *)renderViews + offset + 0x74),
                          entry->nearClip, entry->farClip, *(f32 *)((u8 *)renderViews + offset + 0x84));
            entry->nearClip = -1.0f;
        }
    }
    viewClipPendingFlag = 0;
}
void func_150A7790(void *, s32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);
extern u8 drawBufferIndex;

void func_1510B5F8(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    func_15047F00((u8 *)renderViews + arg0 * 0x180 + 0xBC, arg1, arg2, arg3, arg4, arg5, arg6);
    func_150A7790((u8 *)renderViews + arg0 * 0x180 + 0xBC,
                  (s32)((u8 *)renderViews + arg0 * 0x180 + (drawBufferIndex << 6) + 0x100));
}

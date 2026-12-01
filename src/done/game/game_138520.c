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

void func_1510B128(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 field_of_view;
    f32 depth;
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
        field_of_view = cutsceneNearClip;
    } else if (arg4 != 0.0f) {
        field_of_view = arg4;
    } else {
        field_of_view = nearClipDistance;
    }
    if (cutsceneFarClip != 0.0f) {
        depth = cutsceneFarClip;
    } else {
        depth = farClipDistance;
    }
    func_1510B5F8(arg0, (void *)(arg0 * 0x180 + renderViews + 0xB8),
                  *(f32 *)(renderViews + offset + 0x78),
                  *(f32 *)(renderViews + offset + 0x74),
                  field_of_view, depth, arg3);
}
void func_1510B128(s32, f32, f32, f32, f32);
extern f32 D_800D9AC0[];
extern s8 D_800D9AF0;
extern s32 maxPlayerIndex;

void func_1510B32C(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    void *temp_v0;

    func_1510B128(arg0, arg1, arg2, arg3, 0.0f);
    temp_v0 = (void *)((u8 *)D_800D9AC0 + (arg0 * 0xC));
    *(f32 *)((u8 *)temp_v0 + 0) = arg3;
    *(f32 *)((u8 *)temp_v0 + 4) = arg1;
    *(f32 *)((u8 *)temp_v0 + 8) = arg2;
    D_800D9AF0 = 1;
}
void func_1510B3B0(void) {
    s32 i;

    for (i = 0; i <= maxPlayerIndex; i++) {
        if (D_800D9AC0[i * 3] != -1.0f) {
            func_1510B128(i, D_800D9AC0[i * 3 + 1], D_800D9AC0[i * 3 + 2], D_800D9AC0[i * 3], 0.0f);
            D_800D9AC0[i * 3] = -1.0f;
        }
    }
    D_800D9AF0 = 0;
}
void func_1510B5F8(s32, void *, f32, f32, f32, f32, f32);
extern f32 D_800D9AF8[];
extern s8 D_800D9B18;

void func_1510B458(s32 arg0, f32 arg1, f32 arg2) {
    s32 temp_v1;
    u8 *temp_v0;

    if (arg1 == 0.0f) {
        arg1 = nearClipDistance;
    }
    if (arg2 == 0.0f) {
        arg2 = farClipDistance;
    }
    temp_v1 = arg0 * 0x180;
    func_1510B5F8(arg0, (void *)((u32)temp_v1 + (u32)renderViews + 0xB8), *(f32 *)((u8 *)renderViews + temp_v1 + 0x78),
        *(f32 *)((u8 *)renderViews + temp_v1 + 0x74), arg1, arg2, *(f32 *)((u8 *)renderViews + temp_v1 + 0x84));
    temp_v0 = (u8 *)D_800D9AF8 + arg0 * 8;
    *(f32 *)(temp_v0 + 0) = arg1;
    *(f32 *)(temp_v0 + 4) = arg2;
    D_800D9B18 = 1;
}
void func_1510B51C(void) {
    f32 *entry;
    s32 offset;
    s32 index;

    for (index = 0; index <= maxPlayerIndex; index++) {
        entry = &D_800D9AF8[index * 2];
        if (entry[0] != -1.0f) {
            offset = index * 0x180;
            func_1510B5F8(index, (void *)(offset + renderViews + 0xB8),
                          *(f32 *)((u8 *)renderViews + offset + 0x78),
                          *(f32 *)((u8 *)renderViews + offset + 0x74),
                          entry[0], entry[1], *(f32 *)((u8 *)renderViews + offset + 0x84));
            entry[0] = -1.0f;
        }
    }
    D_800D9B18 = 0;
}
void func_150A7790(void *, s32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);
extern u8 drawBufferIndex;

void func_1510B5F8(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    func_15047F00((u8 *)renderViews + arg0 * 0x180 + 0xBC, arg1, arg2, arg3, arg4, arg5, arg6);
    func_150A7790((u8 *)renderViews + arg0 * 0x180 + 0xBC,
                  (s32)((u8 *)renderViews + arg0 * 0x180 + (drawBufferIndex << 6) + 0x100));
}

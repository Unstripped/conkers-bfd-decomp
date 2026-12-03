#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_13D350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151108C4
 * - func_15110CFC
 * - func_15111AF4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game13D350ViewWord {
    u32 w0;
    u32 w1;
} Game13D350ViewWord;

typedef struct Game13D350ViewAngles {
    u8 pad0[0xC];
    f32 pitch;
    f32 yaw;
    f32 roll;
} Game13D350ViewAngles;

typedef struct Game13D350Command *(*Game13D350ViewDraw)(struct Game13D350Command *, f32, f32, f32, f32, f32, f32, s32);

struct Game13D350Command *func_151106A8(struct Game13D350Command *);
struct Game13D350Command *screenFillRect(struct Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);
s32 func_151108C4(f32, f32, f32, f32, f32);
void *viewScissorEmit(void *, s16, s32, s32, s32, s32);
extern u8 viewPrimColor;
extern u8 D_800D9B69;
extern u8 D_800D9B6A;
extern u8 D_800D9B6B;
extern u8 D_800D9B6C;
extern u8 D_800D9B6D;
extern u8 D_800D9B6E;
extern u8 D_800D9B6F;
extern u8 D_800D9B70;
extern u8 D_800D9B71;
extern u8 D_800D9B72;
extern u8 D_800D9B73;
extern u8 viewEnvColor;
extern u8 D_800D9B79;
extern u8 D_800D9B7A;
extern u8 D_800D9B7B;
extern u8 D_800D9B7C;
extern u8 D_800D9B7D;
extern u8 D_800D9B7E;
extern u8 D_800D9B7F;
extern u8 D_800D9B80;
extern u8 D_800D9B81;
extern u8 D_800D9B82;
extern u8 D_800D9B83;
extern u8 D_800BE635;
extern u8 D_800C35EA;
extern u8 cutsceneHidesSky;
extern u8 cutsceneSkyFill;
extern s32 renderPlayerIndex;
extern s16 D_80082FA6;
extern s32 framebufferWidth;
extern s32 framebufferHeight;
extern void *cameras;
extern struct Game13D350Record *renderViews;
extern Game13D350ViewAngles cameraOscillationOffsets[];
extern struct Game13D350State *levelSettings;
extern Game13D350ViewDraw D_800891D8[];

Game13D350ViewWord *viewDrawSky(Game13D350ViewWord *commands, s32 unused) {
    u8 *record;
    f32 pitch;
    f32 yaw;
    f32 roll;
    s32 visible;
    f32 x;
    f32 y;
    f32 z;

    viewPrimColor = 0;
    D_800D9B69 = 0;
    D_800D9B6A = 0;
    viewEnvColor = 0;
    D_800D9B79 = 0;
    D_800D9B7A = 0;
    D_800D9B6B = 0;
    D_800D9B6C = 0;
    D_800D9B6D = 0;
    D_800D9B7B = 0;
    D_800D9B7C = 0;
    D_800D9B7D = 0;
    D_800D9B6E = 0;
    D_800D9B6F = 0;
    D_800D9B70 = 0;
    D_800D9B7E = 0;
    D_800D9B7F = 0;
    D_800D9B80 = 0;
    D_800D9B71 = 0;
    D_800D9B72 = 0;
    D_800D9B73 = 0;
    D_800D9B81 = 0;
    D_800D9B82 = 0;
    D_800D9B83 = 0;
    { Game13D350ViewWord *command = commands++; command->w0 = 0xD9FFF9FF; command->w1 = 0; }
    commands = (Game13D350ViewWord *)func_151106A8((struct Game13D350Command *)commands);
    { Game13D350ViewWord *command = commands++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (D_800BE635 != 0) {
        commands = (Game13D350ViewWord *)screenFillRect((struct Game13D350Command *)commands, 0, 0, framebufferWidth, framebufferHeight, 0, 0, 0);
    }
    if (D_800C35EA == 1 && cutsceneHidesSky != 0) {
        return commands;
    }
    pitch = 360.0f - (*(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x388) + cameraOscillationOffsets[renderPlayerIndex].pitch);
    while (pitch < -180.0f) {
        pitch += 360.0f;
    }
    while (pitch >= 180.0f) {
        pitch -= 360.0f;
    }
    yaw = 360.0f - (*(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x380) + cameraOscillationOffsets[renderPlayerIndex].yaw);
    while (yaw < 0.0f) {
        yaw += 360.0f;
    }
    while (yaw >= 360.0f) {
        yaw -= 360.0f;
    }
    roll = *(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x5EC) + cameraOscillationOffsets[renderPlayerIndex].roll;
    while (roll < -180.0f) {
        roll += 360.0f;
    }
    while (roll >= 180.0f) {
        roll -= 360.0f;
    }
    x = *(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x2F8);
    y = *(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x2FC);
    z = *(f32 *)((u8 *)cameras + renderPlayerIndex * 0x9A0 + 0x300);
    if (cutsceneSkyFill != 0) {
        record = (u8 *)renderViews + renderPlayerIndex * 0x180;
        return (Game13D350ViewWord *)screenFillRect((struct Game13D350Command *)commands,
                                                   (s32)*(f32 *)(record + 0x2C), (s32)*(f32 *)(record + 0x24),
                                                   (s32)(*(f32 *)(record + 0x30) - 1.0f),
                                                   (s32)*(f32 *)(record + 0x28), 0x16, 0x1C, 0x1B);
    }
    visible = func_151108C4(x, y, z, pitch, yaw);
    if (visible != 0) {
        commands = (Game13D350ViewWord *)D_800891D8[((u8 *)levelSettings)[8]]((struct Game13D350Command *)commands, x, y, z, pitch, yaw, roll, visible);
    }
    commands = viewScissorEmit(commands, D_80082FA6, 0, 0, 0, 0);
    { Game13D350ViewWord *command = commands++; command->w0 = 0xD9FFFFFF; command->w1 = 0x400; }
    return commands;
}
void func_150A8050(void *, f32, f32, f32);
void matrixBuildYawPitchRoll(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void matrixBuildYawPitchRoll(void *matrix, f32 pitch, f32 yaw, f32 roll) {
    f32 rotation[16];

    func_150A8050(matrix, 0.0f, yaw, 0.0f);
    func_150A8050(rotation, pitch, 0.0f, 0.0f);
    func_150A7A48(matrix, rotation, matrix);
    func_150A8050(rotation, 0.0f, 0.0f, roll);
    func_150A7A48(matrix, rotation, matrix);
}
typedef struct Game13D350Record {
    u8 pad0[0xBC];
    u8 payload[0xC4];
} Game13D350Record;

extern Game13D350Record *renderViews;

void func_15110360(s32 view, void *matrix, f32 pitch, f32 yaw, f32 roll) {
    matrixBuildYawPitchRoll(matrix, pitch, yaw, roll);
    func_150A7A48(matrix, renderViews[view].payload, matrix);
}
void *func_1501A6CC(void *, s32, s32, s32, s32);
typedef struct Game13D350Command {
    u32 w0;
    u32 w1;
} Game13D350Command;

Game13D350Command *screenFillRect(Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);
extern s32 maxPlayerIndex;
extern u8 viewClearColor[];

Game13D350Command *viewClearAndDividers(Game13D350Command *commands, s32 unused1, s32 unused2, s32 unused3) {
    Game13D350Record *record = (Game13D350Record *)((u8 *)renderViews + renderPlayerIndex * 0x180);

    commands = screenFillRect(commands,
                         (s32)*(f32 *)((u8 *)record + 0x2C),
                         (s32)*(f32 *)((u8 *)record + 0x24),
                         (s32)(*(f32 *)((u8 *)record + 0x30) - 1.0f),
                         (s32)*(f32 *)((u8 *)record + 0x28),
                         viewClearColor[0], viewClearColor[1], viewClearColor[2]);
    if (maxPlayerIndex != 0 && renderPlayerIndex == 0) {
        { Game13D350Command *command = commands++; command->w0 = 0xE7000000; command->w1 = 0; }
        commands = viewScissorEmit(commands, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = commands++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
        commands = func_1501A6CC(commands, 0, (framebufferHeight >> 1) - 6, framebufferWidth, (framebufferHeight >> 1) + 6);
        if (maxPlayerIndex != 1) {
            commands = func_1501A6CC(commands, (framebufferWidth >> 1) - 1, 0, (framebufferWidth >> 1) + 1, framebufferHeight);
        }
    }
    return commands;
}

void *func_1501A680(void *);
void *func_1501A6CC(void *, s32, s32, s32, s32);

#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 0x1))
Game13D350Command *screenFillRect(Game13D350Command *commands, s32 left, s32 top, s32 right,
                                 s32 bottom, s32 red, s32 green, u8 blue) {
    { Game13D350Command *command = commands++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game13D350Command *command = commands++; command->w0 = 0xEF302C0F; command->w1 = 4; }
    commands = func_1501A680(commands);
    { Game13D350Command *command = commands++; command->w0 = 0xF7000000; command->w1 = (GPACK_RGBA5551((u8)red, (u8)green, blue, 1) << 16) | GPACK_RGBA5551((u8)red, (u8)green, blue, 1); }
    return func_1501A6CC(commands, left, top, right, bottom);
}
extern s32 currentLevel;

s32 viewFillLevelBorders(s32 commands, s32 unused1, s32 unused2, s32 unused3) {
    u8 *color;

    if ((currentLevel == 0x1B) || (currentLevel == 0x1E) ||
        ((currentLevel == 0x31) &&
         (*(u8 *)((u8 *)*(void **)((u8 *)cameras + 0x3D4) + 0x78) == 3))) {
        color = viewClearColor;
        commands = (s32)screenFillRect((void *)commands, 2, 0, framebufferWidth - 2,
                                   framebufferHeight, color[0], color[1], color[2]);
    }
    return commands;
}
/* Call context: viewScissorEmit: unique active project prototype */
void * viewScissorEmit(void *, s16, s32, s32, s32, s32);
void *func_1501A680(void *);                        /* extern */
void *func_1501A6CC(void *, s32, s32, s32, s32);    /* extern */
extern s32 depthBuffer;
extern u8 D_800BEAC2;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game13D350Command *func_151106A8(Game13D350Command *commands) {
    if (renderPlayerIndex == 0) {
        { Game13D350Command *command = commands++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        { Game13D350Command *command = commands++; command->w0 = 0xEF302C0F; command->w1 = 4; }
        { Game13D350Command *command = commands++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFE793C; }
        { Game13D350Command *command = commands++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(framebufferWidth - 1, 0, 12); command->w1 = depthBuffer; }
        { Game13D350Command *command = commands++; command->w0 = 0xF7000000; command->w1 = 0xFFFCFFFC; }
        commands = viewScissorEmit(commands, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = commands++; command->w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(framebufferWidth - 2, 14, 10) | _SHIFTL(framebufferHeight, 2, 10); command->w1 = _SHIFTL(2, 14, 10) | _SHIFTL(0, 2, 10); }
        { Game13D350Command *command = commands++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        commands = func_1501A680(commands);
        if (maxPlayerIndex != 0) {
            { Game13D350Command *command = commands++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
            commands = viewScissorEmit(commands, 0xFF, 0, 0, 0, 0);
            { Game13D350Command *command = commands++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
            commands = func_1501A6CC(commands, 0, (framebufferHeight >> 1) - 6, framebufferWidth, (framebufferHeight >> 1) + 6);
            if (maxPlayerIndex != 1) {
                commands = func_1501A6CC(commands, (framebufferWidth >> 1) - 1, 0, (framebufferWidth >> 1) + 1, framebufferHeight);
            }
            if (D_800BEAC2 != 0) {
                commands = func_1501A6CC(commands, 0, 0, framebufferWidth, framebufferHeight);
            }
        }
    }
    return commands;
}
extern u8 D_800C35E8;

s32 func_151108C4(f32 x, f32 y, f32 z, f32 pitch, f32 yaw) {
    s32 result;
    s32 flag;

    switch (currentLevel) {
    case 6:
    case 59:
        result = (s32)(y * 40.0f / 1800.0f + 200.0f);
        break;
    case 20:
        result = (s32)(y * 22.0f / 1800.0f + 113.0f);
        break;
    case 12:
        result = (s32)(y * 90.0f / 1800.0f + 150.0f);
        break;
    case 0:
        if (y < 1600.0f && 26.0f < pitch) {
            result = 0;
            break;
        }
        result = (s32)(y * 51.0f / 1800.0f + 134.0f);
        break;
    case 7:
        if (z < -1100.0f) {
            result = 0x140;
            break;
        }
        if (20.0f < pitch) {
            result = 0;
            break;
        }
        result = (s32)(y * 54.0f / 1800.0f + 167.0f);
        break;
    case 65:
        result = 0x89;
        break;
    case 60:
        if (z < -1650.0f || (3495.0f < x && x < 4578.0f && z < 2960.0f)) {
            result = 0x140;
        } else {
            result = 0;
        }
        break;
    case 11:
        flag = 0;
        if (scenePointActorOutside(0, 0x18) == 1) {
            if (scenePointActorOutside(0, 0x2E) == 0) {
                if (0.0f < pitch) {
                    result = 0;
                } else {
                    flag = 1;
                }
            } else {
                result = 0;
            }
        } else {
            flag = 1;
        }
        if (flag != 0) {
            if (y < 1218.0f) {
                result = 0x1E;
                break;
            }
            if (y < 2000.0f) {
                result = 0xA0;
            } else {
                s32 tailValue = 0x140; // FAKE: block-scoped local gives as1 a block boundary so the else li is hoisted above c.lt (Q1647/Q1650)
                result = tailValue;
            }
        }
        break;
    case 19:
        if (D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1)) {
            result = 0x140;
            break;
        }
        if (y < 1900.0f) {
            result = 0x10E;
        } else {
            result = 0x140;
        }
        break;
    case 28:
        result = (s32)(y * 34.0f / 1800.0f + 130.0f);
        break;
    case 14:
        result = 0xA5;
        break;
    case 57:
        result = 0x54;
        break;
    case 45:
        result = (s32)(y * 53.0f / 1800.0f + 139.0f);
        break;
    case 48:
        result = (s32)(y * 53.0f / 1800.0f + 139.0f);
        break;
    default:
        result = 0x140;
        break;
    }
    return result;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_13D350/func_15110CFC.s")
typedef struct Game13D350State {
    u8 pad0[8];
    u8 mode;
    u8 selection;
} Game13D350State;

void func_10004074(s32);
void func_1510D694(s32);
void func_15111858(void);
void func_1502B7F0(void **, s32, s32, u8);
extern u8 extendedMemoryActive;
extern s32 *D_800891BC[];
extern Game13D350State *levelSettings;
extern void *D_800DBE80;

void func_1511172C(s32 request) {
    s32 i;

    if (request == 1) {
        levelSettings->mode = 1;
        if (D_800DBE80 != 0) {
            func_10004074((s32) D_800DBE80);
        }
        func_15111858();
        return;
    }
    if ((request != levelSettings->selection) && (levelSettings->mode == 4)) {
        i = 0;
        if (extendedMemoryActive != 0) {
            do {
                func_1510D694(*D_800891BC[levelSettings->selection] + i);
                i++;
            } while (i != 0x168);
        }
        func_10004074((s32) D_800DBE80);
        levelSettings->selection = (u8) request;
        func_1502B7F0(&D_800DBE80, 2, 0xD, levelSettings->selection);
    }
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern void *D_800DBE80;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15111858(void) {
    s32 index;
    struct { u16 x, y, z; u8 kind, alpha; } *stars;

    D_800DBE80 = func_10003C40(0xFA00, 1, 0, 0);
    stars = D_800DBE80;
    for (index = 0; index < 8000; index++) {
        f32 temp_fs0;
        f32 temp_fs1;
        f32 temp_fv1;
        f32 var_fa0;
        s32 temp_ft3;
        union { f32 value; u16 half[2]; } bits;

        temp_fs1 = (f32) (randomU32() % 36000U) * 0.00017453292f;
        temp_fv1 = (f32) (s32) ((randomU32() % 1584400U) - 0xC1624) * 0.01f;
        if (temp_fv1 >= 0.0f) {
            var_fa0 = 89.0f - sqrtf(temp_fv1);
        } else {
            var_fa0 = sqrtf(-temp_fv1) + -89.0f;
        }
        var_fa0 *= 0.017453292f;
        temp_ft3 = (s32) (func_150AD78C(var_fa0) * 256.0f);
        bits.value = (f32) temp_ft3;
        stars[index].y = bits.half[0];
        temp_fs0 = sqrtf((f32) (0x10000 - (temp_ft3 * temp_ft3)));
        bits.value = (f32) (s32) (func_150AD78C(temp_fs1) * temp_fs0);
        stars[index].x = bits.half[0];
        bits.value = (f32) (s32) (func_150AD780(temp_fs1) * temp_fs0);
        stars[index].z = bits.half[0];
        stars[index].alpha = (s8) ((randomU32() % 191U) + 0x40);
        stars[index].kind = (s8) (randomU32() % 5U);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_13D350/func_15111AF4.s")

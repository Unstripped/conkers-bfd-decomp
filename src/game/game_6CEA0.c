#include "types.h"

/*
 * Reviewed source unit: src/game/game_6CEA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503F9F0
 * - func_1503FB40
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s8 **playerPadTable;

void func_1503F9F0(s16 arg0, s16 *arg1, s16 *arg2) {
    static s16 D_80084484 = 5;
    s8 *entry;
    s16 value;
    s32 clamped;
    s8 first;
    s8 second;

    entry = playerPadTable[arg0];
    if (--D_80084484 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    D_80084484 = 5;
    first = entry[2];
    if ((first < -0x14) || (first >= 0x15)) {
        *arg1 = first;
    } else {
        *arg1 = 0;
    }
    second = entry[3];
    if ((second < -0x14) || (second >= 0x15)) {
        *arg2 = second;
    } else {
        *arg2 = 0;
    }
    entry[2] = 0;
    entry[3] = 0;

    value = *arg1;
    if (value < -1) {
        *arg1 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg1 = clamped;
    }
    value = *arg2;
    if (value < -1) {
        *arg2 = -1;
    } else {
        if (value >= 2) {
            clamped = 1;
        } else {
            clamped = value;
        }
        *arg2 = clamped;
    }
}
extern s32 D_80084488;
extern s32 D_8008448C;
extern s8 D_80084490;
extern u8 D_80084494;
extern f32 D_800C6850;

void func_1503FB08(void) {
    D_80084488 = 0;
    D_800C6850 = 0.0f;
    D_8008448C = 0;
    D_80084490 = 0x1E;
    D_80084494 = 0;
}

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

extern u16 playerButtonsPressed[];
extern s32 frameTicks;
extern s32 framebufferWidth;
extern u8 *gameFlags;
extern u8 D_80084498;
void func_15017790(void);
void func_150177F8(void);
s32 countNamedDescriptors(void);
s32 findDescriptorByResourceId(s32);
const char *getDescriptorName(s32);
s32 getDescriptorPackedId(s32);
s32 func_10022EEC(void *);
void *func_150417AC(void *, f32, f32, void *, u8, u8, u8, u8, f32, f32, s32);
void func_150428D4(void *, s32 *, s32 *, s32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1503FB40(Gfx **dl, u16 cancelMask, u16 selectMask) {
    s32 id;
    s16 stickX;
    s16 stickY;
    u8 visible;
    u8 i;
    u8 start;
    u8 alpha;
    s32 y;
    s32 row;
    s32 width;
    s32 height;
    s32 baseline;
    s32 count;
    char *name;
    f32 x;
    f32 scroll;
    f32 drawY;
    Gfx *gfx;
    u16 buttons;
    s32 selHeight;
    s32 step;
    s32 iconWidth;
    s32 iconHeight;
    f32 iconX;
    f32 iconY;

    alpha = 0;
    buttons = playerButtonsPressed[0];
    i = 0;
    row = 0;
    width = 0;
    height = 0;
    count = countNamedDescriptors();
    {
        extern u8 D_800859A0[];

        gfx = (*dl)++;
        gfx->words.w0 = 0xDE000000; gfx->words.w1 = (u32)D_800859A0; // LAYOUT: both words on one line keep the la ahead of the stores; the scope's .endb is the as1 boundary before the visible clamp
    }
    visible = (count < 19) ? count : 19;
    y = 1;
    if (D_8008448C == 0 && (buttons & 0x20) && (buttons & 0x10)) {
        D_8008448C = 60;
        func_15017790();
        func_150177F8();
    }
    if (D_8008448C != 0) {
        buttons = 0;
        D_8008448C -= frameTicks;
        if (D_8008448C <= 0) {
            D_8008448C = 0;
        }
    }
    if (buttons & selectMask) {
        if (!(gameFlags[findDescriptorByResourceId(D_80084498 + 1) >> 3] &
              (1 << (findDescriptorByResourceId(D_80084498 + 1) & 7)))) {
            return findDescriptorByResourceId(D_80084498 + 1);
        }
    }
    if ((buttons & cancelMask) || (buttons & 0x4000)) {
        return -1;
    }
    func_1503F9F0(0, &stickX, &stickY);
    if (D_80084488 != 0) {
        D_800C6850 += 1.25f * (f32)(D_80084488 * frameTicks);
        if (D_800C6850 < -11.0f) {
            D_800C6850 = -11.0f;
        } else {
            scroll = (D_800C6850 > 11.0f) ? 11.0f : D_800C6850;
            D_800C6850 = scroll;
        }
        if (fabsf(D_800C6850) >= 11.0f) {
            step = (*(u16 *)playerPadTable[0] & 0x2000) ? 3 : 1;
            if (D_80084488 == 1) {
                D_80084498 -= step;
                if (count < D_80084498) {
                    D_80084498 += count;
                }
            } else if (D_80084488 == -1) {
                D_80084498 = (D_80084498 + step) % count;
            }
            D_80084488 = 0;
            D_800C6850 = 0.0f;
        }
    } else if ((buttons & 4) || (stickY == -1)) {
        D_80084488 = -1;
        D_800C6850 = 0.0f;
    } else if ((buttons & 8) || (stickY == 1)) {
        D_80084488 = 1;
        D_800C6850 = 0.0f;
    }
    start = D_80084498 - (u8)((visible - 1) >> 1);
    if (count < start) {
        start += count;
    }
    D_80084490 -= frameTicks;
    if (D_80084490 <= 0) {
        D_80084490 = 30;
        D_80084494 ^= 1;
    }
    do {
        extern char D_80098930[]; // LAYOUT: the loop body's declarations make it a scope whose .endb is the as1 boundary before the ++i test
        extern char D_80098944[];
        extern char D_80098948[];
        extern char D_8008449C[];

        id = findDescriptorByResourceId(start + 1);
        if (D_8008448C != 0) {
            name = D_80098930;
            func_150428D4(name, &width, &height, &baseline);
        } else {
            name = (char *)getDescriptorName(id);
            func_150428D4(name, &width, &height, &baseline);
            if (gameFlags[id >> 3] & (1 << (id & 7))) {
                if (start == D_80084498) {
                    if (D_80084494 != 0) {
                        name = D_80098948;
                    } else {
                        name = (char *)getDescriptorName(id);
                    }
                    func_150428D4(name, &width, &selHeight, &baseline);
                } else {
                    name = (char *)getDescriptorName(id);
                }
            } else {
                name = (char *)getDescriptorName(id);
            }
        }
        x = (f32)framebufferWidth * 0.5f - (f32)(width >> 1);
        drawY = (f32)y + 1.0f + D_800C6850;
        if (getDescriptorPackedId(id) & 0x80000000) {
            func_150428D4(D_80098944, &iconWidth, &iconHeight, &baseline);
            iconX = (f32)framebufferWidth * 0.5f - (f32)(iconWidth >> 1);
            iconY = (f32)y + 1.0f + D_800C6850;
            *dl = func_150417AC(*dl, iconX, iconY, D_80098944, 255, 255, 255, alpha, 4096.0f, 4096.0f,
                                func_10022EEC(D_80098944));
            y += iconHeight;
            drawY += (f32)iconHeight;
        }
        if (row < 3) {
            alpha = (row << 6) + 0x40;
        } else if (visible - 3 < row) {
            alpha = (visible - row) << 6;
        } else {
            alpha = 0xFF;
        }
        if (name == NULL) {
            name = D_8008449C;
        }
        if (D_8008448C == 0 && (start != D_80084498 || D_80084488 != 0)) {
            *dl = func_150417AC(*dl, x, drawY, name, 255, 255, 255, alpha, 4096.0f, 4096.0f,
                                func_10022EEC(name));
        } else {
            *dl = func_150417AC(*dl, x, drawY, name, 255, 0, 0, alpha, 4096.0f, 4096.0f,
                                func_10022EEC(name));
        }
        y += height;
        row++;
        start++;
        start %= count;
    } while (++i < visible);
    return -2;
}

#include "types.h"

/*
 * Reviewed source unit: src/game/game_203340.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_type4b_framebuffer_groups.md
 */

extern s32 framebufferWidth;
extern s32 framebufferHeight;

typedef struct Game203340Command { u32 first, second; } Game203340Command;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
Game203340Command *func_151D5E90(Game203340Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 width;
    u32 y;
    u32 height;
    s32 address;
    u32 rows;
    u32 x;
    u32 cols;

    width = framebufferWidth;
    height = framebufferHeight;
    address = arg1;
    { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; }
    { Game203340Command *command = arg0++; command->first = 0xFCFFFFFF; command->second = 0xFFFCF279; }
    { Game203340Command *command = arg0++; command->first = 0xEF000CFF; command->second = 0x0F0A4000; }
    { Game203340Command *command = arg0++; command->first = 0xD9000000; command->second = 0; }
    { Game203340Command *command = arg0++; command->first = 0xD7000002; command->second = 0xFFFFFFFF; }
    rows = 16;
    for (y = 0; y < height; y += rows) {
        if (y + rows > height) rows = height - y;
        for (x = 0, cols = 128; x < width; x += cols) {
            if (x + cols > width) cols = width - x;
            { Game203340Command *command = arg0++; command->first = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(width - 1, 0, 12); command->second = address; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((((x + cols - 1) - x + 1) * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->second = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE6, 24, 8); command->second = 0; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF4, 24, 8) | _SHIFTL(x << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); command->second = _SHIFTL(7, 24, 3) | _SHIFTL((x + cols - 1) << 2, 12, 12) | _SHIFTL((y + rows - 1) << 2, 0, 12); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((((x + cols - 1) - x + 1) * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->second = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF2, 24, 8) | _SHIFTL(x << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); command->second = _SHIFTL(0, 24, 3) | _SHIFTL((x + cols - 1) << 2, 12, 12) | _SHIFTL((y + rows - 1) << 2, 0, 12); }
            { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE4, 24, 8) | _SHIFTL((x + cols) << 2, 12, 12) | _SHIFTL((y + rows) << 2, 0, 12); command->second = _SHIFTL(0, 24, 3) | _SHIFTL(x << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE1, 24, 8); command->second = _SHIFTL(x << 5, 16, 16) | _SHIFTL(y << 5, 0, 16); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF1, 24, 8); command->second = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
            { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; }
        }
    }
    { Game203340Command *command = arg0++; command->first = 0xEF080C3F; command->second = 0x0F0A4000; }
    return arg0;
}


void func_151D61B0(void *arg0) {
    s32 height;
    s32 width;
    s32 y;
    s32 x;
    u16 red;
    u16 green;
    u16 blue;
    u16 previous;
    u16 current;
    u16 next;
    u16 *row;
    u16 *cursor;

    width = framebufferWidth;
    height = framebufferHeight;
    row = arg0;
    for (y = 0; y < height; y++) {
        cursor = row + 1;
        current = row[1];
        next = row[2];
        for (x = 1; x < width - 1; x++) {
            previous = current;
            current = next;
            next = cursor[2];
            red = (current >> 11) & 31;
            red += (previous >> 12) & 15;
            red += (next >> 12) & 15;
            green = (current >> 6) & 31;
            green += (previous >> 7) & 15;
            green += (next >> 7) & 15;
            blue = (current >> 1) & 31;
            blue += (previous >> 2) & 15;
            blue += (next >> 2) & 15;
            previous = ((red & 0x3E) << 10) | ((green & 0x3E) << 5) | (blue & 0x3E) | 1; // FAKE: packed pixel computed into the register of previous (t4 at 0x151D629C/6344/63E0); a direct cursor[1] store leaves it in ring temp t6, a fresh local stops the 2x unroll
            cursor[1] = previous;
            cursor++;
        }
        row += width;
    }
}
Game203340Command *func_151D6418(Game203340Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 width;
    u32 y;
    u32 height;
    s32 address;
    u32 stride;

    width = framebufferWidth;
    height = framebufferHeight;
    address = arg1;
    stride = width * 8;
    { Game203340Command *command = arg0++; command->first = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(0, 0, 8); command->second = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(arg3, 0, 8); }
    { Game203340Command *command = arg0++; command->first = 0xFC11FE23; command->second = 0xFFFFF7FB; }
    { Game203340Command *command = arg0++; command->first = 0xEF000CFF; command->second = 0x00504340; }
    { Game203340Command *command = arg0++; command->first = 0xD9000000; command->second = 0; }
    { Game203340Command *command = arg0++; command->first = 0xD7000002; command->second = 0xFFFFFFFF; }
    for (y = 0; y < height; y += 4) {
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(1 - 1, 0, 12); command->second = address + 0x80000000; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 9, 9) | _SHIFTL(0, 0, 9); command->second = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE6, 24, 8); command->second = 0; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF3, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->second = _SHIFTL(7, 24, 3) | _SHIFTL(MIN(((width * 4) + 0 >> 0) - 1, 0x7FF), 12, 12) | _SHIFTL(CALC_DXT(width, 2), 0, 12); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((width * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->second = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->second = _SHIFTL(0, 24, 3) | _SHIFTL((width - 1) << 2, 12, 12) | _SHIFTL((4 - 1) << 2, 0, 12); }
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE4, 24, 8) | _SHIFTL((width - arg2) << 2, 12, 12) | _SHIFTL((y + 4) << 2, 0, 12); command->second = _SHIFTL(0, 24, 3) | _SHIFTL(0 << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE1, 24, 8); command->second = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); } { Game203340Command *command = arg0++; command->first = _SHIFTL(0xF1, 24, 8); command->second = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; }
        address += stride;
    }
    return arg0;
}
void func_100043B4(void *, s32);
extern u8 extendedMemoryActive;
extern s32 feedbackFrameBuffer;
extern s8 D_800BE574;
extern s8 D_800BE575;
extern s32 currentLevel;

void func_151D66F0(s32 arg0, s32 arg1) {
    if ((currentLevel != 6) || (extendedMemoryActive != 0)) {
        if (arg1 == 0) {
            arg0 = 0;
        }
        D_800BE574 = arg0;
        if (arg0 != 0) {
            D_800BE575 = arg1;
        } else {
            D_800BE575 = 0;
        }
        if ((arg0 == 0) && (feedbackFrameBuffer != 0)) {
            func_100043B4((void *)feedbackFrameBuffer, 3);
            feedbackFrameBuffer = 0;
        }
    }
}
void *drawBufferColorImageEmit(void *);
s32 func_10003C40(s32, s32, s32, s32);
Game203340Command *func_151D6418(Game203340Command *, s32, s32, s32);
Game203340Command *func_151D5E90(Game203340Command *, s32, s32, s32);
extern s32 framebuffers[];
extern u8 drawBufferIndex;
extern u8 gamePaused;


Game203340Command *func_151D6778(Game203340Command *arg0) {
    u32 flags;

    if (((u8)D_800BE574 == 0 && currentLevel != 0x32 && currentLevel != 0x33) || gamePaused != 0) {
        return arg0;
    }
    flags = (u8)D_800BE574;
    if (flags != 0) {
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xE7, 24, 8); command->second = 0; }
        if (feedbackFrameBuffer != 0) {
            arg0 = func_151D6418(arg0, feedbackFrameBuffer, 0, flags);
        } else {
            feedbackFrameBuffer = func_10003C40(framebufferWidth * framebufferHeight * 2, 1, 3, 1);
            if (feedbackFrameBuffer == 0) {
                return arg0;
            }
        }
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(framebufferWidth - 1, 0, 12); command->second = feedbackFrameBuffer; }
        { Game203340Command *command = arg0++; command->first = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(0) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(0) * 4.0f), 0, 12); command->second = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)(framebufferWidth) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(framebufferHeight) * 4.0f), 0, 12); }
        arg0 = func_151D5E90(arg0, framebuffers[drawBufferIndex], 0, 4);
        { Game203340Command *command = arg0++; command->first = 0xEF082C3F; command->second = 0x552230; }
        { Game203340Command *command = arg0++; command->first = 0xD9FFFFFF; command->second = 0x220405; }
        arg0 = drawBufferColorImageEmit(arg0);
    }
    return arg0;
}

// func_1516C934 (src/game/game_197F20.c): stage 6: full=79 text=81 reloc=0 shape=16; frame 0x120 and line/width/height/spacing rows match; gSPDisplayList(gfx++) (_g block word), width/height/spacing in the line-end arm scope (fixes b delay slot), overflow test as ternary. LEVER: func_150417AC (game_6EA90, asm) reads params 4-7 with lbu -> prototype (void *, f32, f32, void *, u8, u8, u8, u8, f32, f32, s32) (draft uses it; removes ucvt(alpha) candidate, blue/alpha hoisted like target). Remaining: callee-saved order (target text=s2 > line LDA s4; mine text s5), skip-newline loop in target reloads text->text through a t0 copy of text (separate variable?), FP y/4096/1.0 register order.
void *func_150417AC(void *, f32, f32, void *, u8, u8, u8, u8, f32, f32, s32);
void func_150428D4(void *, s32 *, s32 *, s32 *);
extern u8 D_800859A0[];
extern u8 drawBufferIndex;
extern u8 *gfxListBuffers[];
extern s32 gfxListCommandLimit;

typedef struct {
    u8 pad0[0x10];
    s32 *flags;
    u8 pad14[0x10];
    u8 *text;
    u8 pad28[8];
    f32 x, y;
    u8 pad38[0x18];
    f32 targetX, targetY;
} Game197F20Text;

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

Gfx *func_1516C934(Gfx *gfx, Game197F20Text *text, u8 red, u8 green, u8 blue, u8 alpha) {
    Gfx *original;
    s32 pad;
    u8 line[80];
    f32 x;
    f32 y;
    f32 offset;
    s32 flags;
    s32 count;
    s32 index;
    s32 first;

    index = 0;
    count = 0;
    original = gfx;
    x = text->targetX - text->x;
    y = text->targetY - text->y;
    gSPDisplayList(gfx++, D_800859A0);
    first = 1;
    while (text->text[index] == '\n') {
        index++;
    }
    do {
        if ((gfxListCommandLimit < (gfx - (Gfx *)gfxListBuffers[drawBufferIndex])) ? 1 : 0) {
            return original;
        }
        line[count] = text->text[index];
        if (line[count] == '\n') {
            line[count] = 0;
        }
        if (line[count] == 0) {
            s32 width;
            s32 height;
            s32 spacing;

            func_150428D4(line, &width, &height, &spacing);
            if (!first) {
                y += (f32)height;
            } else {
                first = 0;
            }
            flags = *text->flags;
            if (flags & 0x20000) {
                offset = (text->x - (f32)(width >> 1)) - 1.0f;
            } else {
                offset = 0.0f;
            }
            if (flags & 0x40000) {
                gfx = func_150417AC(gfx, x + offset + 1.0f, y, line, 255, 255, 255, alpha, 4096.0f, 4096.0f, count);
            } else if (!(flags & 4)) {
                gfx = func_150417AC(gfx, x + offset + 1.0f, y, line, 0, 0, 0, alpha, 4096.0f, 4096.0f, count);
            } else {
                gfx = func_150417AC(gfx, x + offset, y, line, red, green, blue, alpha, 4096.0f, 4096.0f, count);
            }
            count = 0;
            y += (f32)spacing;
        } else {
            count++;
        }
    } while (text->text[index++] != 0);
    return gfx;
}

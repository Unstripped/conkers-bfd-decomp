#include "types.h"
#include <PR/os_thread.h>

/*
 * Debugger source unit: debugger UI, rendering, and controller I/O.
 * US virtual range: 0x16000000..0x16001AD0 (exclusive end).
 * Evidence: docs/evidence/debugger/us_debugger_source_units.md
 */

void debuggerDrawText(s32 position, const u8 *text);
extern const u8 debuggerLabelPressButton[];

void debuggerDrawSplash(void) {
    debuggerDrawText(0x116, debuggerLabelPressButton);
}
extern s32 debuggerButtonsPressed;
enum DebuggerScreen {
    DEBUGGER_SCREEN_SPLASH = 0,
    DEBUGGER_SCREEN_MENU = 1,
    DEBUGGER_SCREEN_REGISTERS = 2,
    DEBUGGER_SCREEN_STACK = 3
};

extern u8 debuggerScreen;

s32 debuggerSplashInput(void) {
    if (debuggerButtonsPressed & 0xC000) {
        debuggerScreen = DEBUGGER_SCREEN_MENU;
        return 3;
    }
    return 0;
}
struct OSThread_s;
extern struct OSThread_s *debuggerThread;
extern u8 debuggerStoppedAtFatalError;
extern s32 debuggerPcPageMapped;
enum DebuggerMenuEntry {
    DEBUGGER_MENU_REGISTERS = 0,
    DEBUGGER_MENU_STACK = 1,
    DEBUGGER_MENU_LEAVE = 2
};

extern s8 debuggerMenuSelection;
extern const u8 *debuggerMenuEntryLabels[2];
extern const u8 debuggerLabelMainMenu[];
extern const u8 debuggerLabelContinue[];
extern const u8 debuggerLabelHostDebug[];
extern const u8 debuggerLabelRetryCode[];
extern const u8 debuggerLabelVersion[];
extern const u8 debuggerLabelBuilt[];
extern const u8 debuggerBuildDateText[];
extern const u8 debuggerBuildTimeText[];
void debuggerSetColor(u8 red, u8 green, u8 blue);
void debuggerDrawNumber(s32 position, s32 mode, u32 value);

void debuggerDrawMenu(void) {
    s32 i;
    s32 position;

    debuggerSetColor(0xFF, 0xFF, 0xFF);
    debuggerDrawText(0x2C, debuggerLabelMainMenu);
    position = 0x6C;
    for (i = 0; i < 2; i++) {
        if (i == debuggerMenuSelection) {
            debuggerSetColor(0xFF, 0, 0);
        } else {
            debuggerSetColor(0xFF, 0xFF, 0xFF);
        }
        debuggerDrawText(position, debuggerMenuEntryLabels[i]);
        position += 0x20;
    }
    if (debuggerMenuSelection == DEBUGGER_MENU_LEAVE) {
        debuggerSetColor(0xFF, 0, 0);
    } else {
        debuggerSetColor(0xFF, 0xFF, 0xFF);
    }
    if (debuggerPcPageMapped != 0) {
        if ((debuggerThread->context.cause == 0x20) && (debuggerStoppedAtFatalError == 0)) {
            debuggerDrawText(position, debuggerLabelContinue);
        } else if (debuggerPcPageMapped != 0) {
            debuggerDrawText(position, debuggerLabelHostDebug);
        }
    } else {
        debuggerDrawText(position, debuggerLabelRetryCode);
    }
    debuggerSetColor(0xFF, 0xFF, 0xFF);
    debuggerDrawText(0x263, debuggerLabelVersion);
    debuggerDrawNumber(0x26B, 1, 0xA3);
    debuggerDrawText(0x283, debuggerLabelBuilt);
    debuggerDrawText(0x28B, debuggerBuildDateText);
    debuggerDrawText(0x297, debuggerBuildTimeText);
}

s32 debuggerMenuInput(void) {
    s32 result = 0;

    if (debuggerButtonsPressed & 0x40000) {
        result = 1;
        debuggerMenuSelection--;
    }
    if (debuggerButtonsPressed & 0x80000) {
        result = 1;
        debuggerMenuSelection++;
    }
    if (debuggerMenuSelection >= 3) {
        debuggerMenuSelection = DEBUGGER_MENU_REGISTERS;
    }
    if (debuggerMenuSelection < 0) {
        debuggerMenuSelection = DEBUGGER_MENU_LEAVE;
    }
    if (debuggerButtonsPressed & 0x8000) {
        switch (debuggerMenuSelection) {
        case DEBUGGER_MENU_REGISTERS:
            result = 3;
            debuggerScreen = DEBUGGER_SCREEN_REGISTERS;
            break;
        case DEBUGGER_MENU_STACK:
            result = 3;
            debuggerScreen = DEBUGGER_SCREEN_STACK;
            break;
        case DEBUGGER_MENU_LEAVE:
            result = 4;
            break;
        }
    }
    return result;
}

/* The registered raw span also contains these two empty return bodies. */
void func_16000304(void) {
}

void func_1600030C(void) {
}
struct OSThread_s;
void debuggerDrawCpuStatus(struct OSThread_s *thread);
void debuggerDrawFpuRegisters(struct OSThread_s *thread);
void debuggerDrawCpuRegisters(struct OSThread_s *thread);
enum DebuggerRegisterPage {
    DEBUGGER_REGISTER_PAGE_CPU = 0,
    DEBUGGER_REGISTER_PAGE_FPU_LOW = 1,
    DEBUGGER_REGISTER_PAGE_FPU_HIGH = 2
};

extern s8 debuggerRegisterPage;

void debuggerDrawRegisters(void) {
    switch (debuggerRegisterPage) {
    case DEBUGGER_REGISTER_PAGE_CPU:
        debuggerDrawCpuStatus(debuggerThread);
        debuggerDrawCpuRegisters(debuggerThread);
        return;
    case DEBUGGER_REGISTER_PAGE_FPU_LOW:
    case DEBUGGER_REGISTER_PAGE_FPU_HIGH:
        debuggerDrawFpuRegisters(debuggerThread);
        return;
    }
}
s32 debuggerRegistersInput(void) {
    s32 result = 0;

    if (debuggerButtonsPressed & 5) {
        debuggerRegisterPage++;
        if (debuggerRegisterPage >= 3) {
            debuggerRegisterPage = DEBUGGER_REGISTER_PAGE_CPU;
        }
        return 3;
    }
    if (debuggerButtonsPressed & 0xA) {
        debuggerRegisterPage--;
        if (debuggerRegisterPage < 0) {
            debuggerRegisterPage = DEBUGGER_REGISTER_PAGE_FPU_HIGH;
        }
        return 3;
    }
    if (debuggerButtonsPressed & 0x4000) {
        debuggerScreen = DEBUGGER_SCREEN_MENU;
        result = 3;
    }
    return result;
}
extern const u8 *debuggerExceptionNames[16];
extern const u8 debuggerLabelPc[];
extern const u8 debuggerLabelCause[];
extern const u8 debuggerLabelSr[];
extern const u8 debuggerLabelBadvaddr[];
extern const u8 debuggerLabelThread[];
extern const u8 debuggerLabelLockupNow[];

void debuggerDrawCpuStatus(struct OSThread_s *thread) {
    u32 cause;
    s32 coprocessor;
    s32 exception;

    debuggerSetColor(0xFF, 0xFF, 0xFF);
    debuggerDrawText(0x23, debuggerLabelPc);
    debuggerDrawNumber(0x2B, 0, thread->context.pc);
    debuggerDrawText(0x43, debuggerLabelCause);
    debuggerDrawNumber(0x4B, 0, thread->context.cause);
    debuggerSetColor(0x80, 0x80, 0xFF);
    cause = thread->context.cause;
    exception = (cause >> 2) & 0xF;
    debuggerDrawText(0x6B, debuggerExceptionNames[exception]);
    if (exception == 0xB) {
        coprocessor = (cause >> 28) & 3;
        debuggerDrawNumber(0x6F, 1, coprocessor);
    }
    debuggerSetColor(0xFF, 0xFF, 0xFF);
    debuggerDrawText(0x83, debuggerLabelSr);
    debuggerDrawNumber(0x8B, 0, thread->context.sr);
    debuggerDrawText(0xA3, debuggerLabelBadvaddr);
    debuggerDrawNumber(0xAB, 0, thread->context.badvaddr);
    debuggerDrawText(0xC3, debuggerLabelThread);
    debuggerDrawNumber(0xCB, 1, thread->id);
    if (debuggerStoppedAtFatalError != 0) {
        debuggerDrawText(0x34, debuggerLabelLockupNow);
    }
}
extern const u8 *debuggerFpuExceptionNames[6];
extern const u8 debuggerLabelFpcsr[];
extern const u8 debuggerLabelFp[];

void debuggerDrawFpuRegisters(struct OSThread_s *thread) {
    s32 position;
    s32 i;
    s32 base;
    u32 bits;
    u32 page = 0;
    u32 *words = (u32 *)thread;

    bits = thread->context.fpcsr;
    debuggerDrawText(3, debuggerLabelFpcsr);
    debuggerDrawNumber(0xA, 0, bits);
    bits >>= 12;
    position = 0x2C;
    for (i = 0; i < 6; i++, bits >>= 1) {
        if (bits & 1) {
            debuggerDrawText(position, debuggerFpuExceptionNames[i]);
            position += 0x20;
        }
    }
    i = 0;
    position = 0xC3;
    if (debuggerRegisterPage == DEBUGGER_REGISTER_PAGE_FPU_LOW) {
        base = 0x4C;
    } else {
        base = 0x6C;
        page = 0x10;
    }
    do {
        debuggerDrawText(position, debuggerLabelFp);
        debuggerDrawNumber(position + 2, 1, i + page);
        debuggerDrawNumber(position + 5, 2, words[base + 1]);
        base += 2;
        position += 0x20;
        i++;
    } while (i < 16);
}
typedef struct {
    u8 bytes[4];
} DebuggerLabel;

extern u8 debuggerRegisterLabels[];
extern DebuggerLabel debuggerRegisterLabelTemplate;

void debuggerDrawCpuRegisters(struct OSThread_s *thread) {
    DebuggerLabel label = debuggerRegisterLabelTemplate;
    s32 position = 0x123;
    u8 *descriptor = debuggerRegisterLabels;
    s32 index;

    debuggerSetColor(0xC0, 0xC0, 0xFF);
    do {
        label.bytes[0] = descriptor[0];
        label.bytes[1] = descriptor[1];
        debuggerDrawText(position, label.bytes);
        position += 3;
        index = descriptor[2];
        debuggerDrawNumber(position, 0, ((u32 *)thread)[index + 1]);
        position += 13;
        descriptor += 3;
    } while (descriptor[0] != 0);
}
extern s32 debuggerStackViewScroll;
extern const u8 debuggerLabelStackView[];
extern const u8 debuggerLabelColon[];
extern const u8 debuggerBlankDecimalField[];
extern u8 idleThreadStack[];
extern u8 gameThreadStack[];

void debuggerDrawStack(void) {
    u32 *stack;
    s32 decimal_position;
    u32 tag;
    s32 position;
    s32 row;
    u32 value;
    u32 *address;

    stack = (u32 *)(u32)debuggerThread->context.sp;
    debuggerSetColor(0, 0xFF, 0);
    debuggerDrawText(0xB, debuggerLabelStackView);
    address = stack + debuggerStackViewScroll;
    if (!((u32)address & 3) && ((u32)address >= 0x80000000U) &&
        ((u32)address < 0x80800001U)) {
        if (debuggerStackViewScroll == 0) {
            debuggerSetColor(0xFF, 0, 0);
        } else if (((u32)address >= (u32)idleThreadStack) &&
                   ((u32)address < ((u32)idleThreadStack + 0x400))) {
            debuggerSetColor(0x80, 0x80, 0xFF);
        } else if (((u32)address >= (u32)gameThreadStack) &&
                   ((u32)address < ((u32)gameThreadStack + 0x4000))) {
            debuggerSetColor(0xFF, 0x80, 0x80);
        } else {
            debuggerSetColor(0xFF, 0xFF, 0xFF);
        }
        position = 0x61;
        row = 0;
        do {
            debuggerDrawNumber(position, 0, (u32)address);
            debuggerDrawText(position + 8, debuggerLabelColon);
            value = *address;
            tag = (value >> 24) & 0xFF;
            if (tag == 0x80) {
                debuggerSetColor(0x80, 0x80, 0xFF);
            } else if (tag == 0x15) {
                debuggerSetColor(0xFF, 0, 0);
            } else if (tag == 0x16) {
                debuggerSetColor(0x80, 0xFF, 0x80);
            } else if (tag == 0x10) {
                debuggerSetColor(0xFF, 0, 0);
            } else {
                debuggerSetColor(0xFF, 0xFF, 0xFF);
            }
            debuggerDrawNumber(position + 0xC, 0, value);
            decimal_position = position + 0x16;
            debuggerDrawText(decimal_position, debuggerBlankDecimalField);
            debuggerSetColor(0xFF, 0xFF, 0xFF);
            debuggerDrawNumber(decimal_position, 1, value);
            if (((u32)address >= (u32)idleThreadStack) &&
                ((u32)address < ((u32)idleThreadStack + 0x400))) {
                debuggerSetColor(0x80, 0x80, 0xFF);
            } else if (((u32)address >= (u32)gameThreadStack) &&
                       ((u32)address < ((u32)gameThreadStack + 0x4000))) {
                debuggerSetColor(0xFF, 0x80, 0x80);
            } else {
                debuggerSetColor(0xFF, 0xFF, 0xFF);
            }
            row++;
            position += 0x20;
            address++;
        } while (row != 0x16);
    }
}
extern s8 D_160036F3;

s32 debuggerStackInput(void) {
    s32 result = 0;

    if ((D_160036F3 >= 0x29) || (debuggerButtonsPressed & 8)) {
        debuggerStackViewScroll--;
        if (debuggerStackViewScroll < 0) {
            debuggerStackViewScroll = 0;
        } else {
            result = 3;
        }
    } else if ((D_160036F3 < -0x28) || (debuggerButtonsPressed & 4)) {
        debuggerStackViewScroll++;
        if (debuggerStackViewScroll >= 0xC9) {
            debuggerStackViewScroll = 0xC8;
        }
        result = 3;
    }
    if (debuggerButtonsPressed & 0x4000) {
        debuggerScreen = DEBUGGER_SCREEN_MENU;
        result = 3;
    }
    return result;
}
/* SDK OSContPad and __OSContReadFormat layouts used by this debugger copy. */
typedef struct {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errno;
} DebuggerControllerPad;
extern u8 debuggerFramebufferIndex;
extern u8 *framebuffers[];
/* Reviewed SDK __osViCurr object; __OSViContext.framep is at +4. */
typedef struct {
    u16 state;
    u16 retraceCount;
    void *framep;
} DebuggerViContext;
extern DebuggerViContext *D_8002BDE0;
extern u8 prenmiReceived;
extern struct OSThread_s gameThread;
typedef struct {
    u8 reserved00[8];
    u32 tlb[4];
} DebuggerCapture;

extern s32 activityCode;
/* DebuggerCapture.tlb at +8 in the 0x18-byte activityCode region.
 * debuggerHandleFault loads four words through this subobject address. */
extern u32 D_8003C8E8[4];
extern u8 D_150AD770[];
/* COP0 EntryLo0, EntryLo1, EntryHi and PageMask captured by func_16003650. */
extern u32 D_160038AC[32];
extern u32 D_1600392C[32];
extern u32 D_160039AC[32];
extern u32 D_16003A2C[32];
extern u32 D_160039E8;
extern u32 D_16003A68;
extern s32 debuggerButtonsHeld;
extern s32 debuggerButtonsPrevious;
extern void (*debuggerScreenDrawHandlers[4])(void);
extern s32 (*debuggerScreenInputHandlers[4])(void);
extern DebuggerControllerPad debuggerControllerPads[4];
void func_16003650(void);
void debuggerClearFramebuffer(void);
void func_10024F10(void);
s32 debuggerPollControllers(void);
void debuggerReadControllers(DebuggerControllerPad *data);

s32 debuggerHandleFault(struct OSThread_s *thread) {
    s32 pad;
    u32 *frame;
    u32 entryLo;
    s32 first;
    s32 state;
    s32 stick;
    u32 page;
    s32 odd;
    s32 offset;
    void (*draw)(void);
    s32 (*input)(void);

    state = 0;
    first = 1;
    if (prenmiReceived != 0) {
        return 0;
    }
    debuggerFramebufferIndex = 0;
    if ((framebuffers[0] == 0) || (framebuffers[1] == 0)) {
        framebuffers[0] = (u8 *)0x80350000;
        framebuffers[1] = (u8 *)0x80350000;
        return 0;
    }
    func_16003650();
    D_160038AC[15] = D_8003C8E8[0];
    D_1600392C[15] = D_8003C8E8[1];
    D_160039E8 = D_8003C8E8[2];
    D_16003A68 = D_8003C8E8[3];
    if ((thread->context.pc & 0xFF000000) != 0x15000000) {
        debuggerPcPageMapped = 1;
    } else {
        page = thread->context.pc & ~0xFFF;
        odd = page & 0x1000;
        page &= ~0x1000;
        debuggerPcPageMapped = 0;
        for (offset = 0; offset < 32; offset++) {
            if (page == D_160039AC[offset]) {
                entryLo = odd ? D_1600392C[offset] : D_160038AC[offset];
                if (entryLo & 2) {
                    debuggerPcPageMapped = 1;
                }
            }
        }
    }
    if ((((u32)activityCode >> 24) & 0xFF) == 0xC) {
        thread = &gameThread;
    }
    frame = (u32 *)D_8002BDE0->framep;
    if (frame == (u32 *)framebuffers[1]) {
        *(s8 *)&debuggerFramebufferIndex = 1; // FAKE: s8 store view of a u8 flag; a plain u8 store gets its own li 1 instead of sharing the register with debuggerPcPageMapped = 1
    }
    debuggerThread = thread;
    debuggerStoppedAtFatalError = 0;
    if ((thread->context.cause == 0x20) &&
        (thread->context.pc == (u32)D_150AD770)) {
        *(s8 *)&debuggerStoppedAtFatalError = 1; // FAKE: s8 store view of a u8 flag; a plain u8 store gets its own li 1 instead of sharing the register with debuggerPcPageMapped = 1
    }
    do {
        if ((first == 0) && (state & 2)) {
            debuggerClearFramebuffer();
        }
        draw = debuggerScreenDrawHandlers[debuggerScreen];
        if (draw != 0) {
            draw();
        }
        func_10024F10();
        do {
            state = 0;
            debuggerButtonsPrevious = debuggerButtonsHeld;
            debuggerPollControllers();
            debuggerReadControllers(debuggerControllerPads);
            if (first != 0) {
                debuggerButtonsPrevious = debuggerButtonsHeld;
            }
            debuggerButtonsHeld = debuggerControllerPads[0].button;
            stick = debuggerControllerPads[0].stick_x;
            if (stick >= 0x33) {
                debuggerButtonsHeld |= 0x20000;
            }
            if (stick < -0x32) {
                debuggerButtonsHeld |= 0x10000;
            }
            stick = debuggerControllerPads[0].stick_y;
            if (stick >= 0x33) {
                debuggerButtonsHeld |= 0x40000;
            }
            if (stick < -0x32) {
                debuggerButtonsHeld |= 0x80000;
            }
            debuggerButtonsPressed = (debuggerButtonsHeld ^ debuggerButtonsPrevious) & debuggerButtonsHeld;
            input = debuggerScreenInputHandlers[debuggerScreen];
            if (input != 0) {
                state = input();
            }
        } while (!(state & 5));
        first = 0;
    } while (!(state & 4));
    if (debuggerPcPageMapped == 0) {
        thread->state = OS_STATE_RUNNING;
        thread->flags = 0;
        return 1;
    }
    if ((thread->context.cause == 0x20) && (debuggerStoppedAtFatalError == 0)) {
        thread->context.pc += 4;
        return 1;
    }
    return 0;
}
extern s32 debuggerFirstVisibleRow;
extern const u8 debuggerFloatNanText[];
extern const u8 debuggerFloatFormat[];
extern const u8 D_160047DC[];
extern const u8 D_160047E0[];
s32 func_16001B34(u8 *buffer, const u8 *format, ...);

void debuggerDrawFloat(s32 position, f32 value) {
    f32 copy;
    u8 buffer[44];
    u32 exponent;

    if ((position >= (debuggerFirstVisibleRow << 5)) && (position < 0x341)) {
        copy = value;
        exponent = (u32)(*(s32 *)&copy & 0x7F800000) >> 23;
        if (((exponent == 0) || (exponent >= 0xFF)) &&
            ((exponent = *(s32 *)&copy * 2) != 0)) { // FAKE: the doubled bits are also assigned to exponent, which is not read again; picks $v0 for the test
            debuggerDrawText(position, debuggerFloatNanText);
            return;
        }
        func_16001B34(buffer, debuggerFloatFormat, D_160047DC, D_160047E0,
                      (f64)value);
        debuggerDrawText(position, buffer);
    }
}
u8 *debuggerPixelAddress(s32 position);
u8 *debuggerDrawGlyph(u8 *destination, u8 character);

typedef struct DebuggerDecimalPowers {
    s32 power[10];
} DebuggerDecimalPowers;
extern DebuggerDecimalPowers debuggerPowersOfTen;
extern const u8 debuggerBitsNanText[];
extern const u8 debuggerBitsFloatFormat[];
extern const u8 D_160047F0[];
extern const u8 D_160047F4[];

void debuggerDrawNumber(s32 position, s32 mode, u32 value) {
    s32 index;
    s32 started;
    s32 decimal_index;
    s32 digit;
    s32 exponent;
    u8 character;
    DebuggerDecimalPowers powers;
    s32 power;
    u32 mantissa;
    union {
        u32 bits;
        f32 value;
    } copy;
    u8 buffer[36];
    u8 *destination;

    powers = debuggerPowersOfTen;
    if ((position >= (debuggerFirstVisibleRow << 5)) && (position < 0x341)) {
        destination = debuggerPixelAddress(position);
        switch (mode) {
        case 0:
            destination += 0x70;
            index = 0;
            do {
                character = value & 0xF;
                if (character >= 10) {
                    character += 7;
                }
                character += '0';
                debuggerDrawGlyph(destination, character);
                value = (s32)value >> 4;
                index++;
                destination -= 0x10;
            } while (index != 8);
            break;
        case 1:
            if ((s32)value < 0) {
                destination = debuggerDrawGlyph(destination, '-');
                value = -value;
            }
            started = 0;
            for (decimal_index = 9; decimal_index >= 0; decimal_index--) {
                power = powers.power[decimal_index];
                digit = (s32)value / power;
                value = (s32)value % power;
                if ((digit > 0) || started || (decimal_index == 0)) {
                    destination = debuggerDrawGlyph(destination, digit + '0');
                    started = 1;
                }
            }
            break;
        case 2:
            exponent = (s32)(value & 0x7F800000) >> 23;
            mantissa = value << 9;
            if (((exponent <= 0) || (exponent >= 0xFF)) &&
                ((exponent != 0) || mantissa)) {
                debuggerDrawText(position, debuggerBitsNanText);
                return;
            }
            copy.bits = value;
            func_16001B34(buffer, debuggerBitsFloatFormat, D_160047F0, D_160047F4,
                          (f64)copy.value);
            debuggerDrawText(position, buffer);
            break;
        }
    }
}

void debuggerDrawText(s32 position, const u8 *text) {
    u8 *destination;
    u8 character;

    if ((text != 0) && (position >= (debuggerFirstVisibleRow << 5)) &&
        (position < 0x341)) {
        destination = debuggerPixelAddress(position);
        while ((character = *text) != 0) {
            destination = debuggerDrawGlyph(destination, character);
            text++;
        }
    }
}
extern u16 debuggerDrawColor;

void debuggerSetColor(u8 red, u8 green, u8 blue) {
    debuggerDrawColor = ((red & 0xF8) << 8) | ((green & 0xF8) << 3) |
                ((blue & 0xF8) >> 2) | 1;
}
extern s32 debuggerFramebufferWidth;

void debuggerFillRect(s16 left, s16 top, s16 right, s16 bottom) {
    u16 *pixel;
    s32 count;

    if ((right < left) || (bottom < top)) {
        return;
    }
    if ((left < 0) || (top < 0)) {
        return;
    }
    right++;
    bottom++;
    pixel = (u16 *)debuggerPixelAddress(0);
    pixel += left + top * debuggerFramebufferWidth;
    right -= left;
    bottom -= top;
    while (bottom > 0) {
        for (count = right; count > 0; count--) {
            *pixel++ = debuggerDrawColor;
        }
        bottom--;
        pixel += debuggerFramebufferWidth - right;
    }
}
extern const u8 debuggerFontGlyphs[];

u8 *debuggerDrawGlyph(u8 *destination, u8 character) {
    u16 *pixel;
    u16 color;
    u32 column;
    u16 bits;
    u32 row;
    const u8 *glyph;
    s32 code;
    u16 value;

    pixel = (u16 *)destination;
    color = debuggerDrawColor;
    column = character; // FAKE: character is copied through column and bits before code; the extra locals steer the register assignment of the glyph loops
    bits = column;
    code = bits;
    if (code < 0x20) {
        code = 0x20;
    }
    row = 0, glyph = debuggerFontGlyphs + ((code - 0x20) << 3);
    for (; row < 8; row++, glyph++) {
        for (column = 0, bits = *glyph; column < 8; column++) {
            value = (bits & 0x80) ? color : 1;
            bits <<= 1;
            *pixel++ = value;
        }
        pixel += debuggerFramebufferWidth - 8;
    }
    return destination + 0x10;
}

u8 *debuggerPixelAddress(s32 position) {
    s32 row = position & 0xFFE0;
    s32 offset = row;

    if (debuggerFramebufferWidth != 0x124) {
        offset = (row >> 2) + row;
    }
    offset = (offset >> 2) * (debuggerFramebufferWidth << 1);
    offset += (position & 0x1F) << 4;
    offset += debuggerFramebufferWidth << 2;
    offset += 0x10;
    return framebuffers[debuggerFramebufferIndex] + offset;
}
void debuggerClearFramebuffer(void) {
    u32 *cursor = (u32 *)framebuffers[debuggerFramebufferIndex];
    s32 height;
    u32 *end;

    if (debuggerFramebufferWidth == 0x124) {
        height = 0xD7;
    } else {
        height = 0x108;
    }
    end = (debuggerFramebufferWidth >> 1) * height + cursor;
    while (cursor < end) {
        cursor[0] = 0x10001;
        cursor[1] = 0x10001;
        cursor[2] = 0x10001;
        cursor[3] = 0x10001;
        cursor += 4;
    }
}
s32 func_160016F4(s32 arg0) {
    return arg0;
}
extern u32 D_80042A10[16];
extern u8 D_80042A50;
extern s32 D_80042A4C;
void debuggerPackReadRequest(void);
s32 debuggerSiStartDma(s32 direction, void *buffer);
u32 func_10024770(void);

s32 debuggerPollControllers(void) {
    s32 result;
    s32 dummy;
    s32 read_dummy;
    u32 deadline;
    u32 read_deadline;
    u32 *cursor;
    u32 *end;

    if (D_80042A50 != 1) {
        debuggerPackReadRequest();
        debuggerSiStartDma(1, D_80042A10);
        dummy = 0;
        deadline = func_10024770() + 0x30D40;
        while (func_10024770() < deadline) {
            dummy = func_160016F4(dummy);
        }
        func_160016F4(dummy);
    }
    cursor = D_80042A10; end = &D_80042A10[16]; // LAYOUT: both assignments share a line; as1 schedules by line
    do {
        *cursor++ = 0xFF;
    } while (cursor < end);
    D_80042A4C = 0;
    result = debuggerSiStartDma(0, D_80042A10);
    D_80042A50 = 1;
    read_dummy = 0;
    read_deadline = func_10024770() + 0xC3500;
    while (func_10024770() < read_deadline) {
        read_dummy = func_160016F4(read_dummy);
    }
    func_160016F4(read_dummy);
    return result;
}



typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 command;
    u16 button;
    s8 stick_x;
    s8 stick_y;
} DebuggerControllerRead;

extern u8 D_80042A51;

void debuggerReadControllers(DebuggerControllerPad *data) {
    u8 *ptr = (u8 *)D_80042A10;
    DebuggerControllerRead packet;
    s32 i;

    for (i = 0; i < D_80042A51; i++, ptr += sizeof(packet), data++) {
        packet = *(DebuggerControllerRead *)ptr;
        data->errno = (packet.rxsize & 0xC0) >> 4;
        if (data->errno != 0) {
            continue;
        }
        data->button = packet.button;
        data->stick_x = packet.stick_x;
        data->stick_y = packet.stick_y;
    }
}
extern u8 D_80042A50;

void debuggerPackReadRequest(void) {
    u8 *ptr = (u8 *)D_80042A10;
    DebuggerControllerRead packet;
    s32 i;

    for (i = 0; i < 16; i++) {
        D_80042A10[i] = 0;
    }
    D_80042A10[15] = 1;
    packet.dummy = 0xFF;
    packet.txsize = 1;
    packet.rxsize = 4;
    packet.command = 1;
    packet.button = 0xFFFF;
    packet.stick_x = -1;
    packet.stick_y = -1;
    for (i = 0; i < D_80042A51; i++, ptr += sizeof(packet)) {
        *(DebuggerControllerRead *)ptr = packet;
    }
    *ptr = 0xFE;
}
s32 debuggerSiBusy(void) {
    u32 status = *(volatile u32 *)0xA4800018;

    if (status & 3) {
        return 1;
    } else {
        return 0;
    }
}
s32 debuggerSiBusy(void);
void func_10022D10(void *address, s32 size);
u32 func_100233C0(void *address);
void func_10023D20(void *address, s32 size);
extern u32 D_A4800000;
extern u32 D_A4800004;
extern u32 D_A4800010;

s32 debuggerSiStartDma(s32 direction, void *buffer) {
    if ((u32)buffer & 3) {
        return -1;
    }
    if (debuggerSiBusy()) {
        return -1;
    }
    if (direction == 1) {
        func_10023D20(buffer, 0x40);
    }
    *(volatile u32 *)0xA4800000 = func_100233C0(buffer);
    if (direction == 0) {
        *(volatile u32 *)0xA4800004 = 0x1FC007C0;
    } else {
        *(volatile u32 *)0xA4800010 = 0x1FC007C0;
    }
    if (direction == 0) {
        func_10022D10(buffer, 0x40);
    }
    return 0;
}

void func_16001A64(void) {
}

s32 debuggerFloatUnprintable(f32 value) {
    s32 bits = *(s32 *)&value; // ORIG: the target stores value to its home slot (swc1 $f12,0(sp) at 0x16001A6C) and reloads the raw bits as an integer (lw a0,0(sp) at 0x16001A70)
    s32 exponent;

    if (((u32)bits << 1) == 0) {
        return 0;
    }
    exponent = (bits & 0x7F800000) >> 23;
    if ((exponent <= 0) || (exponent >= 0xFF)) {
        return 1;
    }
    return 0;
}
void func_16001AB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
}

/* Initialized state layout: docs/evidence/debugger/us_debugger_source_units.md.
 * Reconstructed storage has named definitions, including unresolved reserved
 * words. Global visibility preserves their symbols in IDO ELF output; it does
 * not establish the original source linkage or assign meaning to reserved data.
 */
DebuggerControllerPad debuggerControllerPads[4] = {{0, 0, 0, 0}};
extern const u8 debuggerErrorNameNon[];
extern const u8 debuggerErrorNameUpdateChars[];
extern const u8 debuggerErrorNameDrawChars[];
extern const u8 debuggerErrorNameUpdateDbobj[];
extern const u8 debuggerErrorNameDrawDbobj[];
extern const u8 debuggerErrorNameTask[];
extern const u8 debuggerErrorNameTaskExec[];
extern const u8 debuggerErrorNameEffects[];
extern const u8 debuggerErrorNameUpdateFrontend[];
extern const u8 debuggerErrorNameDrawFrontend[];
extern const u8 debuggerErrorNameMainUpdateOncePerView[];
extern const u8 debuggerErrorNameGfxLockup[];
extern const u8 debuggerErrorNameMaincodeLockup[];
extern const u8 debuggerErrorNameDeliberateLockup[];
extern const u8 debuggerErrorNameScheduler[];
extern const u8 debuggerErrorNameAudioTimer[];
extern const u8 debuggerErrorNameSchedulerCpuLockup[];
extern const u8 debuggerErrorNameNotEnoughCutsceneBits[];
extern const u8 debuggerErrorNameDodownloadDataBiggerThanMemoryBuffer[];
extern const u8 debuggerErrorNameDodownloadCompressedDataBiggerThanMemoryBuffer[];
extern const u8 debuggerErrorNameDodownloadSizeMismatch[];
extern const u8 debuggerErrorNameZeroSizeLevelInfoDownload[];
extern const u8 debuggerErrorNameDbObjectInitNotEnoughSpace[];
extern const u8 debuggerErrorNameNotEnoughMemoryForVisibleTri[];
extern const u8 debuggerErrorNameMoveThingyOnObject[];
extern const u8 debuggerErrorNameOutOfMemoryDownloadingCharacterToHeap[];
extern const u8 debuggerErrorNameOutOfMemoryDownloadingAnimationTables[];
extern const u8 debuggerErrorNameOutOfMemoryDownloadingCharacterInfoTables[];
extern const u8 debuggerErrorNameLightingHardwareTooManyLights[];
extern const u8 debuggerErrorNameLightingHardwareWrongNumberOfLights[];
extern const u8 debuggerErrorNameTooManyCharactersToDecompress[];
extern const u8 debuggerErrorNameLastDisplayListNotFreed[];
extern const u8 debuggerErrorNameHeapRanOutOfMemory[];
extern const u8 debuggerErrorNameHeapBlockError[];
extern const u8 debuggerErrorNameHeapSizeWrong[];
extern const u8 debuggerErrorNameHeapError[];
extern const u8 debuggerErrorNameInvalidTextureNumber[];
extern const u8 debuggerErrorNameTaskOutOfGlist[];
extern const u8 debuggerErrorNameTaskOutOfSafetyBufferGlist[];
extern const u8 debuggerErrorNameTaskTooManyCommandsForGlistSafetyBuffer[];
extern const u8 debuggerErrorNameDbHitpolyInitIncMaxTriSpace[];
extern const u8 debuggerErrorNameDbHitpolyInitIncMaxTreeSpace[];
extern const u8 debuggerErrorNameHitsCOutOfRangeApd[];
extern const u8 debuggerErrorNameHeapLowPriTooMuch[];
extern const u8 debuggerErrorNameScStackOverflow[];
extern const u8 debuggerErrorNameWetcharacterMatrixIndexOra[];
extern const u8 debuggerErrorNameCharacternodeMatrixIndexOra[];
extern const u8 debuggerErrorNameCharacterFireConkerMatrix[];
extern const u8 debuggerErrorNameAbiListError[];
extern const u8 debuggerErrorNameAudioCacheDmaNotDone[];
extern const u8 debuggerErrorNameAudioCacheDmaStartFailed[];
extern const u8 debuggerErrorNameEffectsStackOverflow[];
extern const u8 debuggerErrorNameEffectsStackUnderflow[];
extern const u8 debuggerErrorNameAudioStackOverflow[];
extern const u8 debuggerErrorNameMallocFreeMismatch[];
extern const u8 debuggerErrorNameChareffectCorruption[];
extern const u8 debuggerErrorNameGfxListCheck[];
extern const u8 debuggerExceptionNameInterrupt[];
extern const u8 debuggerExceptionNameTlbModification[];
extern const u8 debuggerExceptionNameTlbRefill[];
extern const u8 debuggerExceptionNameTlbRefillStore[];
extern const u8 debuggerExceptionNameAddrError[];
extern const u8 debuggerExceptionNameAddrErrorStore[];
extern const u8 debuggerExceptionNameBusErrorFetch[];
extern const u8 debuggerExceptionNameBusErrorData[];
extern const u8 debuggerExceptionNameSyscall[];
extern const u8 debuggerExceptionNameBreakpoint[];
extern const u8 debuggerExceptionNameReservedInst[];
extern const u8 debuggerExceptionNameCoprocessorUnusable[];
extern const u8 debuggerExceptionNameArithmeticOverflow[];
extern const u8 debuggerExceptionNameTrap[];
extern const u8 debuggerExceptionNameReserved[];
extern const u8 debuggerExceptionNameFloatingPoint[];
extern const u8 debuggerLabelRegisters[];
extern const u8 debuggerLabelStack[];
extern const u8 debuggerFpuExceptionNameInexactOp[];
extern const u8 debuggerFpuExceptionNameUnderflow[];
extern const u8 debuggerFpuExceptionNameOverflow[];
extern const u8 debuggerFpuExceptionNameDivBy0[];
extern const u8 debuggerFpuExceptionNameInvalidOp[];
extern const u8 debuggerFpuExceptionNameUnimplementedOp[];
extern const u8 D_160047DC[];
extern const u8 D_160047E0[];
extern const u8 D_160047F0[];
extern const u8 D_160047F4[];
const u8 * debuggerErrorNames[57] = {debuggerErrorNameNon, debuggerErrorNameUpdateChars, debuggerErrorNameDrawChars, debuggerErrorNameUpdateDbobj, debuggerErrorNameDrawDbobj, debuggerErrorNameTask, debuggerErrorNameTaskExec, debuggerErrorNameEffects, debuggerErrorNameUpdateFrontend, debuggerErrorNameDrawFrontend, debuggerErrorNameMainUpdateOncePerView, debuggerErrorNameGfxLockup, debuggerErrorNameMaincodeLockup, debuggerErrorNameDeliberateLockup, debuggerErrorNameScheduler, debuggerErrorNameAudioTimer, debuggerErrorNameSchedulerCpuLockup, debuggerErrorNameNotEnoughCutsceneBits, debuggerErrorNameDodownloadDataBiggerThanMemoryBuffer, debuggerErrorNameDodownloadCompressedDataBiggerThanMemoryBuffer, debuggerErrorNameDodownloadSizeMismatch, debuggerErrorNameZeroSizeLevelInfoDownload, debuggerErrorNameDbObjectInitNotEnoughSpace, debuggerErrorNameNotEnoughMemoryForVisibleTri, debuggerErrorNameMoveThingyOnObject, debuggerErrorNameOutOfMemoryDownloadingCharacterToHeap, debuggerErrorNameOutOfMemoryDownloadingAnimationTables, debuggerErrorNameOutOfMemoryDownloadingCharacterInfoTables, debuggerErrorNameLightingHardwareTooManyLights, debuggerErrorNameLightingHardwareWrongNumberOfLights, debuggerErrorNameTooManyCharactersToDecompress, debuggerErrorNameLastDisplayListNotFreed, debuggerErrorNameHeapRanOutOfMemory, debuggerErrorNameHeapBlockError, debuggerErrorNameHeapSizeWrong, debuggerErrorNameHeapError, debuggerErrorNameInvalidTextureNumber, debuggerErrorNameTaskOutOfGlist, debuggerErrorNameTaskOutOfSafetyBufferGlist, debuggerErrorNameTaskTooManyCommandsForGlistSafetyBuffer, debuggerErrorNameDbHitpolyInitIncMaxTriSpace, debuggerErrorNameDbHitpolyInitIncMaxTreeSpace, debuggerErrorNameHitsCOutOfRangeApd, debuggerErrorNameHeapLowPriTooMuch, debuggerErrorNameScStackOverflow, debuggerErrorNameWetcharacterMatrixIndexOra, debuggerErrorNameCharacternodeMatrixIndexOra, debuggerErrorNameCharacterFireConkerMatrix, debuggerErrorNameAbiListError, debuggerErrorNameAudioCacheDmaNotDone, debuggerErrorNameAudioCacheDmaStartFailed, debuggerErrorNameEffectsStackOverflow, debuggerErrorNameEffectsStackUnderflow, debuggerErrorNameAudioStackOverflow, debuggerErrorNameMallocFreeMismatch, debuggerErrorNameChareffectCorruption, debuggerErrorNameGfxListCheck};
u32 debuggerReserved37EC = 0;
u8 debuggerRegisterLabels[85] = {
    118, 48, 10, 118, 49, 12, 97, 48, 14, 97, 49, 16, 97, 50, 18, 97, 51, 20, 116, 48, 22, 116, 49, 24, 116, 50, 26, 116, 51, 28, 116, 52, 30, 116, 53, 32, 116, 54, 34, 116, 55, 36, 116, 56, 54, 116, 57, 56, 115, 48, 38, 115, 49, 40, 115, 50, 42, 115, 51, 44, 115, 52, 46, 115, 53, 48, 115, 54, 50, 115, 55, 52, 115, 56, 62, 115, 112, 60, 103, 112, 58, 114, 97, 64, 0
};
const u8 * debuggerExceptionNames[16] = {debuggerExceptionNameInterrupt, debuggerExceptionNameTlbModification, debuggerExceptionNameTlbRefill, debuggerExceptionNameTlbRefillStore, debuggerExceptionNameAddrError, debuggerExceptionNameAddrErrorStore, debuggerExceptionNameBusErrorFetch, debuggerExceptionNameBusErrorData, debuggerExceptionNameSyscall, debuggerExceptionNameBreakpoint, debuggerExceptionNameReservedInst, debuggerExceptionNameCoprocessorUnusable, debuggerExceptionNameArithmeticOverflow, debuggerExceptionNameTrap, debuggerExceptionNameReserved, debuggerExceptionNameFloatingPoint};
u8 debuggerFramebufferIndex = 0;
u16 debuggerDrawColor = 0xFFFF;
s32 debuggerButtonsPressed = 0;
s32 debuggerButtonsHeld = 0;
s32 debuggerButtonsPrevious = 0;
struct OSThread_s *debuggerThread = 0;
s32 debuggerFirstVisibleRow = 0;
u8 debuggerStoppedAtFatalError = 0;
s32 debuggerFramebufferWidth = 292;
u32 D_160038AC[32] = {0};
u32 D_1600392C[32] = {0};
u32 D_160039AC[32] = {0};
u32 D_16003A2C[32] = {0};
u32 debuggerReserved3AAC[17] = {0};
s32 debuggerPcPageMapped = 1;
u8 debuggerScreen = 0;
void (*debuggerScreenDrawHandlers[4])(void) = {debuggerDrawSplash, debuggerDrawMenu, debuggerDrawRegisters, debuggerDrawStack};
s32 (*debuggerScreenInputHandlers[4])(void) = {debuggerSplashInput, debuggerMenuInput, debuggerRegistersInput, debuggerStackInput};
u32 debuggerReserved3B18 = 0x80500000;
s8 debuggerMenuSelection = 0;
const u8 * debuggerMenuEntryLabels[2] = {debuggerLabelRegisters, debuggerLabelStack};
s8 debuggerRegisterPage = 0;
u32 debuggerReserved3B2C = 0;
const u8 * debuggerFpuExceptionNames[6] = {debuggerFpuExceptionNameInexactOp, debuggerFpuExceptionNameUnderflow, debuggerFpuExceptionNameOverflow, debuggerFpuExceptionNameDivBy0, debuggerFpuExceptionNameInvalidOp, debuggerFpuExceptionNameUnimplementedOp};
DebuggerLabel debuggerRegisterLabelTemplate = {{0, 0, 0x20, 0}};
s32 debuggerStackViewScroll = 0;
DebuggerDecimalPowers debuggerPowersOfTen = {{1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000}};
/* Three 80-byte records. The 72 coefficient bytes are independently compared
 * with the reviewed VI records; no OSViMode ABI is inferred from that equality. */
typedef struct {
    u8 type;
    u32 coefficients[18];
    u32 reserved;
} DebuggerVideoRecord;
DebuggerVideoRecord debuggerVideoRecords[3] = {
    {30, {0x00000140, 0x0404233A, 0x00000271, 0x00150C69, 0x0C6F0C6E, 0x00800300, 0x00000200, 0x00000000, 0x00000280, 0x00000400, 0x005F0239, 0x0009026B, 0x00000002, 0x00000280, 0x00000400, 0x005F0239, 0x0009026B, 0x00000002}, 0},
    {30, {0x00000140, 0x04651E39, 0x0000020D, 0x00040C11, 0x0C190C1A, 0x006C02EC, 0x00000200, 0x00000000, 0x00000280, 0x00000400, 0x002501FF, 0x000E0204, 0x00000002, 0x00000280, 0x00000400, 0x002501FF, 0x000E0204, 0x00000002}, 0},
    {62, {0x00000124, 0x03E52239, 0x0000020D, 0x00000C15, 0x0C150C15, 0x008C02D5, 0x00000200, 0x00000000, 0x00000248, 0x00000400, 0x003D01E8, 0x000E0204, 0x00000002, 0x00000248, 0x00000400, 0x003D01E8, 0x000E0204, 0x00000002}, 0},
};
u32 debuggerReserved3C68[2] = {0};

/* Locally extracted, editable glyph pixels and text stay ignored. */
#include "debugger-assets/ui.inc.c"

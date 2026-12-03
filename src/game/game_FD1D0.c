#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FD1D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * Scrolling on-screen text objects built on effectTimedCreate: a 0x28-byte
 * effect header, a text cursor over a 0xBD-separated line list, and a
 * per-handler state block holding two line buffers.
 */

void *func_10022EC0(void *, const void *, u32);
extern s32 frameTicks;
extern f32 frameDelta;

typedef struct GameFD1D0TextCursor {
    u8 id;
    u8 pad1[3];
    u8 *source;
    u8 flags;
    u8 pad9[3];
    u8 *line;
    u8 *cursor;
    u8 width;
    u8 page;
    u8 pad16[2];
    u8 *buffers[2];
    void *state;
    s8 handler;
    u8 mode;
    u8 pad26[2];
} GameFD1D0TextCursor;

typedef struct GameFD1D0State {
    u8 pad0[0xE];
    s16 timer;
    u8 pad10[0x18];
    GameFD1D0TextCursor text;
} GameFD1D0State;

typedef struct {
    f32 progress;
    s16 shown;
    u8 pad6[2];
} GameFD1D0TypeState;

typedef s32 (*GameFD1D0HandlerFn)(GameFD1D0State *);
typedef void (*GameFD1D0ModeFn)(GameFD1D0State *);

extern GameFD1D0HandlerFn textHandlerCallbacks[];
extern GameFD1D0ModeFn textModeCallbacks[];

u8 *textFindLineEnd(u8 *text) {
    while (*text != 0xBD && *text != 0) {
        text++;
    }
    return text;
}
u8 *textFindEnd(u8 *text) {
    while (*text != 0) {
        text++;
    }
    return text;
}
s32 textLineLength(u8 *text, u8 **end) {
    *end = textFindLineEnd(text);
    return *end - text;
}
s32 textMaxLineLength(u8 *text) {
    s32 maxLen;
    u8 *end;
    u8 *next;

    maxLen = 0;
    end = textFindEnd(text);
    while (text < end) {
        s32 len = textLineLength(text, &next);

        if (maxLen < len) {
            maxLen = len;
        }
        text = next + 1;
    }
    return maxLen;
}
void textCopyLineToBuffer(GameFD1D0State *object) {
    GameFD1D0TextCursor *text = &object->text;

    func_10022EC0(text->buffers[text->page], text->line, text->width);
    text->buffers[text->page][text->width] = 0;
}
void textAdvanceLine(GameFD1D0State *object) {
    GameFD1D0TextCursor *text;

    text = &object->text;
    if (*text->cursor != 0) {
        text->line = text->cursor + 1;
        text->width = textLineLength(text->line, &text->cursor);
        text->page ^= 1;
        textCopyLineToBuffer(object);
        text->flags |= 1;
    }
}
GameFD1D0State *textObjectCreate(u8 id, u8 *text, s16 initialTimer, s32 stateSize, s8 handler, u8 mode, u8 arg6,
                              s32 row) {
    GameFD1D0TextCursor packet;
    GameFD1D0State *object;
    s32 bufferLen;
    GameFD1D0TextCursor *dest;

    packet.mode = mode;
    packet.handler = handler;
    packet.page = 0;
    packet.flags = 1;
    packet.source = text;
    packet.line = text;
    packet.id = id;
    packet.width = textLineLength(text, &packet.cursor);
    packet.buffers[0] = 0;
    packet.buffers[1] = 0;
    packet.state = 0;
    bufferLen = textMaxLineLength(text) + 1;
    object = effectTimedCreate(initialTimer, -1, -1, 5, 3, 0x47, stateSize + sizeof(GameFD1D0TextCursor) + bufferLen * 2,
                               arg6, row);
    if (object != NULL) {
        dest = &object->text;
        func_10022EC0(dest, &packet, sizeof(packet));
        dest->state = dest + 1;
        dest->buffers[0] = (u8 *)dest->state + stateSize;
        dest->buffers[1] = dest->buffers[0] + bufferLen;
        *dest->buffers[0] = 0;
        *dest->buffers[1] = 0;
        textCopyLineToBuffer(object);
    }
    return object;
}
s32 textDrawDispatch(s32 passthrough, GameFD1D0State *object, s32 unused) {
    GameFD1D0TextCursor *text = &object->text;

    if ((text->handler != -1) && (textHandlerCallbacks[text->handler](object) == 0)) {
        object->timer = -1;
        return passthrough;
    }
    text->flags &= ~1;
    return passthrough;
}

void textMessageHandler(GameFD1D0State *object, u8 *payload, u8 message) {
    GameFD1D0ModeFn callback;

    if (message == 0x51) {
        if (*payload == object->text.id) {
            textAdvanceLine(object);
        }
    } else {
        callback = textModeCallbacks[object->text.mode];
        if (callback != NULL) {
            callback(object);
        }
    }
}

typedef struct GameFD1D0ByteSlot {
    u8 pad0[8];
    u8 value;
} GameFD1D0ByteSlot;

typedef struct GameFD1D0SmallByteSlot {
    u8 pad0[4];
    u8 value;
    u8 pad5[4];
} GameFD1D0SmallByteSlot;

void textFadeCreate(u8 id, u8 *text, s16 initialTimer, u8 arg3, s32 row) {
    GameFD1D0State *object;
    GameFD1D0ByteSlot slot;

    slot.value = 0;
    object = textObjectCreate(id, text, initialTimer, 8, 0, 0, arg3, row);
    if (object != NULL) {
        func_10022EC0(object->text.state, &slot.value, 1);
    }
}

s32 textFadeDraw(GameFD1D0State *object) {
    GameFD1D0TextCursor *text;
    s8 *fadeTimer;
    s16 fade;
    u8 alpha;

    text = &object->text;
    fadeTimer = text->state;
    if (text->flags & 1) {
        *fadeTimer = 8;
    }
    if (*fadeTimer > 0) {
        fade = (u8)(*fadeTimer * 31);
        alpha = 0xFF - fade;
        *fadeTimer -= frameTicks;
    } else {
        alpha = 0xFF;
        fade = 0;
    }
    if (alpha != 0) {
        hudLayoutSetPrimaryColor(0xCE, 0xC4, 0x61, alpha);
        hudLayoutQueueAt(0x92, 0xBE, 0x81, (s32)text->buffers[text->page]);
    }
    if (fade != 0) {
        hudLayoutSetPrimaryColor(0xCE, 0xC4, 0x61, fade);
        hudLayoutQueueAt(0x92, 0xBE, 0x81, (s32)text->buffers[text->page ^ 1]);
    }
    if (fade) { // FAKE: keeps fade live past the last print so it takes s0, not a spilled caller-saved register
    }
    return 1;
}

void textTypeCreate(u8 id, u8 *text, s16 initialTimer, u8 arg3, s32 row) {
    GameFD1D0State *object;
    GameFD1D0TypeState packet;

    packet.shown = 0;
    packet.progress = 0.0f;
    object = textObjectCreate(id, text, initialTimer, 8, 1, 0, arg3, row);
    if (object != NULL) {
        func_10022EC0(object->text.state, &packet, sizeof(packet));
    }
}

s32 textTypeDraw(GameFD1D0State *object) {
    GameFD1D0TextCursor *text;
    GameFD1D0TypeState *typing;
    u8 line[0x50];
    u8 prompt[] = "C:> ";

    text = &object->text;
    typing = text->state;
    if (text->flags & 1) {
        typing->shown = 0;
        typing->progress = 0.0f;
    }
    if (typing->progress < text->width) {
        typing->progress += 0.437f * frameDelta;
        while (typing->progress > 1.0f) {
            typing->shown++;
            if (text->width < typing->shown) {
                typing->shown = text->width;
            }
            typing->progress -= 1.0f;
        }
    }
    func_10022EC0(line, prompt, 4);
    func_10022EC0(line + 4, text->buffers[text->page], typing->shown);
    line[4 + typing->shown] = 0x20;
    line[5 + typing->shown] = 0xBB;
    line[6 + typing->shown] = 0;
    hudLayoutSetPrimaryColor(0, 0xFF, 0, 0x96);
    hudLayoutQueueAt(0xF, 0xBE, 0x80, (s32)line);
    return 1;
}
void textFadeWhiteCreate(u8 id, u8 *text, s16 initialTimer, u8 arg3, s32 row) {
    GameFD1D0SmallByteSlot slot;
    GameFD1D0State *object;

    slot.value = 0;
    object = textObjectCreate(id, text, initialTimer, 8, 2, 0, arg3, row);
    if (object != NULL) {
        func_10022EC0(object->text.state, &slot.value, 1);
    }
}
s32 textFadeDrawWhite(GameFD1D0State *object) {
    GameFD1D0TextCursor *text;
    s8 *fadeTimer;
    s16 fade;
    u8 alpha;

    text = &object->text;
    fadeTimer = text->state;
    if (text->flags & 1) {
        *fadeTimer = 0x14;
    }
    if (*fadeTimer > 0) {
        fade = (u8)(*fadeTimer * 12);
        alpha = 0xFF - fade;
        *fadeTimer -= frameTicks;
    } else {
        alpha = 0xFF;
        fade = 0;
    }
    if (alpha != 0) {
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, alpha);
        hudLayoutQueueAt(0x14, 0x14, 0x80, (s32)text->buffers[text->page]);
    }
    if (fade != 0) {
        hudLayoutSetPrimaryColor(0xFF, 0xFF, 0xFF, fade);
        hudLayoutQueueAt(0x14, 0x14, 0x80, (s32)text->buffers[text->page ^ 1]);
    }
    if (fade) { // FAKE: keeps fade live past the last print so it takes s0, not a spilled caller-saved register
    }
    return 1;
}

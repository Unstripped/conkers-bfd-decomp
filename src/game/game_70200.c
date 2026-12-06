#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_70200.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 * HUD layout naming evidence: docs/evidence/assets/naming/hud_layout_semantics.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15043384
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef u8 *Game70200VaList;
#define GAME70200_VA_START(ap, last) ((ap) = (u8 *)&(last) + sizeof(last))
#define GAME70200_VA_ARG(ap, type) \
    (*(((type *)((ap) = (u8 *)((((s32)(ap) + 3) & ~3) + sizeof(type)))) - 1))
#define GAME70200_VA_END(ap) ((void)0)

typedef union Game70200Command {
    struct { u32 w0; u32 w1; } words;
    u64 alignment;
} Game70200Command;

s32 func_15043384(Game70200Command *dl);
extern s32 hudLayoutQueueHead;
void *func_10022EC0(void *, const void *, u32);

void hudLayoutReset(void) {
    hudLayoutQueueHead = 0;
    func_15043384(0);
}
extern u8 hudLayoutFlags;
extern s16 hudLayoutX;
extern s16 hudLayoutY;
void hudLayoutParseAndQueue();

/* hud_set_layout_flags: set raw flags for subsequently queued layout nodes. */
void hudLayoutSetFlags(u8 flagsRaw) {
    hudLayoutFlags = flagsRaw;
}
/* hud_queue_layout_at: set position/flags and pass sixteen argument words to the parser. */
void hudLayoutQueueAt(s32 x, s32 y, u8 flagsRaw, u8 *format, ...) {
    Game70200VaList args;
    s32 argumentWords[16];
    s32 argumentIndex;

    hudLayoutFlags = flagsRaw;
    hudLayoutX = x;
    hudLayoutY = y;
    GAME70200_VA_START(args, format);
    for (argumentIndex = 0; argumentIndex < 16; argumentIndex++) {
        argumentWords[argumentIndex] = GAME70200_VA_ARG(args, s32);
    }
    GAME70200_VA_END(args);
    hudLayoutParseAndQueue(format, argumentWords);
}

/* hud_queue_layout_at_current_position: pass sixteen argument words to the parser. */
void hudLayoutQueue(u8 *format, ...) {
    Game70200VaList args;
    s32 argumentWords[16];
    s32 argumentIndex;

    GAME70200_VA_START(args, format);
    for (argumentIndex = 0; argumentIndex < 16; argumentIndex++) {
        argumentWords[argumentIndex] = GAME70200_VA_ARG(args, s32);
    }
    GAME70200_VA_END(args);
    hudLayoutParseAndQueue(format, argumentWords);
}

typedef struct Game70200Anchor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Game70200Anchor;

/* 0x5C-byte queued layout node; field_12..field_15 remain unresolved. */
typedef struct Game70200TextNode {
    Game70200Anchor *attachedObject;
    f32 scale;
    s16 x;
    s16 yOrVerticalOffset;
    u8 flagsRaw;
    u8 kindSelector;
    u8 primaryRed;
    u8 primaryGreen;
    u8 primaryBlue;
    u8 primaryAlpha;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 pad_16[2];
    struct Game70200TextNode *next;
    u8 text[0x40];
} Game70200TextNode;

void *func_10003C40(s32, s32, s32, s32);
s32 func_151EFF94(u8 *, const u8 *, ...);
extern u8 D_80085CC0[];
extern u8 D_80085CC4[];
extern s8 humanPlayerCount;
extern s32 D_80098B90;
extern s32 D_80098B94;
extern Game70200TextNode *hudLayoutQueueTail;
extern u8 D_800CBD6C;
extern u8 D_800CBD6D;
extern u8 D_800CBD6E;
extern u8 D_800CBD6F;
extern u8 hudLayoutPrimaryRed;
extern u8 hudLayoutPrimaryGreen;
extern u8 hudLayoutPrimaryBlue;
extern u8 hudLayoutPrimaryAlpha;
extern s32 hudLayoutAttachedObject;
extern s16 hudLayoutVerticalOffset;
extern f32 hudLayoutScale;

/* hud_parse_and_queue_layout: append text or 1-based HUD sprite-selector nodes. */
void hudLayoutParseAndQueue(u8 *format, s32 *argumentWords) {
    s32 pad2;
    s32 finished;
    s32 pad;
    Game70200TextNode *node;
    u8 *out;
    s32 argumentIndex;
    s32 conversionIndex;
    u8 ch;
    u8 *conversion;

    argumentIndex = 0;
    conversion = D_80085CC4;
    while (*format != 0) {
        node = func_10003C40(sizeof(Game70200TextNode), 1, 0, 1);
        if (node == 0) {
            return;
        }
        node->next = 0;
        finished = 0;
        if (hudLayoutQueueTail == 0) {
            hudLayoutQueueHead = (s32)node;
        } else {
            hudLayoutQueueTail->next = node;
        }
        out = node->text;
        node->kindSelector = 0;
        do {
            ch = *format;
            if (ch == '%') {
                format++;
                *conversion = '%';
                for (conversionIndex = 1; conversionIndex != 0; conversionIndex++, format++) {
                    u8 *destination = &conversion[conversionIndex];

                    destination[0] = *format;
                    destination[1] = 0;
                    switch (destination[0]) {
                    case 'X':
                    case 'd':
                    case 'x':
                        func_151EFF94(out, conversion,
                                     argumentWords[argumentIndex++]);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    case 'F':
                    case 'f': {
                        f32 *number = (f32 *)argumentWords[argumentIndex++];
                        f32 value = *number;

                        func_151EFF94(out, D_80085CC0, &D_80098B90,
                                     &D_80098B94,
                                     (f64)value);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    }
                    case 's':
                        func_151EFF94(out, conversion,
                                     argumentWords[argumentIndex++]);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    case '%':
                        *out++ = *format;
                        *out = 0;
                        conversionIndex = -1;
                        break;
                    default: // FAKE: empty default at the join (bound check to 0x150430D4) adds CFG blocks that give argumentWords s4 and the conversion buffer s3; without it they swap
                        break;
                    }
                }
            } else if (ch == '#') {
                node->kindSelector = argumentWords[argumentIndex++];
                format += 2;
            } else if (ch == '\n') {
                format++;
                finished = 1;
            } else if (ch == 0) {
                finished = 1;
            } else {
                *out = ch;
                format++;
                out++;
                *out = 0;
            }
        } while (finished == 0);

        node->flagsRaw = hudLayoutFlags;
        node->attachedObject = (Game70200Anchor *)hudLayoutAttachedObject;
        if (node->attachedObject != 0) {
            node->yOrVerticalOffset = hudLayoutVerticalOffset;
            node->flagsRaw |= 1;
            node->flagsRaw = node->flagsRaw; // ORIG: the target stores the or-ed flags twice (sb t6,0xC(v0) at 0x1504317C and again at 0x15043180)
            if (humanPlayerCount >= 2) {
                node->scale = hudLayoutScale + hudLayoutScale;
            } else {
                node->scale = hudLayoutScale;
            }
        } else {
            node->x = hudLayoutX;
            node->yOrVerticalOffset = hudLayoutY;
            node->scale = hudLayoutScale;
        }
        node->primaryRed = hudLayoutPrimaryRed;
        node->primaryGreen = hudLayoutPrimaryGreen;
        node->primaryBlue = hudLayoutPrimaryBlue;
        node->primaryAlpha = hudLayoutPrimaryAlpha;
        node->field_12 = D_800CBD6C;
        node->field_13 = D_800CBD6D;
        node->field_14 = D_800CBD6E;
        node->field_15 = D_800CBD6F;
        hudLayoutQueueTail = node;
        if (node->kindSelector != 0) {
            node->primaryRed = 0xFF;
            node->primaryGreen = 0xFF;
            node->primaryBlue = 0xFF;
        } else {
            hudLayoutY += 0xB;
        }
    }
    hudLayoutAttachedObject = 0;
}

/* hud_set_layout_scale: set scale for subsequently queued layout nodes. */
void hudLayoutSetScale(f32 scale) {
    hudLayoutScale = scale;
}

/* hud_attach_layout_to_object: set the object and pre-projection vertical offset. */
void hudLayoutAttachToObject(s32 attachedObject, s32 verticalOffset) {
    hudLayoutFlags |= 1;
    hudLayoutFlags = hudLayoutFlags; // ORIG: the target stores the or-ed flags twice (sb t8,0(v0) at 0x150432E0 and again at 0x150432E4)
    hudLayoutVerticalOffset = verticalOffset;
    hudLayoutAttachedObject = attachedObject;
}
/* hud_set_layout_position: set X/Y for subsequently queued screen layout nodes. */
void hudLayoutSetPosition(s16 x, s16 y) {
    hudLayoutX = x;
    hudLayoutY = y;
}

/* hud_set_primary_rgba: set primary color bytes for subsequently queued nodes. */
void hudLayoutSetPrimaryColor(u8 red, u8 green, u8 blue, u8 alpha) {
    hudLayoutPrimaryRed = red;
    hudLayoutPrimaryGreen = green;
    hudLayoutPrimaryBlue = blue;
    hudLayoutPrimaryAlpha = alpha;
}
/* Partial renderer descriptor; field_4 remains unresolved. */
typedef struct Game70200TextureInfo {
    s32 flatAssetIndex;
    s16 field_4;
    s16 tileWidth;
    s16 tileHeight;
} Game70200TextureInfo;

void func_10004074(s32);
s32 func_10022EEC(void *);
void *func_150417AC(void *, f32, f32, void *, s32, s32, s32, s32, f32, f32, s32);
void func_150428D4(void *, s32 *, s32 *, s32 *);
s32 spriteProjectPoint(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
void *func_151ED430(void *, Game70200TextureInfo *, s32, s32, s32, s32, f32, s32);
extern s32 renderPlayerIndex;
extern u8 D_800859A0[];
/* Eight-byte HUD selector metadata at D_800859E0; scaleByte is divided by 128. */
typedef struct Game70200Effect {
    u8 tileColumns;
    u8 tileRows;
    u8 scaleByte;
    u8 flagsRaw;
    s32 flatAssetIndex;
} Game70200Effect;
extern Game70200Effect D_800859E0[];
extern Game70200Effect D_80085AA8;
extern s32 D_80085CD0;
extern f32 uiScaleX;
extern f32 uiScaleY;
extern f32 D_80098C64;
extern s32 elapsedFrameTicks;
extern Game70200TextureInfo D_80090060;

#define GAME70200_COMMAND(p, first, second) do { \
    Game70200Command *command = (p)++; \
    command->words.w0 = (u32)(first); \
    command->words.w1 = (u32)(second); \
} while (0)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15043384 CURRENT (3873) */
s32 func_15043384(Game70200Command *dl) {
    s32 width;
    s32 unused1;
    s32 unused2;
    Game70200TextNode *text;
    Game70200Effect *effect;
    s32 visible;
    s32 extra_pass;
    f32 scale;
    s32 pulse;
    s32 alpha;
    f32 projected_x;
    f32 projected_y;
    f32 projected_z;
    f32 projected_w;
    s32 base;

    text = (Game70200TextNode *)hudLayoutQueueHead;
    D_80085CD0++;
    if (text != 0) {
        GAME70200_COMMAND(dl, 0xDE000000, (s32)D_800859A0);
        GAME70200_COMMAND(dl, 0xEF002C3F, 0x00504240);
        while (text != 0) {
                if (text->kindSelector == 0) {
                    visible = 1;
                    extra_pass = 0;
                    if (text->flagsRaw & 0x40) {
                        text->flagsRaw &= ~0x40;
                    } else {
                        text->x = (s32)((f32)text->x * uiScaleX);
                        text->yOrVerticalOffset = (s32)((f32)text->yOrVerticalOffset * uiScaleY);
                    }
                    if (text->flagsRaw & 0x80) {
                        extra_pass = 1;
                        text->flagsRaw &= ~0x80;
                    }
                    base = (s32)text->attachedObject;
                    if (base != 0) {
                        renderPlayerIndex = 0;
                        visible = spriteProjectPoint(
                            ((Game70200Anchor *)base)->x,
                            ((Game70200Anchor *)base)->y + (f32)text->yOrVerticalOffset,
                            ((Game70200Anchor *)base)->z,
                            &projected_x, &projected_y,
                            &projected_z, &projected_w,
                            D_80098C64);
                        if (visible != 0) {
                            text->x = (s32)projected_x;
                            text->yOrVerticalOffset = (s32)projected_y;
                        }
                    }
                    if ((text->flagsRaw == 1) || (text->field_15 != 0)) {
                        func_150428D4(text->text, &width,
                                      &unused1, &unused2);
                        width = (s32)((f32)width * text->scale);
                    }
                    if (text->flagsRaw == 1) {
                        text->x -= width >> 1;
                    }
                    if (visible != 0) {
                        scale = text->scale * 4096.0f;
                        if (extra_pass != 0) {
                            dl = func_150417AC(dl,
                                (f32)(text->x + 1), (f32)(text->yOrVerticalOffset + 1), text->text,
                                0, 0, 0, text->primaryAlpha, scale, scale,
                                func_10022EEC(text->text));
                        }
                        dl = func_150417AC(dl,
                            (f32)text->x, (f32)text->yOrVerticalOffset, text->text,
                            text->primaryRed, text->primaryGreen, text->primaryBlue, text->primaryAlpha,
                            scale, scale, func_10022EEC(text->text));
                    }
                    GAME70200_COMMAND(dl, 0xE7000000, 0);
                } else {
                    pulse = text->kindSelector - 1;
                    effect = &D_800859E0[pulse];
                    scale = (f32)effect->scaleByte * 0.0078125f;
                    GAME70200_COMMAND(dl, 0xFC12D225, 0xFFA7FFFF);
                    base = effect->flagsRaw;
                    if (base & 2) {
                        D_80090060.tileWidth = 0x10;
                        D_80090060.tileHeight = 0x10;
                    }
                    if (base & 1) {
                        GAME70200_COMMAND(dl, 0xE7000000, 0);
                        GAME70200_COMMAND(dl, 0xFB000000, (text->primaryRed << 24) | (text->primaryGreen << 16) |
                                (text->primaryBlue << 8) | text->primaryAlpha);
                        D_80090060.flatAssetIndex = effect[-1].flatAssetIndex;
                        dl = func_151ED430(dl, &D_80090060, text->x, text->yOrVerticalOffset,
                                          effect[-1].tileColumns, effect[-1].tileRows, scale, 0);
                        pulse = (elapsedFrameTicks * 2) & 0x7F;
                        if (pulse >= 0x40) {
                            pulse = 0x7F - pulse;
                        }
                        alpha = (s32)(text->primaryAlpha * ((pulse + pulse + pulse) + 0x3F)) >> 8;
                        if (alpha >= 0x100) {
                            alpha = 0xFF;
                        }
                        text->primaryAlpha = alpha;
                    }
                    GAME70200_COMMAND(dl, 0xE7000000, 0);
                    GAME70200_COMMAND(dl, 0xFB000000, (text->primaryRed << 24) | (text->primaryGreen << 16) |
                            (text->primaryBlue << 8) | text->primaryAlpha);
                    base = effect->flatAssetIndex;
                    D_80090060.flatAssetIndex = base;
                    if (effect == &D_80085AA8) {
                        pulse = (D_80085CD0 >> 1) % 10;
                        if (pulse >= 6) {
                            pulse = 10 - pulse;
                        }
                        D_80090060.flatAssetIndex = base + pulse;
                    }
                    dl = func_151ED430(dl, &D_80090060, text->x, text->yOrVerticalOffset,
                                      effect->tileColumns, effect->tileRows, scale, 0);
                    GAME70200_COMMAND(dl, 0xDE000000, (s32)D_800859A0);
        GAME70200_COMMAND(dl, 0xEF002C3F, 0x00504240);
                    if (effect->flagsRaw & 2) {
                        D_80090060.tileWidth = 0x20;
                        D_80090060.tileHeight = 0x20;
                    }
                }
            {
                Game70200TextNode *next = text->next;
                func_10004074((s32)text);
                text = next;
            }
        }
        GAME70200_COMMAND(dl, 0xE7000000, 0);
    }
    hudLayoutPrimaryRed = 0xFF;
    hudLayoutPrimaryGreen = 0xFF;
    hudLayoutPrimaryBlue = 0xFF;
    hudLayoutPrimaryAlpha = 0xFF;
    D_800CBD6C = 0;
    D_800CBD6D = 0;
    D_800CBD6E = 0;
    D_800CBD6F = 0x80;
    hudLayoutX = 10;
    hudLayoutY = 10;
    hudLayoutScale = 1.0f;
    hudLayoutFlags = 0;
    hudLayoutQueueHead = 0;
    hudLayoutQueueTail = 0;
    hudLayoutAttachedObject = 0;
    return (s32)dl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15043384 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_70200/func_15043384.s")
typedef struct Game70200Entry {
    s32 buffer;
    s32 size;
    s32 readPosition;
    s32 writePosition;
} Game70200Entry;

void ringBufferInit(Game70200Entry *ring, s32 buffer, s32 size) {
    if (ring) {
        ring->buffer = buffer;
        ring->size = size;
        ring->writePosition = 0;
        ring->readPosition = 0;
    }
}
s32 ringBufferWrite(s32 buffer, s32 size, s32 position, s32 *data, s32 length) {
    s32 chunk;

    if (length != 0) {
        do {
            if (size < position + length) {
                chunk = size - position;
            } else {
                chunk = length;
            }
            func_10022EC0((u8 *)buffer + position, data, chunk);
            position += chunk;
            data = (s32 *)((u8 *)data + chunk);
            length -= chunk;
            if (position >= size) {
                position = 0;
            }
        } while (length != 0);
    }
    return position;
}
s32 ringBufferRead(s32 buffer, s32 size, s32 position, s32 *data, s32 length) {
    s32 chunk;

    if (length != 0) {
        do {
            if (size < position + length) {
                chunk = size - position;
            } else {
                chunk = length;
            }
            func_10022EC0(data, (u8 *)buffer + position, chunk);
            position += chunk;
            data = (s32 *)((u8 *)data + chunk);
            length -= chunk;
            if (position >= size) {
                position = 0;
            }
        } while (length != 0);
    }
    return position;
}
s32 ringBufferSkip(s32 buffer, s32 size, s32 position, s32 length) {
    s32 chunk;

    if (length != 0) {
        do {
            if (size < (position + length)) {
                chunk = size - position;
            } else {
                chunk = length;
            }
            position += chunk;
            length -= chunk;
            if (position >= size) {
                position = 0;
            }
        } while (length != 0);
    }
    return position;
}
s32 ringBufferWrite(s32, s32, s32, s32 *, s32);       /* extern */

s32 ringBufferPushMessage(Game70200Entry *ring, s32 *message, s32 length) {
    s32 position;
    s32 limit;

    if (length != 0 && message != 0) {
        length += 4;
        length = (length + 3) & ~3;
        position = ring->writePosition;
        limit = ring->readPosition;
        if (position < limit) {
            if (position + length >= limit) {
                return 1;
            }
        } else if (position + length - ring->size >= limit) {
            return 1;
        }
        length -= 4;
        ring->writePosition = ringBufferWrite(ring->buffer, ring->size,
            ringBufferWrite(ring->buffer, ring->size, position, &length, 4),
            message, length);
    }
    return 0;
}
s32 ringBufferRead(s32, s32, s32, s32 *, s32);       /* extern */

s32 ringBufferPopMessage(Game70200Entry *ring, u8 *message, s32 capacity) {
    s32 header[2];
    s32 position;
    s32 result;

    header[0] = 0;
    position = ring->readPosition;
    if (position == ring->writePosition) {
        return 0;
    }
    result = ringBufferRead(ring->buffer, ring->size, position, header, 4);
    if (capacity < header[0]) {
        capacity -= 1;
        result = ringBufferRead(ring->buffer, ring->size, result, (s32 *)message, capacity);
        message[capacity] = 0;
        result = ringBufferSkip(ring->buffer, ring->size, result, header[0] - capacity);
    } else if (header[0] != 0) {
        result = ringBufferRead(ring->buffer, ring->size, result, (s32 *)message, header[0]);
    }
    ring->readPosition = result;
    return header[0];
}

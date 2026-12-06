#include "types.h"

/*
 * Reviewed source unit: src/game/game_1478C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1511A410
 * - func_1511A494
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_1478C0/func_1511A410.s")

typedef struct {
    s32 *entries;
    u8 count, kind;
    s8 world;
    u8 stride, bounce;
    u8 pad9[3];
} Game1478C0Sequence;

extern Game1478C0Sequence D_80089324[], D_80089444[];
extern s32 currentLevel;
s32 func_1511A410(s8 *, s32 *);
s32 textureResourceLoad(s32, s32 *, s32, s32);
void placedObjectAddTextureBinding(s32, s32, s32, s32, s32);

typedef struct Game1478C0SeqObject {
    u8 pad0[0x1C];
    s8 *markers;
    u8 pad20[0x34];
    u16 kind;
} Game1478C0SeqObject;

void func_1511A494(void *arg0, void *arg1, void *arg2) {
    Game1478C0Sequence *cursor;
    s32 loadedOffset;
    s32 kind;
    Game1478C0Sequence *selected;
    s32 result;
    s32 position;
    s32 direction;
    s32 upper;
    s32 source;
    s32 pad;
    s32 secondary;
    s32 flags;
    s32 address;

    selected = NULL;
    cursor = D_80089324; do { // LAYOUT: cursor's la shares the loop-head line with the hoisted end/currentLevel addresses
        kind = cursor->kind;
        if (cursor->world != -1) {
            if (currentLevel != cursor->world) {
                continue;
            }
            if (kind != 0xFF) {
                kind |= 0x8000;
            }
        }
        if (kind == 0xFF || kind == ((Game1478C0SeqObject *)arg0)->kind) {
            selected = cursor;
            break;
        }
    } while (++cursor != D_80089444);
    if (selected == NULL) {
        return;
    }
    if (*(s32 *)arg1 == 0) {
        result = func_1511A410(((Game1478C0SeqObject *)arg0)->markers, &upper);
        *(s32 *)arg1 = (upper << 16) | result;
    } else {
        upper = (*(s32 *)arg1 >> 16) & 0xFFFF;
    }
    direction = (s16)((*(s32 *)arg2 >> 16) & 0xFFFF);
    position = *(s32 *)arg2 & 0xFFFF;
    if (direction == 0) {
        direction = 1;
    }
    position += direction;
    if (selected->bounce) {
        if (position < 0) {
            direction = 1;
            position = selected->stride;
        } else if (position >= selected->count * selected->stride) {
            direction = -1;
            position = (selected->count - 1) * selected->stride;
        }
    } else if (position >= selected->count * selected->stride) {
        position -= selected->count * selected->stride;
        direction = 1;
    }
    source = selected->entries[position / selected->stride];
    secondary = 0;
    if (currentLevel == 6 || currentLevel == 0x3B) {
        flags = 3;
    } else {
        flags = 0x3E;
    }
    address = textureResourceLoad(source, &loadedOffset, flags, 0);
    if (upper != 0) {
        secondary = loadedOffset + address - 0x20;
    }
    placedObjectAddTextureBinding((s32)arg0, address, secondary, 4, 5);
    *(s32 *)arg2 = (direction << 16) | position;
}
void func_15116110(void);
void func_1511A494(void *, void *, void *);

void func_1511A6FC(void *arg0) {
    if (*(s32 *)((u8 *)arg0 + 0x3C) != 0) {
        func_15116110();
    }
    func_1511A494(arg0, (u8 *)arg0 + 0x80, (u8 *)arg0 + 0x84);
}
s32 cutsceneObjectHasTrack(s32, s32);
void func_151162D4(void *);
extern u8 cutsceneState;
extern s32 placedObjects;

void func_1511A738(void *arg0) {
    if ((cutsceneState == 1) &&
        (cutsceneObjectHasTrack(((s32)arg0 - placedObjects) / 160, 0) != 0)) {
        *(s32 *)((u8 *)arg0 + 0x7C) = 0;
        *(f32 *)((u8 *)arg0 + 0x18) = 0.0f;
    }
    func_151162D4(arg0);
    func_1511A494(arg0, (u8 *)arg0 + 0x80, (u8 *)arg0 + 0x84);
}

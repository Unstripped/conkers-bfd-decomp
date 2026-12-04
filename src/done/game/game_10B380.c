#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10B380.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_150DDED0(void *arg0) {
    void *object;
    s32 tag;

    object = effectTimedCreateNoDraw(0x64, 2, -1, 1, 0, 1, 0xFF, 0);
    if (object == 0) {
        return;
    }
    tag = *(u8 *)((u8 *)arg0 + 0x72);
    switch (tag) {
    case 0xFB:
        *(s8 *)((u8 *)object + 0x28) = 1;
        break;
    case 0xFC:
        *(s8 *)((u8 *)object + 0x28) = 2;
        break;
    case 0xFD:
        *(s8 *)((u8 *)object + 0x28) = 4;
        break;
    case 0xFE:
        *(s8 *)((u8 *)object + 0x28) = 3;
        break;
    default:
        effectNodeDestroy(object);
        break;
    }
}
extern void func_150DBD70(u8, void *);

void func_150DDF88(void *effect) {
    func_150DBD70(*(u8 *)((u8 *)effect + 0x28), effect);
}
f32 randomUnitFloat();

typedef struct {
    s32 field_00;
    s16 field_04;
    s8 field_06;
    u8 pad_07;
    s32 field_08;
    s32 field_0C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 pad_16[2];
    s32 field_18;
    u32 pad_1C;
    /* func_1513C350 copies the complete 0x28-byte descriptor. */
    u8 unknown_20[8];
} Game10B380Packet;

typedef struct Game10B380Entry {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[8];
} Game10B380Entry;

s32 func_150DDFAC(u8 *emitter, s32 arg1, s32 arg2, s32 arg3, f32 y, void *arg5) {
    void *state;
    Game10B380Entry *points;
    Game10B380Packet packet;
    f32 scale;

    state = *(void **)(emitter + 0x98);
    points = *(Game10B380Entry **)(emitter + 0x94);
    scale = (randomUnitFloat() * 70.0f) + 10.0f;
    *(s8 *)((u8 *)state + 0x20) = 4;
    switch (randomU32() & 1) {
    case 0:
        packet.field_06 = 0x1D;
        break;
    case 1:
        packet.field_06 = 0x1E;
        break;
    }
    packet.field_08 = 0;
    packet.field_0C = 0;
    packet.field_00 = 0x11;
    packet.field_04 = 0x64;
    packet.field_10 = 0xFF;
    packet.field_11 = 0xFF;
    packet.field_12 = 0;
    packet.field_13 = 0;
    packet.field_14 = 0;
    packet.field_15 = 0xFF;
    packet.field_18 = 0x30002;
    func_1513C73C((s32)&packet, 5, 0, (s32)arg5, points[(s8)emitter[0x2D]].x, y, points[(s8)emitter[0x2D]].z, scale, scale, randomU32() & 0xFF, (randomU32() & 1) + (randomU32() & 1), 0, emitter[0xC], emitter[1]);
    return 1;
}

s32 func_150DE12C(u8 *emitter, s32 arg1, s32 arg2, s32 arg3, f32 y, void *arg5) {
    void *state;
    Game10B380Entry *points;
    Game10B380Packet packet;
    f32 scale;

    state = *(void **)(emitter + 0x98);
    points = *(Game10B380Entry **)(emitter + 0x94);
    scale = (randomUnitFloat() * 10.0f) + 10.0f;
    *(s8 *)((u8 *)state + 0x20) = 4;
    switch (randomU32() & 1) {
    case 0:
        packet.field_06 = 0x1B;
        break;
    case 1:
        packet.field_06 = 0x1C;
        break;
    }
    packet.field_08 = 0;
    packet.field_0C = 0;
    packet.field_00 = 0x11;
    packet.field_04 = 0x64;
    packet.field_10 = 0xFF;
    packet.field_11 = 0xFF;
    packet.field_12 = 0;
    packet.field_13 = 0;
    packet.field_14 = 0;
    packet.field_15 = 0xAA;
    packet.field_18 = 0x30002;
    func_1513C73C((s32)&packet, 5, 0, (s32)arg5, points[(s8)emitter[0x2D]].x, y, points[(s8)emitter[0x2D]].z, scale, scale, randomU32() & 0xFF, (randomU32() & 1) + (randomU32() & 1), 0, emitter[0xC], emitter[1]);
    return 1;
}
typedef struct Game10B380Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
} Game10B380Object;

s32 func_150DE2A4(Game10B380Object *effect) {
    s16 value = effect->field_1C;

    if (value < 0x20) {
        effect->field_28 = value * 8;
    }

    return 1;
}
void func_150DE2C4(void *effect) {
    *(s16 *)((u8 *)effect + 0x34) = (s16) (*(s16 *)((u8 *)effect + 0x34) - 0x1A);
    *(s16 *)((u8 *)effect + 0x36) = (s16) (*(s16 *)((u8 *)effect + 0x36) - 0x1A);
    if ((*(s16 *)((u8 *)effect + 0x34) < 0xA) || (*(s16 *)((u8 *)effect + 0x36) < 0xA)) {
        *(s16 *)((u8 *)effect + 0x38) = 0;
    }
}

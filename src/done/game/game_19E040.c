#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19E040.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

typedef struct Game70F4CPacket {
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    f32 random[3];
    f32 scale[3];
    s32 life;
    s32 texture;
    u32 pad44;
    f32 color[3];
    u8 flags[10];
    u8 pad5E[2];
} Game70F4CPacket;

s32 displayListAcquire(s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_151718F0(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);
extern f32 breakPieceOffsets[][3];

void func_15170B90(s32 object, s32 baseKind, s32 arg2, s32 mode, u8 arg4, s32 arg5) {
    f32 originX;
    Game70F4CPacket packet;
    f32 originY;
    f32 originZ;
    s32 index;
    s32 texture;
    s32 kind;
    f32 x;

    originX = *(s16 *)(object + 0x10);
    originY = *(s16 *)(object + 0x12);
    originZ = *(s16 *)(object + 0x14);
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.life = 60;
    packet.color[0] = 0.3f;
    packet.color[1] = -0.7f;
    packet.flags[0] = 2;
    packet.color[2] = -0.2f;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.flags[5] = 60;
    packet.flags[7] = arg2;
    packet.flags[8] = 0;
    packet.flags[9] = 0;
    index = 0;
    do {
        if (mode & 2) {
            const u8 kinds[6] = { 7, 2, 3, 8, 9, 10 };
            kind = kinds[index];
        } else if (mode & 1) {
            kind = baseKind + index;
        } else {
            kind = baseKind;
        }
        texture = displayListAcquire(kind);
        x = breakPieceOffsets[index][0];
        packet.position[0] = x + originX;
        packet.position[1] = breakPieceOffsets[index][1] + originY;
        packet.position[2] = breakPieceOffsets[index][2] + originZ;
        packet.flags[6] = kind;
        packet.velocity[0] = x * 0.08f;
        packet.velocity[1] = fabsf(breakPieceOffsets[index][1]) * 0.08f + 7;
        packet.velocity[2] = breakPieceOffsets[index][2] * 0.08f;
        packet.velocity[0] += (f32)((s32)randomU32() >> 16) * 0.00006103515625f;
        packet.velocity[1] += (f32)((s32)randomU32() >> 16) * 0.00006103515625f;
        packet.velocity[2] += (f32)((s32)randomU32() >> 16) * 0.00006103515625f;
        packet.random[0] = (f32)((s32)randomU32() >> 16) * 0.0000762939453125f;
        packet.random[1] = (f32)((s32)randomU32() >> 16) * 0.0000762939453125f;
        packet.random[2] = (f32)((s32)randomU32() >> 16) * 0.0000762939453125f;
        packet.texture = texture;
        func_15168BE4((struct Game1944C0State *)&packet, arg4, arg5);
        index++;
    } while (index != 6);
    func_151718F0(originX, originY - 80.0f, originZ, 70.0f, 500,
                  0.00457763671875f, 0, 10, arg4, arg5);
    *(s8 *)(object + 0x6E) = 1;
}


void func_15170B90(s32, s32, s32, s32, u8, s32);
extern s32 currentLevel;

void func_15170EC4(s32 object, u8 arg1, s32 arg2) {
    switch (currentLevel) {
    case 2:
        func_15170B90(object, 1, 1, 1, (s32)arg1, arg2);
        return;
    case 16:
        func_15170B90(object, 0xA9, 8, 0, (s32)arg1, arg2);
        return;
    }
}
typedef struct Game70F4CEntry {
    u16 kind;
    u16 pad2;
    f32 position[3];
    f32 rotation[3];
} Game70F4CEntry;

f32 randomUnitFloat(void);
f32 fabsf(f32);
extern Game70F4CEntry breakPieceTable[];

void func_15170F4C(u8 *object, u8 arg1, s32 arg2) {
    f32 rate;
    Game70F4CPacket packet;
    s32 count;
    f32 originX;
    f32 originY;
    f32 originZ;
    Game70F4CEntry *entry;
    s32 index;
    s32 texture;

    packet.flags[8] = 2;
    packet.flags[9] = 1;
    packet.flags[7] = 6;
    packet.flags[5] = 0;
    count = 6;
    entry = breakPieceTable;
    index = 0;
    originX = *(s16 *)(object + 0x10);
    originY = *(s16 *)(object + 0x12);
    originZ = *(s16 *)(object + 0x14);
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 2.0f;
    packet.scale[1] = 2.0f;
    packet.scale[2] = 2.0f;
    packet.life = 60;
    packet.flags[0] = 2;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.color[0] = 0.3f;
    packet.color[1] = -0.7f;
    packet.color[2] = -0.2f;
    rate = 0.1f;
    do {
        texture = displayListAcquire(entry->kind);
        packet.flags[6] = entry->kind;
        packet.position[0] = entry->position[0] + originX;
        packet.position[1] = entry->position[1] + originY;
        packet.position[2] = entry->position[2] + originZ;
        packet.velocity[0] = entry->position[0] * 0.09f;
        packet.velocity[1] = fabsf(entry->position[1]) * 0.23f;
        packet.velocity[2] = entry->position[2] * 0.09f;
        packet.rotation[0] = entry->rotation[0];
        packet.rotation[1] = entry->rotation[1];
        packet.rotation[2] = entry->rotation[2];
        packet.random[0] = packet.rotation[0] * rate;
        packet.random[1] = randomUnitFloat() * 4.0f - 2.0f;
        packet.random[2] = randomUnitFloat() * 10.0f - 5.0f;
        packet.texture = texture;
        func_15168BE4((struct Game1944C0State *)&packet, arg1, arg2);
        index++;
        entry++;
    } while (index < count);
    object[0x6E] = 1;
}


void func_150C3D5C(void);
void actorDestroy(u8 *, s32);

void func_151711C4(u8 *actor) {
    if (actor[4] == 0x33) {
        func_150C3D5C();
    }
    actorDestroy(actor, 1);
}
void func_15171200(s32 count, s32 kind, f32 originX, f32 originY, f32 originZ, f32 arg5, f32 minSize, f32 maxSize,
                   f32 scatter, s32 arg9, s32 life, f32 arg11, u8 arg12, s32 arg13) {
    s32 i;
    Game70F4CPacket packet;
    f32 range;
    s32 texture;
    f32 size;
    f32 driftX;
    f32 lift;
    f32 driftZ;
    f32 spread;

    range = maxSize - minSize;
    packet.life = life;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.color[0] = arg11 * -0.75f;
    packet.color[1] = arg11;
    packet.flags[0] = 2;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.flags[6] = kind;
    packet.flags[7] = arg9;
    packet.flags[8] = 1;
    packet.flags[9] = 1;
    scatter *= 1.5258789e-05f;
    packet.color[2] = -0.2f;
    spread = arg5 * 6.1035157e-06f;
    arg5 *= 0.8f;
    for (i = 0; i < count; i++) {
        packet.position[0] = (f32)((s32)randomU32() >> 16) * scatter + originX;
        packet.position[1] = (f32)((s32)randomU32() >> 16) * scatter + originY;
        packet.position[2] = (f32)((s32)randomU32() >> 16) * scatter + originZ;
        texture = displayListAcquire(kind);
        packet.texture = texture;
        driftX = (f32)((s32)randomU32() >> 16) * 0.00022888184f;
        packet.velocity[0] = driftX;
        lift = (f32)(randomU32() & 0xFFFF) * spread + arg5;
        packet.velocity[1] = lift;
        driftZ = (f32)((s32)randomU32() >> 16) * 0.00022888184f;
        packet.velocity[2] = driftZ;
        packet.random[0] = (f32)((s32)randomU32() >> 16) * 0.00015258789f;
        packet.random[1] = (f32)((s32)randomU32() >> 16) * 0.00015258789f;
        packet.random[2] = (f32)((s32)randomU32() >> 16) * 0.00015258789f;
        packet.scale[0] = (f32)(randomU32() & 0xFFFF) * 1.5258789e-05f * range + minSize;
        packet.scale[1] = (f32)(randomU32() & 0xFFFF) * 1.5258789e-05f * range + minSize;
        size = (f32)(randomU32() & 0xFFFF) * 1.5258789e-05f * range + minSize;
        packet.flags[5] = (packet.scale[1] + packet.scale[0] + size) * 6.666667f + 20.0f;
        packet.scale[2] = size;
        func_15168BE4((struct Game1944C0State *)&packet, arg12, arg13);
    }
}

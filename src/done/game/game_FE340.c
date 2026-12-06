#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FE340.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void actorSpawnHitFragments();
void func_15145A50(u8 *);
void func_10010154(s32, void *, s32, s32, s32);
void func_1507CD64(void *, s32);
void func_151951E0(u8 *);
extern s32 tileScrollS0;
extern s32 tileScrollT0;
extern s32 tileScrollS1;
extern s32 tileScrollT1;
extern s32 frameTicks;
extern u8 actors[];
extern u8 *placedObjects;
extern u32 *placedObjectActorMasks;

void func_150D0E90(s32 arg0) {
    s32 i;
    s32 index;

    tileScrollS0 += frameTicks * 0x28;
    tileScrollT0 += frameTicks * -0x42;
    tileScrollS1 += frameTicks * -8;
    tileScrollT1 += frameTicks * 0x5C;
    i = 0;
    if ((*(u8 **)(actors + 0x31C))[0x120] == 0) {
        do {
            index = ((u8 *)placedObjectFindById(0xFA - i) - placedObjects) / 160;
            if (placedObjectActorMasks[index] & 1) {
                func_151951E0(actors);
                func_10010154(0x627, actors, 0x7FFF, 0xC8, 0x2BC);
            }
            i++;
        } while (i != 3);
        index = ((u8 *)placedObjectFindById(0xFB) - placedObjects) / 160;
        if (placedObjectActorMasks[index] & 1) {
            func_10010154(0x627, actors, 0x7FFF, 0xC8, 0x2BC);
            actorSpawnHitFragments(actors, 1, 1, 1, 1, 0, 0xFF, 1);
            func_15145A50(actors);
            func_1507CD64(actors, 6);
        }
    }
}
typedef struct GameFE340Packet {
    u8 id;
    u8 pad1[3];
    void *object;
    s8 value8;
    u8 pad9[3];
    f32 valueC;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s8 value24;
    u8 pad25;
    s16 value26;
    s16 value28;
    s16 value2A;
    s16 value2C;
    s8 value2E;
    s8 value2F;
    s8 value30;
    u8 pad31[3];
    f32 value34;
    s8 value38;
    s8 value39;
    u8 pad3A[2];
} GameFE340Packet;

void *func_15134DAC();
extern f32 D_800A0890;

void func_150D10E4(u8 *arg0, u8 arg1, void *arg2, s32 arg3) {
    GameFE340Packet packet;

    packet.id = arg0[0x3B];
    packet.object = arg0;
    packet.value8 = 0;
    packet.valueC = 0.0f;
    packet.value10 = 0.0f;
    packet.value14 = 0.0f;
    packet.value18 = 0.0f;
    if (arg1 != 0) {
        packet.value1C = -30.0f;
    } else {
        packet.value1C = 30.0f;
    }
    packet.value20 = 0.0f;
    packet.value24 = 2;
    packet.value26 = 0x32;
    packet.value28 = 0x16;
    packet.value2A = 0x7D0;
    packet.value2C = 0;
    packet.value2E = 6;
    packet.value2F = 7;
    packet.value30 = -1;
    packet.value38 = 0;
    packet.value39 = -1;
    packet.value34 = D_800A0890;
    func_15134DAC(&packet.id, 0, arg2, arg3);
}
f32 randomUnitFloat();                                /* extern */
extern f32 D_800A0894;

s32 func_150D11B4(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x74) = (f32) (((randomUnitFloat() * 150.0f) + 350.0f) * D_800A0894);
    return 1;
}

void func_151DB5D0(s32, void *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A0898;
extern f32 D_800A089C;
extern f32 D_800A08A0;
extern f32 D_800A08A4;

typedef struct { u8 unk0; u8 unk1; u8 pad2[0xA]; u8 unkC; u8 padD[0x67]; f32 unk74; } Fx150D1204;

void func_150D1204(Vec3f *arg0, Vec3f *arg1,
                    Vec3f *arg2, Vec3f *arg3,
                    f32 arg4, Fx150D1204 *arg5) {
    Vec3f start;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 delta[3];

    start.x = arg0->x + arg2->x * arg4;
    start.y = arg0->y + arg2->y * arg4;
    start.z = arg0->z + arg2->z * arg4;
    endX = arg1->x + arg3->x * arg4;
    endY = arg1->y + arg3->y * arg4;
    endZ = arg1->z + arg3->z * arg4;
    delta[0] = (endX - start.x) * arg5->unk74;
    delta[1] = (endY - start.y) * arg5->unk74;
    delta[2] = (endZ - start.z) * arg5->unk74;
    func_151DB5D0(0, &start, delta,
                  randomUnitFloat() * 61.0f + 60.0f, D_800A0898, D_800A089C,
                  randomUnitFloat() * D_800A08A0 + D_800A08A4,
                  (randomU32() & 0xF) + 0x23, (randomU32() % 156U) + 0x64,
                  0x1E, 8, 0, arg5->unkC, arg5->unk1);
}

#include "types.h"

/*
 * Reviewed source unit: src/game/game_CB1C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

s32 func_1509DD10(s32 unused) {
    return 1;
}
s32 func_1509DD20(s32 unused) {
    return 1;
}
s32 func_1509DD30(s32 unused) {
    return 1;
}
s32 func_1509DD40(s32 unused) {
    return 1;
}

typedef struct GameCB1C0Record {
    u8 pad0[7];
    u8 field_7;
    u8 pad8[3];
    u8 field_B;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
} GameCB1C0Record;

void func_15177F90(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32,
                   s32);

s32 func_1509DD50(s32 unused, GameCB1C0Record *record) {
    func_15177F90(record->field_7, 0, record->field_B, record->field_C,
                  record->field_10, record->field_14, record->field_18, 0x7FFF,
                  0xFF, record->field_1C, 0);
    return 1;
}
void soundEmitterDestroyById(u8 arg0);

s32 func_1509DDC4(s32 arg0, u16 arg1) {
    arg1 = arg0;
    soundEmitterDestroyById(arg1);
    return 0;
}
void soundEmitterSetTargetVector(u8, void *, s16);
void soundEmitterSetTargetPosition(u8, s32, s32, s32, s16);
s32 findActorIndexBySpawnIndex(s32);
extern u8 actors;

typedef struct GameCB1C0WordPair { s16 unk0; s16 unk2; } GameCB1C0WordPair;
typedef struct struct215 { u8 pad0[8]; s32 unk8; union { GameCB1C0WordPair s; struct { s32 unk0; } i; } unkC; s32 unk10; s32 unk14; } struct215;

s32 func_1509DDFC(s32 id, s32 mode, struct215 *record) {
    switch (mode) {
    case 0: {
        s32 mask = ~0x2000;
        soundEmitterSetTargetVector(id & 0xFF, &((struct127 *)((u8 *)&actors + findActorIndexBySpawnIndex(record->unk8 & mask) * 0x32C))->x_position, record->unkC.s.unk2);
        return 1;
    }
    case 1:
        soundEmitterSetTargetPosition(id & 0xFF, record->unk8, record->unkC.i.unk0, record->unk10, record->unk14);
        return 1;
    }
    return 0;
}
s32 soundEmitterDistanceToActor(u8, s32);                         /* extern */

s32 func_1509DEC4(s32 id, s32 mode, struct215 *record) {
    if (mode == 0) {
        s32 mask = ~0x2000;
        return soundEmitterDistanceToActor(id & 0xFF, findActorIndexBySpawnIndex(record->unk8 & mask));
    }
    return 0;
}

#include "types.h"
#include "game_functions.h"
#include "game_effect_desc.h"

/*
 * Reviewed source unit: src/game/game_E3900.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_150B6450(s32 arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x4A) {
        effectNodeDestroy((u8 *)arg0);
    }
}


void yawPitchRadiusToVector(s16, s16, f32, void *);
void *func_150B3F5C(GameE1280Spawn *, Vec3f *, s16);
extern Vec3f D_8009FC3C[];
extern f32 D_8009FC60[], D_8009FC6C[], D_8009FC78[];
extern s16 D_8009FC84[];
extern s16 D_8009FC8E[][2];
extern f32 D_8009FCCC, D_8009FCD0, D_8009FCD4;
extern f32 D_8009FCD8, D_8009FCDC, D_8009FCE0, D_8009FCE4;

void func_150B648C(u8 arg0) {
    GameE1280Spawn spawn;
    Vec3f position;
    if (arg0 == 0) {
        spawn.velocity.x = byteAngleSin(0xAA) * 10.0f;
        spawn.velocity.y = 3.0f;
        spawn.velocity.z = byteAngleSin(0xEA) * 10.0f;
        position.x = D_8009FCCC - byteAngleSin(0xAA) * 150.0f;
        position.y = D_8009FCD0;
        position.z = D_8009FCD4 - byteAngleSin(0xEA) * 150.0f;
    } else if (arg0 == 1) {
        yawPitchRadiusToVector(-0x45, 0x1C, 9.349999f, &spawn.velocity);
        position = D_8009FC3C[arg0];
    } else {
        yawPitchRadiusToVector(0x18, 0xF, 9.349999f, &spawn.velocity);
        position = D_8009FC3C[arg0];
    }
    spawn.field10 = 4;
    spawn.field1C = 6;
    spawn.fieldC = D_8009FC60[arg0];
    spawn.field24 = 0x80;
    spawn.field26 = 0xFF;
    spawn.field30 = 2;
    spawn.field31 = 5;
    spawn.field32 = 5;
    spawn.field33 = 0x33;
    spawn.field34 = 3;
    spawn.field35 = 0x55;
    spawn.field38 = 0;
    spawn.field14 = D_8009FCD8;
    spawn.field18 = D_8009FCDC;
    spawn.field20 = D_8009FCE0;
    spawn.field28 = D_8009FC6C[arg0];
    spawn.field2C = D_8009FC78[arg0];
    spawn.field36 = D_8009FC84[arg0];
    spawn.field3C = D_8009FCE4;
    func_150B3F5C(&spawn, &position, D_8009FC8E[arg0][0]);
}

typedef struct {
    u8 pad0[0x68];
    u8 mode;
} GameE3900Input;

typedef struct {
    u8 pad0[9];
    u8 enabled;
    u8 padA[0x25];
    u8 duration;
} GameE3900Output;

typedef struct {
    u8 pad0[0x14];
    GameE3900Output *output;
    GameE3900Input *input;
} GameE3900State;

s32 func_150B66DC(GameE3900State *arg0) {
    GameE3900Input *input;
    s32 mode;

    input = arg0->input;
    mode = input->mode - 0xF;
    switch (mode) {
    case 0:
        arg0->output->enabled = 1;
        break;
    case 1:
        arg0->output->enabled = 0;
        arg0->output->duration = 0x14;
        break;
    default:
    case 2:
        arg0->output->enabled = 0;
        arg0->output->duration = 0x28;
        break;
    }
    return 1;
}
void screenFlashSpawn(s32, s32, s32, s32, s32, s32, s32, s32);

void func_150B6754(u8 arg0, s32 arg1) {
    u32 time;
    u32 value;

    value = randomU32();
    time = randomU32();
    screenFlashSpawn(0xCC, 0xCC, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 11U) + 0xF, 0, (s32) arg0, arg1);
}

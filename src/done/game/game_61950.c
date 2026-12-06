#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_61950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game61950Matrix {
    f32 values[16];
} Game61950Matrix;

typedef struct Game61950Actor {
    s32 field_0;
    u8 kind;
    u8 mode;
    u8 pad6[0x96];
    s32 field_9C;
    u8 padA0[0x134];
    Game61950Matrix *matrices;
    u8 pad1D8[0x10C];
    s16 field_2E4;
    s16 field_2E6;
    u8 pad2E8[0x44];
} Game61950Actor;

extern Game61950Actor actors[];
extern u8 D_800CC2D4[];
void func_1503B9BC(void);

s16 *func_150344A0(s16 *output, s32 actorIndex) {
    s32 value;

    output[0] = 0x12;
    value = actors[actorIndex].field_2E6;
    output[1] = value * 3.640889f;
    output[2] = 0xE;
    value = -actors[actorIndex].field_2E4;
    output[3] = value * 3.640889f;
    return output + 4;
}
void func_1503453C(s32 actorIndex) {
    switch (D_800CC2D4[actorIndex * 0x32C]) {
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_SHC_SOLDIER_VARIANT:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        func_1503B9BC();
        break;
    }
}
void func_15034EB4(void *, s32, s32);
void func_150DFDA4(void *);
void func_150F1A00(void *);
void func_15036310(s32, s32, s32, s32);
extern u8 multiplayerActive;

void func_150345E4(s32 actorIndex) {
    if (actors[actorIndex].matrices != 0) {
        if (actors[actorIndex].field_0 == 1 || actors[actorIndex].mode == 7) {
            func_1503453C(actorIndex);
        }
        if (actors[actorIndex].field_0 == 0x22) {
            func_1503453C(actorIndex);
        }
        switch (actors[actorIndex].kind) {
        case MODEL_CONKER_VARIANT_4:
            if (multiplayerActive == 0) {
                func_15036310(0, actorIndex, 9, 0);
                func_15036310(0, actorIndex, 4, 0);
                return;
            }
            break;
        case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
            func_15034EB4(&actors[actorIndex], 10, 11);
            return;
        case MODEL_THE_EXPERIMENT:
            func_150F1A00(&actors[actorIndex]);
            return;
        case 0x60:
            func_150DFDA4(&actors[actorIndex]);
            break;
        }
    }
}

void func_15034728(Game61950Actor *actor) {
    s32 count;
    s32 i;
    s32 row;
    s32 column;
    Game61950Matrix *matrices;
    u8 *matrix;

    if (actor->matrices != 0 && actor->field_9C != 0) {
        count = func_1502DB20(actor->kind) - 1;
        matrices = actor->matrices;
        i = 31;
        if (count < 31) {
            i = count;
        }
        for (; i >= 0; i--) {
            if (actor->field_9C & (1U << i)) {
                matrix = (i << 6) + (u8 *)matrices;
                for (row = 0; row < 3; row++) {
                    for (column = 0; column < 3; column++) {
                        *(f32 *)(matrix + (row << 4) + column * 4) = 0.0f;
                    }
                }
            }
        }
    }
}
extern u8 gamePaused;
extern Game61950Actor D_800D121C;

void func_150347E8(void) {
    Game61950Actor *actor;
    Game61950Actor *end;

    if (gamePaused == 0) {
        actor = actors;
        end = &D_800D121C;
        do {
            if ((actor->field_0 != 0) && (actor->field_9C != 0)) {
                func_15034728(actor);
            }
            actor++;
        } while (actor != end);
    }
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_123960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_150F64B0(void *arg0) {
    func_150F6478(arg0);
    func_151411C4(arg0);
}
typedef struct Game123960Actor {
    s32 active;
    u8 pad04[0x10];
    f32 position[3];
    u8 pad20[0x1B];
    u8 generation;
    u8 pad3C[0x58];
    u32 flags;
    u8 pad98[0x13C];
    s32 transform;
} Game123960Actor;
typedef struct Game123960Effect {
    Game123960Actor *actor;
    u8 generation;
    u8 pad05;
    s16 timer;
} Game123960Effect;
typedef struct Game123960Object {
    u8 pad00, flags01;
    u8 pad02[0xA];
    u8 flags0C, pad0D;
    s16 lifetime;
    u8 pad10[0x18];
    Game123960Effect effect;
} Game123960Object;

s32 func_10010F88(s32, u16, s16, u8, s32, s32, s32, s32, s32, s32);
void matrixTransformOffset(f32 *, f32 *, s32);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 randomUnitFloat(void);
extern f32 D_800A1B30[3];
extern s32 frameTicks;

void func_150F64DC(Game123960Object *object) {
    Game123960Effect *effect;
    Game123960Actor *actor;
    s8 count;

    actor = object->effect.actor;
    effect = &object->effect;
    if (actor->active == 0 || actor->generation != effect->generation) {
        object->lifetime = -1;
        return;
    }
    if (actor->transform != 0 && !(actor->flags & 2)) {
        effect->timer -= frameTicks;
        if (effect->timer < 0) {
            func_10010F88(0x679, 0x18CE, 0, 0, 0, (s32)actor->position[0],
                (s32)actor->position[1], (s32)actor->position[2], 0x7918, 0x7D00);
            count = (randomU32() & 1) + 2;
            {
                f32 position[3];
                GameLightDescriptor light;
                s32 integerPosition[3];
                u8 color[4];

                matrixTransformOffset(D_800A1B30, position, actor->transform);
                light.flags = 3;
                light.updateIndex = -1;
                light.lifetime = randomU32() % 9U + 0xA;
                light.typeIndex = 0;
                integerPosition[0] = (s32)position[0];
                integerPosition[1] = (s32)position[1];
                integerPosition[2] = (s32)position[2];
                lightEffectCreate(&light, integerPosition, randomU32() % 61U + 0x3C,
                    0xFF, 0xFF, 0xFF, 0xFF, 0, 0, object->flags0C, object->flags01);
                do {
                    color[0] = 0xA0;
                    color[1] = 0xA0;
                    color[2] = 0xFF;
                    color[3] = randomU32() % 101U + 0x9B;
                    func_15107C1C(actor, 0, D_800A1B30, randomU32() & 0xFF,
                        randomU32() % 43U - 0x32, randomU32() % 18U + 5, 4, 27.0f,
                        randomUnitFloat() * 16.0f + 20.0f, 0, 2, (struct Game133190Color *)color,
                        object->flags0C, object->flags01);
                    count--;
                } while (count > 0);
            }
            effect->timer = randomU32() % 91U + 0x5A;
        }
    }
}

void effectOwnerLinkMessage(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_150F6850(s32 arg0, s32 arg1, u8 arg2) {
    effectOwnerLinkMessage(arg1, (s32) arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}

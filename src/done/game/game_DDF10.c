#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_DDF10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

f32 randomUnitFloat();                                /* extern */
extern f32 D_8009F870;

void func_150B0A60(u8 *owner, u8 *player, f32 *forward, f32 *side, f32 *position, s16 *angle) {
    f32 roll;
    f32 spread;

    *angle = (*(f32 *)(owner + 0x40) * D_8009F870) - 128.0f;
    roll = randomUnitFloat() * 248.0f;
    spread = randomUnitFloat() + -0.5f;
    if (roll < 122.0f) {
        position[0] = (forward[0] * -31.5f) + (side[0] * spread * 122.0f);
        position[1] = 0.0f;
        position[2] = (forward[1] * -31.5f) + (side[1] * spread * 122.0f);
    } else {
        f32 lateral;

        roll -= 122.0f;
        lateral = 61.0f;
        if (roll < 63.0f) {
            lateral = -lateral;
            *angle += 0x40;
        } else {
            *angle -= 0x40;
        }
        position[0] = (forward[0] * 63.0f * spread) + (side[0] * lateral);
        position[1] = 0.0f;
        position[2] = (forward[1] * 63.0f * spread) + (side[1] * lateral);
    }
    position[0] += *(f32 *)(owner + 0x14);
    position[1] += *(f32 *)(player + 0x118);
    position[2] += *(f32 *)(owner + 0x1C);
}
extern void func_150B0C58(void *arg0, u8 arg1, s32 arg2);

void func_150B0C34(void *arg0) {
    func_150B0C58(arg0, 0xFF, 1);
}
void *func_10022EC0(void *, const void *, u32);
typedef struct GameDDF10B0C58Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} GameDDF10B0C58Packet;

void func_150B0C58(void *arg0, u8 arg1, s32 arg2) {
    GameDDF10B0C58Packet packet;
    u8 *temp_v0;

    packet.owner = arg0;
    packet.type = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.value = 0.0f;
    temp_v0 = effectTimedCreate(0x12C, -1, 0x58, -1, 0, 0x43, 0xC, arg1, arg2);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0xC);
    }
}
void func_150B0CE0(s32 arg0, s32 arg1, u8 arg2) {
    effectOwnerLinkMessage(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_150B0A60(u8 *, u8 *, f32 *, f32 *, f32 *, s16 *);
void sinCosScaled(f32, f32, f32 *, f32 *);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32,
                  f32, f32, s32, s32, s32, s32, s32, s32);
extern f32 D_8009F860[], D_8009F868[];
extern f32 D_800A5480[3], frameDelta;
extern u8 actors[];

void func_150B0D20(u8 *arg0) {
    f32 randomSize;
    u8 *owner;
    f32 randomAlpha;
    GameDDF10B0C58Packet *state;
    u8 *player;
    s32 big;
    f32 forward[2], side[2];
    u8 *motion;
    f32 position[3], velocity[3];
    s16 angle;
    u8 idx;
    u32 choice;
    u32 other;

    owner = *(u8 **)(arg0 + 0x28);
    state = (GameDDF10B0C58Packet *)(arg0 + 0x28);
    if (*(s32 *)owner == 0 || state->type != owner[0x3B]) {
        *(s16 *)(arg0 + 0xE) = -1;
        return;
    }
    idx = owner[0x124];
    player = actors + idx * 0x32C;
    big = 0;
    if ((*(u8 **)(player + 0x31C))[0x4F] == 2) {
        f32 size;
        f32 min;

        size = *(f32 *)(owner + 0x3C);
        min = *(f32 *)(player + 0x44) * 1.35f;
        if (size < min) {
            size = min;
        }
        if (size > 26.0f) {
            big = 1;
        }
    }
    if (big != 0) {
        state->value += (D_8009F860[big] + randomUnitFloat() * D_8009F868[big]) * frameDelta;
        if (state->value > 1.0f) {
            if (func_1515C0F8((struct Game1890A0State *)owner, &motion) == 0) {
                motion = (u8 *)D_800A5480;
            }
            sinCosScaled(*(f32 *)(owner + 0x40) * 0.017453292f, 1.0f,
                          &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                func_150B0A60(owner, player, forward, side, position, &angle);
                choice = randomU32();
                yawPitchRadiusToVector(angle, (s16)(choice % 26U - 41),
                              randomUnitFloat() * 3.77f + 4.06f, velocity);
                velocity[0] -= *(f32 *)motion * 0.9250001f;
                velocity[2] -= *(f32 *)(motion + 8) * 0.9250001f;
                randomSize = randomUnitFloat();
                other = randomU32();
                choice = randomU32();
                randomAlpha = randomUnitFloat();
                func_151D9014(position, velocity, 5,
                              randomSize * 0.178f + -0.44200003f,
                              other % 21U + 20, choice % 101U + 155,
                              randomAlpha * 50.0f + 80.0f,
                              randomUnitFloat() < 0.044000003f,
                              1.4f, 1.4f, 1, 0, 1, 0, arg0[0xC], arg0[1]);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}

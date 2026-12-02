#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D5FD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 */

void *func_10022EC0(void *, const void *, u32);
f32 scenePointVolumeFootprintArea(void *);
void collisionSelectSet(s32);
void *collisionLeafAt(s32, s32);
extern f32 D_800A8F50;
extern f32 D_800A8F54;

typedef struct Game1D5FD0Payload {
    u8 flags;
    u8 pad1[3];
    s16 *owner;
    f32 rate;
    f32 randomRate;
    f32 x, y, z;
    f32 value1C;
    f32 radius;
    u8 pad24;
    s8 testCallback;
    s8 emitCallback;
    u8 pad27;
    f32 time;
    f32 limit;
    u8 pad30[0x14];
    s32 state44;
    u8 state48;
    u8 state49;
    u8 pad4A[2];
    s32 state4C;
    void *node;
    f32 squaredRadius;
} Game1D5FD0Payload;

void *func_151A8B20(void *arg0, s16 arg1, s32 arg2, u8 arg3, s32 arg4) {
    void *result;
    Game1D5FD0Payload packet;

    func_10022EC0(&packet, arg0, 0x28);
    packet.state44 = 0;
    packet.state48 = 0;
    packet.state49 = 0;
    packet.state4C = 0;
    packet.time = 0.0f;
    packet.limit = D_800A8F50;
    result = effectTimedCreate(arg1 == -1 ? 0x12C : arg1, -1, 0x25, -1,
                           arg1 == -1 ? 0 : 1, 0x22,
                           arg2 + 0x58, arg3, arg4);
    if (result != 0) {
        Game1D5FD0Payload *payload;

        payload = (Game1D5FD0Payload *)((u8 *)result + 0x28);
        func_10022EC0(payload, &packet, 0x58);
        if (payload->flags & 4) {
            f32 z;
            f32 x;

            if ((payload->flags & 2) && (payload->owner != 0)) {
                x = payload->owner[0];
                z = payload->owner[2];
            } else {
                x = payload->x;
                z = payload->z;
            }
            collisionSelectSet(0);
            payload->node = collisionLeafAt((s32)x, (s32)z);
        } else {
            payload->node = 0;
        }
        if ((payload->flags & 2) && (payload->owner != 0)) {
            payload->squaredRadius = scenePointVolumeFootprintArea(payload->owner);
        } else {
            payload->squaredRadius = payload->radius * payload->radius * D_800A8F54;
        }
    }
    return result;
}
typedef struct {
    u8 pad_0[0x2C];
    s32 field_2C;
} Game1D5FD0State;

f32 randomUnitFloat(void);
s32 collisionFindGround(f32 *, u16, f32, void *);
void func_151A8F1C(Game1D5FD0State *, f32 *, f32 *, f32 *);
void func_151A8F6C(Game1D5FD0State *, f32 *, f32 *, f32 *);
extern s32 (*D_8008F980[])(Game1D5FD0State *);
extern void (*D_8008F970[])(Game1D5FD0State *, f32 *, f32, u8);
extern f32 frameDelta;

void func_151A8CEC(Game1D5FD0State *arg0) {
    Game1D5FD0Payload *payload = (Game1D5FD0Payload *)((u8 *)arg0 + 0x28);
    void (*generate)(Game1D5FD0State *, f32 *, f32 *, f32 *);
    f32 position[3];
    f32 lower;
    f32 upper;
    u8 unavailable;

    if (payload->testCallback != -1 && D_8008F980[payload->testCallback](arg0) == 0) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    if ((payload->flags & 4) && payload->node != 0 && func_151464B8(payload->node) != 0) {
        return;
    }
    if (!(payload->flags & 1)) {
        return;
    }
    payload->time += (payload->rate + randomUnitFloat() * payload->randomRate) *
                     frameDelta * payload->squaredRadius;
    if (payload->time > 1.0f) {
        generate = ((payload->flags & 2) && payload->owner != 0) ?
                   func_151A8F1C : func_151A8F6C;
        do {
            generate(arg0, position, &upper, &lower);
            if (payload->flags & 8) {
                unavailable = 1;
                position[1] = lower;
            } else if (collisionFindGround(position, 0, lower, &payload->limit) != 0) {
                position[1] = payload->limit;
            } else {
                position[1] = lower;
                unavailable = 1;
            }
            if (payload->emitCallback != -1) {
                D_8008F970[payload->emitCallback](arg0, position, upper, unavailable);
            }
            payload->time -= 1.0f;
        } while (payload->time > 1.0f);
    }
}
void scenePointVolumeRandomColumn(s32, f32 *, f32 *, f32 *, f32 *);

void func_151A8F1C(Game1D5FD0State *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    scenePointVolumeRandomColumn(arg0->field_2C, arg1, arg1 + 2, arg2, arg3);
    arg1[1] = *arg2;
}

void func_151A8F6C(Game1D5FD0State *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    u8 *state;

    state = (u8 *)arg0 + 0x28;
    yawRadiusToXZOffset((s16)(randomU32() & 0xFF), *(f32 *)(state + 0x20) * randomUnitFloat(),
                  arg1, arg1 + 2);
    arg1[0] += *(f32 *)(state + 0x10);
    arg1[2] += *(f32 *)(state + 0x18);
    arg1[1] = *(f32 *)(state + 0x14);
    *arg2 = *(f32 *)(state + 0x14);
    *arg3 = *(f32 *)(state + 0x1C);
}

void func_151A931C(void *, u8 *, u8);

void func_151A9024(void *arg0, s32 arg1, u8 arg2) {
    if (*(u8 *)((u8 *)arg0 + 0x4C) != 1) {
        return;
    }
    func_151A931C(arg0, (u8 *)arg1, arg2);
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FF5C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_periodic_actor_resource_groups.md
 */

typedef struct GameFF5C0Packet {
    s8 field0;
    u8 pad1[3];
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    u8 field14;
    u8 field15;
    u8 pad16[2];
} GameFF5C0Packet;

extern u8 D_800D9900;
void *func_10022EC0(void *, const void *, u32);

void screenFlashCreate(s16 lifetime, f32 flashDuration, f32 gapDuration, u8 arg3, u8 arg4,
                   u8 arg5, s32 arg6) {
    GameFF5C0Packet packet;
    void *temp_v0;

    D_800D9900++;
    packet.field8 = flashDuration;
    packet.fieldC = gapDuration;
    packet.field10 = flashDuration + gapDuration;
    packet.field0 = 0;
    packet.field4 = 0.0f;
    packet.field14 = arg3;
    packet.field15 = arg4;
    temp_v0 = effectTimedCreate(lifetime, -1, 0x2F, 2, 1, 0x26, 0x18, arg5, arg6);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)temp_v0 + 0x28, &packet, sizeof(packet));
    }
}
extern f32 frameDelta;
void lightSetDefaultColor(s32, s32, s32, u8);

void screenFlashPeriodUpdate(void *effect) {
    GameFF5C0Packet *packet;

    packet = (GameFF5C0Packet *)((u8 *)effect + 0x28);
    packet->field4 += frameDelta;
    while (packet->field4 > packet->field10) {
        packet->field4 -= packet->field10;
    }
    if (packet->field4 <= packet->field8) {
        packet->field0 = 1;
        lightSetDefaultColor(0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        packet->field0 = 0;
    }
}
void screenFlashCountDecrement(u8 *arg0);

void screenFlashDestroy(void *effect) {
    screenFlashCountDecrement(effect);
    effectNodeDestroyWithViewBuffers(effect);
}
void screenFlashFree(void *effect) {
    screenFlashCountDecrement(effect);
    effectNodeFreeWithViewBuffers(effect);
}
void screenFlashCountDecrement(u8 *unused) {
    D_800D9900--;
}
typedef struct GameFF5C0Params {
    u8 pad0[0x28];
    u8 field_28;
    u8 pad29[0x13];
    u8 field_3C;
    u8 field_3D;
} GameFF5C0Params;

s32 screenOverlayFill(s32, s32, s32, s32, s32, s32);

s32 screenFlashOverlayDraw(s32 gdl, GameFF5C0Params *effect, s16 arg2) {
    if (effect->field_28 == 1) {
        gdl = screenOverlayFill(gdl, effect->field_3C, 0xFF, 0xFF, 0xFF, arg2);
    } else {
        gdl = screenOverlayFill(gdl, effect->field_3D, 0, 0, 0, arg2);
    }
    return gdl;
}
typedef struct GameFF5C0SpawnParams {
    s32 base_delay;
    s32 random_delay;
    s32 next_delay;
    s16 base_id;
    s16 random_id;
    f32 value0;
    f32 value1;
    u8 field18;
    u8 field19;
} GameFF5C0SpawnParams;

typedef struct GameFF5C0Controller {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    GameFF5C0SpawnParams params;
} GameFF5C0Controller;

extern s32 frameTicks;

void screenFlashControllerUpdate(GameFF5C0Controller *controller) {
    s16 temp_a0;
    GameFF5C0SpawnParams *temp_v1;

    controller->params.next_delay -= frameTicks;
    if (controller->params.next_delay < 0) {
        temp_v1 = &controller->params;
        temp_a0 = (randomU32() % (u32)(temp_v1->random_id + 1))
                + temp_v1->base_id;
        screenFlashCreate(temp_a0, temp_v1->value0, temp_v1->value1,
                       temp_v1->field18, temp_v1->field19, controller->fieldC,
                       controller->field1);
        temp_v1->next_delay =
            (randomU32() % (u32)(temp_v1->random_delay + 1))
            + temp_v1->base_delay;
    }
}

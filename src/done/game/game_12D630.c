#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12D630.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void func_15100180(void *arg0) {
    struct {
        void *actor;
        u8 field4;
    } message;

    message.actor = arg0;
    message.field4 = *(u8 *)((u8 *)arg0 + 0x3B);
    func_151494E0(&message, 0x48);
}
typedef struct {
    s32 field0;
    u8 field4;
    u8 pad5[0x36];
    u8 field3B;
    u8 pad3C[0x2DC];
    s32 field318;
} Game12D630Actor;

typedef struct {
    Game12D630Actor *actor;
    u8 field4;
    u8 pad5;
    s16 field6;
} Game12D630EffectPacket;

void *func_10022EC0(void *, const void *, u32);

void func_151001B4(Game12D630Actor *arg0) {
    Game12D630EffectPacket packet;
    u8 *effect;

    packet.actor = arg0;
    packet.field4 = arg0->field3B;
    packet.field6 = 0;
    effect = effectTimedCreate(0x12C, -1, 0x4E, -1, 0, 0x3B, 8, 0xFF, 1);
    if (effect != 0) {
        func_10022EC0(effect + 0x28, &packet, sizeof(packet));
    }
}
void func_15149514(s32, u8, s32, s32, s32);
void func_15100230(void *arg0, void *arg1, u8 arg2) {
    u8 *packet;

    packet = (u8 *)arg0 + 0x28;
    if (arg2 == 0x48) {
        if (*(s32 *)packet == *(s32 *)arg1) {
            goto hit;
        }
        if (packet[4] == ((u8 *)arg1)[4]) {
        hit:
            effectNodeDestroy(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) packet, (s32) (packet + 4), (s32) arg0);
    }
}
extern s32 frameTicks;

void func_151002BC(u8 *arg0) {
    Game12D630EffectPacket *packet;
    Game12D630Actor *actor;

    packet = (Game12D630EffectPacket *)(arg0 + 0x28);
    actor = packet->actor;
    if (actor->field0 == 0 || actor->field4 == 0xFF || actor->field3B != packet->field4) {
        *(s16 *)(arg0 + 0xE) = -1;
        return;
    }
    if (actor->field318 != 0) {
        packet->field6 -= frameTicks;
    }
}

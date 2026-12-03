#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EB020.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150BDB70
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameEB020State {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[0x16C - 0x26];
    f32 unk16C;
    f32 unk170;
    u8 pad174[0x197 - 0x174];
    u8 unk197;
    u8 pad198[3];
    u8 unk19B;
    u8 pad19C[2];
    s16 unk19E;
} GameEB020State;

typedef struct GameEB020Actor {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[0x65 - 5];
    u8 unk65;
    u8 unk66;
    u8 pad67[0x76 - 0x67];
    s16 unk76;
    u8 pad78[2];
    s16 unk7A;
    u8 pad7C[0x124 - 0x7C];
    s8 unk124;
    u8 pad125[2];
    u8 unk127;
    u8 pad128[0x13C - 0x128];
    u8 unk13C;
    u8 pad13D[0x232 - 0x13D];
    u8 unk232;
    u8 pad233[0x23D - 0x233];
    u8 unk23D;
    u8 pad23E[0x2E4 - 0x23E];
    s32 unk2E4;
    s32 unk2E8;
    u8 pad2EC[0x2FC - 0x2EC];
    s8 unk2FC;
    u8 pad2FD[0x318 - 0x2FD];
    struct GameEB020Actor *unk318;
    GameEB020State *unk31C;
    u8 pad320[0xC];
} GameEB020Actor;

void func_15052F9C(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(u8 *, f32, f32, s32, s32);
void *findOwnedActor(void *, s32);
extern f32 D_8009FFF0;
extern u8 multiplayerActive;
extern s32 contactSlotMask;
extern GameEB020Actor actors[];
extern u16 D_800D18A0;

void func_150BDB70(GameEB020Actor *actor) {
    s32 waitState;
    s32 attackState;
    s32 attackAnim;
    s32 attackMode;
    s32 freeSlots;
    s32 i;

    waitState = 1;
    if (actor->unk4 == 0x23) {
        waitState = 0xA;
        attackState = 0xB;
        attackAnim = 0xC;
        attackMode = 1;
    } else {
        attackState = 2;
        attackAnim = 3;
        attackMode = 3;
    }
    actor->unk2E8 = 0;
    actor->unk2FC = 0;
    actor->unk2E4 -= actor->unk2E4 >> 3;
    if (multiplayerActive != 0) {
        actor->unk66 &= ~0x20;
    }
    if (actor->unk13C != 0) {
        GameEB020Actor *owner;

        owner = &actors[actor->unk13C - 100];
        if (owner->unk318 != NULL) {
            actor->unk2FC = 1 << owner->unk318->unk23D;
        }
        if (owner->unk31C != NULL && owner->unk31C->unk197 != 0) {
            s16 angle;
            f32 yaw;

            angle = owner->unk31C->unk16C * D_8009FFF0;
            actor->unk7A = angle;
            actor->unk76 = angle;
            yaw = owner->unk31C->unk170;
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            yaw *= 10.0f;
            actor->unk2E4 = yaw;
            actor->unk2E8 = 1;
            actor->unk66 |= 0x20;
            if (angle) {}  // FAKE: dead read keeps angle live into the yaw blocks (adjsave 3.0 -> 2.0), so owner and owner->unk31C are coloured first (v0, v1)
        }
    }
    func_15052590((struct Game7FA40Owner *)actor);
    if (attackState == actor->unk232) {
        func_15052F9C((u8 *)actor, 100.0f, attackMode, 4, 0, attackAnim, 0, 0, 0, 0);
        return;
    }
    if (waitState == actor->unk232 && (~D_800D18A0 & contactSlotMask) && findOwnedActor(actor, 0) == NULL) {
        freeSlots = ~D_800D18A0 & contactSlotMask;
        for (i = 0; i < 25; i++) {
            while (!((1 << i) & freeSlots) && i < 25) {
                i++;
            }
            if (i >= 25) {
                break;
            }
            if (actors[i].unk127 != 0xFF && actors[i].unk65 == 0 && actors[i].unk31C->unk19B == 0 &&
                actors[i].unk31C->unk197 == 0 && actors[i].unk13C == 0) {
                actor->unk124 = i;
                func_1505327C((u8 *)actor, 44.0f, 3.2f, attackState, attackMode);
                actors[i].unk31C->unk24 = 0x258;
                actors[i].unk31C->unk19E = 0;
                return;
            }
        }
    }
}

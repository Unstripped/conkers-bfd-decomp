#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_104AE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D7928
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 frameTicks;
extern u16 D_800D9910;

void func_150D7630(s32 arg0) {
    if (arg0 == 0) {
        D_800D9910 += frameTicks << 6;
    }
}
s32 textureResourceLoad(s32, s32 *, s32, s32);
extern s32 *D_80088900[2];

typedef struct { s32 *entries[2]; } PointerPair;
Gfx *func_150D765C(Gfx *gdl) {
    s32 temp_v0;
    s32 sp60[3];
    s32 i;
    s32 base;
    s32 var_s2;
    PointerPair table;

    var_s2 = 0;
    table = *(PointerPair *)D_80088900;
    base = D_800D9910 >> 8;
    for (i = 0; i < 6; i++) {
        if (i >= 4) {
            var_s2 = 1;
        }
        temp_v0 = textureResourceLoad(table.entries[var_s2][(base + i * 13) % 5], sp60, 3, 0);
        gSPSegment(gdl++, i + 2, temp_v0);
    }
    return gdl;
}
void func_10010154(s32, void *, s32, s32, s32);
u8 *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
s32 findProgressEntry(s32);
void pathProgressCopyEntry(s32, s32);
extern u8 currentActorIndex;

void func_150D7790(u8 *arg0, s32 arg1) {
    s32 new_id;
    s32 old_id;
    s32 variant;
    u8 *created;

    /* Keep field reads inline: named pointer/value locals change IDO stack layout. */
    variant = 0;
    if ((*(u8 **)(arg0 + 0x31C)) != 0 && *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) <= 0) {
        return;
    }
    switch (arg1) {
    case 0x30:
    case 0x31:
        if ((*(u8 **)(arg0 + 0x31C)) != 0) {
            *(s16 *)((*(u8 **)(arg0 + 0x31C)) + 0x12C) = 0x78;
            *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
            func_10010154(0x628, arg0, 0x7FFF, 0x1F4, 0x3E8);
        }
        return;
    case 0x33:
        variant = 1;
    case 0x32:
        break;
    default:
        return;
    }
    created = func_1506C460(*(f32 *)(arg0 + 0x40), 310.0f, 0.0f, 0.0f,
                             ((variant * 0x1E) + 0x1E), 0xD, 0.0f, 1.0f, 0, 1, variant == 0);
    if (created != 0) {
        *(s8 *)(created + 0x124) = currentActorIndex + 1;
    }
    if (created != 0 && ((variant * 0x1E) + 0x1E) != 0x1E) {
        *(s8 *)(created + 0x221) = -1;
        old_id = findProgressEntry((s32)arg0);
        if (old_id != -1) {
            new_id = pathProgressAllocExtra(created);
            if (new_id != -1) {
                pathProgressCopyEntry(old_id, new_id);
            }
        }
    }
    if ((*(u8 **)(arg0 + 0x31C)) != 0) {
        *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
    }
}
extern u8 actors[];
extern s32 contactSlotMask;
extern u8 cutsceneState;
extern f32 D_800A0AF0;
extern f32 D_800A0AF4;
extern f32 D_800A0AF8;
extern f32 D_800A0AFC;
extern f32 D_800A0B00;
extern f32 D_800A0B04;
extern f32 D_800A0B08;
f32 fabsf(f32);
#pragma intrinsic(fabsf)
GameCoreNode *func_15033E84(struct127 *);
void actorApproachXZVelocity(f32, void *, f32, f32, u8);
void func_15059140(u8 *);
s32 func_15052F9C(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(u8 *, f32, f32, s32, s32);
void actorLimitVerticalMotion(void *, f32, f32, f32, f32, f32, f32);
void currentActorStartAnimation(s32, f32, f32);
void func_100109D0(struct127 *);
void func_10010FFC(s32, s32, s32, s32, s32, void *);
s32 func_100107F8(struct127 *);
void func_1001091C(struct127 *, s32);
void func_15052490(void *, u16, f32, f32);
s32 func_150535F4(u8 *);
void func_1505C7D8(struct127 *, s32);

void func_150D7928(struct127 *actor) {
    f32 yawStep;
    u8 index;
    f32 speed;
    struct127 *other;
    s32 subtype;
    GameCoreNode *node;
    s32 targetYaw;
    u16 yaw;
    u8 id;
    s32 j;
    f32 limit;
    f32 fall;
    f32 saved;
    s32 i;
    s16 *dst;
    s16 *src;
    s32 volume;

    index = actor->unk124;
    speed = actor->xz_velocity;
    id = actor->id;
    subtype = -1;
    if (id == 0x48) {
        node = func_15033E84(actor);
        if (node != NULL) {
            subtype = node->tag;
        }
    }
    actor->unkB0 = 0x19;
    if (actor->unkE4 != 0) {
        actor->attachedObjectYOffset = actor->unkE4;
    }
    if (actor->unk13C != 0 && ((struct127 *)(actors + index * 0x32C))->playerData->unk4E != 0) {
        other = (struct127 *)(actors + index * 0x32C);
        targetYaw = other->unk7A;
        actor->unkE4 = 0;
        actor->unk180 = other->unk180;
        actor->unk184 = other->unk184;
        dst = (s16 *)actor->groundTriangle;
        src = (s16 *)other->groundTriangle;
        for (j = 0; j < 9; j++, src++) {
            *dst++ = *src;
        }
        actor->gravity = 6.0f;
        yawStep = other->unk54 * D_800A0AF0;
        actor->moveSpeed = other->rollDegrees;
        if (id == 0x7F) {
            other->immune = 0x14;
            other->unk184 &= ~0x1F;
            other->unk184 |= 4;
            actor->y_position = other->y_position;
            actor->x_position = actor->x_position + (other->x_position - actor->x_position) * 0.5f;
            actor->z_position = actor->z_position + (other->z_position - actor->z_position) * 0.5f;
            other->disable_jump = 0xA;
            if (other->playerData->pad4F[0] == 2) {
                limit = other->moveSpeed * D_800A0AF4;
                if (speed < limit) {
                    speed = limit;
                }
                other->unkAA = 0x46;
            }
        } else {
            actor->y_velocity = 0.0f;
        }
        yaw = actor->unk21C;
        actor->unk21C = yaw + (s16)(targetYaw - yaw) / 3;
        actor->unk7A = yaw;
        actor->movingAngle = yaw;
        actor->xz_velocity = other->xz_velocity;
        if (actor->unkD0 != 0) {
            func_1505C7D8(actor, currentActorIndex);
        }
    } else {
        actor->unk21C = actor->unk7A;
        if (actor->unk13C != 0) {
            if (((struct127 *)(actors + index * 0x32C))->stunned != 0) {
                actor->target_speed = 15.0f;
                actor->y_velocity = 80.0f;
            }
            actor->unk13C = 0;
        }
        index = currentActorIndex;
        actor->linkedActorSlot = 0;
        actor->unkE4 = *(s16 *)&actor->attachedObjectYOffset;
        actorApproachXZVelocity(0.0f, actor, 0.0f, 0.5f, 1);
        saved = actor->xz_velocity;
        actor->stunned = 0x1E;
        func_15059140((u8 *)actor);
        actor->xz_velocity = saved;
        yawStep = (actor->rollDegrees - actor->moveSpeed) * D_800A0AF8;
        if (actor->unk232 == 4) {
            if (id == 0x48) {
                ((struct127 *)actors)->unk1E4 = 1;
            }
            if (func_15052F9C((u8 *)actor, 50.0f, 0x17, 4, 0, 5, 0, 0, 0, 0) != 0) {
                return;
            }
        } else {
            for (i = 0; i < 2; i++) {
                if (((struct127 *)actors)[i].interaction_state == 1 &&
                    ((struct127 *)actors)[i].playerData->playerMode == 0 &&
                    ((struct127 *)actors)[i].playerData->actionState == 0 && ((1 << i) & contactSlotMask) &&
                    ((struct127 *)actors)[i].y_velocity < 0.0f) {
                    actor->unk124 = i;
                    fall = 39.0f;
                    if (id == 0x48) {
                        ((struct127 *)actors)[i].stunned = 0;
                        fall = 0.0f;
                    }
                    func_1505327C((u8 *)actor, fall, 3.0f, 4, -1);
                }
            }
        }
    }
    actor->immune = 0xFF;
    actor->heightAboveGround = actor->y_position - actor->unk180;
    if (id == 0x48) {
        if (subtype == 0x7A) {
            f32 base;

            base = actor->unk180 + 180.0f;
            actor->unkF8 |= 0x10000;
            actorLimitVerticalMotion(actor, base + 10.0f, 1.2f, base, D_800A0AFC, 4.0f, -4.0f);
            if (actor->unk13C != 0) {
                ((struct127 *)(actors + actor->unk124 * 0x32C))->unkCC = 0x1E;
            }
            actor->rollDegrees = -actor->y_velocity;
            actor->yawDegrees = actor->unk7A * 0.0054931640625f;
        }
    } else {
        currentActorStartAnimation(0, 2.0f, 4.0f);
        if (actor->heightAboveGround > 75.0f) {
            if (actor->unk102 < 30) {
                actor->unk102++;
            }
        } else if (actor->unk102 < 10) {
            actor->unk102 = 0;
        }
        if (actor->unk102 > 10) {
            other = (struct127 *)(actors + index * 0x32C);
            if (other->heightAboveGround == 0.0f || actor->in_water != 0 ||
                (actor->unk124 != 0 && other->playerData->pad4F[0] == 2)) {
                if (actor->unk13C != 0) {
                    ((struct127 *)(actors + actor->unk124 * 0x32C))->unkCC = 0;
                    ((struct127 *)(actors + actor->unk124 * 0x32C))->playerData->unk4E = 0;
                    ((struct127 *)(actors + actor->unk124 * 0x32C))->in_water = 0;
                    ((struct127 *)(actors + actor->unk124 * 0x32C))->gravity = 4.0f;
                }
                func_100109D0(actor);
                func_10010FFC(0, 0x51, 0x6D60, 0, 0, actor);
                actor->health = 0;
            }
        }
        if (actor->y_scale < 1.0f) {
            actor->y_scale += D_800A0B00;
        }
        if (actor->heightAboveGround == 0.0f) {
            actor->target_speed = 0.0f;
            *(f32 *)&actor->padBC *= 0.5f;
        }
        if (actor->target_speed == 0.0f) {
            actor->rollDegrees = actor->moveSpeed + yawStep;
        } else {
            actor->rollDegrees += actor->target_speed;
            if (actor->rollDegrees < 0.0f) {
                actor->rollDegrees += 360.0f;
            } else if (actor->rollDegrees > 360.0f) {
                actor->rollDegrees -= 360.0f;
            }
        }
        if (actor->unk13C != 0) {
            actor->unkC8 = (s16)(fabsf(actor->rollDegrees * D_800A0B04) + 44.0f);
            ((struct127 *)(actors + actor->unk124 * 0x32C))->unkCC = (s16)(actor->unkC8 + 44) * actor->y_scale;
        } else {
            actor->unkC8 = 44.0f;
        }
        if (D_800A0B08 < speed && actor->heightAboveGround < 10.0f && actor->health != 0 && cutsceneState != 1) {
            volume = 1000.0f * speed;
            if (volume > 0x4650) {
                volume = 0x4650;
            }
            if (func_100107F8(actor) == 0) {
                func_10010154(0x678, actor, volume, 0x3E8, 0x7D0);
            } else {
                func_1001091C(actor, volume);
            }
        } else {
            func_100109D0(actor);
        }
        func_15052490(actor, actor->movingAngle, speed, 0.55f);
    }
    func_150535F4((u8 *)actor);
}

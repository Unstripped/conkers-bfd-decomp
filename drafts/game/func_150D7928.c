// func_150D7928 (src/game/game_104AE0.c): stage 5: full=237 text=229 reloc=6 shape=11; frame 0x88, s0/ra, 606 insns all match (D9AU). Remaining: (1) target's id variable gets a v0 piece in the first block (lbu t8->v0, ring t8 consumed) - every variant (id=actor->id; if(id==0x48) / (id=actor->id)==0x48 / u32 id / if(actor->id==0x48)) gives either no ring temp (CSE v0) or two (memory reload); id adjsave -0.5 in uopt_trace -l 5, so all later ring temps are shifted one register; (2) subtype=-1 store scheduled before swc1 speed (target after lbu id; putting id before subtype fixes schedule but swaps t7/t8). Kept: block-scoped f32 base (its .endb leaves the b delay slot unfilled), block-scoped player loop pointer (v0 spill at 0x3C), separate copy counter j (a0) with *dst++ = *src++ (two pointer IVs, i stays t0), int literal +44 in (s16)(unkC8 + 44) splits the 44.0f web, *(s16 *)&attachedObjectYOffset for lh, s32 func_15052F9C return (def is void: lever).
#include "types.h"
#include "game_functions.h"

extern s32 frameTicks;
extern u8 currentActorIndex;
void func_10010154(s32, void *, s32, s32, s32);

extern u8 actors[];
extern s32 contactSlotMask;
extern u8 D_800C35EA;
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
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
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
    s32 pad2;
    f32 limit;
    f32 fall;
    f32 saved;
    s32 i;
    s16 *dst;
    s16 *src;
    s32 volume;
    s32 j;
    s32 id;

    index = actor->unk124;
    speed = actor->xz_velocity;
    subtype = -1;
    id = actor->id;
    if (actor->id == 0x48) {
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
        dst = (s16 *)&actor->unk18C;
        src = (s16 *)&other->unk18C;
        for (j = 0; j < 9; j++) {
            *dst++ = *src++;
        }
        actor->gravity = 6.0f;
        yawStep = other->unk54 * D_800A0AF0;
        actor->moveSpeed = other->rollDegrees;
        if (id == 0x7F) {
            other->unk184 &= ~0x1F;
            other->immune = 0x14;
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
            struct127 *player;

            player = (struct127 *)actors;
            for (i = 0; i < 2; i++, player++) {
                if (player->interaction_state == 1 && player->playerData->playerMode == 0 &&
                    player->playerData->actionState == 0 && ((1 << i) & contactSlotMask) &&
                    player->y_velocity < 0.0f) {
                    actor->unk124 = i;
                    fall = 39.0f;
                    if (id == 0x48) {
                        player->stunned = 0;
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
            func_15058EA4(actor, base + 10.0f, 1.2f, base, D_800A0AFC, 4.0f, -4.0f);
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
        if (D_800A0B08 < speed && actor->heightAboveGround < 10.0f && actor->health != 0 && D_800C35EA != 1) {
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

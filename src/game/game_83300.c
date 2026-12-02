#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_83300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - actorConfineToZone
 * - func_150562FC
 * - func_15056B08
 * - func_15058898
 * - actorApplyBuoyancy
 * - actorApproachXZVelocity
 * - func_1505A9AC
 * - func_1505B9C4
 * - func_1505C1E4
 * - func_1505C7D8
 * - func_1505DADC
 * - actorStartAnimation
 * - func_1505E874
 * - func_1505F298
 * - actorDestroy
 * - func_150611E8
 * - func_150619A8
 * - func_15061B4C
 * - func_15062800
 * - func_15062D10
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Lev83ZonePost {
    s16 x;
    s16 z;
    s16 y;
    s16 height;
    u16 radius;
} Lev83ZonePost;

typedef struct Lev83Zone {
    Lev83ZonePost *posts;
    u16 count;
    u16 id;
} Lev83Zone;

extern Lev83Zone *zoneTable;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void actorConfineToZone(u8 *actor, s32 zoneId) {
    Lev83ZonePost *post;
    s32 i;
    s32 count;
    s32 outside;
    s32 found;
    f32 nearX;
    f32 nearZ;
    f32 best;
    f32 px;
    f32 pz;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 distSq;
    f32 dist;
    f32 inv;
    Lev83ZonePost *posts;
    f32 push;

    outside = 1;
    found = 0;
    if (actor[4] == 0x3A) {
        if (*(f32 *)(actor + 0x14) > 1200.0f) {
            *(f32 *)(actor + 0x14) = 1200.0f;
        }
        if (*(f32 *)(actor + 0x14) < -1200.0f) {
            *(f32 *)(actor + 0x14) = -1200.0f;
        }
        if (*(f32 *)(actor + 0x1C) > 1200.0f) {
            *(f32 *)(actor + 0x1C) = 1200.0f;
        }
        if (*(f32 *)(actor + 0x1C) < -1200.0f) {
            *(f32 *)(actor + 0x1C) = -1200.0f;
        }
    }
    if (zoneId != 0 && zoneTable != NULL && actor[0x13D] < 100) {
        best = 1000000000.0f;
        for (i = 0; zoneId != zoneTable[i].id; i++) {
            if (zoneTable[i].posts == NULL) {
                return;
            }
        }
        posts = zoneTable[i].posts;
        count = zoneTable[i].count;
        for (i = 0; i < count; i++) {
            post = &posts[i];
            if (outside || (post->radius & 0x8000)) {
                if (post->y <= *(f32 *)(actor + 0x18) && *(f32 *)(actor + 0x18) <= post->height + post->y) {
                    radius = post->radius & 0x7FFF;
                    px = post->x;
                    dx = *(f32 *)(actor + 0x14) - px;
                    pz = post->z;
                    dz = *(f32 *)(actor + 0x1C) - pz;
                    if (post->radius & 0x8000) {
                        distSq = dx * dx + dz * dz + 0.1f;
                        if (distSq < radius * radius) {
                            inv = 1.0f / sqrtf(distSq);
                            push = dx * inv * radius;
                            *(f32 *)(actor + 0x14) = px + push;
                            *(f32 *)(actor + 0x1C) = post->z + dz * inv * radius;
                            *(s32 *)(actor + 0xF4) |= 0x2000;
                        }
                    } else {
                        found = 1;
                        distSq = dx * dx + dz * dz + 0.1f;
                        if (distSq < radius * radius) {
                            outside = 0;
                        } else {
                            if (sqrtf(distSq) - radius < best) {
                                dist = sqrtf(distSq);
                                inv = 1.0f / dist;
                                best = dist - radius;
                                nearX = dx * inv * radius;
                                nearX = px + nearX;
                                nearZ = dz * inv * radius;
                                nearZ = pz + nearZ;
                            }
                        }
                    }
                }
            }
        }
        if (outside && found) {
            *(f32 *)(actor + 0x14) = nearX; // ORIG: reads uninitialized stack at 0x15056110
            *(f32 *)(actor + 0x1C) = nearZ; // ORIG: reads uninitialized stack at 0x1505611C
            *(s32 *)(actor + 0xF4) |= 0x2000;
        }
    }
}

extern f32 D_80099440;
extern s32 pathPointTables;

void actorLeashToPathPoint(void *actor) {
    u8 *point;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 maxDist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    if (*(s32 *)((u8 *)actor + 0x2E8) != 0) {
        point = ((u8 **)pathPointTables)[*(u8 *)((u8 *)actor + 0x13F)];
        cx = *(s16 *)(point + 8);
        cz = *(s16 *)(point + 0xC);
        cy = *(s16 *)(point + 0xA);
        maxDist = *(s32 *)((u8 *)actor + 0x2E8);
        maxDist *= 8.0f;
        dx = *(f32 *)((u8 *)actor + 0x14) - cx;
        dz = *(f32 *)((u8 *)actor + 0x1C) - cz;
        dy = *(f32 *)((u8 *)actor + 0x18) - cy;
        dist = sqrtf(dx * dx + dz * dz + dy * dy + D_80099440);
        dx *= 1.0f / dist;
        dz *= 1.0f / dist;
        dy *= 1.0f / dist;
        if (maxDist < dist) {
            *(f32 *)((u8 *)actor + 0x14) = dx * maxDist + cx;
            *(f32 *)((u8 *)actor + 0x1C) = dz * maxDist + cz;
            *(f32 *)((u8 *)actor + 0x18) = dy * maxDist + cy;
        }
    }
}
extern f32 D_80099444;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void actorFollowGroundMotion(void *arg) {
    f32 *actor = arg;
    f32 cur;
    f32 delta;
    f32 scale;

    cur = actor[0x118 / 4];
    delta = cur - actor[0x11C / 4];
    actor[0x11C / 4] = cur;
    scale = 2.0f * (actor[0x18 / 4] - ((cur - 60.0f) - 170.0f));
    if (scale < 0.0f) {
        return;
    }
    if (fabsf(delta) > 30.0f) {
        return;
    }
    if (scale > 300.0f) {
        scale = 300.0f;
    }
    actor[0x18 / 4] += scale * delta * D_80099444;
}
#ifdef NON_MATCHING
struct Game83300Actor;
struct Game83300State585F0;

typedef struct D3UAnimSub {
    u16 anim;
    u8 speed;
    u8 pad3;
} D3UAnimSub;

typedef struct D3UAnimRec {
    u8 pad0[0xA];
    D3UAnimSub sub[3];
    u8 pad16[2];
} D3UAnimRec;

typedef struct D3UBlock {
    u8 pad0[0x1A];
    s16 field1A;
} D3UBlock;

typedef struct D3ULink {
    u8 pad0[0x240];
    D3UBlock block240;
} D3ULink;

typedef struct D3UActor {
    s32 kind;
    u8 id;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 field20;
    f32 field24;
    f32 field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x1C];
    s32 field5C;
    u8 pad60[5];
    u8 field65;
    u8 pad66[0x14];
    u16 angle;
    u8 pad7C[8];
    u16 field84;
    u8 pad86[0x27];
    u8 modeAD;
    u8 padAE[0x16];
    f32 fieldC4;
    u8 padC8[0x39];
    u8 field101;
    u8 pad102[0xA];
    s16 field10C;
    u8 pad10E;
    u8 field10F;
    u8 pad110[0x15];
    u8 field125;
    u8 pad126[0x17];
    u8 field13D;
    u8 field13E;
    u8 pad13F[0x41];
    f32 field180;
    u8 pad184[0x48];
    f32 field1CC;
    u8 pad1D0[4];
    D3ULink *link;
    u8 pad1D8[0x44];
    u16 timer;
} D3UActor;

extern u8 actors[];
extern u8 currentActorIndex;
extern u8 frameSteps;
extern u8 levelJustLoaded;
extern void *modelDataTable[];
extern f32 D_80099448;
extern f32 D_8009944C;
u8 func_150599C8(struct Game83300State585F0 *, u8, u16);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void actorStartAnimation(struct Game83300Actor *, u16, f32, f32, f32, f32, s32);
u32 actorFindAnimationIndex(s32, void *);
void func_150649A0(u32, u32);

void func_150562FC(D3UActor *arg0) {
    void *ptr;
    D3UAnimRec *anims;
    D3UBlock *blk;
    u32 animIdx;
    f32 climb;
    f32 offX;
    f32 offZ;
    f32 offY;
    f32 destX;
    u8 slot;
    f32 blend;
    s32 variant;
    s32 flag;
    s32 sfx;
    f32 limit;
    f32 destZ;
    f32 animSpeed;
    s32 tmp;
    D3UActor *other;

    slot = arg0->field13D - 0x64;
    if (0) {
        actorFindAnimationIndex(0, &slot); // FAKE: dead escape keeps slot memory-resident (target sb/lbu home)
    }
    flag = 0;
    limit = 5.0f;
    arg0->field125 = 0x1E;
    other = (D3UActor *)(actors + slot * 0x32C);
    variant = 0;
    sfx = 0xD;
    arg0->field180 = other->field180;
    arg0->field1CC = arg0->y;
    arg0->field24 = 4.5f;
    arg0->field20 = 0; // FAKE: int-0 spelling keeps this single-use zero out of the shared 0.0f constant web
    if (arg0->timer < 0x1E) {
        arg0->timer += frameSteps;
    }
    if (arg0->id == 0x57) {
        arg0->field5C = 9;
        if (arg0->timer < 0xA) {
            return;
        }
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x114) {
            sfx = 0x24;
        }
        if (tmp == 0x116) {
            variant = 1;
        }
        if (tmp == 0x117) {
            variant = 2;
        }
        func_150649A0(slot, currentActorIndex);
    } else if (arg0->id == 0x8C) {
        arg0->field5C = 4;
        if (arg0->timer < 0xA) {
            return;
        }
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x1A6) {
            variant = 1;
        }
        if (tmp == 0x1A7) {
            variant = 2;
        }
        func_150649A0(slot, currentActorIndex);
    } else if (arg0->id == 0xA8 || arg0->id == 0xA9) {
        arg0->field5C = 9;
        tmp = other->field84;
        flag = 1;
        if (tmp == 0x1B0) {
            variant = 1;
        }
        if (tmp == 0x1B1) {
            variant = 2;
        }
    } else if (arg0->id == 0x5E) {
        arg0->field5C = 9;
        tmp = other->field84; limit = 16.0f; // LAYOUT: one line lets as1 put li.s 16.0 before the field84 load
        flag = 1;
        if (tmp == 0x286) {
            variant = 2;
        }
        if (tmp == 0x27E) {
            variant = 1;
        }
    }
    animIdx = actorFindAnimationIndex(sfx, arg0);
    ptr = modelDataTable[arg0->id];
    anims = *(D3UAnimRec **)((u8 *)ptr - 8);
    if (other->kind == 1 && other->modeAD != 0) {
        arg0->field5C = 4;
        flag = 1; if (anims[animIdx].sub[1].anim != 0) { // LAYOUT: one line lets as1 put the index addu before the flag store
            variant = 1;
        }
    }
    tmp = arg0->timer;
    if (tmp < 0x14) {
        blend = (f32)(u32)tmp / 50.0f;
        if (levelJustLoaded != 0) {
            blend = 1.0f;
        }
    } else {
        blend = D_80099448;
    }
    offX = (f32)arg0->field10F;
    {
        typedef s32 D3UBar;

        func_150599C8((struct Game83300State585F0 *)arg0, 0x10, other->angle + (arg0->field13E << 8));
        if (other->link != 0) {
            climb = (f32)(arg0->field10C / 100);
            if (other->kind != 0x15) {
                tmp = arg0->timer;
                blk = &other->link->block240;
                if (tmp >= 7) {
                    arg0->y = (f32)blk->field1A;
                    if (tmp < 0xE) {
                        climb = (f32)(u32)tmp / 14.0f * climb;
                    }
                    arg0->y = arg0->y + climb;
                }
                if (arg0->id == 0xE) {
                    arg0->fieldC4 = 0; // FAKE: int-0 spelling (separate constant web)
                } else if (arg0->id == 0x13) {
                    offX = 204.0f;
                    arg0->fieldC4 = 0; // FAKE: int-0 spelling (separate constant web)
                }
            }
        }
        if (other->kind == 0x15) {
            animIdx = actorFindAnimationIndex(0x39, arg0);
            arg0->angle = other->angle;
            arg0->y = other->y - 10.0f;
            if (arg0->field28 > 100.0f && arg0->timer >= 0x15) {
                variant = 1;
            } else {
                limit = 0; // FAKE: int-0 spelling (separate constant web)
            }
            offX = 0.0f;
            arg0->fieldC4 = arg0->fieldC4 + (other->fieldC4 - arg0->fieldC4) * D_8009944C;
            arg0->field3C = 0.0f;
        }
    }
    func_1505A184(other->angle, offX, 0, &offX, &offZ, &offY);
    destX = other->x + offX;
    destZ = other->z + offZ;
    arg0->x = arg0->x + (destX - arg0->x) * blend;
    arg0->z = arg0->z + (destZ - arg0->z) * blend;
    {
        typedef s32 D3UBar2;

        animSpeed = (f32)anims[animIdx].sub[variant].speed;
        do {
        } while (0);
        animSpeed /= 100.0f;
        actorStartAnimation((struct Game83300Actor *)arg0, anims[animIdx].sub[variant].anim,
                      animSpeed, limit, 0, 0, 0);
    }
    if (flag != 0) {
        arg0->field65 = slot + 1;
        arg0->field101 |= 4;
    } else {
        arg0->field65 = 0;
    }
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_150562FC.s")
#endif
extern u8 actors[];

s32 pathPointContainsActor(void *owner, s32 slot) {
    f32 radius;
    f32 dx;
    f32 dz;
    u8 *entry;
    u8 *actor;

    entry = ((u8 **)pathPointTables)[*(u8 *)((u8 *)owner + 0x13F)];
    if (*(u16 *)(entry + 6) == 0) {
        return 1;
    }
    radius = *(u16 *)(entry + 6) * 8;
    radius = radius * radius;
    actor = actors + slot * 0x32C;
    dx = *(s16 *)(entry + 0) - *(f32 *)(actor + 0x14);
    dz = *(s16 *)(entry + 4) - *(f32 *)(actor + 0x1C);
    if (dx * dx + dz * dz < radius) {
        return 1;
    }
    return 0;
}
extern u8 D_80099A3C[][10];

void func_15056A00(void *actor, u8 turnAngle, u8 row) {
    u8 index;
    u16 current;
    u8 *entry;

    index = 0;
    if (D_80099A3C[row][7] < turnAngle) {
        index = 5;
    } else if (D_80099A3C[row][2] < turnAngle) {
        index = 2;
    }
    current = *(u16 *)((u8 *)actor + 0x76);
    if ((*(u16 *)((u8 *)actor + 0x78) - current) & 0x8000) {
        index += 3;
    } else {
        index += 4;
    }
    entry = &D_80099A3C[row][index];
    if (*entry != 0xFF) {
        *(s32 *)((u8 *)actor + 0x218) -= 5;
        *(s16 *)((u8 *)actor + 0x21C) = 0x4E20;
        *(s8 *)((u8 *)actor + 0x223) = 0xD;
        *(f32 *)((u8 *)actor + 0x44) = 0.0f;
        *(s16 *)((u8 *)actor + 0x244) = *entry;
        *(s32 *)((u8 *)actor + 0xF4) &= ~0xE;
        *(s32 *)((u8 *)actor + 0xF4) |= 4;
        *(u16 *)((u8 *)actor + 0x78) = current;
        *(u16 *)((u8 *)actor + 0x7A) = current;
        *(s8 *)((u8 *)actor + 0x138) = 0;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_15056B08.s")
typedef struct Game83300Inner {
    u8 pad0[0x28];
    s32 field_28;
    u8 pad2C[4];
    s32 field_30;
    s32 field_34;
    u8 pad38[9];
    u8 field_41;
    u8 pad42[0x1CF];
    u8 field_211;
} Game83300Inner;

typedef struct Game83300Actor {
    u8 pad0[4];
    u8 modelIndex; /* +0x04: bank-01 model index; not an actor-instance ID. */
    u8 pad5[0x23];
    f32 vertical;
    u8 pad2C[0x10];
    f32 speed;
    u8 pad40[0x44];
    s16 field_84;
    u8 pad86[0xC6];
    f32 scale;
    u8 pad150[0x80];
    s8 pitch;
    u8 pad1D1[0x52];
    u8 mode;
    u8 pad224[8];
    u16 motion_flags;
    u8 pad22E[0x16];
    u16 animation;
    u8 rate_flags;
    u8 pad247[2];
    u8 rate_low;
    u8 pad24A[6];
    u8 strength;
    u8 pad251[0x7F];
    Game83300Inner *field_2D0;
} Game83300Actor;


extern s32 D_800418B0[][16];
extern u8 D_800419A0;
extern f32 D_80099468;
extern f32 D_8009946C;
extern f32 D_80099470;
extern f32 D_80099474;
void actorStartAnimation(Game83300Actor *, u16, f32, f32, f32, f32, s32);

void actorStartMoveAnimation(Game83300Actor *actor, f32 idleRate) {
    Game83300Inner *inner;
    f32 speed;
    f32 fade;
    f32 rate;
    f32 scaled_speed;
    s32 flags;

    flags = actor->rate_flags;
    rate = (f32)(((flags & 0x1F) << 8) + actor->rate_low) * D_80099468;
    if (!(flags & 0x80)) {
        speed = actor->speed;
        if ((speed <= 1.0f) || ((actor->motion_flags & 0x10) && (actor->vertical == 0.0f))) {
            rate = idleRate;
        } else {
            scaled_speed = speed;
            scaled_speed *= 0.5f / actor->scale;
            rate *= 10.0f;
            rate = scaled_speed / rate + D_8009946C;
            if (!(flags & 0x20)) {
                rate += D_80099470;
            }
        }
    }
    if (actor->mode == 0xD) {
        rate = (f32)(actor->strength & 0x7F) * D_80099474;
    }
    if (flags == 0xFF) {
        rate = 0.0f;
    }
    actorStartAnimation(actor, actor->animation, rate,
                 (f32)actor->pitch, 0.0f, 0.0f, 0);
    if (actor->rate_flags == 0xFF) {
        fade = (f32)D_800418B0[D_800419A0][0];
        if (fade >= 0.0f) {
            inner = actor->field_2D0;
            *(f32 *)((u8 *)inner + 8) = (*(f32 *)((u8 *)inner + 0x18) * (32768.0f - fade)) / 32768.0f;
        }
    }
}
typedef struct Game83300Child585F0 {
    u8 pad0[0x7D];
    u8 field7D;
} Game83300Child585F0;

typedef struct Game83300State585F0 {
    s32 kind;
    u8 pad4[0x14];
    f32 height18;
    u8 pad1C[4];
    f32 field20, field24, field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x36];
    u16 angle76, angle78, angle7A;
    u8 pad7C[4];
    u8 field80, field81, pad82, field83;
    u8 pad84[0x29];
    u8 modeAD;
    u8 padAE[0xA];
    f32 fieldB8;
    u8 padBC[0x38];
    s32 flagsF4, flagsF8;
    u8 padFC[8];
    u8 count104;
    u8 pad105[4];
    u8 strength109, pad10A, flags10B;
    s16 timer10C;
    u8 pad10E[0xA];
    f32 ground118;
    u8 pad11C[0xAE];
    u8 field1CA, pad1CB;
    f32 height1CC;
    u8 pad1D0[0x18];
    u8 field1E8, pad1E9;
    u16 field1EA, field1EC;
    u8 pad1EE[0x2E];
    s16 cooldown21C;
    u8 pad21E[0x1A];
    u8 owner238, pad239, backup23A;
    u8 pad23B[0xE1];
    Game83300Child585F0 *child31C;
} Game83300State585F0;

void actorApproachXZVelocity(f32, void *, f32, f32, u8);
u8 func_150599C8(Game83300State585F0 *, u8, u16);
void func_1505E874(u8, void *);
void func_1506B078(void);
extern f32 D_80099478, D_8009947C, D_80099480, D_80099484;
extern u8 multiplayerActive, currentActorIndex;
extern s16 actorFrameDeltaPercent;

void func_150585F0(u8 *arg0, f32 arg1) {
    Game83300State585F0 *actor;
    Game83300Child585F0 *child;
    f32 value;
    s32 mode;
    s32 count;
    s32 flags;
    s32 copiedAngle;
    u16 angle;
    s32 owner;

    actor = (void *)arg0;
    arg1 = (f32)(u32)actor->strength109 * D_80099478;
    actorApproachXZVelocity(0.0f, actor, 1.0f, arg1, 0);
    if (actor->height1CC < D_8009947C) {
        actor->height1CC = actor->height18;
    }
    mode = actor->modeAD;
    if (mode != 0 && mode < 10) {
        value = actor->field20;
        actor->field24 = 0.0f;
        if (value < 60.0f) {
            actor->field20 = value * D_80099480;
        }
        if ((actor->ground118 - 60.0f) + 40.0f < actor->height18) {
            actor->field81 = 0;
            actor->field83 = 0;
            actor->modeAD = 0;
            actor->fieldB8 = 0.0f;
            actor->field24 = 4.0f;
        }
    }
    if (multiplayerActive == 0 || actor->kind != 1) {
        actor->cooldown21C = 0;
    }
    count = actor->count104;
    if (count != 255) {
        if (count != 254 && (actor->field1CA != 0 || actor->kind != 1)) {
            actor->count104 = count - 1;
        }
        actor->timer10C -= actorFrameDeltaPercent;
        if (actor->field28 < D_80099484 && (actor->flagsF4 & 0x100)) {
            actor->timer10C = 0;
        }
        if (actor->timer10C <= 0) {
            child = actor->child31C;
            if (child != 0) {
                child->field7D = 0;
            }
            actor->timer10C = 0;
            func_1505E874(currentActorIndex, actor);
        }
        if (actor->count104 == 0) {
            copiedAngle = actor->angle7A;
            actor->field3C = 0.0f;
            actor->field81 = 0;
            actor->angle78 = copiedAngle;
            actor->angle76 = copiedAngle;
            if (actor->modeAD != 0) {
                actor->field20 = 0.0f;
                if (actor->kind == 1) {
                    func_1506B078();
                }
            } else if (actor->kind == 1) {
                actor->field24 = 4.0f;
                actor->flagsF8 &= 0xFFFF7FFF;
            }
            owner = actor->owner238;
            if (owner != 0) {
                actor->backup23A = owner;
            }
        } else {
            flags = actor->flags10B;
            if (!(flags & 2)) {
                angle = actor->angle76;
                if (flags & 4) {
                    angle ^= 0x8000;
                }
                actor->field80 = 10;
                func_150599C8(actor, 12, angle);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_15058898.s")
void func_15058EA4(void *actor, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)actor + 0x18);
    if (arg1 < temp_fv0) {
        *(f32 *)((u8 *)actor + 0x24) = arg2;
    } else if (temp_fv0 < arg3) {
        *(f32 *)((u8 *)actor + 0x24) = arg4;
    }
    temp_fv0 = arg5;
    temp_fv1 = *(f32 *)((u8 *)actor + 0x20);
    if (temp_fv0 < temp_fv1) {
        *(f32 *)((u8 *)actor + 0x20) = temp_fv0;
        return;
    }
    temp_fv0 = arg6;
    if (temp_fv1 < temp_fv0) {
        *(f32 *)((u8 *)actor + 0x20) = temp_fv0;
    }
}

void actorApplyBuoyancy(void *actor, f32 arg1, f32 arg2) {
    f32 diff;
    f32 ground;
    f32 rise;
    f32 y;
    f32 cap;
    f32 minVel;

    arg2 = arg1; // FAKE: the unused third parameter holds the copy of arg1 (a separate local keeps the a2 home store sw a2,24(sp))
    rise = 0.5f - arg1;
    if (arg1 >= 0.5f) {
        arg1 -= 0.5f;
    }
    y = *(f32 *)((u8 *)actor + 0x18);
    ground = *(f32 *)((u8 *)actor + 0x118) + 9.0f;
    if (y < ground || *((u8 *)actor + 0xAD) >= 100) {
        if (*((u8 *)actor + 0xAD) == 0) {
            *(f32 *)((u8 *)actor + 0x18) = ground;
            *((u8 *)actor + 0xAD) = 100;
            *(f32 *)((u8 *)actor + 0x24) = rise * -6.0f;
            *(f32 *)((u8 *)actor + 0x20) *= arg2;
        } else {
            if (ground + 100.0f < y) {
                *((u8 *)actor + 0xAD) = 0;
            }
            if (rise < 0.0f) {
                *(f32 *)((u8 *)actor + 0x24) = rise * -6.0f;
            } else {
                y = *(f32 *)((u8 *)actor + 0x18);
                diff = y - ((ground + 10.0f) - 120.0f * arg1);
                if (fabsf(diff) < 2.0f && fabsf(*(f32 *)((u8 *)actor + 0x20)) < 2.0f) {
                    *(f32 *)((u8 *)actor + 0x18) = y - diff * 0.6f;
                    *(f32 *)((u8 *)actor + 0x20) = 0.0f;
                    *(f32 *)((u8 *)actor + 0x24) = 1.0f;
                } else if (diff > 0.0f) {
                    if (*(f32 *)((u8 *)actor + 0x20) > 0.0f) {
                        *(f32 *)((u8 *)actor + 0x24) = rise * 6.0f;
                        *(f32 *)((u8 *)actor + 0x20) *= 0.5f;
                    }
                } else {
                    cap = rise * 80.0f;
                    if (cap < *(f32 *)((u8 *)actor + 0x20)) {
                        *(f32 *)((u8 *)actor + 0x20) = cap;
                    }
                    *(f32 *)((u8 *)actor + 0x24) = rise * -6.0f;
                }
            }
        }
        minVel = -100.0f * arg1;
        if (*(f32 *)((u8 *)actor + 0x20) < minVel) {
            *(f32 *)((u8 *)actor + 0x20) = minVel;
        }
    }
}
void func_150511E8(u8 *);
void func_15056B08(u8 *);
void func_15058898(u8 *, s32);
void actorApplyWaterCurrent(s32);
void func_15059C84(void *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
void func_1505A770(void *);
void actorResolveGroundContact(u8 *, f32);
void func_1505C7D8(s32 *, s32);
void actorCollideWithActors(u8 *, s32);
extern s32 contactSlotMask;
extern u8 frameSteps;
extern f32 D_800994A8;
extern f32 D_800994AC;
extern f32 D_800994B0;
extern f32 D_800994B4;

void func_15059140(u8 *actor) {
    f32 scale;
    s32 flags;
    s32 value;
    s32 step;

    scale = 0.5f;
    contactSlotMask = 0;
    if ((actor[0x13D] == 0 || *(u16 *)(actor + 0x21C) < 16) &&
        actor[0x223] != 8) {
        func_15059C84(actor);
        func_1505A770(actor);
    }
    actorCollideWithActors(actor, currentActorIndex);
    actorConfineToZone(actor, actor[0x1E4]);
    if (actor[4] == 8) {
        actorLeashToPathPoint(actor);
    }
    if (actor[0x13D] < 100) {
        func_15058898(actor, *(s32 *)(actor + 0x30));
    }
    flags = *(s32 *)(actor + 0xF4);
    if ((flags & 0x40000) && ((flags & 0x12000) || contactSlotMask != 0)) {
        *(u16 *)(actor + 0x21C) = 0;
    }
    value = *(s8 *)(actor + 0xB0);
    if (value != 0) {
        actorApplyBuoyancy(actor, (f32)value * D_800994A8, 1.0f);
    }
    if (*(s32 *)(actor + 0xF8) & 0x20000) {
        actorFollowGroundMotion(actor);
    }
    if (actor[0xAD] != 0) {
        actorApplyWaterCurrent((s32)actor);
    }
    if (actor[4] == 10) {
        *(f32 *)(actor + 0x180) = D_800994AC;
    }
    if (*(s32 *)(actor + 0xF8) & 0x180000) {
        func_150511E8(actor);
    }
    actorResolveGroundContact(actor, *(f32 *)(actor + 0x180));
    if ((*(s32 *)(actor + 0xF4) & 0x1000) &&
        *(f32 *)(actor + 0x28) < D_800994B0) {
        func_15056B08(actor);
    }
    if (*(s32 *)(actor + 0xF8) & 0x80000) {
        scale = D_800994B4;
    }
    func_1505A250(0.0f, 0.0f, scale,
                   (f32 *)(actor + 0x164), (f32 *)(actor + 0x168));
    if (actor[0xD0] != 0) {
        func_1505C7D8((s32 *)actor, currentActorIndex);
    }
    if (actor[0x13D] == 0) {
        value = frameSteps;
        step = actor[0x10F];
        if (value >= step) {
            actor[0x10F] = 0;
        } else {
            actor[0x10F] = step - value;
        }
    }
    value = actor[0x107];
    if (value != 0) {
        actor[0x107] = value - 1;
    }
    step = actor[0x125];
    if (step != 255) {
        value = frameSteps;
        if (value >= step) {
            actor[0x125] = 0;
        } else {
            actor[0x125] = step - value;
        }
    }
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void actorBlendDrift(s32 actorAddr, u16 angle, f32 distance, f32 blend) {
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;

    func_1505A184(angle, distance, 0.0, &offsetX, &offsetZ, &offsetY);
    *(f32 *)((u8 *)actorAddr + 0x16C) += (offsetX - *(f32 *)((u8 *)actorAddr + 0x16C)) * blend;
    *(f32 *)((u8 *)actorAddr + 0x170) += (offsetZ - *(f32 *)((u8 *)actorAddr + 0x170)) * blend;
}
s32 findDescriptorIndexById(s32);
s32 scenePointActorOutside(s32, s32);
void func_150611E8(u8 *, s32);
extern s32 currentLevel;

void actorApplyWaterCurrent(s32 actorAddr) {
    s32 sp1C;

    sp1C = -1;
    switch (currentLevel) {
    case 4:
        actorBlendDrift(actorAddr, 0x4000U, 50.0f, 0.06f);
        break;
    case 6:
        sp1C = findDescriptorIndexById(0x1C);
        break;
    case 0x29: {
        s32 var_v0;

        if (scenePointActorOutside(currentActorIndex, 0x4028) == 0) {
            var_v0 = 0xC;
        } else if (scenePointActorOutside(currentActorIndex, 0x400E) == 0) {
            var_v0 = 0xA;
        } else if (scenePointActorOutside(currentActorIndex, 0x400D) == 0) {
            var_v0 = 9;
        } else {
            var_v0 = 6;
        }
        sp1C = findDescriptorIndexById(var_v0 & 0xFF);
    }
        break;
    case 0x2B:
        sp1C = findDescriptorIndexById(0x12);
        break;
    case 0x41: {
        s32 var_v0;

        if (scenePointActorOutside(currentActorIndex, 0x401F) == 0) {
            var_v0 = 0x1B;
        } else {
            var_v0 = 0x1A;
        }
        sp1C = findDescriptorIndexById(var_v0 & 0xFF);
    }
        break;
    }
    if (sp1C != -1) {
        func_150611E8((u8 *)actorAddr, sp1C);
    }
}
typedef struct Game83300AnimationRecord {
    u8 pad00[0x15];
    u8 flags;
    u8 pad16[2];
} Game83300AnimationRecord;

extern u16 pickUpCarrierAnimations[];
extern f32 pickUpCarrierAnimationSpeeds[];
extern u16 pickUpCarriedAnimations[];
extern void *modelDataTable[];
s32 yawFromXZDelta(f32, f32, s32);
u32 actorFindAnimationIndex(s32, void *);

void actorBeginPickedUp(void *actor, s32 slot, void *arg2) {
    Game83300Actor *other;
    Game83300AnimationRecord *animations;
    s32 selection;

    *(u32 *)((u8 *)actor + 0xF8) &= 0xFF7FFFFF;
    *((u8 *)actor + 0x13D) = slot + 0x64;
    *(u16 *)((u8 *)actor + 0x21C) = 0;
    other = (Game83300Actor *)((u8 *)&actors + slot * 0x32C);
    *(f32 *)((u8 *)actor + 0x24) = 4.0f;
    *(u32 *)((u8 *)actor + 0x25C) &= ~8;
    other->pad40[0x43] = 0xFF;
    other->pad86[3] = 0xFF;
    arg2 = (void *)(u32)*((u8 *)actor + 4);
    selection = 0;
    if ((u32)arg2 == 0x57) selection = 1;
    if (other->modelIndex == 0x9B) selection = 2;
    if ((u32)arg2 == 0x5E) selection = 3;
    if ((u32)arg2 == 0x3C) {
        other->pad86[0xB6] = 0;
        selection = 4;
        *(u16 *)((u8 *)other + 0x76) = yawFromXZDelta(
            *(f32 *)((u8 *)actor + 0x14) - *(f32 *)((u8 *)other + 0x14),
            *(f32 *)((u8 *)other + 0x1C) - *(f32 *)((u8 *)actor + 0x1C), 0);
    }
    arg2 = (void *)(u32)*((u8 *)actor + 4);
    if ((u32)arg2 == 0x89) selection = 5;
    actorStartAnimation(other, pickUpCarrierAnimations[selection], pickUpCarrierAnimationSpeeds[selection],
        0.0f, 0.0f, 0.0f, 0);
    *((u8 *)actor + 0x104) = 0xFE;
    *((u8 *)actor + 0x105) = 0;
    *((u8 *)actor + 0x106) = actorFindAnimationIndex(pickUpCarriedAnimations[selection], actor);
    *(u16 *)((u8 *)actor + 0x84) = 0xFFFF;
    func_1505E874(currentActorIndex, actor);
    if (modelDataTable[*((u8 *)actor + 4)] != 0) {
        animations = *(Game83300AnimationRecord **)((u8 *)modelDataTable[*((u8 *)actor + 4)] - 8);
        if (animations != 0 && (animations[*((u8 *)actor + 0x106)].flags & 2)) {
            *(u16 *)((u8 *)actor + 0x7A) = *(u16 *)((u8 *)other + 0x7A);
        }
        if (animations == 0 || !(animations[*((u8 *)actor + 0x106)].flags & 1)) {
            *((u8 *)actor + 0x13E) = (s32)(*(u16 *)((u8 *)actor + 0x7A) -
                *(u16 *)((u8 *)other + 0x7A)) >> 8;
            return;
        }
        *((u8 *)actor + 0x13E) = 0;
        return;
    }
    *((u8 *)actor + 0x13E) = (s32)(*(u16 *)((u8 *)actor + 0x7A) -
        *(u16 *)((u8 *)other + 0x7A)) >> 8;
}
typedef struct Game83300InteractionState {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0xD];
    u8 unk27;
    u8 pad28[0x173];
    u8 unk19B;
} Game83300InteractionState;

typedef struct Game83300InteractionActor {
    s32 unk0;
    u8 unk4;
    u8 pad5[0x23];
    f32 unk28;
    u8 pad2C[0x10];
    f32 unk3C;
    u8 pad40[0x49];
    u8 unk89;
    u8 pad8A[0x7A];
    u8 unk104;
    u8 pad105[0x22];
    u8 unk127;
    u8 unk128;
    u8 pad129[0x13];
    u8 unk13C;
    u8 unk13D;
    u8 pad13E[0x8C];
    u8 unk1CA;
    u8 pad1CB[0x91];
    s32 unk25C;
    u8 pad260[0xBC];
    Game83300InteractionState *unk31C;
    u8 pad320[0xC];
} Game83300InteractionActor;

extern s8 playerActorCount;

void actorTryGetPickedUp(struct127 *arg0) {
    s32 i;
    Game83300InteractionState *state;
    Game83300InteractionActor *other;
    s32 mask;
    s32 id;

    mask = contactSlotMask;
    for (i = 0; i < playerActorCount; i++) {
        other = (Game83300InteractionActor *)actors + i;
        if (((1 << i) & mask) && other->unk13C == 0 && other->unk89 == 0 &&
            other->unk0 == 1 && other->unk104 == 0 && other->unk127 != 0xFF) {
            break;
        }
    }
    if (i != playerActorCount) {
        other = (Game83300InteractionActor *)actors + i;
        if (other->unk13C == 0) {
            state = other->unk31C;
            if (state->unk27 == 0 && other->unk1CA != 0 && arg0->unk13D == 0 &&
                (arg0->stunned != 0 || (arg0->unk25C & 0x1000) || arg0->id == 0x57) &&
                arg0->heightAboveGround == 0.0f && other->unk28 == 0.0f && (arg0->unk25C & 8) &&
                state->unk19B == 0 && ((id = arg0->id) != 0xA9 || other->unk128 == 0) &&
                (id != 0xA8 || other->unk128 != 0)) {
                other->unk13C = currentActorIndex + 0x64;
                other->unk3C = 0.0f;
                state->unk18 = 0;
                actorBeginPickedUp(arg0, i, state);
            }
        }
    }
}

u8 func_150599C8(Game83300State585F0 *actor, u8 arg1, u16 targetAngle) {
    s32 limit;
    s16 diff;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    limit = ((arg1 << 8) + actor->field1E8) * actorFrameDeltaPercent / 100;
    diff = targetAngle - actor->angle7A;
    if (actor->field1EA != 0) {
        range = actor->field1EA * actorFrameDeltaPercent / 100;
        hi = actor->field1EC + range;
        lo = actor->field1EC - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < limit) {
        limit = diff;
    }
    if (!(actor->flagsF4 & 1) && actor->field80 != 0) {
        if (sign < 0) {
            actor->angle7A = actor->angle7A - limit;
        } else {
            actor->angle7A = actor->angle7A + limit;
        }
    }
    return diff >> 8;
}


s32 actorTurnMovingAngle(void *actor, u16 maxTurn) {
    s16 diff;
    s16 mag;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    diff = *(u16 *)((u8 *)actor + 0x78) - *(u16 *)((u8 *)actor + 0x76);
    mag = diff;
    if (diff < 0) {
        mag = diff ^ 0xFFFF;
    }
    if (*(u16 *)((u8 *)actor + 0x1EA) != 0) {
        range = *(u16 *)((u8 *)actor + 0x1EA) * actorFrameDeltaPercent / 100;
        hi = *(u16 *)((u8 *)actor + 0x1EC) + range;
        lo = *(u16 *)((u8 *)actor + 0x1EC) - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < maxTurn) {
        maxTurn = diff;
    }
    if (!(*(s32 *)((u8 *)actor + 0xF4) & 1)) {
        if (sign < 0) {
            *(u16 *)((u8 *)actor + 0x76) = *(u16 *)((u8 *)actor + 0x76) - maxTurn;
            *(u16 *)((u8 *)actor + 0x1EC) = -maxTurn;
        } else {
            *(u16 *)((u8 *)actor + 0x76) = *(u16 *)((u8 *)actor + 0x76) + maxTurn;
            *(u16 *)((u8 *)actor + 0x1EC) = maxTurn;
        }
    }
    return (mag >> 8) & 0xFF;
}
typedef struct Game83300Point {
    f32 values[3];
} Game83300Point;

typedef struct Game83300Triangle {
    Game83300Point vertices[3];
} Game83300Triangle;

void func_15049350(Game83300Triangle);
extern s32 D_800D1548;
extern f32 trianglePlaneNormalX;
extern f32 trianglePlaneNormalY;
extern f32 trianglePlaneNormalZ;
extern f32 actorFrameDelta;

void func_15059C84(void *actor) {
    f32 x;
    f32 z;
    f32 y;
    f32 vertical;
    u16 angle;
    Game83300Triangle triangle;
    f32 speed;
    s32 i;
    f32 length;
    f32 scale;

    speed = *(f32 *)((u8 *)actor + 0x3C);
    angle = *(u16 *)((u8 *)actor + 0x76);
    if (D_800D1548 == 1) {
        return;
    }
    if (*((u8 *)actor + 0x1FC) & 8) {
        *((u8 *)actor + 0x1FC) &= ~8;
        return;
    }
    if (*((u8 *)actor + 0x127) != 0xFF) {
        if (*(s16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x46) > 0) {
            angle += *(u16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x10);
            *(u16 *)((u8 *)actor + 0x7A) = angle;
        }
    }
    if (*(f32 *)((u8 *)actor + 0x3C) < 1.0f && *(f32 *)((u8 *)actor + 0x3C) >= 0.0f &&
        !(*((u8 *)actor + 0x1FC) & 1)) {
        if (*((u8 *)actor + 0x7E) < 0xFA) {
            *((u8 *)actor + 0x7E) += 1;
        }
        if (*(f32 *)((u8 *)actor + 0x164) == 0.0f && *(f32 *)((u8 *)actor + 0x168) == 0.0f &&
            *(f32 *)((u8 *)actor + 0x16C) == 0.0f && *(f32 *)((u8 *)actor + 0x170) == 0.0f) {
            *(f32 *)((u8 *)actor + 0x1F4) = 0.0f;
            return;
        }
    } else {
        *((u8 *)actor + 0x7E) = 0;
    }
    if ((*((u8 *)actor + 0xAD) != 0 && (*(u8 **)((u8 *)actor + 0x31C) == NULL ||
                                        *(*(u8 **)((u8 *)actor + 0x31C) + 0x21) == 0)) ||
        (*(u16 *)((u8 *)actor + 0x22C) & 8)) {
        x = *(f32 *)((u8 *)actor + 0xB8);
        if (x > 90.0f) {
            x = 90.0f;
        } else if (x < -90.0f) {
            x = -90.0f;
        }
    } else {
        x = 0.0f;
    }
    if (*((u8 *)actor + 0x1FC) & 1) {
        *((u8 *)actor + 0x1FC) &= ~1;
        if (actorFrameDelta) {
            speed = 2.0f * (*(f32 *)((u8 *)actor + 0x14C) * *(f32 *)((u8 *)actor + 0x1F4) / actorFrameDelta);
        }
        *(f32 *)((u8 *)actor + 0x1F4) = *(f32 *)((u8 *)actor + 0x3C);
        angle = *(u16 *)((u8 *)actor + 0x7A);
    }
    *(f32 *)((u8 *)actor + 0x1F4) = speed;
    func_1505A184(angle, speed, x, &x, &z, &y);
    x += *(f32 *)((u8 *)actor + 0x164) + *(f32 *)((u8 *)actor + 0x16C);
    z += *(f32 *)((u8 *)actor + 0x168) + *(f32 *)((u8 *)actor + 0x170);
    if (*((u8 *)actor + 0xAD) == 0xA) {
        y = 0.0f;
    }
    if ((*(s32 *)actor != 1 || *(*(u8 **)((u8 *)actor + 0x31C) + 0x4F) == 0) &&
        *(f32 *)((u8 *)actor + 0x28) <= 0.0f && *((u8 *)actor + 0xAD) == 0 &&
        !(*(u16 *)((u8 *)actor + 0x22C) & 8)) {
        for (i = 0; i < 3; i++) {
            triangle.vertices[i].values[0] = *(s16 *)((u8 *)actor + 0x18C + i * 6);
            triangle.vertices[i].values[1] = *(s16 *)((u8 *)actor + 0x18E + i * 6);
            triangle.vertices[i].values[2] = *(s16 *)((u8 *)actor + 0x190 + i * 6);
        }
        func_15049350(triangle);
        if (trianglePlaneNormalY != 0.0f) {
            vertical = (-trianglePlaneNormalX * x - trianglePlaneNormalZ * z) / trianglePlaneNormalY;
            if (vertical > 4.0f || *(s32 *)actor != 1 ||
                *(*(u8 **)((u8 *)actor + 0x31C) + 0x4E) != 2) {
                length = sqrtf(x * x + z * z + vertical * vertical);
                if (length != 0.0f) {
                    scale = sqrtf(x * x + z * z);
                    x = x * scale / length;
                    y = vertical * scale / length;
                    z = z * scale / length;
                }
            }
        }
    }
    x *= actorFrameDelta;
    z *= actorFrameDelta;
    y *= actorFrameDelta;
    *(f32 *)((u8 *)actor + 0x14) += x;
    *(f32 *)((u8 *)actor + 0x1C) += z;
    *(f32 *)((u8 *)actor + 0x18) += y;
}
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern f32 D_800994B8;
extern f32 D_800994BC;

void func_1505A184(u16 heading, register f32 distance, f32 pitch, f32 *outX,
    f32 *outZ, f32 *outY) {
    f32 sine;
    f32 cosine;
    f32 height;
    register f32 angle;

    distance *= 0.5f;
    pitch *= D_800994B8;
    height = func_150AD78C(pitch) * -distance;
    *outY = height;
    distance = func_150AD780(pitch) * distance;
    angle = (f32)heading * D_800994BC;
    sine = func_150AD780(angle);
    cosine = -func_150AD78C(angle);
    *outX = sine * distance;
    *outZ = cosine * distance;
}

void func_1505A250(f32 targetX, f32 targetY, f32 speed, f32 *x, f32 *y) {
    f32 dx;
    f32 dy;
    f32 length;
    f32 stepX;
    f32 stepY;

    dx = targetX - *x;
    dy = targetY - *y;
    if ((dx != 0.0f) || (dy != 0.0f)) {
        length = sqrtf((dx * dx) + (dy * dy));
        speed *= actorFrameDelta;
        stepX = fabsf((dx / length) * speed);
        stepY = fabsf((dy / length) * speed);
        if (dx >= 0.0f) {
            *x += stepX;
            if (targetX < *x) {
                *x = targetX;
            }
        } else {
            *x -= stepX;
            if (*x < targetX) {
                *x = targetX;
            }
        }
        if (dy >= 0.0f) {
            *y += stepY;
            if (targetY < *y) {
                *y = targetY;
            }
        } else {
            *y -= stepY;
            if (*y < targetY) {
                *y = targetY;
            }
        }
    }
}
extern f32 D_800994C0;
extern f32 D_800994C4;
extern f32 D_800994C8;
extern f32 D_800994CC;
extern f32 D_800994D0;
extern u8 D_800CC27C;

void actorApproachXZVelocity(f32 targetSpeed, void *arg1, f32 accel, f32 decel, u8 arg4) {
    struct127 *actor = arg1;
    u8 flags;
    f32 dummy = decel; // FAKE: dead copy numbers decel before accel so accel gets $f20

    accel *= actorFrameDelta;
    decel *= actorFrameDelta;
    if ((D_800CC27C != 0) && (actor->heightAboveGround < 5.0f) && (actor->interaction_state != 0x1E)) {
        accel = 0.0f;
    }
    if (actor->interaction_state == 1) {
        if (actor->in_water != 0) {
            decel *= D_800994C0;
            accel = 2.0f;
        }
        if (actor->unkA8 != 0) {
            decel *= 0.25f;
        }
        flags = actor->unk81;
        if (flags != 0) {
            if (flags & 0x40) {
                if (flags & 0x20) {
                    decel = 0.0f;
                } else {
                    decel = D_800994C4;
                }
            } else {
                decel *= D_800994C8;
                if (arg4 >= 0x2E) {
                    accel *= 0.5f;
                }
                if (arg4 >= 0x5B) {
                    targetSpeed *= 0.5f;
                }
            }
        }
        if (actor->unkAE != 0) {
            decel *= D_800994CC;
        }
    }
    if (targetSpeed < 0.0f) {
        if (actor->xz_velocity > 0.0f) {
            decel += accel;
        } else {
            decel = accel;
        }
    } else if (actor->xz_velocity < 0.0f) {
        accel += decel;
    }
    if (targetSpeed < actor->xz_velocity) {
        actor->xz_velocity -= decel;
        if (actor->xz_velocity < targetSpeed) {
            actor->xz_velocity = targetSpeed;
        }
    } else {
        if ((targetSpeed - 1.0f) < actor->xz_velocity) {
            accel *= D_800994D0;
        }
        actor->xz_velocity += accel;
        if (targetSpeed < actor->xz_velocity) {
            actor->xz_velocity = targetSpeed;
        }
    }
}

extern f32 D_800994D4;

f32 padStickSpeed(void *pad) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 result;

    temp_fv1 = (f32) *(s8 *)((u8 *)pad + 2);
    temp_fa0 = (f32) *(s8 *)((u8 *)pad + 3);
    /* The result-to-clamp handoff keeps IDO's scale and clamp FP registers. */
    result = sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) * D_800994D4;
    temp_fv1 = result;
    if (temp_fv1 > 35.0f) {
        temp_fv1 = 35.0f;
    }
    return temp_fv1;
}
f32 func_150484A0(f32, f32);
extern f32 D_800994D8;

s32 yawFromXZDelta(f32 deltaX, f32 deltaZ, s32 unused) {
    return ((u16)(u32)(func_150484A0(-deltaX, deltaZ) * D_800994D8) + 0x4000) & 0xFFFF;
}
f32 actorDistanceXZ(void *actorA, void *actorB) {
    f32 dz;
    f32 dx;

    dx = *(f32 *)((u8 *)actorA + 0x14) - *(f32 *)((u8 *)actorB + 0x14);
    dz = *(f32 *)((u8 *)actorA + 0x1C) - *(f32 *)((u8 *)actorB + 0x1C);
    dx *= dx;
    dz *= dz;
    return sqrtf(dx + dz);
}
f32 actorDistance3D(void *actorA, void *actorB) {
    f32 dz;
    f32 dy;
    f32 dx;

    dx = *(f32 *)((u8 *)actorA + 0x14) - *(f32 *)((u8 *)actorB + 0x14);
    dz = *(f32 *)((u8 *)actorA + 0x1C) - *(f32 *)((u8 *)actorB + 0x1C);
    dy = *(f32 *)((u8 *)actorA + 0x18) - *(f32 *)((u8 *)actorB + 0x18);
    dx *= dx;
    dz *= dz;
    dy *= dy;
    return sqrtf(dx + dz + dy);
}
extern f32 D_800994DC;
extern f32 D_800994E0;
extern f32 D_800994E4;

void func_1505A770(void *actor) {
    f32 velocity;
    f32 decrement;
    s32 count;
    s32 i;

    if ((*(f32 *)((u8 *)actor + 0x28) != 0.0f) ||
        (velocity = *(f32 *)((u8 *)actor + 0x20), velocity > 0.0f)) {
        decrement = *(f32 *)((u8 *)actor + 0x24) * 0.1f;
        count = (s32)(actorFrameDelta / 0.1f);
        for (i = 0; i < count; i++) {
            *(f32 *)((u8 *)actor + 0x20) -= decrement;
            *(f32 *)((u8 *)actor + 0x18) +=
                *(f32 *)((u8 *)actor + 0x20) * 0.05f;
        }
        if (*(f32 *)((u8 *)actor + 0x20) < -500.0f) {
            *(f32 *)((u8 *)actor + 0x20) = -500.0f;
        }
    } else {
        *(f32 *)((u8 *)actor + 0x20) = velocity -
            (*(f32 *)((u8 *)actor + 0x24) * actorFrameDelta);
        velocity = *(f32 *)((u8 *)actor + 0x20); *(f32 *)((u8 *)actor + 0x18) += velocity * actorFrameDelta * 0.5f;
        if (velocity < -500.0f) {
            *(f32 *)((u8 *)actor + 0x20) = -500.0f;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505A9AC.s")
void func_1506E5FC(void);
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_8009950C;
extern f32 D_80099510;
extern f32 D_80099514;
extern void *levelSettings;
extern s32 commandArg;

void actorResolveGroundContact(u8 *actor, f32 groundHeight) {
    f32 previousSpeed;
    f32 height;
    f32 factor;
    f32 speed;
    s32 count;
    s32 remaining;
    s32 step;
    s32 sound;
    u8 *owner;

    previousSpeed = *(f32 *)(actor + 0x28);
    if (!(*(s32 *)(actor + 0xF8) & 0x8000)) {
        if (actor[0x252] != 0 && (f32)(actor[0x253] * 8) < *(f32 *)(actor + 0x1CC) - *(f32 *)(actor + 0x18) &&
            actor[0x104] == 0) {
            count = actor[0x252];
            actor[0x104] = 0xFE;
            actor[0x105] = 0;
            actor[0x106] = actorFindAnimationIndex(count, actor);
            *(s16 *)(actor + 0x84) = 0xFF;
            func_1505E874(currentActorIndex, actor);
            *(f32 *)(actor + 0x18) = *(f32 *)(actor + 0x30);
        }
        height = *(f32 *)(actor + 0x18);
        *(f32 *)(actor + 0x28) = height - groundHeight;
        if (height <= groundHeight) {
            *(s32 *)(actor + 0xF4) |= 0x8000;
            step = ((u8 *)levelSettings)[0x13];
            if (step != 0 && previousSpeed != 0.0f) {
                func_15174690(currentActorIndex, 0, 0x1000 / step, 0, 0x199, 4, 0xAA, 0xFF, 0);
            }
            *(f32 *)(actor + 0x18) = groundHeight;
            *(f32 *)(actor + 0x28) = 0.0f;
            if (actor[0x104] != 0 || !(*(s32 *)(actor + 0xF8) & 0x10000)) {
                if (*(s32 *)actor == 1) {
                    if (*(f32 *)(actor + 0x20) < -6.0f) {
                        *(f32 *)(actor + 0x20) = -6.0f;
                    }
                } else {
                    if (*(f32 *)(actor + 0x1CC) - *(f32 *)(actor + 0x18) > 450.0f) {
                        remaining = actor[0x1CA];
                        if (remaining > 0) {
                            owner = *(u8 **)(actor + 0x144);
                            if (owner != NULL && !(owner[0xE] & 0x80)) {
                                actor[0x1CA] = remaining - 1;
                            }
                        }
                    }
                    *(f32 *)(actor + 0x1CC) = groundHeight;
                    if (actor[0x104] == 0 && (speed = *(f32 *)(actor + 0x24)) > 0.5f) {
                        if ((*(s32 *)(actor + 0xF8) & 0x800) && previousSpeed != 0.0f &&
                            *(f32 *)(actor + 0x20) < -4.0f * speed * actorFrameDelta) {
                            sound = *(s32 *)(actor + 0x2CC);
                            factor = (f32)(s8)actor[0x2CB] * D_8009950C;
                            *(f32 *)(actor + 0x20) = (0.0f - *(f32 *)(actor + 0x20)) * factor;
                            if (sound != 0 && *(f32 *)(actor + 0x20) > 5.0f) {
                                commandArg = sound;
                                func_1506E5FC();
                            }
                        } else if (*(s32 *)actor != 7) {
                            *(f32 *)(actor + 0x20) = -4.0f * actorFrameDelta;
                        }
                    } else {
                        if (*(s32 *)(actor + 0xF4) & 0x80) {
                            *(f32 *)(actor + 0x20) = -4.0f;
                        } else if (previousSpeed == 0.0f ||
                                   -1.5f * *(f32 *)(actor + 0x24) * actorFrameDelta < *(f32 *)(actor + 0x20)) {
                            *(f32 *)(actor + 0x20) = 0.0f;
                        } else {
                            factor = (f32)(s8)actor[0x2CB] * D_80099510;
                            *(f32 *)(actor + 0x20) = (0.0f - *(f32 *)(actor + 0x20)) * factor;
                        }
                        *(f32 *)(actor + 0x3C) *= D_80099514;
                    }
                }
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505B9C4.s")
typedef struct {
    u8 pad_0[0x14];
    f32 field_14;
    u8 pad_18[4];
    f32 field_1C;
    u8 pad_20[0x5A];
    u16 field_7A;
} Game83300Position;


s32 actorFacingAngleDifference(Game83300Position *target, Game83300Position *viewer) {
    s16 delta;
    s32 result;

    delta = yawFromXZDelta(target->field_14 - viewer->field_14,
                           viewer->field_1C - target->field_1C, 0);
    delta = delta - viewer->field_7A;
    result = delta;
    if (delta < 0) {
        delta = (s16)-delta;
        result = delta;
    }
    return result;
}
extern s32 D_8009A9F8;

void *func_1505C1A4(void *actor) {
    void *result;
    void **header;
    u8 index;

    index = *(u8 *)((u8 *)actor + 4);
    if ((index != 0xFF) && (modelDataTable[index] != 0)) {
        header = (void **)((u8 *)modelDataTable[index] - 0xC);
        result = *header;
    } else {
        result = &D_8009A9F8;
    }
    return result;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505C1E4.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505C7D8.s")
s32 func_1505C1E4(s32 *, void *, void *, s32, s32, s32, s32);
void func_1505B9C4(s32 *, void *, void *, void *, s32, s32, s32);
extern u8 D_800C35EA;
extern s32 D_800D121C;
extern u16 D_800D1292;
extern u16 D_800D1296;
extern s8 D_800D1340;
extern void *currentActor;

s32 func_1505D024(void *actor, s32 flags, u16 angle, s32 sourceSlot) {
    s32 index;
    s32 result;
    s32 mask;
    void *record;

    record = &D_8009A9F8;
    if (D_800C35EA == 1) {
        return 0;
    }
    if (flags & 0x20000) {
        if (((u8 *)actor)[0x125]) {
            return 0;
        }
    }
    if (flags & 0x40000) {
        if (((u8 *)actor)[0x104]) {
            return 0;
        }
    }
    if (!(flags & 0x100000)) {
        if (!((u8 *)actor)[0x1CA]) {
            return 0;
        }
    }
    if (sourceSlot == -1) {
        D_800D1340 = 0;
    } else {
        D_800D1340 = sourceSlot + 1;
    }
    D_800D1292 = angle;
    D_800D1296 = angle;
    if (flags & 0x10000) {
        record = func_1505C1A4(currentActor);
    }
    index = ((u8 *)actor - actors) / 812;
    mask = 1 << index;
    result = mask;
    if (flags & 0x80000) {
        result = func_1505C1E4(&D_800D121C, actor, record, flags & 0xFF, index + 1, 0, 7);
    } else {
        func_1505B9C4(&D_800D121C, actor, record, record, flags & 0xFF, index + 1, 7);
    }
    return result;
}
void actorResetSlot(u32);
extern f32 D_800D1230;
extern f32 D_800D1234;
extern f32 D_800D1238;
extern s8 D_800D12EC;
extern f32 D_800D1330;
extern s8 D_800D1359;
extern f32 D_800D1368;
extern f32 D_800D136C;
extern s32 D_800D1510;

void func_1505D1C4(f32 x, f32 y, f32 z, s32 arg3, s32 sourceSlot, u16 angle, s32 arg6, s32 arg7) {
    s32 *obj = &D_800D121C;
    s32 saved_state;

    saved_state = currentActorIndex;
    actorResetSlot((u32)obj);
    D_800D1230 = x;
    D_800D1234 = y;
    D_800D1238 = z;
    D_800D1340 = sourceSlot + 1;
    D_800D1359 = arg6;
    D_800D1292 = angle;
    currentActorIndex = 0x19;
    D_800D1510 = arg7;
    D_800D1330 = 100.0f;
    D_800D12EC = (arg3 & 0xFF) + 1;
    D_800D1368 = 0.5f;
    D_800D136C = 0.5f;
    func_1505C7D8(obj, 0x19);
    currentActorIndex = saved_state;
}
extern u8 actorLaunchProfiles[];

void actorApplyLaunchProfile(void *actor, u8 index) {
    void *entry;

    entry = (u8 *)actorLaunchProfiles + (index * 0x28);
    *(f32 *)((u8 *)actor + 0x20) = *(f32 *)((u8 *)entry + 0x18);
    *(f32 *)((u8 *)actor + 0x3C) = *(f32 *)((u8 *)entry + 0x14);
    *(f32 *)((u8 *)actor + 0x24) = *(f32 *)((u8 *)entry + 0x1C);
    *(u8 *)((u8 *)actor + 0x104) = 0xFE;
    *(u8 *)((u8 *)actor + 0x105) = 0;
    *(u8 *)((u8 *)actor + 0x106) = actorFindAnimationIndex((*(u8 *)((u8 *)actor + 0x10E) & 0x7F), actor);
    *(u8 *)((u8 *)actor + 0x10E) = 0xFF;
    func_1505E874(currentActorIndex, actor);
}
extern f32 D_80099520;

f32 rotateOffsetByHeading(f32 heading, f32 arg1, f32 arg2, f32 scale, f32 *outZ) {
    struct {
        f32 output;
        f32 cosine;
        f32 sine;
    } rotation;
    f32 angle;

    if (scale != 1.0f) {
        arg1 *= scale;
        arg2 *= scale;
    }
    angle = (heading - 90.0f) * D_80099520;
    rotation.sine = func_150AD780(angle);
    rotation.cosine = func_150AD78C(angle);
    rotation.output = (-arg1 * rotation.cosine) + (arg2 * rotation.sine);
    *outZ = rotation.output;
    return (arg1 * rotation.sine) + (arg2 * rotation.cosine);
}
extern f32 D_80099524;
extern f32 D_80099528;
extern f32 D_8009952C;
extern s8 D_800CC26C;
extern s8 pickUpCandidateTag;

void actorResolveOverlap(void *actor, void *other, f32 dx, f32 dy, f32 dz, f32 distSq, f32 range, s32 slot) {
    f32 scale;
    f32 dist;
    f32 inv;
    u8 rankA;
    u8 rankB;

    scale = D_80099524;
    rankA = 0;
    rankB = 0;
    if (distSq < 1.0f) {
        distSq = D_80099528;
    }
    if ((dx == 0.0f) && (dz == 0.0f)) {
        dx = 1.0f;
    }
    contactSlotMask |= 1 << slot;
    if (*(s32 *)((u8 *)other + 0xF8) & 0x10) {
        D_800CC26C = slot;
        scale = D_8009952C;
        if ((*(u8 *)((u8 *)other + 4) == 0x61) && (*(s32 *)actor == 1)) {
            return;
        }
    }
    if (*(s32 *)((u8 *)actor + 0xF8) & 1) {
        rankA = 1;
    }
    if (*(s32 *)((u8 *)actor + 0xF8) & 0x200) {
        rankA |= 2;
    }
    if (*(s32 *)((u8 *)other + 0xF8) & 1) {
        rankB = 1;
    }
    if (*(s32 *)((u8 *)other + 0xF8) & 0x200) {
        rankB |= 2;
    }
    if (rankB < rankA) {
        return;
    }
    if ((*(s32 *)((u8 *)other + 0xF8) & 0x400) && (*(f32 *)((u8 *)other + 0x28) == 0.0f)) {
        pickUpCandidateTag = slot + 0x64;
    }
    dist = sqrtf(distSq);
    inv = 1.0f / dist;
    dx *= inv;
    dy *= inv;
    dz *= inv;
    range -= dist;
    range *= scale;
    *(f32 *)((u8 *)actor + 0x14) += range * dx;
    *(f32 *)((u8 *)actor + 0x1C) += range * dz;
    *(f32 *)((u8 *)actor + 0x18) += range * dy;
}
void actorResolveOffsetSphereOverlap(void *actor, void *other, f32 x, f32 y, f32 z, f32 arg5, f32 radius, s32 slot, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12) {
    f32 offset;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 range;

    offset = rotateOffsetByHeading(*(f32 *)((u8 *)other + 0x40), arg11, arg12, *(f32 *)((u8 *)other + 0x14C), &arg12);
    arg8 *= *(f32 *)((u8 *)other + 0x14C);
    scale = *(f32 *)((u8 *)other + 0x150);
    arg9 *= scale;
    dx = x - (*(f32 *)((u8 *)other + 0x14) + offset);
    dz = z - (*(f32 *)((u8 *)other + 0x1C) + arg12);
    dy = y - (*(f32 *)((u8 *)other + 0x18) + (arg10 * scale));
    dy *= (arg5 + (arg8 / arg9)) * 0.5f;
    dist = (dx * dx) + (dy * dy) + (dz * dz);
    range = radius + arg8;
    if (dist < (range * range)) {
        actorResolveOverlap(actor, other, dx, dy, dz, dist, range, slot);
    }
}
typedef struct Game83300ContactActor {
    s32 state;
    u8 kind;
    u8 pad05[0xF];
    f32 x, y, z;
    u8 pad20[0x45];
    u8 owner;
    u8 pad66[0x7E];
    s16 radius;
    u8 padE6[2];
    s16 height;
    u8 padEA[2];
    f32 scale;
    u8 padF0[8];
    s32 flags;
    u8 padFC[0x2B];
    u8 mode, team;
    u8 pad129[0x14];
    u8 cooldown;
    u8 pad13E[0x113];
    u8 subtype;
    u8 pad252[0xA8];
    u8 enabled;
    u8 pad2FB[0x21];
    u8 *detail;
    u8 pad320[0xC];
} Game83300ContactActor;

extern f32 D_80099530;
extern u8 D_800CC5EC[];
void actorResolveOffsetSphereOverlap(void *, void *, f32, f32, f32, f32, f32, s32,
                   f32, f32, f32, f32, f32);

void actorCollideWithActors(u8 *arg0, s32 slot) {
    f32 dx, dz;
    f32 radius;
    f32 scale;
    f32 x, y, z;
    f32 distance;
    f32 otherRadius;
    f32 combinedRadius;
    f32 dy;
    Game83300ContactActor *other;
    s32 flags;
    s32 otherFlags;
    s32 index;
    s32 count;
    u8 *initialDetail;
    u8 *detail;
    Game83300ContactActor *self;

    self = (Game83300ContactActor *)arg0;
    contactSlotMask = 0;
    D_800CC26C = 0;
    pickUpCandidateTag = 0;
    count = 25;
    if (self->state == 1) {
        initialDetail = *(u8 **)(D_800CC5EC + slot * 0x32C);
        if (initialDetail[0x4E] != 0 || initialDetail[0x27] != 0) {
            return;
        }
    }
    if (self->cooldown >= 100 || self->radius == 0 || self->owner != 0) {
        return;
    }
    flags = self->flags;
    if ((flags & 0x01000000) || (flags & 0x4000)) {
        return;
    }
    radius = (f32)self->radius;
    scale = self->scale;
    x = self->x;
    y = self->y + self->height;
    z = self->z;
    if (flags & 0x02000000) {
        count = 1;
    }
    index = 0;
    if (count <= 0) {
        return;
    }
    other = (Game83300ContactActor *)&actors;
    do {
        if (other->state != 0 && other->radius >= 2) {
            otherFlags = other->flags;
            if ((!(otherFlags & 0x02000000) || self->mode != 0xFF) && !(otherFlags & 0x01000000) &&
                index != slot && slot + 1 != other->owner && other->cooldown < 100 && other->enabled != 0) {
                otherRadius = (f32)other->radius;
                combinedRadius = radius + otherRadius;
                dx = x - other->x;
                dz = z - other->z;
                dy = y - (other->y + other->height);
                dy *= (scale + other->scale) * 0.5f;
                if (multiplayerActive != 0 && dx * dx + dy * dy + dz * dz < D_80099530 &&
                    self->state == 1 && other->state == 1 && self->team != other->team) {
                    detail = self->detail;
                    if (detail[0x78] == 0 && other->detail[0x78] != 0) {
                        detail[0x4A] = 0x14;
                    }
                }
                distance = dx * dx + dy * dy + dz * dz;
                if (distance < combinedRadius * combinedRadius) {
                    actorResolveOverlap(self, other, dx, dy, dz, distance, combinedRadius, index);
                }
                if (other->kind == 0x34) {
                    if (other->subtype == 2) {
                        actorResolveOffsetSphereOverlap(self, other, x, y, z, scale, radius, index,
                                       120.0f, 250.0f, 120.0f, -130.0f, 0.0f);
                    } else {
                        actorResolveOffsetSphereOverlap(self, other, x, y, z, scale, radius, index,
                                       130.0f, 140.0f, 250.0f, -50.0f, 0.0f);
                    }
                }
            }
        }
        index++;
        other++;
    } while (index != count);
}

typedef struct {
    s32 state;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x5A];
    u16 heading;
    u8 pad7C[0x7C];
    s32 flags;
    u8 padFC[8];
    u8 priority;
    u8 pad105[0xC5];
    u8 active;
    u8 pad1CB[0x12F];
    u8 enabled;
    u8 pad2FB[0x31];
} Game83300AimActor;

extern f32 D_80099534;
extern f32 D_80099538;
f32 actorMeasureToSlot(void *, u8, s16 *, f32 *, f32 *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                   f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 func_1505DADC(self, angleOut, pitch, excluded, range)
Game83300AimActor *self;
u16 *angleOut;
u8 pitch;
u8 excluded;
u8 range;
{
    u8 priority;
    u8 result;
    u16 angle;
    f32 x;
    f32 y;
    f32 z;
    f32 horizontalSquared;
    f32 vertical;
    f32 distance;
    s32 hit;
    s16 vertices[9];
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 hitDistance;
    f32 bestDistance;
    u8 index;
    Game83300AimActor *other;

    bestDistance = D_80099534;
    priority = 0;
    result = 0xFF;
    if (excluded == 0xFE) {
        bestDistance = D_80099538;
    }
    for (index = 0; index < 0x19; index++) {
        if (index) {}  // FAKE: deadsweep dead statement (steers uopt: two extra loop blocks put priority above the actors/812 constants and the excluded cvt above result)
        other = (Game83300AimActor *)&actors + index;
        if ((other->state != 0) && (other->active != 0) &&
            index != ((self - (Game83300AimActor *)&actors) & 0xFF) &&
            (other->flags & 0x40) && (index != excluded) &&
            (other->enabled != 0)) {
            distance = actorMeasureToSlot(self, index, (s16 *)&angle,
                                      &horizontalSquared, &vertical, 0);
            if ((distance < bestDistance) || ((other->priority == 0) && (priority != 0))) {
                if ((((s32)((u16)angle - self->heading) >> 8) +
                     range & 0xFF) < range * 2) {
                    if (((((yawFromXZDelta(sqrtf(horizontalSquared), -vertical, 0) >> 8) &
                           0xFF) - pitch + 0x10) & 0xFF) < 0x20) {
                        y = self->y;
                        z = self->z;
                        x = self->x;
                        if ((func_150AC9C0(x, y + 80.0f, z, other->x - x,
                                             other->y - y, other->z - z, &hit,
                                             vertices, &hitX, &hitY, &hitZ, &hitDistance,
                                             0, 0, 0.0f) == 0) ||
                            (hitDistance *= hitDistance, !(hitDistance < distance))) {
                            priority = other->priority;
                            result = index;
                            bestDistance = distance;
                            *angleOut = angle;
                        }
                    }
                }
            }
        }
    }
    return result;
}
extern s32 maxPlayerIndex;


s8 findPlayerInFrontArc(void *actor, s32 unused, u16 arcWidth, f32 arg3) {
    s16 i;
    s16 angle;
    f32 horizontal;
    f32 vertical;
    f32 range;

    for (i = 0; i <= maxPlayerIndex; i = (u8)(i + 1)) {
        if (*(s32 *)((u8 *)&actors + i * 0x32C) == 0) {
            continue;
        }
        range = *(f32 *)((u8 *)actor + 0x3C) * arg3 * 0.5f;
        if (actorMeasureToSlot(actor, i, &angle, &horizontal, &vertical, 0) < range * range
            && ((*(u16 *)((u8 *)actor + 0x76) - (u16)angle + arcWidth / 2) & 0xFFFF) < arcWidth) {
            return i;
        }
    }
    return -1;
}


f32 actorMeasureToSlot(void *actor, u8 slot, s16 *angleOut, f32 *horizontalSqOut, f32 *verticalOut, s32 unused) {
    u8 *target;
    f32 x;
    f32 y;
    f32 z;

    target = (u8 *)&actors + slot * 0x32C;
    x = *(f32 *)(target + 0x14) - *(f32 *)((u8 *)actor + 0x14);
    y = *(f32 *)((u8 *)actor + 0x18) - *(f32 *)(target + 0x18);
    z = *(f32 *)((u8 *)actor + 0x1C) - *(f32 *)(target + 0x1C);
    *verticalOut = y;
    *angleOut = yawFromXZDelta(x, z, 0);
    x *= x;
    y *= y;
    z *= z;
    *horizontalSqOut = x + z;
    return x + y + z;
}

void func_100226F0(void *, s32);
extern u16 modelMatrixCounts[];

void actorResetAnimationState(Game83300Actor *actor) {
    s32 modelIndex;
    Game83300Inner *inner;
    u16 *temp_v1;

    inner = actor->field_2D0;
    *(u16 *)&actor->field_84 = 0xFFFF;
    if (inner != 0) {
        modelIndex = actor->modelIndex;
        inner->field_28 = 0;
        func_100226F0((u8 *)inner + 0x40, 0x3A0);
        temp_v1 = &modelMatrixCounts[modelIndex];
        inner->field_41 = *temp_v1 + 1;
        inner->field_211 = (u8)(*temp_v1 + 1);
        inner->field_30 = 0;
        inner->field_34 = 0;
    }
}
/* Call context: func_10023A10: unique active project prototype */
void func_10023A10(void *, void *, s32);

void animationStateSavePrevious(u8 *arg0) {
    *(u16 *)((u8 *)arg0 + 6) = (u16) *(u16 *)((u8 *)arg0 + 4);
    *(f32 *)((u8 *)arg0 + 0xC) = (f32) *(f32 *)((u8 *)arg0 + 8);
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) *(f32 *)((u8 *)arg0 + 0x10);
    *(f32 *)((u8 *)arg0 + 0x24) = (f32) *(f32 *)((u8 *)arg0 + 0x20);
    *(f32 *)((u8 *)arg0 + 0x1C) = (f32) *(f32 *)((u8 *)arg0 + 0x18);
    *(s8 *)((u8 *)arg0 + 0x39) = (s8) *(s8 *)((u8 *)arg0 + 0x38);
    *(s32 *)((u8 *)arg0 + 0x2C) = (s32) *(s32 *)((u8 *)arg0 + 0x28);
    func_10023A10(arg0 + 0x40, arg0 + 0x210, 0x1D0);
}
s32 func_1502AF04(u8 *, s32, s32, s32);
s32 func_1502B110(u8 *, s32, s32, u32, ...);
void func_1000480C(s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
void func_150627D4(void *);
extern s32 D_8008630C[];
extern u16 D_800993F8[];
extern f32 D_8009953C;

void func_1505E0C4(Game83300Actor *actor, u16 *arg1, u8 *arg2, s32 unused, s32 arg4, s32 animationId, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, s32 arg11) {
    s32 index;
    s32 flag;
    s32 sp8C;
    s32 t1;
    s32 sp84;
    s32 sp80;
    s32 *v0;
    s16 cur;
    s32 mask;
    u8 sp48[0x2C];

    flag = 0;
    if (arg4 != 0) {
        flag = 1;
        arg8 = 0.0f;
    } else if (animationId != (*(u16 *)(arg2 + 4) & 0xFFFF7FFF)) {
        flag = 1;
    } else if (actor != NULL && (animationId != *(u16 *)((u8 *)actor + 0x84) || *(u16 *)((u8 *)actor + 0x84) == 0xFFFF || *((u8 *)actor + 0x103) != 0)) {
        flag = 1;
    }
    if (flag != 0) {
        if (actor != NULL) {
            index = ((s32)actor - (s32)&actors) / 812;
            t1 = 2;
            arg6 = *((u8 *)actor + 6);
        } else {
            t1 = 10;
        }
        if (arg1 != NULL) {
            sp8C = arg1[0];
        } else {
            sp8C = animationId * 2;
        }
        if (actor != NULL) {
            *(u16 *)((u8 *)actor + 0x84) = animationId;
            *(f32 *)((u8 *)actor + 0x4C) = arg7;
            *(s32 *)((u8 *)actor + 0x1C4) = *(s32 *)(arg1 + 2);
            *(s8 *)((u8 *)actor + 0x138) = 0;
            *((u8 *)actor + 0x103) = 0;
            *(f32 *)((u8 *)actor + 0xB4) = 0.0f;
            if (index < playerActorCount) {
                u8 *p = (u8 *)&actors + index * 0x32C;
                *(s8 *)(*(u8 **)(p + 0x31C) + 0x58) = 0;
                *(s16 *)(*(u8 **)(p + 0x31C) + 0x5A) = 0;
                *(s8 *)(*(u8 **)(p + 0x31C) + 0x59) = 0;
            }
        }
        if (*(s32 *)(arg2 + 0x28) != 0) {
            cur = *(s16 *)(arg2 + 0x3C);
            if (arg8 >= 1.0f) {
                *(s16 *)(arg2 + 0x3A) = 500 / (s16)arg8;
                if (*(s16 *)(arg2 + 0x3C) > 0 && animationId == (*(u16 *)(arg2 + 6) & 0xFFFF7FFF)) {
                    *(s16 *)(arg2 + 0x3C) = 0x3FF - *(s16 *)(arg2 + 0x3C);
                    cur = 0;
                } else if (cur < 600) {
                    *(s16 *)(arg2 + 0x3C) = 0x3FF;
                }
            } else {
                *(s16 *)(arg2 + 0x3C) = 0;
            }
            if (cur < 600) {
                *(u16 *)(arg2 + 6) = *(u16 *)(arg2 + 4);
                *(f32 *)(arg2 + 0xC) = *(f32 *)(arg2 + 8);
                *(f32 *)(arg2 + 0x14) = *(f32 *)(arg2 + 0x10);
                *(f32 *)(arg2 + 0x24) = *(f32 *)(arg2 + 0x20);
                *(f32 *)(arg2 + 0x1C) = *(f32 *)(arg2 + 0x18);
                *(s8 *)(arg2 + 0x39) = *(s8 *)(arg2 + 0x38);
                *(s32 *)(arg2 + 0x2C) = *(s32 *)(arg2 + 0x28);
                func_10023A10(arg2 + 0x40, arg2 + 0x210, 0x1D0);
            }
        }
        *(u16 *)(arg2 + 4) = animationId;
        if (arg11 != 0) {
            *(u16 *)(arg2 + 4) |= 0x8000;
        }
        *(f32 *)(arg2 + 8) = arg9;
        *(f32 *)(arg2 + 0x10) = arg7;
        *(f32 *)(arg2 + 0x20) = arg10;
        if (arg1 != NULL) {
            *(s32 *)arg2 = D_8008630C[arg1[1]];
        } else {
            *(s32 *)arg2 = 0;
        }
        if (actor != NULL && *(u8 **)((u8 *)actor + 0x58) != NULL) {
            v0 = (s32 *)func_1502AF04(*(u8 **)((u8 *)actor + 0x58), (s32)sp48, sp8C, 2);
        } else {
            v0 = (s32 *)func_1502B110(NULL, 2, (s32)sp48, 3, t1, arg6, sp8C);
        }
        if (v0 != NULL) {
            sp84 = v0[1];
            sp80 = v0[0];
            *(s32 *)(arg2 + 0x28) = v0[2];
        }
        {
            s32 size = (sp84 + 0xF) & ~0xF;
            if (sp84 == 0) {
                actorResetAnimationState(actor);
                return;
            }
            if (size < 200) {
                func_1000480C(sp80, (s32)(arg2 + 0x40), size);
            } else {
                func_10004514(sp80, (s32)(arg2 + 0x40), size, 1);
            }
        }
        *(f32 *)(arg2 + 0x18) = (u32)arg2[0x43];
        if (arg2[0x43] == 0xFF && actor != NULL) {
            switch (*((u8 *)actor + 4)) {
            case 0x92:
                *(f32 *)(arg2 + 0x18) = (u32)D_800993F8[*(u16 *)((u8 *)actor + 0x84)];
                break;
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *(f32 *)(arg2 + 0x18) = D_8009953C;
                break;
            }
        }
        mask = 0x303;
        if (actor != NULL) {
            *((u8 *)actor + 0x24E) = 0;
            *((u8 *)actor + 0x1FC) |= 2;
            *((u8 *)actor + 0x1FC) &= ~1;
            if (*((u8 *)actor + 0x104) == 0) {
                mask = 0x30B;
            }
            *(s32 *)((u8 *)actor + 0xF4) &= ~mask;
            if (*(s32 *)((u8 *)actor + 0xF4) & 0x20) {
                *(s32 *)((u8 *)actor + 0xF4) |= 2;
                *(s32 *)((u8 *)actor + 0xF4) &= ~0x20;
            }
            if (arg2[0x47] & 0x20) {
                *((u8 *)actor + 0x1FD) = arg2[0x4B];
            } else {
                *((u8 *)actor + 0x1FD) = 0;
            }
        }
        if (arg2[0x45] == 0) {
            *(s32 *)(arg2 + 0x28) = 1;
        }
    } else {
        if (actor != NULL) {
            *(f32 *)((u8 *)actor + 0x4C) = arg7;
        }
        *(f32 *)(arg2 + 0x10) = arg7;
        if (arg11 != 0) {
            *(u16 *)(arg2 + 4) |= 0x8000;
        } else {
            *(u16 *)(arg2 + 4) &= 0xFFFF7FFF;
        }
        if (D_800C35EA == 1 && (*(u16 *)(arg2 + 4) & 0x8000)) {
            *(f32 *)(arg2 + 8) = arg9;
        }
    }
    if (actor != NULL && flag != 0) {
        func_150627D4(actor);
    }
}
s32 cutsceneActorHasTrack(void *);
extern u8 cutsceneTrackedActorsOnly;
extern u8 cutsceneRunsNormalActorUpdate;
extern u16 modelAnimationCounts[];

void actorStartAnimation(Game83300Actor *arg0, u16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    u16 *entry;
    s32 model;
    s32 count;
    Game83300Inner *inner;

    model = arg0->modelIndex;
    if (cutsceneTrackedActorsOnly != 0) {
        if (cutsceneRunsNormalActorUpdate == 0) {
            return;
        }
        if (cutsceneActorHasTrack(arg0) != 0) {
            return;
        }
    }
    if (arg0->modelIndex == 0xFF) {
        return;
    }
    count = modelAnimationCounts[arg0->modelIndex];
    if (count == 0) {
        return;
    }
    inner = arg0->field_2D0;
    if (inner == NULL || count == 0 || arg1 >= count) {
        return;
    }
    if (modelDataTable[model] == NULL) {
        actorResetAnimationState(arg0);
        return;
    }
    if (arg1 >= modelAnimationCounts[model]) {
        return;
    }
    entry = modelDataTable[model];
    if (*entry == 999) {
        return;
    }
    entry = ((u16 (*)[4])entry)[arg1];
    if (*entry == 999) {
        return;
    }
    if (*entry >= 30000) {
        actorResetAnimationState(arg0);
        return;
    }
    if (*((u8 *)arg0 + 0x2FF) == 0) {
        arg3 = 0.0f;
    }
    func_1505E0C4(arg0, entry, (u8 *)inner, 0, 0, arg1, 0, arg2, arg3, arg4, arg5, arg6);
}
u32 actorFindAnimationIndex(s32 animationId, void *actor) {
    u32 count;
    u32 index;
    u8 *entries;
    u8 *entry;
    u8 modelIndex;
    void *modelData;

    modelIndex = *(u8 *)((u8 *)actor + 4);
    if (modelIndex == 0xFF) {
        return 0U;
    }
    modelData = modelDataTable[modelIndex];
    if (modelData == 0) {
        return 0U;
    }
    count = *(u32 *)((u8 *)modelData + -4);
    if (count == 0) {
        return 0U;
    }
    count /= 24U;
    entries = *(u8 **)((u8 *)modelData + -8);
    if (entries == 0) {
        return 0U;
    }
    index = 0;
    if (count != 0) {
        entry = entries;
        do {
            if (animationId == *entry) {
                return index;
            }
            index += 1;
            entry += 0x18;
        } while (index < count);
    }
    return 0U;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505E874.s")
void actorDestroy(u8 *, s32);

u8 *actorAllocateSlot(void) {
    s32 i;
    struct127 *tmp;

    for (i = 0, tmp = (struct127 *)&actors; i < 25 && tmp->interaction_state != 0; i++) {
        tmp++;
    }
    if (i == 25) {
        tmp = (struct127 *)&actors;
        for (i = 0; i < 25 && (tmp->interaction_state != 0x27 || tmp->matrices != NULL); i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            actorDestroy((u8 *)tmp, 0);
        }
    }
    if (i == 25) {
        tmp = (struct127 *)&actors;
        for (i = 0; i < 25 && tmp->interaction_state != 0x27; i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            actorDestroy((u8 *)tmp, 0);
        }
    }
    if (i == 25 && tmp->interaction_state != 0) {
        actorDestroy((u8 *)tmp, 0);
    }
    actorResetSlot((u32)tmp);
    return (u8 *)tmp;
}

struct127 *findActorByState(s32 interactionState, s32 *indexOut) {
    struct127 *tmp = (struct127 *)&actors;
    s32 i = 0;

    while (i < 25 && interactionState != tmp->interaction_state) {
        i++;
        tmp++;
    }
    *indexOut = i;
    return tmp;
}
extern u8 D_800CC40F;
extern s32 D_800CC5FC;

struct127 *findActorBySpawnIndex(s32 spawnIndex) {
    struct127 *tmp = (struct127 *)&actors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (spawnIndex == tmp->spawnIndex)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
extern u8 D_800CC3F7;

struct127 *findActorByPlayerIndex(s32 playerIndex) {
    struct127 *tmp = (struct127 *)&actors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (playerIndex == tmp->playerIndex)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
extern u8 D_800CC2D4;

struct127 *findActorById(s32 id) {
    struct127 *tmp = (struct127 *)&actors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (id == tmp->id)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
void actorResetOpacity(void *);

void actorResetSlot(u32 actorAddr) {
    s32 *p;
    f32 one;
    f32 initial;

    for (p = (s32 *)actorAddr; p < (s32 *)(actorAddr + 0x32C); p++) {
        *p = 0;
    }
    one = 1.0f;
    initial = -10000.0f;
    *(s8 *)((u8 *)actorAddr + 0x2FD) = 2;
    *(s16 *)((u8 *)actorAddr + 0x38) = -0x2710;
    *(f32 *)((u8 *)actorAddr + 0x14C) = one;
    *(f32 *)((u8 *)actorAddr + 0x150) = one;
    *(f32 *)((u8 *)actorAddr + 0x118) = initial;
    *(f32 *)((u8 *)actorAddr + 0x180) = initial;
    *(f32 *)((u8 *)actorAddr + 0x24) = 3.3f;
    *(u8 *)((u8 *)actorAddr + 0x1DC) = 0xFF;
    *(u8 *)((u8 *)actorAddr + 0x127) = 0xFF;
    *(u16 *)((u8 *)actorAddr + 0x84) = 0xFFFF;
    *(u8 *)((u8 *)actorAddr + 0x13F) = 0xFF;
    *(s32 *)((u8 *)actorAddr + 0x2C4) = (s32) (actorAddr + 4);
    *(s8 *)((u8 *)actorAddr + 0x2C8) = 1;
    *(s8 *)((u8 *)actorAddr + 0x2C9) = 1;
    *(u8 *)((u8 *)actorAddr + 4) = 0xFF;
    *(s8 *)((u8 *)actorAddr + 0x2CB) = 0x32;
    *(f32 *)((u8 *)actorAddr + 0x48) = one;
    *(s8 *)((u8 *)actorAddr + 0x6E) = (s8) ((randomU32() % 50U) + 0x32);
    actorResetOpacity((void *) actorAddr);
    *(u8 *)((u8 *)actorAddr + 0x1DD) = 0xFF;
    *(u8 *)((u8 *)actorAddr + 0x1DE) = 0xFF;
    *(u8 *)((u8 *)actorAddr + 0x1DF) = 0xFF;
    *(s16 *)((u8 *)actorAddr + 0x18C) = 0;
    *(s16 *)((u8 *)actorAddr + 0x18E) = 0;
    *(s16 *)((u8 *)actorAddr + 0x190) = 0;
    *(s16 *)((u8 *)actorAddr + 0x192) = 0;
    *(s16 *)((u8 *)actorAddr + 0x194) = 0;
    *(s16 *)((u8 *)actorAddr + 0x196) = 0xA;
    *(s16 *)((u8 *)actorAddr + 0x198) = 0xA;
    *(s16 *)((u8 *)actorAddr + 0x19A) = 0;
    *(s16 *)((u8 *)actorAddr + 0x19C) = 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_1505F298.s")
extern s32 frameTicks;
extern u16 *currentControllerPad;
extern u8 D_800CBFA8[];
s32 dialogueExists(s32);
s32 func_15065A5C(void *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150642AC(void *, s32, s32, s32, s32);

void func_1506045C(void *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 flag;
    s32 desired;
    s32 expired;
    s32 special;
    s32 result = 0;
    s32 saved;

    if (D_800C35EA != 1) {
        special = 0;
        flag = 0;
        expired = 0;
        if (*(u16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x72) != 0 && arg4 == 0) {
            if (frameTicks < *(u16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x72)) {
                *(u16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x72) -= frameTicks;
            } else {
                expired = 1;
                *(u16 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x72) = 0;
            }
        }
        desired = (*(u8 **)((u8 *)actor + 0x31C))[0x75];
        desired &= ~0x80;
        if ((*(u8 **)((u8 *)actor + 0x31C))[0x7C] != 0 && desired == 0) {
            desired = (*(u8 **)((u8 *)actor + 0x31C))[0x7C];
        }
        if (currentLevel != 0x29 && currentLevel != 0x2E &&
            (*(u8 **)((u8 *)actor + 0x31C))[0x78] == 0 && (*currentControllerPad & 0x20)) {
            if (dialogueExists(desired)) {
                desired = 0x1A;
            }
        }
        if ((*(u8 **)((u8 *)actor + 0x31C))[0x78] == 0x1A) {
            desired = 0x1A;
        }
        if ((*(u8 **)((u8 *)actor + 0x31C))[0x78] == 0x2A) {
            desired = 0x2A;
        }
        if (((u8 *)actor)[0x13C] != 0 || ((u8 *)actor)[0x137] != 0) {
            if (arg4 == 0) {
                desired = 0;
            } else {
                special = 1;
            }
        }
        if (((u8 *)actor)[0x65] != 0 && arg4 == 0) {
            switch (D_800CBFA8[((u8 *)actor)[0x65] * 0x32C]) {
            case 0x23:
            case 0x8A: desired = 0x1B; break;
            case 0xC: desired = 8; break;
            case 0x28: desired = 0; break;
            default: desired = 0xE; break;
            }
        }
        if ((*(u8 **)((u8 *)actor + 0x31C))[0x17] != 0) {
            desired = 0x3C;
        }
        if (arg4 == 0 && *(u8 *)(*(u8 **)((u8 *)actor + 0x31C) + 0x78) &&
            desired != ((*(u8 **)((u8 *)actor + 0x31C))[0x78] & ~0x80)) {
            saved = (*(u8 **)((u8 *)actor + 0x31C))[0x75];
            (*(u8 **)((u8 *)actor + 0x31C))[0x75] = (*(u8 **)((u8 *)actor + 0x31C))[0x78];
            func_1506045C(actor, arg1, arg2, arg3, 1);
            (*(u8 **)((u8 *)actor + 0x31C))[0x75] = saved;
            (*(u8 **)((u8 *)actor + 0x31C))[0x78] = 0;
        }
        if (((u8 *)actor)[0x104] != 0) {
            flag = 1;
            arg2 = 0;
            arg1 = 0;
        }
        if (desired != 0 && (*(u8 **)((u8 *)actor + 0x31C))[0x4E] == 0) {
            result = func_15065A5C(actor, arg1, arg2, arg3, arg4, desired, flag, expired, special);
        }
        if ((*(u8 **)((u8 *)actor + 0x31C))[0x7B] != 0 || (arg2 & 0x4000)) {
            func_150642AC(actor, arg2, arg3, special, result);
        }
    }
}
typedef struct {
    u8 pad0[0x14];
    f32 x_position;
    f32 y_position;
    f32 z_position;
    u8 pad20[0x6C];
    u16 unk8C;
    u16 unk8E;
    u8 pad90[0xAF];
    u8 spawnIndex;
    u8 pad140[0x44];
    u32 unk184;
    u8 pad188[0x190];
    void *field_318;
} Game83300DispatchState;

void func_1000F85C(u16, s32, s32);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
u16 func_10010E78(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
u16 func_10010BE8(u16, s32, s32, s32, s32, s32, s32);
s32 func_1001147C(u16);

void actorPlayTrackedSound(s32 arg0, Game83300DispatchState *actor, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 flags) {
    s32 channel;
    u32 handle;
    u16 *slot;

    handle = 0;
    slot = 0;
    if (flags & 8) {
        channel = 0;
    } else {
        channel = (actor->unk184 >> 3) & 0x30;
    }
    switch (flags & 3) {
    case 1:
        slot = &actor->unk8C;
        handle = actor->unk8C;
        break;
    case 2:
    case 3:
        slot = &actor->unk8E;
        handle = actor->unk8E;
        if ((flags & 3) == 2) {
            break;
        }
        if ((func_1001147C(handle) == arg0) & 0x7FFF) { // ORIG: target masks the compare result (sltiu then andi t4,t3,0x7fff at 0x15060834)
            if (flags & 4) {
                func_1000F91C(handle, (u16)(arg2 + channel * 50),
                              (s16)(actor->spawnIndex * 10 + arg3), channel & 0xFF, 0,
                              (s32)actor->x_position,
                              (s32)actor->y_position,
                              (s32)actor->z_position, arg4, arg5);
            } else {
                func_1000F85C(handle, 0x10, arg3);
                func_1000F85C(handle, 8, arg2 + channel * 50);
            }
            return;
        }
        arg0 |= 0x8000;
        break;
    }
    if (flags & 4) {
        handle = func_10010E78(handle, arg0, (u16)(arg2 + channel * 50),
                              (s16)arg3, channel, 0,
                              (s32)actor->x_position,
                              (s32)actor->y_position,
                              (s32)actor->z_position, arg4, arg5);
    } else {
        handle = func_10010BE8(handle, arg0, (u16)(arg2 + channel * 50),
                              0x40, arg3, channel, 1);
    }
    if (slot != 0) {
        *slot = handle;
    }
}

/* Call context: func_10010344: unique active project prototype */
s32 func_10010344(s32, s32, u32, s16, s32);
void func_10010630(u16, Game83300DispatchState *, s32, s32, s32);

void actorPlaySound(s32 arg0, Game83300DispatchState *actor) {
    if (actor->field_318 == 0) {
        func_10010344((u16)arg0, (s32)actor, 0x6D60U, 0x1F4, 0x9C4);
        return;
    }
    actorPlayTrackedSound(arg0, actor, 0x5DC0, 0, 0x1F4, 0x9C4, 1);
}

void func_15060A9C(s32 arg0, Game83300DispatchState *actor) {
    if (actor->field_318 == 0) {
        func_10010630((u16)arg0, actor, 0x5DC0, 0x1F4, 0x9C4);
        return;
    }
    actorPlayTrackedSound(arg0, actor, 0x5DC0, 0, 0x1F4, 0x9C4, 0);
}
void func_15060B04(s32 arg0, Game83300DispatchState *actor, s32 arg2) {
    if (actor->field_318 == 0) {
        func_10010630((u16)arg0, actor, arg2, 0x1F4, 0x9C4);
        return;
    }
    actorPlayTrackedSound(arg0, actor, (u16)arg2, 0, 0x1F4, 0x9C4, 0);
}
void func_10010154(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15060B70(u16 arg0, s32 arg1) {
    func_10010154(arg0, arg1, 0x6D60, 0x1F4, 0x9C4);
}
s32 actorAddHealth(void *actor, s32 amount) {
    s32 health;

    health = *(u8 *)((u8 *)actor + 0x1CA);
    if (health == 6) {
        return 0;
    }
    *(u8 *)((u8 *)actor + 0x1CA) = health + amount;
    if (*(u8 *)((u8 *)actor + 0x1CA) >= 7) {
        *(u8 *)((u8 *)actor + 0x1CA) = 6U;
    }
    return 1;
}
typedef struct Game83300Motion {
    u8 pad0[0x10];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    u8 pad1C[0x14];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 pad3C[4];
} Game83300Motion;

typedef struct Game83300MotionInfo {
    u8 pad0[0x14];
    s16 scale;
    u8 pad16[0x11];
    u8 motionIndex;
} Game83300MotionInfo;

typedef struct Game83300MotionOwner {
    u8 pad0[4];
    u8 index;
    u8 pad5[0xF];
    f32 fallbackX;
    f32 fallbackY;
    f32 fallbackZ;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x68];
    s16 resultX;
    s16 resultY;
    s16 resultZ;
    u8 pad1C2[0x12];
    Game83300Motion *motions;
} Game83300MotionOwner;

extern u8 matricesAreFixedPoint;
extern u8 *modelInfoTable[];

void func_15060BE0(struct127 *arg0) {
    f32 pad0;
    f32 pad1;
    f32 pad2;
    f32 pad3;
    f32 offsetZ;
    f32 length;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 targetLength;
    f32 offsetY;
    f32 factor;
    f32 offsetX;
    s32 hasMatrix;
    struct124 *modelInfo;
    u8 *matrix;

    hasMatrix = 0;
    if (arg0->id != 0xFF) {
        if ((arg0->matrices != 0) && (matricesAreFixedPoint == 0)) {
            modelInfo = (struct124 *)modelInfoTable[arg0->id];
            matrix = (u8 *)arg0->matrices;
            matrix += *(u8 *)((u8 *)modelInfo + 0x27) << 6;
            targetLength = (f32) *(s16 *)((u8 *)modelInfo + 0x14) * arg0->y_scale;
            if (targetLength) {
                dirX = *(f32 *)(matrix + 0x10);
                dirY = *(f32 *)(matrix + 0x14);
                dirZ = *(f32 *)(matrix + 0x18);
                length = sqrtf((dirX * dirX) + (dirY * dirY) + (dirZ * dirZ));
                factor = length;
                if (length) {
                    factor = targetLength / length;
                }
                offsetX = dirX * factor;
                offsetY = dirY * factor;
                offsetZ = dirZ * factor;
            } else {
                offsetY = (offsetZ = 0.0f);
                offsetX = offsetY;
            }
            hasMatrix = 1;
            *(s16 *)((u8 *)arg0 + 0x1BC) = (s16) (s32) (*(f32 *)(matrix + 0x30) + offsetX);
            *(s16 *)((u8 *)arg0 + 0x1BE) = (s16) (s32) (*(f32 *)(matrix + 0x34) + offsetY);
            *(s16 *)((u8 *)arg0 + 0x1C0) = (s16) (s32) (*(f32 *)(matrix + 0x38) + offsetZ);
        }
    }
    if (hasMatrix == 0) {
        *(s16 *)((u8 *)arg0 + 0x1BC) = (s16) (s32) arg0->x_position;
        *(s16 *)((u8 *)arg0 + 0x1BE) = (s16) (s32) arg0->y_position;
        *(s16 *)((u8 *)arg0 + 0x1C0) = (s16) (s32) arg0->z_position;
    }
}
typedef struct Game83300ActorLink {
    s32 active;
    u8 pad4[0x61];
    u8 owner_index;
    u8 pad66[0x2C6];
} Game83300ActorLink;

void actorReleaseLinkedActors(Game83300ActorLink *actor) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((((Game83300ActorLink *)&actors)[i].active != 0) &&
            ((actor - (Game83300ActorLink *)&actors) + 1 == ((Game83300ActorLink *)&actors)[i].owner_index)) {
            ((Game83300ActorLink *)&actors)[i].owner_index = 0;
        }
    }
}

typedef struct Game83300CleanupHeader {
    u16 flags;
    u8 released;
} Game83300CleanupHeader;
typedef struct Game83300CleanupChild {
    u8 pad0[0x11C];
    s32 allocation;
} Game83300CleanupChild;
typedef struct Game83300CleanupActor {
    u8 pad0[5], kind, pad6[0x139], slot, pad140[4];
    Game83300CleanupHeader *header;
    u8 pad148[0x90];
    s32 allocation1D8;
    u8 pad1DC[0x84];
    s32 allocations[4];
    u8 pad270[0x60];
    s32 allocation2D0;
    u8 *effect;
    u8 pad2D8[0x2C];
    s32 viewAllocations[4], allocation314;
    u8 pad318[4];
    Game83300CleanupChild *child;
    u8 pad320[4];
    s32 allocation324;
} Game83300CleanupActor;

s32 actorReleaseEffects(void *);
void effectBroadcastObject(void *, u8);
void func_15084558(void *);
void actorDestroyLinkedActors(s32, s32);
void func_1504AF10(void *, s32, s32);
void func_1503E260(s32);
void func_10004074(s32);
void func_100043B4(s32, s32);
void func_10010AA8(u8 *);
s32 func_150303E4(void *);
void func_15188AD0(s32);
extern u8 *descriptorActorSlots;

#define GAME83300_CLEANUP_ACTOR ((Game83300CleanupActor *)arg0)

void actorDestroy(u8 *arg0, s32 arg1) {
    Game83300CleanupHeader *header;
    u8 *entry;
    s32 slot;
    u8 *effect;

    actorReleaseEffects(arg0);
    effectBroadcastObject(arg0, 0);
    if (GAME83300_CLEANUP_ACTOR->kind != 2 && GAME83300_CLEANUP_ACTOR->kind != 3) {
        func_15084558(arg0);
        actorDestroyLinkedActors((s32)arg0, arg1);
    }
    if (arg1 == 1) {
        func_1504AF10(arg0, 1, 0);
        func_1503E260((arg0 - (u8 *)&actors) / 0x32C);
    }
    slot = GAME83300_CLEANUP_ACTOR->slot;
    if (slot != 0xFF) {
        if (arg1 != 2) {
            if (GAME83300_CLEANUP_ACTOR->header != 0) {
                header = GAME83300_CLEANUP_ACTOR->header;
                if (header->flags & 0x20) {
                    header->released = 1;
                    descriptorActorSlots[GAME83300_CLEANUP_ACTOR->slot] = 0;
                } else if (header->flags & 1) {
                    descriptorActorSlots[slot] = 0;
                } else {
                    header->released = 1;
                    {
                        u8 *slotEntry = GAME83300_CLEANUP_ACTOR->slot + descriptorActorSlots;
                        *slotEntry &= 0x80;
                    }
                }
            } else {
                entry = slot + descriptorActorSlots;
                *entry &= 0x80;
            }
        } else {
            descriptorActorSlots[slot] = 0;
        }
    }
    if (GAME83300_CLEANUP_ACTOR->allocations[0] != 0) func_10004074(GAME83300_CLEANUP_ACTOR->allocations[0]);
    if ((u32)GAME83300_CLEANUP_ACTOR->allocations[1] != 0) func_10004074((u32)GAME83300_CLEANUP_ACTOR->allocations[1]);
    if ((u32)GAME83300_CLEANUP_ACTOR->allocations[2] != 0) func_10004074((u32)GAME83300_CLEANUP_ACTOR->allocations[2]);
    if ((u32)GAME83300_CLEANUP_ACTOR->allocations[3] != 0) func_10004074((u32)GAME83300_CLEANUP_ACTOR->allocations[3]);
    if (GAME83300_CLEANUP_ACTOR->allocation1D8 != 0) func_10004074(GAME83300_CLEANUP_ACTOR->allocation1D8);
    effect = GAME83300_CLEANUP_ACTOR->effect;
    if (effect != 0) effectNodeDestroy(effect);
    if (GAME83300_CLEANUP_ACTOR->viewAllocations[0] != 0) {
        arg1 = 0;
        if (maxPlayerIndex >= 0) {
            do {
                func_100043B4(GAME83300_CLEANUP_ACTOR->viewAllocations[arg1], 4);
                arg1 = (arg1 + 1) & 0xFF;
            } while (maxPlayerIndex >= arg1);
        }
    }
    if ((u32)GAME83300_CLEANUP_ACTOR->allocation314 != 0) func_100043B4((u32)GAME83300_CLEANUP_ACTOR->allocation314, 4);
    if (GAME83300_CLEANUP_ACTOR->allocation2D0 != 0) func_10004074(GAME83300_CLEANUP_ACTOR->allocation2D0);
    if (GAME83300_CLEANUP_ACTOR->allocation324 != 0) func_10004074(GAME83300_CLEANUP_ACTOR->allocation324);
    if (GAME83300_CLEANUP_ACTOR->child != 0) {
        if (GAME83300_CLEANUP_ACTOR->child->allocation != 0) func_10004074(GAME83300_CLEANUP_ACTOR->child->allocation);
    }
    func_10010AA8(arg0);
    func_150303E4(arg0);
    actorReleaseLinkedActors((Game83300ActorLink *)arg0);
    func_15188AD0((s32)arg0);
    if (GAME83300_CLEANUP_ACTOR->child != 0) func_10004074((s32)GAME83300_CLEANUP_ACTOR->child);
    actorResetSlot((u32)arg0);
}

#undef GAME83300_CLEANUP_ACTOR

extern f32 D_8009968C;
extern s32 pathPointCounts;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150611E8 CURRENT (10964) */
void func_150611E8(u8 *arg0, s32 arg1) {
    s32 sp30;
    f32 sp1C;
    f32 sp18;
    f32 var_ft4;
    f32 var_fv1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a1;
    s32 temp_a1_2;
    u8 *temp_a2;
    s16 temp_ft1;
    s16 temp_ft3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_a3;
    s32 var_t0;
    s32 var_t4;
    s32 var_t4_2;
    u16 temp_v0_7;
    u8 temp_t5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_v1_6;
    u8 *var_a2;
    u8 *var_a2_2;

    temp_t5 = *(u8 *)(pathPointCounts + arg1);
    if ((s32) temp_t5 >= 3) {
        temp_ft1 = (s32) *(f32 *)((u8 *)arg0 + 0x14);
        var_t0 = 0x7FFFFFFF;
        var_a3 = 0;
        temp_ft3 = (s32) *(f32 *)((u8 *)arg0 + 0x1C);
        for (var_a3 = 0; var_a3 < temp_t5; var_a3++) {
            var_a2 = *(u8 **)(pathPointTables + arg1 * 4) + var_a3 * 8;
            temp_a0 = temp_ft1 - *(s16 *)(var_a2 + 0);
            temp_a1 = temp_ft3 - *(s16 *)(var_a2 + 4);
            if (temp_a0 * temp_a0 + temp_a1 * temp_a1 < var_t0) {
                sp30 = var_a3;
                var_t0 = temp_a0 * temp_a0 + temp_a1 * temp_a1;
            }
        }
        var_t4_2 = sp30;
        if ((var_t4_2 != 0) && (temp_t5 != (var_t4_2 + 1))) {
            temp_a2 = (void *)(*(u8 **)(pathPointTables + (arg1 * 4)));
            if (var_t0 >= 0x6D61) {
                temp_a0_6 = (void *)(temp_a2 + (var_t4_2 * 8));
                temp_v0_5 = (s16) temp_ft1 - *(s16 *)((u8 *)temp_a0_6 + 8);
                temp_v1_4 = (s16) temp_ft3 - *(s16 *)((u8 *)temp_a0_6 + 0xC);
                temp_v0_6 = (s16) temp_ft1 - *(s16 *)((u8 *)temp_a0_6 + -8);
                temp_v1_5 = (s16) temp_ft3 - *(s16 *)((u8 *)temp_a0_6 + -4);
                if (((temp_v0_6 * temp_v0_6) + (temp_v1_5 * temp_v1_5)) < ((temp_v0_5 * temp_v0_5) + (temp_v1_4 * temp_v1_4))) {
                    var_t4_2 -= 1;
                }
            }
            temp_a0_7 = (void *)(temp_a2 + (var_t4_2 * 8));
            temp_v0_7 = *(u16 *)((u8 *)temp_a0_7 + 0xE);
            if (temp_v0_7 == 0) {
                var_fv1 = 8.0f;
            } else {
                var_fv1 = (f32)(u32)temp_v0_7;
            }
            var_ft4 = var_fv1 * D_8009968C;
            if (var_ft4 > 1.0f) {
                var_ft4 = 1.0f;
            }
            sp18 = var_ft4;
            sp1C = var_fv1;
            temp_v0_8 = yawFromXZDelta((f32) (*(s16 *)((u8 *)temp_a0_7 + 8) - *(s16 *)((u8 *)temp_a0_7 + 0)), (f32) (*(s16 *)((u8 *)temp_a0_7 + 4) - *(s16 *)((u8 *)temp_a0_7 + 0xC)), 0);
            temp_v1_6 = (void *)(*(void **)((u8 *)arg0 + 0x31C));
            if ((temp_v1_6 != 0) && (var_fv1 > 20.0f)) {
                *(s16 *)((u8 *)temp_v1_6 + 0x68) = (s16) (temp_v0_8 | 1);
            }
            actorBlendDrift((s32) arg0, temp_v0_8 & 0xFFFF, var_fv1, var_ft4);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150611E8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_150611E8.s")
void actorResetOpacity(void *arg0) {
    u8 *p = arg0;

    p[7] = 0xFF;
    p[8] = 0xFF;
    p[0xF] = p[0xA] = p[9] = 0;
    p[0xE] = 0xFF;
    p[0xD] = 0xFF;
    p[0xC] = 0xFF;
    p[0xB] = 0xFF;
}
extern s32 D_800DBFF4;

void func_1506160C(u8 *actor, u8 arg1, u8 target, u8 step, u8 playerIndex) {
    s32 temp_a3;
    s32 var_v1;
    s32 var_a2;

    if (arg1 >= 8) {
        if (arg1 != 0xA) {
            if (arg1 == 8) {
                var_v1 = 1 << playerIndex;
                *(u8 *)((u8 *)actor + 0xF) = (u8) (*(u8 *)((u8 *)actor + 0xF) | var_v1);
                var_a2 = 0;
            } else {
                var_v1 = 1 << playerIndex;
                *(u8 *)((u8 *)actor + 0xF) = (u8) (*(u8 *)((u8 *)actor + 0xF) & ~var_v1);
                var_a2 = 0xFF;
            }
            temp_a3 = var_v1 * 0x10;
            if (*(u8 *)((u8 *)actor + 0xF) & temp_a3) {
                *(s8 *)((u8 *)(actor + playerIndex) + 0xB) = var_a2;
            }
            *(u8 *)((u8 *)actor + 0xF) = (u8) (*(u8 *)((u8 *)actor + 0xF) & ~temp_a3);
        } else {
            *(u8 *)((u8 *)actor + 0xF) = (u8) (*(u8 *)((u8 *)actor + 0xF) | ((1 << playerIndex) * 0x10));
            var_a2 = 0;
        }
        if ((*(u8 *)((u8 *)actor + 0x2FD) != 0) || (*((u8 *)&D_800DBFF4 + playerIndex) != 0)) {
            *(s8 *)((u8 *)(actor + playerIndex) + 0xB) = var_a2;
        }
    } else if (arg1 >= (s32) *(u8 *)((u8 *)actor + 0xA)) {
        if (arg1 == 4) {
            *(u8 *)((u8 *)actor + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)actor + 7) = 0U;
            *(u8 *)((u8 *)actor + 8) = 0xFFU;
            *(s8 *)((u8 *)actor + 9) = 0x20;
        } else if (arg1 == 5) {
            *(u8 *)((u8 *)actor + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)actor + 8) = 0U;
            *(s8 *)((u8 *)actor + 9) = 0x20;
        } else if (arg1 == 6) {
            *(u8 *)((u8 *)actor + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)actor + 8) = 0U;
            *(s8 *)((u8 *)actor + 9) = 8;
        } else if (arg1 == 2) {
            *(u8 *)((u8 *)actor + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)actor + 8) = target;
            *(s8 *)((u8 *)actor + 9) = step;
        } else if (arg1 == 1) {
            *(u8 *)((u8 *)actor + 0xA) = 0U;
            *(u8 *)((u8 *)actor + 7) = target;
            *(u8 *)((u8 *)actor + 8) = target;
        }
        if (D_800DBFF4 != 0) {
            *(u8 *)((u8 *)actor + 7) = (u8) *(u8 *)((u8 *)actor + 8);
        }
    }
}

void actorUpdateOpacity(u8 *actor) {
    s32 i;
    s32 mask;
    s32 value;

    if (*(s32 *)actor != 0) {
        mask = 1;
        for (i = 0; i <= maxPlayerIndex; i++) {
            if (actor[0xF] & mask) {
                if (actor[i + 0xB] > 0) {
                    if (((u8 *)&D_800DBFF4)[i] == 0) {
                        value = actor[i + 0xB] - 50;
                        if (value < 0) {
                            value = 0;
                        }
                    } else {
                        value = 0;
                    }
                    actor[i + 0xB] = value;
                }
            } else {
                if (actor[i + 0xB] < 0xFF) {
                    if (((u8 *)&D_800DBFF4)[i] == 0) {
                        value = actor[i + 0xB] + 50;
                        if (value > 0xFF) {
                            value = 0xFF;
                        }
                    } else {
                        value = 0xFF;
                    }
                    actor[i + 0xB] = value;
                }
            }
            mask <<= 1;
        }
        if (actor[0xA] != 0) {
            if (actor[8] != actor[7]) {
                if (actor[7] < actor[8]) {
                    value = actor[9] + actor[7];
                    if (actor[8] < value) {
                        value = actor[8];
                    }
                } else {
                    value = actor[7] - actor[9];
                    if (value < actor[8]) {
                        value = actor[8];
                    }
                }
                actor[7] = value;
            }
            if (actor[8] == actor[7]) {
                if (actor[0xA] == 6) {
                    actorDestroy(actor, 1);
                } else if (actor[0xA] == 5) {
                    actorDestroy(actor, 2);
                } else {
                    actor[0xA] = 0;
                }
            }
        }
    }
}
s32 func_1506196C(u8 *actor, s32 playerIndex) {
    s32 var_v1;

    var_v1 = *(u8 *)((u8 *)actor + 7) * *(u8 *)((u8 *)(actor + playerIndex) + 0xB);
    if (var_v1 == 0xFE01) {
        var_v1 = 0xFF;
    } else {
        var_v1 >>= 8;
    }
    return var_v1;
}
s32 actorNeedsAnimationUpdate(u8 *);                            /* extern */
void *findActorByUniqueId(u8);                            /* extern */

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150619A8 CURRENT (3880) */
void func_150619A8(void) {
    u8 sp5C[25];
    s32 *var_s0;
    s32 var_s0_2;
    s32 var_s4_2;
    s32 var_s6;
    u8 *var_s5;
    u8 temp_a0;
    u8 temp_v0;
    s32 var_s4;
    u8 *temp_s3;
    u8 *temp_v0_2;
    u8 *var_s1;

    var_s6 = 0;
    var_s0 = &actors;
    var_s4 = 0;
    do {
        if (*(s32 *)((u8 *)var_s0 + 0) != 0) {
            temp_v0 = *(u8 *)((u8 *)var_s0 + 0x2FD);
            if (temp_v0 != 0) {
                *(u8 *)((u8 *)var_s0 + 0x2FD) = (u8) (temp_v0 - 1);
            }
            actorUpdateOpacity((u8 *) var_s0);
            if (actorNeedsAnimationUpdate((u8 *) var_s0) != 0) {
                *(u8 *)((u8 *)var_s0 + 0x2FA) = (u8) (*(u8 *)((u8 *)var_s0 + 0x2FA) | 1);
            } else {
                *(u8 *)((u8 *)var_s0 + 0x2FA) = (u8) (*(u8 *)((u8 *)var_s0 + 0x2FA) & ~1);
                if ((*(u8 *)((u8 *)var_s0 + 0x20B) != 0) || (*(u8 *)((u8 *)var_s0 + 0x20C) != 0) || (*(u8 *)((u8 *)var_s0 + 0x20D) != 0) || (*(u8 *)((u8 *)var_s0 + 0x20E) != 0)) {
                    sp5C[var_s6] = var_s4;
                    var_s6 += 1;
                }
            }
        }
        var_s4 += 1;
        var_s0 = (s32 *)((u8 *)var_s0 + 0x32C);
    } while ((s32) var_s4 < 0x19);
    if (var_s6 != 0) {
        var_s4_2 = 0;
        if (var_s6 > 0) {
            var_s5 = sp5C;
            do {
                temp_s3 = (void *)((*var_s5 * 0x32C) + (u8 *)&actors);
                var_s1 = temp_s3;
                var_s0_2 = 0;
loop_16:
                temp_a0 = *(u8 *)((u8 *)var_s1 + 0x20B);
                if ((temp_a0 != 0) && (temp_v0_2 = findActorByUniqueId(temp_a0), (temp_v0_2 != 0)) && (*(u8 *)((u8 *)temp_v0_2 + 0x2FA) & 1)) {
                    *(u8 *)((u8 *)temp_s3 + 0x2FA) = (u8) (*(u8 *)((u8 *)temp_s3 + 0x2FA) | 1);
                } else {
                    var_s0_2 += 1;
                    var_s1 += 1;
                    if (var_s0_2 != 4) {
                        goto loop_16;
                    }
                }
                var_s4_2 += 1;
                var_s5 += 1;
            } while (var_s4_2 != var_s6);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150619A8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_83300/func_150619A8.s")
typedef struct G83_1B4CActor {
    s32 active;
    u8 modelIndex;
    u8 pad5[0x63];
    u8 frame[2];
    u8 pad6A[2];
    u8 frameSource[2];
    u8 pad6E[0x16];
    u16 state;
    u8 pad86[0x14E];
    s32 matrices;
    u8 pad1D8[0x114];
    s32 scriptValue;
    u8 pad2F0[0xA];
    u8 visible;
    u8 pad2FB[0x31];
} G83_1B4CActor;

typedef struct G83_1B4CState {
    f32 spinA;
    f32 spinB;
    s8 jitter;
    s8 level;
    s8 step;
    u8 offset[4];
    u8 timer;
    u8 fade;
} G83_1B4CState;

#define G83_1B4C_STATE ((G83_1B4CState *)D_800CC298)

struct Game83300MorphObject;
extern s32 D_800860F0;
extern s32 D_8009942C[];
extern f32 D_80099690;
extern u8 D_800CC298[];
extern s32 *modelVertexGroupStarts[];
void func_1501B660(void *, f32 *, s32);
void func_150F1CB0(void *);
void func_15062D10(s32, s32, s32, s32, s32, s32);
void func_15062E24(s32, s32, s32, s32, s32, s32, s32);
void func_15062FC0(struct Game83300MorphObject *, s32, u8, s32, s32, s32, s32, s32);

/* Shared model-specific updates. The 0x15061FA8..0x1506208C branch selects
 * model 75 (Haybot); within that branch +0x69 is its selector phase.
 * Do not name this entire routine or the shared actor field after Haybot.
 */
void func_15061B4C(void) {
    s32 slot;
    s32 model;
    s32 scroll;
    s8 level;
    u8 done[10];
    f32 blend[4];
    s32 i;
    u8 steps[4];
    G83_1B4CActor *actor;
    s32 phase;
    s32 value;
    f32 fadeValue;

    func_100226F0(done, 10);
    for (slot = 0; slot < 25; slot++) {
        actor = &((G83_1B4CActor *)actors)[slot];
        if (actor->active != 0 && actor->visible != 0) {
            model = actor->modelIndex;
            if (model == 0x13 && done[0] == 0) {
                func_15062D10(model, 0x5E, 0, -1, 0, 0);
                func_15062D10(model, 0x60, 0, -1, 0, 0);
                func_15062D10(model, 0x62, 0, -1, 0, 0);
                func_15062D10(model, 0x64, 0, -1, 0, 0);
                done[0] = 1;
            } else if (model == 0x23 && done[1] == 0) {
                func_15062D10(model, 0x1E9, 0, -1, 0, 0);
                func_15062D10(model, 0x1EB, 0, -1, 0, 0);
                func_15062D10(model, 0x1ED, 0, -1, 0, 0);
                func_15062D10(model, 0x1EF, 0, -1, 0, 0);
                done[1] = 1;
            } else if (model == 0x24 && done[2] == 0) {
                if (randomU32() % 1000U < 300) {
                    G83_1B4C_STATE->jitter = randomU32() % 5U - 2;
                }
                func_15062D10(model, 4, -4, G83_1B4C_STATE->jitter, 0, 0);
                if (modelVertexGroupStarts[model] != NULL) {
                    func_15062E24(model, modelVertexGroupStarts[model][0], 0x37, 0, (s32)G83_1B4C_STATE->spinB, 2, 1);
                    func_15062E24(model, modelVertexGroupStarts[model][1], 0x27, 0x37, (s32)G83_1B4C_STATE->spinA, 1, 0);
                }
                G83_1B4C_STATE->spinA += -4.0f * (f32)frameTicks;
                if (G83_1B4C_STATE->spinA <= 0.0f) {
                    G83_1B4C_STATE->spinA += 360.0f;
                }
                G83_1B4C_STATE->spinB += -0.5f * (f32)frameTicks;
                if (G83_1B4C_STATE->spinB <= 0.0f) {
                    G83_1B4C_STATE->spinB += 360.0f;
                }
                done[2] = 1;
            } else if (model == 0x2C && done[3] == 0) {
                level = G83_1B4C_STATE->level;
                if (level >= 0x29) {
                    G83_1B4C_STATE->step = -1;
                } else if (level <= 0) {
                    G83_1B4C_STATE->step = 1;
                }
                G83_1B4C_STATE->level = level + G83_1B4C_STATE->step;
                func_15062D10(model, 0xAA, G83_1B4C_STATE->level, 0, 0, 1);
                done[3] = 1;
            } else if (model == 0x3A && done[4] == 0) {
                *(s32 *)steps = D_800860F0;
                if (actor->matrices != 0) {
                    s32 j;

                    for (j = 0; j < 4; j++) {
                        blend[j] = (func_150489B0(G83_1B4C_STATE->offset[j]) + 1.0f) * 0.5f;
                        G83_1B4C_STATE->offset[j] += steps[j];
                    }
                    func_1501B660(actor, blend, 1);
                    done[4] = 1;
                }
            } else if (model == 0x3F && done[5] == 0) {
                func_15062D10(model, 4, 0, -4, 0, 0);
                done[5] = 1;
            } else if (model == 0x4B) {
                if (done[6] == 0) {
                    done[6] = 1;
                    func_15062D10(model, 0x173, -4, 0, 0, 0);
                    func_15062D10(model, 0x175, -2, 0, 0, 0);
                    func_15062D10(model, 0x177, -1, 0, 0, 0);
                }
                if (G83_1B4C_STATE->timer >= 4) {
                    phase = actor->frame[1];
                    G83_1B4C_STATE->timer = 0;
                    if (phase == 5) {
                        actor->frame[1] = 0;
                    } else {
                        actor->frame[1] = phase + 1;
                    }
                    if (actor->frame[1] >= 3) {
                        actor->frame[0] = 5 - actor->frame[1];
                    } else {
                        actor->frame[0] = actor->frame[1];
                    }
                    actor->frame[0] += 0xF;
                } else {
                    G83_1B4C_STATE->timer += frameTicks;
                }
            } else if (model == 0x45) {
                s32 pose;

                pose = actor->frameSource[1];
                if (pose >= 0xA) {
                    pose -= 0xA;
                } else {
                    pose = pose * 2 + 6;
                }
                actor->frame[0] = pose;
            } else if (model == 0x5B) {
                for (i = 0; i < 2; i++) {
                    value = actor->frameSource[i];
                    if (value >= 0xA) {
                        value -= 0xA;
                    } else {
                        value = D_8009942C[value];
                    }
                    actor->frame[i] = value;
                }
            } else if (model == 0x54) {
                if (actor->scriptValue != 0) {
                    if (G83_1B4C_STATE->fade < 0xEB) {
                        G83_1B4C_STATE->fade += 0x14;
                    } else {
                        G83_1B4C_STATE->fade = 0xFF;
                    }
                } else {
                    if (G83_1B4C_STATE->fade >= 0x15) {
                        G83_1B4C_STATE->fade -= 0x14;
                    } else {
                        G83_1B4C_STATE->fade = 0;
                    }
                }
                fadeValue = (f32)(u32)G83_1B4C_STATE->fade * D_80099690;
                func_1501B660(actor, &fadeValue, 0);
            } else if (model == 0x8A) {
                if (currentLevel != 0x30) {
                    if (actor->state == 1) {
                        func_15062D10(model, 0x253, 0, 0x10, 0, 0);
                        func_15062D10(model, 0x255, 0, 8, 0, 0);
                        func_15062D10(model, 0x257, 0, 4, 0, 0);
                    }
                } else {
                    if (actor->state == 1) {
                        scroll = frameTicks * -0x28;
                    } else {
                        scroll = 0;
                    }
                    func_15062FC0((struct Game83300MorphObject *)actor, 0, 0, 0x1000, 0x1000, 0xC, 0, scroll);
                }
            } else if (model == 0x42) {
                if (actor->state == 2 || actor->state == 1) {
                    if (actor->frame[0] == 0xD) {
                        actor->frame[0] = 0xC;
                    }
                    if ((randomU32() & 3) == 0) {
                        if (actor->frame[0] == 0x15) {
                            actor->frame[0] = 0xC;
                        } else {
                            actor->frame[0] = 0x15;
                        }
                    }
                } else {
                    actor->frame[0] = 0xD;
                }
            } else if (model == 0x7B) {
                func_150F1CB0(actor);
            } else if (model == 0x92 && done[9] == 0) {
                func_15062D10(model, 4, 0, -2, 0, 0);
                func_15062D10(model, 0x13B, 0, -2, 0, 0);
                func_15062D10(model, 0x20D, 0, -2, 0, 0);
                done[9] = 1;
            } else if (model == 0x43) {
                func_15062D10(model, 4, 0x14, 8, 0, 0);
            }
        }
    }
}
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern s32 renderViews;
extern u8 viewFloatMatrices[];

s32 actorNeedsAnimationUpdate(u8 *actor) {
    f32 radius;
    f32 height;
    s32 clear;
    s32 i;
    u32 sum;
    u8 type;
    u8 *cursor;

    if (*(u8 **)(actor + 0x144) != 0) {
        radius = (f32)(u32)*(u16 *)(*(u8 **)(actor + 0x144) + 0x2A);
    } else {
        radius = 0.0f;
    }
    if (radius == 0.0f) {
        return 1;
    }
    if (actor[0x127] != 0xFF) {
        return 1;
    }
    if (cutsceneTrackedActorsOnly != 0 && cutsceneActorHasTrack(actor) != 0) {
        return 1;
    }
    sum = 0;
    cursor = actor;
    if (maxPlayerIndex >= 0) {
        do {
            sum += cursor[0xB];
            cursor++;
        } while (cursor <= maxPlayerIndex + actor);
    }
    if (sum == 0) {
        return 0;
    }
    if ((actor[0x74] & 0xF) != 0xF) {
        return 1;
    }
    if (((u8 *)pathPointCounts)[actor[0x13F]] != 0) {
        clear = 1;
        for (i = 0; i < playerActorCount; i++) {
            f32 dx = (f32)*(s16 *)((u8 **)pathPointTables)[actor[0x13F]] - *(f32 *)(actors + i * 0x32C + 0x14);
            f32 dz = (f32)*(s16 *)(((u8 **)pathPointTables)[actor[0x13F]] + 4) - *(f32 *)(actors + i * 0x32C + 0x1C);

            if (dx * dx + dz * dz < (f32)(s32)((u32)*(u16 *)(((u8 **)pathPointTables)[actor[0x13F]] + 6) * (u32)*(u16 *)(((u8 **)pathPointTables)[actor[0x13F]] + 6))) {
                clear = 0;
                break;
            }
        }
        if (clear == 0) {
            return 1;
        }
    }
    type = actor[4];
    height = *(f32 *)(actor + 0x150) * (f32)*(s16 *)(modelInfoTable[type] + 0x10);
    for (i = 0; i <= maxPlayerIndex; i++) {
        clear = 1;
        if (func_150A6360(i * 0x180 + (u8 *)renderViews, viewFloatMatrices + i * 0x40, *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18) + height, *(f32 *)(actor + 0x1C), radius, radius, 20000.0f) != 0) {
            clear = 0;
            break;
        }
    }
    if (clear == 0) {
        return 1;
    }
    return 0;
}

void actorDestroyLinkedActors(s32 actorAddr, s32 arg1) {
    struct127 *actor;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = &((struct127 *)actors)[i];
        if ((actor->interaction_state != 0) &&
            (actor->linkedActorSlot == ((struct127 *)actorAddr - (struct127 *)actors) + 1) &&
            (actor->playerIndex == 0xFF)) {
            actorDestroy((u8 *)actor, arg1);
        }
    }
}
void func_1503B840(void *arg0);
void func_15039CC8(void *arg0);

void func_150627D4(void *actor) {
    *(s8 *)((u8 *)actor + 0x2FB) = 0;
    func_1503B840(actor);
    func_15039CC8(actor);
}
typedef struct Game83300SwapChild {
    u8 pad0[0x197];
    u8 field197;
} Game83300SwapChild;

typedef struct Game83300SwapView {
    u8 pad0[0x3D4];
    Game83300SwapChild *child;
    u8 pad3D8[0x5C8];
} Game83300SwapView;

/* Whole actor copies and bank arithmetic prove strides 0x32C and 0x9A0. */
typedef struct Game83300SwapActor {
    s32 active;
    u8 pad4[0x37];
    u8 generation;
    u8 pad3C[0x29];
    u8 owner;
    u8 pad66[0xC1];
    s8 slot127;
    u8 pad128[0x14];
    u8 link;
    u8 peer;
    u8 pad13E;
    s8 slot13F;
    u8 pad140[4];
    s32 header;
    u8 pad148[0x18C];
    u8 *effect;
    u8 pad2D8[0x40];
    Game83300SwapView *view;
    Game83300SwapChild *child;
    u8 pad320[0xC];
} Game83300SwapActor;

void effectBroadcastActorSwap(void *, void *);
void func_15033EC4(s32, s32);
extern Game83300SwapView *cameras;

void func_15062800(Game83300SwapActor *arg0, Game83300SwapActor *arg1) {
    s32 firstIndex;
    s32 secondIndex;
    Game83300SwapActor copy;
    s32 temp;
    s32 i;
    Game83300SwapActor *actor;
    u8 link;

    effectBroadcastActorSwap(arg0, arg1);
    func_10023A10(arg1, &copy, 0x32C);
    func_10023A10(arg0, arg1, 0x32C);
    func_10023A10(&copy, arg0, 0x32C);
    firstIndex = arg0 - (Game83300SwapActor *) actors;
    secondIndex = arg1 - (Game83300SwapActor *) actors;
    if (secondIndex == 0) {}  // FAKE: deadsweep dead statement (block split: secondIndex n 22 -> bucket 7, caller-save slot order)
    arg1->slot127 = secondIndex;
    arg1->generation = secondIndex + 1;
    arg1->slot13F = secondIndex;
    arg1->view = &cameras[secondIndex];
    arg0->slot127 = firstIndex;
    arg0->generation = firstIndex + 1;
    arg0->slot13F = firstIndex;
    arg0->view = 0;
    temp = arg0->header;
    arg0->header = arg1->header;
    arg1->header = temp;
    cameras[secondIndex].child = arg1->child;
    arg1->child->field197 = 0;
    func_15033EC4(arg1->generation, arg0->generation);
    if (arg1->effect != 0) {
        effectNodeDestroy(arg1->effect);
        arg1->effect = 0;
    }
    if (arg0->effect != 0) {
        effectNodeDestroy(arg0->effect);
        arg0->effect = 0;
    }
    actorResetOpacity(arg1);
    for (i = 0; i != 25; i++) {
        if (i == secondIndex || i == firstIndex) {
            continue;
        }
        actor = (Game83300SwapActor *) ((u8 *) &actors + i * 0x32C);
        if (actor->active != 0) {
            temp = actor->owner;
            if (temp != 0) {
                temp--;
                if (temp == secondIndex) {
                    actor->owner = firstIndex + 1;
                } else if (temp == firstIndex) {
                    actor->owner = secondIndex + 1;
                }
            }
        }
    }
    if (arg1->link >= 100) {
        link = arg1->link - 100;
        ((Game83300SwapActor *) actors)[link].peer = secondIndex + 100;
    }
    func_150627D4(arg1);
}

void actorUpdateAspectRatios(void *actor) {
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = *(s16 *)((u8 *)actor + 0xE6);
    if ((temp_v0 != 0) && ((temp_v1 = *(s16 *)((u8 *)actor + 0xE4)) != 0)) {
        f32 temp_fv0 = (f32) temp_v1;
        f32 temp_fv1 = (f32) temp_v0;

        *(f32 *)((u8 *)actor + 0xEC) = temp_fv0 / temp_fv1;
        *(f32 *)((u8 *)actor + 0xF0) = temp_fv1 / temp_fv0;
    } else {
        *(f32 *)((u8 *)actor + 0xEC) = 0.0f;
        *(f32 *)((u8 *)actor + 0xF0) = 0.0f;
    }
}
void func_15062B84(void *);

void actorSetWidthFromScale(void *actor, f32 radius) {
    *(s16 *)((u8 *)actor + 0xE4) = (s16) (s32) (*(f32 *)((u8 *)actor + 0x14C) * radius);
    actorUpdateAspectRatios(actor);
}
void actorSetHeightFromScale(void *actor, f32 arg1) {
    *(s16 *)((u8 *)actor + 0xE6) = (s16) (s32) (*(f32 *)((u8 *)actor + 0x150) * arg1);
    actorUpdateAspectRatios(actor);
}
void func_15062B84(void *actor) {
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = *(s16 *)((u8 *)actor + 0xD4);
    if ((temp_v0 != 0) && ((temp_v1 = *(s16 *)((u8 *)actor + 0xD2)) != 0)) {
        f32 temp_fv0 = (f32) temp_v1;
        f32 temp_fv1 = (f32) temp_v0;

        *(f32 *)((u8 *)actor + 0xDC) = temp_fv0 / temp_fv1;
        *(f32 *)((u8 *)actor + 0xE0) = temp_fv1 / temp_fv0;
    } else {
        *(f32 *)((u8 *)actor + 0xDC) = 0.0f;
        *(f32 *)((u8 *)actor + 0xE0) = 0.0f;
    }
}

void actorSetScale(u8 *actor, f32 xzScale, f32 yScale) {
    f32 temp_fv0;
    f32 temp_fv1;
    u8 modelIndex;
    u8 *modelInfo;

    modelIndex = actor[4];
    *(f32 *)(actor + 0x14C) = xzScale;
    *(f32 *)(actor + 0x150) = yScale;
    if (modelIndex != 0xFF) {
        modelInfo = modelInfoTable[modelIndex];
        temp_fv1 = *(f32 *)(actor + 0x14C);
        temp_fv0 = *(f32 *)(actor + 0x150);
        *(s16 *)(actor + 0xD2) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x20) * temp_fv1);
        *(s16 *)(actor + 0xD4) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x22) * temp_fv0);
        *(s16 *)(actor + 0xD6) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x24) * temp_fv0);
        *(s16 *)(actor + 0xE4) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x1A) * temp_fv1);
        *(s16 *)(actor + 0xE6) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x1C) * temp_fv0);
        *(s16 *)(actor + 0xE8) =
            (s16)(s32)((f32)*(s16 *)(modelInfo + 0x1E) * temp_fv0);
        actorUpdateAspectRatios(actor);
        func_15062B84(actor);
    }
}
extern u8 modelDisplayLists[];
extern u8 modelStreamBase[];

void func_15062D10(s32 modelIndex, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 absolute) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v1;
    u8 *row;
    u8 *temp_a3;

    temp_v0 = modelIndex * 4;
    temp_v1 = arg4 * 4;
    if (*(s32 *)(modelStreamBase + temp_v0) != 0) {
        row = *(u8 **)(*(u8 **)(modelDisplayLists + modelIndex * 4) + temp_v1);
        temp_a2 = *(s32 *)(row + 4 + (arg1 * 8));
        temp_a3 = row + (arg1 * 8);
        temp_v1 = ((temp_a2 >> 0xC) & 0xFFF) + 2;
        modelIndex = (temp_a2 & 0xFFF) + 2;
        temp_a2 = *(s32 *)temp_a3;
        if (absolute != 0) {
            var_v0 = arg2 & 0xFFF;
        } else {
            temp_a1 = ((temp_a2 >> 0xC) & 0xFFF) + arg2;
            var_v0 = temp_a1;
            if (temp_v1 < temp_a1) {
                var_v0 = temp_a1 - temp_v1;
            } else if (temp_a1 < 0) {
                var_v0 = temp_a1 + temp_v1;
            }
        }
        if (absolute != 0) {
            var_v1 = arg3 & 0xFFF;
        } else {
            temp_a1_2 = (temp_a2 & 0xFFF) + arg3;
            var_v1 = temp_a1_2;
            if (modelIndex < temp_a1_2) {
                var_v1 = temp_a1_2 - modelIndex;
            } else if (temp_a1_2 < 0) {
                var_v1 = temp_a1_2 + modelIndex;
            }
        }
        temp_a2 = (temp_a2 & 0xFF000000) | (var_v1 & 0xFFF) | ((var_v0 & 0xFFF) << 0xC);
        *(s32 *)temp_a3 = temp_a2;
    }
}
void func_15094AB8(s32, s32, s32, f32, s32, s32);
extern u8 drawBufferIndex;
extern u8 *modelTextureEntries[];
extern void *modelSavedTexCoords[];

typedef struct Game83300Slot62E24 {
    s32 active;
    u8 modelIndex;
    u8 pad5[0x287];
    u8 *buffers[2];
    u8 pad294[0x66];
    u8 visible;
    u8 pad2FB[0x31];
} Game83300Slot62E24;

void func_15062E24(s32 modelIndex, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6) {
    u8 *target;
    s32 i;
    s32 width;
    s32 height;

    if (modelSavedTexCoords[modelIndex] != 0) {
        for (i = 0; i != 0x19; i++) {
            if (((Game83300Slot62E24 *)actors)[i].active == 0) {
                continue;
            }
            if (((Game83300Slot62E24 *)actors)[i].modelIndex != modelIndex) {
                continue;
            }
            if (((Game83300Slot62E24 *)actors)[i].visible == 0) {
                continue;
            }
            width = *(u16 *)(modelTextureEntries[modelIndex] + (arg5 * 0xC) + 8);
            height = *(u16 *)(modelTextureEntries[modelIndex] + (arg5 * 0xC) + 0xA);
            if (arg6 != 0) {
                width *= 2;
                height *= 2;
            }
            target = ((Game83300Slot62E24 *)actors)[i].buffers[drawBufferIndex];
            if (target != 0) {
                target += arg1 * 0x10;
                func_15094AB8((s32)target, (s32)((s32 *)modelSavedTexCoords[modelIndex] + arg3), arg2,
                              (f32)arg4, height, width);
            }
        }
    }
}
typedef struct Game83300MorphVertex {
    u8 pad0[8];
    s16 x;
    s16 y;
    u8 padC[4];
} Game83300MorphVertex;

typedef struct Game83300MorphObject {
    u8 pad0[4];
    u8 modelIndex;
    u8 pad5[0x1C3];
    u8 channel;
    u8 pad1C9[0xC3];
    Game83300MorphVertex *buffers[4];
} Game83300MorphObject;


void func_15062FC0(Game83300MorphObject *actor, s32 arg1, u8 unused,
                   s32 wrapX, s32 wrapY, s32 count, s32 offsetX, s32 offsetY) {
    u8 *channelBase;
    Game83300MorphVertex *source;
    Game83300MorphVertex *target;
    s32 offset;
    s32 i;

    channelBase = (u8 *)actor + (actor->channel * 8);
    target = ((Game83300MorphVertex **)(channelBase + 0x28C))[drawBufferIndex];
    source = ((Game83300MorphVertex **)(channelBase + 0x28C))[!drawBufferIndex];
    if (target == 0) {
        return;
    }
    if (arg1 != -1) {
        offset = modelVertexGroupStarts[actor->modelIndex][arg1] * 0x10;
        target = (Game83300MorphVertex *)((u8 *)target + offset);
        source = (Game83300MorphVertex *)((u8 *)source + offset);
    }
    if (offsetX != 0) {
        if (wrapX < target->x) {
            offsetX -= wrapX;
        } else if (target->x < 0) {
            offsetX += wrapX;
        }
    }
    if (offsetY != 0) {
        if (wrapY < target->y) {
            offsetY -= wrapY;
        } else if (target->y < 0) {
            offsetY += wrapY;
        }
    }
    for (i = 0; i < count; i++) {
        target[i].x = source[i].x + offsetX;
        target[i].y = source[i].y + offsetY;
    }
}
typedef struct Game83300Nested63168 {
    u8 pad0[0x1AC];
    u8 active;
} Game83300Nested63168;

typedef struct Game83300Actor63168 {
    u8 pad0[0x31C];
    Game83300Nested63168 *nested;
    u8 pad320[0xC];
} Game83300Actor63168;

void func_15194FF4(Game83300Actor63168 *, Game83300Actor63168 *, u8);

void func_15063168(Game83300Actor63168 *actor) {
    s32 i;
    Game83300Actor63168 *other;
    Game83300Nested63168 *nested;

    for (i = 0; i < playerActorCount; i++) {
        if ((i != ((s32)actor - (s32)&actors) / 0x32C) && ((1 << i) & contactSlotMask)) {
            other = (Game83300Actor63168 *)((u8 *)&actors + (i * 0x32C));
            nested = other->nested;
            if ((nested != 0) && (nested->active == 0)) {
                func_15194FF4(actor, other, 1);
            }
        }
    }
}
void actorSpawnFromDescriptor(void *, s32, s32, s32, s32);

void actorRespawnInPlace(struct127 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    struct129 *ptr;
    s32 spawnIndex;
    s32 index;
    struct108 *saved;
    f32 x;
    f32 y;
    f32 z;
    f32 b8;
    f32 f40;
    f32 c4;
    s32 rot;

    spawnIndex = arg0->spawnIndex;
    ptr = arg0->unk144;
    ptr->unk4 = arg1;
    ptr->unk3 = arg2;
    ptr->unk20 = arg3;
    ptr->unk24 = arg3;
    ptr->unk2 = 0;
    saved = arg0->camera;
    x = arg0->x_position;
    y = arg0->y_position;
    z = arg0->z_position;
    b8 = arg0->unkB8;
    f40 = arg0->yawDegrees;
    c4 = arg0->unkC4;
    rot = arg0->movingAngle;
    index = ((s32)arg0 - (s32)&actors) / 812;
    actorDestroy((u8 *)arg0, 0);
    actorSpawnFromDescriptor(ptr, spawnIndex, 0, 0, index + 1);
    arg0->camera = saved;
    arg0->x_position = x;
    arg0->y_position = y;
    arg0->z_position = z;
    arg0->unkB8 = b8;
    arg0->yawDegrees = f40;
    arg0->unkC4 = c4;
    arg0->movingAngle = rot;
    arg0->unk7A = rot;
    arg0->old_x_position = x;
    arg0->old_y_position = y;
    arg0->old_z_position = arg0->z_position;
    arg0->fallStartY = arg0->y_position;
    arg0->camera->playerData = arg0->playerData;
}

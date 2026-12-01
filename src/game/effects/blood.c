#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/blood.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_blood.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15134E48
 * - func_15135480
 * - func_15136404
 * - func_15136F50
 * - func_151382E0
 * - func_1513A594
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct BloodState {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0xA];
    u8 unk28;
    u8 pad29[0x14];
    u8 field3D;
    u8 pad3E[0x6];
    u16 field44;
    u8 pad46[0xA];
    u8 field50;
    u8 pad51[0xF];
    s32 flags60;
    u8 pad64[0x10C];
    s32 unk170;
} BloodState;

void func_151BC5A4(BloodState *arg0, s32 arg1, u8 arg2);
void func_1513A5E0(s32 arg0, u8 arg1, s32 arg2);

enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_WEASEL_GUARD_TALL_VARIANT = 17,
    MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT = 20,
    MODEL_UGA_BUGA_BLUE_HEADGEAR = 22,
    MODEL_TNT_IMP = 52,
    MODEL_ROCKMAN_BOW_TIE = 56,
    MODEL_WISE_GUY = 59,
    MODEL_ROBO_SPIDER = 71,
    MODEL_SHC_SOLDIER = 88,
    MODEL_TEDIZ = 90,
    MODEL_RODENT = 91,
    MODEL_TEDIZ_AMMUNITION_BELT = 95,
    MODEL_GREGG_THE_GRIM_REAPER_SCYTHE = 112,
    MODEL_TEDIZ_VARIANT_1 = 116,
    MODEL_TEDIZ_VARIANT_2 = 117,
    MODEL_TEDIZ_VARIANT_3 = 122,
    MODEL_SHC_SOLDIER_VARIANT = 128,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM = 135,
    MODEL_UGA_BUGA = 136,
    MODEL_SURF_PUNK_SUNGLASSES = 144,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM = 152,
    MODEL_VILLAGER_BROWN_HAT = 156,
    MODEL_VILLAGER_STRIPED_BONNET = 157,
    MODEL_ZOMBIE_DARK_SUIT = 159,
    MODEL_ZOMBIE_PURPLE_DRESS = 160,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT = 176,
    MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT = 177,
    MODEL_GREGG_THE_GRIM_REAPER_HOODED = 178,
    MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE = 180
};

/*
 * Descriptive role: actor_get_fragment_effect_profile_index.
 * Actor model byte +0x04 selects a shared 20-entry descriptor/fragment
 * profile, or 99 when unsupported. The profile indexes fragmentEffectProfiles,
 * D_80089A20 and D_800A3F14; it is not a bank or model ID.
 */
extern f32 frameDelta;
s32 func_15134070(void *actor) {
    switch (*((u8 *)actor + 4)) {
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        return 0xE;
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        return 0xF;
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        return 0x10;
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        return 0x11;
    case 0xAB:
        return 0x12;
    case MODEL_ROCKMAN:
    case MODEL_ROCKMAN_BOW_TIE:
    case MODEL_ROCKWOMAN:
        return 0xD;
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
        return 0xC;
    case MODEL_TNT_IMP:
        return 0xB;
    case MODEL_ROBO_SPIDER:
        return 0xA;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_WISE_GUY:
        return 1;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
        return 2;
    case MODEL_SHC_SOLDIER:
    case MODEL_RODENT:
    case MODEL_SHC_SOLDIER_VARIANT:
        return 3;
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
        return 4;
    case MODEL_VILLAGER_BROWN_HAT:
        return 5;
    case MODEL_VILLAGER_STRIPED_BONNET:
        return 6;
    case MODEL_CONKER_BLACK_OUTFIT:
        return 7;
    case MODEL_ZOMBIE_PURPLE_DRESS:
        return 8;
    case MODEL_ZOMBIE_DARK_SUIT:
        return 9;
    case 0x9A:
        return 0x13;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        return 0;
    default:
        return 0x63;
    }
}
s32 func_1513416C(void *effect) {
    short life;

    life = *(short *)((char *)effect + 0x1C);
    if (life < 0x20) {
        *(char *)((char *)effect + 0x28) = (char)(life * 8);
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void matrixTransformOffset(f32 *, f32 *, s32);

typedef struct {
    u8 pad0[0x10];
    s32 target[2];
    u8 field18;
    u8 pad19[3];
    void *field1C;
    u8 field20;
    u8 pad21[3];
    f32 offset[3];
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;
    s8 callback;
    u8 pad3D[3];
    Vec3f previous;
    f32 inverseDiameter;
    f32 accumulator;
} BloodDrip;

void *func_1513418C(void *template, s32 extraSize, u8 arg2, s32 arg3) {
    BloodDrip *drip;
    u8 *bones;
    u8 flags;
    void *owner;

    drip = func_15167A68(0x28, arg3, extraSize + 0x58, 1, (s32)arg2, 1);
    if (drip == (void *)0) {
        return (void *)0;
    }
    func_10022EC0((u8 *)drip + 0x10, template, 0x30);
    flags = drip->flags;
    if (flags & 2) {
        owner = drip->field1C;
        if ((*(s32 *)owner == 0) ||
            (drip->field18 != *(u8 *)((u8 *)owner + 0x3B))) {
            effectNodeDestroy(drip);
            return (void *)0;
        }
        bones = *(u8 **)((u8 *)owner + 0x1D4);
        if ((bones != 0) && ((*(u8 *)((u8 *)owner + 0x74) & 0xF) != 0xF)) {
            matrixTransformOffset(drip->offset, &drip->previous.x,
                          (s32)((u8 (*)[0x40])bones)[drip->field20]);
        } else {
            drip->flags = flags | 8;
        }
    } else {
        drip->flags = flags | 0x18;
    }
    drip->inverseDiameter = 1.0f / (drip->radius + drip->radius);
    drip->accumulator = 0.0f;
    return drip;
}

extern s32 frameTicks;
extern u8 drawBufferIndex;
extern u8 D_800C35EA;
extern void (*D_80089A70[])(f32, f32, f32, f32, f32, f32, void *);
extern s32 (*D_80089AA0[])(void *);
f32 randomUnitFloat(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_151342BC(BloodDrip *drip) {
    f32 *source;
    u8 dead;
    u8 flags;
    f32 position[3];
    s32 target;
    u8 *bones;
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;
    s32 index;
    f32 scale;
    f32 distance;

    dead = 0;
    if (drip->flags & 4) {
        drip->lifetime -= frameTicks;
        if (drip->lifetime < 0) {
            dead = 1;
        }
    }
    flags = drip->flags;
    source = (flags & 8) ? position : &drip->previous.x;
    if (flags & 1) {
        position[0] = *(f32 *)((u8 *)drip->field1C + 0x14);
        position[1] = *(f32 *)((u8 *)drip->field1C + 0x18);
        position[2] = *(f32 *)((u8 *)drip->field1C + 0x1C);
    } else {
        if (flags & 2) {
            if ((*(s32 *)drip->field1C == 0) || (*(s32 *)drip->field1C == 8) || (drip->field18 != *((u8 *)drip->field1C + 0x3B))) {
                effectNodeDestroy(drip);
                return;
            }
            bones = *(u8 **)((u8 *)drip->field1C + 0x1D4);
            if ((bones == NULL) || ((*((u8 *)drip->field1C + 0x74) & 0xF) == 0xF)) {
                drip->flags = flags | 8;
                return;
            }
            target = (s32)((u8 (*)[0x40])bones)[drip->field20];
        } else if (!(flags & 0x10)) {
            index = drawBufferIndex ? 0 : 1;
            target = drip->target[index];
        } else {
            return;
        }
        matrixTransformOffset(drip->offset, position, target);
    }
    deltaX = source[0] - position[0];
    deltaY = source[1] - position[1];
    deltaZ = source[2] - position[2];
    distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
    scale = drip->inverseDiameter * distance + 1.0f;
    drip->accumulator += scale * frameDelta * drip->rate;
    if (drip->accumulator > 7.0f) {
        drip->accumulator = 7.0f;
    }
    if ((drip->flags & 0x20) && (D_800C35EA == 1)) {
        while (drip->accumulator > 1.0f) {
            drip->accumulator -= 1.0f;
        }
    } else {
        while (drip->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = drip->radius + drip->radius;
            fraction = randomUnitFloat();
            if (D_80089A70[drip->emitter] != NULL) {
                randomX = randomUnitFloat();
                randomY = randomUnitFloat();
                D_80089A70[drip->emitter](
                    (position[0] + deltaX * fraction + drip->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + drip->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + drip->radius) - randomUnitFloat() * diameter,
                    deltaX, deltaY, deltaZ, drip);
            }
            drip->accumulator -= 1.0f;
        }
    }
    drip->previous = *(Vec3f *)position;
    drip->flags &= ~8;
    if (!dead) {
        if ((drip->callback != -1) && (D_80089AA0[drip->callback](drip) == 0)) {
            dead = 1;
        }
    }
    if (dead) {
        effectNodeDestroy(drip);
    }
}
s32 func_151346D0(s32 arg0, void *drip, s32 arg2) {
    *((unsigned char *)drip + 0x3A) =
        (unsigned char)(*((unsigned char *)drip + 0x3A) & 0xFFEF);
    return arg0;
}
void func_151346EC(void *effect) {
    func_15169804(effect);
}
void func_1513470C(void *effect) {
    func_15169824(effect);
}
extern void (*D_80089AAC[])(void);

void func_1513472C(BloodState *effect) {
    s32 index;

    index = effect->field3D;
    if (index < 0) {
        index = 0;
    }
    if (index >= 0xA) {
        index = 0;
    }
    D_80089AAC[index]();
}
extern void (*D_80089AD4[])(void);

void func_1513477C(BloodState *effect) {
    s32 index;

    index = effect->field3D;
    if (index < 0) {
        index = 0;
    }
    if (index >= 0xA) {
        index = 0;
    }
    D_80089AD4[index]();
}
typedef struct {
    u8 pad00[0x18];
    u8 field18;
    u8 pad19[3];
    s32 field1C;
    u8 pad20[0x1D];
    u8 field3D;
} Blood347CCState;

typedef struct {
    s32 field00;
    union {
        s32 word;
        u8 bytes[4];
    } field04;
    u8 field08;
    u8 field09;
} Blood347CCEvent;

void func_151347CC(Blood347CCState *effect, Blood347CCEvent *event, u8 eventKind) {
    s32 temp_v0;

    temp_v0 = eventKind; // FAKE: redundant alias of arg2, the later compares read the copy
    if ((eventKind == 0) || (eventKind == 3)) {
        if ((event->field00 == effect->field1C) ||
            (effect->field18 == event->field04.bytes[0])) {
            effectNodeDestroy(effect);
        }
    } else if (temp_v0 == 0x11) {
        if ((effect->field3D == 5) &&
            ((event->field00 == effect->field1C) ||
             (effect->field18 == event->field04.bytes[0]))) {
            effectNodeDestroy(effect);
        }
    } else if (temp_v0 == 0x16) {
        if ((s32)event == effect->field1C) {
            effectNodeDestroy(effect);
        }
    } else if (temp_v0 == 0x2D) {
        temp_v0 = event->field00;
        if (temp_v0 == effect->field1C) {
            effect->field1C = event->field04.word;
            effect->field18 = event->field09;
            return;
        }
        if (effect->field1C != event->field04.word) {
            return;
        }
        effect->field1C = temp_v0;
        effect->field18 = *((u8 *)event + 8);
    }
}
void func_151348F0(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}

typedef struct {
    u8 pad0[0x10];
    f32 *x;
    f32 *y;
    f32 *z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;
    u8 field28;
    s8 callback;
    u8 pad2A[2];
    Vec3f previous;
    f32 inverseDiameter;
    f32 accumulator;
} BloodTrail;

void *func_15134908(void *config, s32 extraSize, u8 arg2, s32 arg3) {
    BloodTrail *trail;
    f32 radius;
    f32 inverseDiameter;

    trail = func_15167A68(0x2A, arg3, extraSize + 0x40, 1, arg2, 1);
    if (trail == 0) {
        return 0;
    }
    *((u8 *)(((s32)config) + 0x16)) |= 2;
    func_10022EC0(((u8 *)trail) + 0x10, config, 0x1C);
    radius = trail->radius;
    inverseDiameter = 1.0f / (radius + radius);
    trail->previous.x = *trail->x;
    trail->previous.y = *trail->y;
    trail->previous.z = *trail->z;
    trail->inverseDiameter = inverseDiameter;
    trail->accumulator = 0.0f;
    return trail;
}

extern s32 (*D_80089B18[])(void *);
extern void (*D_80089AFC[])(f32, f32, f32, f32, f32, f32, void *);

f32 sqrtf(f32);
void func_151349D0(BloodTrail *trail) {
    u8 flags;
    f32 position[3];
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;

    position[0] = *trail->x;
    position[1] = *trail->y;
    position[2] = *trail->z;
    if (trail->flags & 4) {
        if ((trail->callback != -1) && (D_80089B18[trail->callback](trail) == 0)) {
            effectNodeDestroy(trail);
            return;
        }
    }
    flags = trail->flags;
    if (flags & 2) {
        trail->flags = flags & ~2;
    } else {
        f32 scale;
        f32 distance;

        deltaX = trail->previous.x - position[0];
        deltaY = trail->previous.y - position[1];
        deltaZ = trail->previous.z - position[2];
        distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
        scale = trail->inverseDiameter * distance + 1.0f;
        trail->accumulator += scale * frameDelta * trail->rate;
        if (trail->accumulator > 7.0f) {
            trail->accumulator = 7.0f;
        }
        while (trail->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = trail->radius + trail->radius;
            fraction = randomUnitFloat();
            if (D_80089AFC[trail->emitter] != NULL) {
                randomX = randomUnitFloat();
                randomY = randomUnitFloat();
                D_80089AFC[trail->emitter](
                    (position[0] + deltaX * fraction + trail->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + trail->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + trail->radius) - randomUnitFloat() * diameter,
                    deltaX, deltaY, deltaZ, trail);
            }
            trail->accumulator -= 1.0f;
        }
    }
    trail->previous = *(Vec3f *)position;
    if (trail->flags & 1) {
        trail->lifetime -= frameTicks;
        if (trail->lifetime < 0) {
            effectNodeDestroy(trail);
        }
    }
}
void func_15134C98(BloodState *effect, s32 event, u8 eventKind) {
    if (effect->unk28 == 1) {
        func_151BC5A4(effect, event, eventKind);
    }
}
void func_15134CD4(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}
extern f32 D_800A45B0;

s32 func_15134CEC(void *effect) {
    s32 alpha;

    alpha = *(u8 *)((u8 *)effect + 0x2E);
    *(f32 *)((u8 *)effect + 0x70) = (f32) (*(f32 *)((u8 *)effect + 0x70) + (0.125f * frameDelta));
    *(f32 *)((u8 *)effect + 0x74) = (f32) (*(f32 *)((u8 *)effect + 0x74) + (D_800A45B0 * frameDelta));
    *(f32 *)((u8 *)effect + 0x14) += *(f32 *)((u8 *)effect + 0x70) * frameDelta;
    *(f32 *)((u8 *)effect + 0x1C) += *(f32 *)((u8 *)effect + 0x74) * frameDelta;
    if (*(f32 *)((u8 *)effect + 0x14) > 130.0f) {
        return 0;
    }
    alpha -= frameTicks * 2;
    if (alpha < 0) {
        return 0;
    }
    *(u8 *)((u8 *)effect + 0x2E) = (u8) alpha;
    return 1;
}
/* Call context: func_10022EC0: unique active declaration in the allowed source */
/* Call context: func_15167A68: unique active declaration in the allowed source */
void *func_15134DAC(void *config, s32 extraSize) {
    u8 *effect;

    effect = func_15167A68(0x29, 0, extraSize + 0x80, 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(effect + 0x18, config, 0x3C);
    *(s16 *)(effect + 0x54) = -*(s16 *)((u8 *)config + 0x28);
    *(s32 *)(effect + 0x10) = 1;
    *(s32 *)(effect + 0x14) = 0;
    *(f32 *)(effect + 0x70) = 0.0f;
    *(f32 *)(effect + 0x74) = 0.0f;
    *(f32 *)(effect + 0x78) = 0.0f;
    return effect;
}
void func_15135424(s32, s32, s32, s32, s32);
extern s32 (*D_80089B1C[])(void *);
extern f32 (*D_80089B5C[])(void *);
extern void (*D_80089B38[])(void *, void *, void *, void *, f32, void *);
extern s32 (*D_80089B6C[])(void *);
extern f32 frameDeltaInverse;

typedef struct D5HBloodEmitter {
    u8 pad0[0x10];
    s32 flags;
    u8 pad14[4];
    u8 type;
    u8 pad19[3];
    u8 *owner;
    u8 bone;
    u8 pad21[3];
    Vec3f offsetA;
    Vec3f offsetB;
    u8 flags2;
    u8 pad3D;
    s16 reload;
    s16 threshold;
    s16 life;
    u16 pad44;
    s8 cb46;
    s8 cb47;
    s8 cb48;
    u8 pad49[3];
    f32 rate;
    u8 pad50;
    s8 cb51;
    u8 pad52[2];
    s16 timer;
    u8 pad56[2];
    Vec3f pos;
    Vec3f vel;
    f32 count;
    f32 field74;
    f32 frac;
} D5HBloodEmitter;

void func_15134E48(void *node) {
    u8 *owner;
    u8 done;
    D5HBloodEmitter *emitter;
    Vec3f A;
    Vec3f B;
    Vec3f vA;
    Vec3f vB;
    f32 inv;
    f32 fs;
    f32 dec;
    Vec3f pos;
    Vec3f vel;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 ez;
    f32 ey;
    f32 ex;
    u8 *matrix;

    emitter = node;
    done = 0;
    owner = emitter->owner;
    if ((*(s32 *)owner == 0) || (emitter->type != owner[0x3B])) {
        done = 1;
    }
    if (emitter->flags & 1) {
        if (done == 0) {
            if ((*(u8 **)(owner + 0x1D4) != 0) && ((owner[0x74] & 0xF) != 0xF)) {
                matrix = *(u8 **)(owner + 0x1D4) + (emitter->bone << 6);
                emitter->timer -= frameTicks;
                if (emitter->timer < -emitter->threshold) {
                    emitter->timer = emitter->reload;
                    func_15135424((s32)matrix, (s32)&emitter->offsetA, (s32)&emitter->offsetB, (s32)&emitter->pos, (s32)&emitter->vel);
                    if ((emitter->cb46 != -1) && (D_80089B1C[emitter->cb46](emitter) == 0)) {
                        done = 1;
                        emitter->timer = -1;
                    }
                }
                if (emitter->timer > 0) {
                    if (emitter->cb48 != -1) {
                        emitter->field74 = D_80089B5C[emitter->cb48](emitter);
                    }
                    emitter->count += emitter->rate * frameDelta;
                    if (emitter->count > 1.0f) {
                        Vec3f *curPos;
                        Vec3f *curVel;
                        Vec3f *newPos;
                        Vec3f *newVel;

                        curPos = &pos;
                        curVel = &vel;
                        newPos = &A;
                        newVel = &B;
                        inv = 1.0f / emitter->count;
                        fs = emitter->frac + frameDelta;
                        dec = fs * inv;
                        *curPos = emitter->pos;
                        *curVel = emitter->vel;
                        func_15135424((s32)matrix, (s32)&emitter->offsetA, (s32)&emitter->offsetB, (s32)newPos, (s32)newVel);
                        dx = newPos->x - emitter->pos.x;
                        dy = newPos->y - emitter->pos.y;
                        dz = newPos->z - emitter->pos.z;
                        ex = newVel->x - emitter->vel.x;
                        ey = newVel->y - emitter->vel.y;
                        ez = newVel->z - emitter->vel.z;
                        vA.x = dx * frameDeltaInverse;
                        vA.y = dy * frameDeltaInverse;
                        vA.z = dz * frameDeltaInverse;
                        vB.x = ex * frameDeltaInverse;
                        vB.y = ey * frameDeltaInverse;
                        vB.z = ez * frameDeltaInverse;
                        do {
                            if (emitter->cb47 != -1) {
                                D_80089B38[emitter->cb47](curPos, curVel, &vA, &vB, fs, emitter);
                            }
                            {
                                f32 t = inv; // FAKE: a step copied in the loop body keeps the inv loads forwarded (no 20-load block cut), so the hoisted products win the callee-saved FPRs (target: inv f14, dec in memory)

                                pos.x += dx * t;
                                pos.y += dy * t;
                                pos.z += dz * t;
                                vel.x += ex * t;
                                vel.y += ey * t;
                                vel.z += ez * t;
                                fs -= dec;
                                emitter->count -= 1.0f;
                            }
                        } while (emitter->count > 1.0f);
                        emitter->pos = *curPos;
                        emitter->vel = *curVel;
                        emitter->frac = fs;
                    }
                }
            }
        }
        if ((emitter->cb51 != -1) && (D_80089B6C[emitter->cb51](emitter) == 0)) {
            done = 1;
        }
        if (emitter->flags2 & 2) {
            emitter->life -= frameTicks;
            if (emitter->life < 0) {
                done = 1;
            }
        }
    }
    if (done != 0) {
        effectNodeDestroy(emitter);
    }
}
void func_151352EC(void *effect) {
    func_15169804(effect);
}
void func_1513530C(void *effect) {
    func_15169824(effect);
}
/* extern */
extern void (*D_80089B70[])(struct102 *);

void func_100111C8(u16 arg0);
void func_1513532C(struct102 *effect) {
    void (**tbl)(struct102 *) = D_80089B70;
    s32 idx = *(u8 *)((s32)effect + 0x50);
    u16 sound;

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    sound = *(u16 *)((s32)effect + 0x44);
    if (sound != 0) {
        func_100111C8(sound);
        *(u16 *)((s32)effect + 0x44) = 0;
    }
    tbl[idx](effect);
}
extern void (*D_80089B88[])(struct102 *);

void func_151353A8(struct102 *effect) {
    void (**tbl)(struct102 *) = D_80089B88;
    s32 idx = *(u8 *)((s32)effect + 0x50);
    u16 sound;

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    sound = *(u16 *)((s32)effect + 0x44);
    if (sound != 0) {
        func_100111C8(sound);
        *(u16 *)((s32)effect + 0x44) = 0;
    }
    tbl[idx](effect);
}
void matrixTransformOffsets(s32 *, s32 *, s32, s32);

void func_15135424(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp20[2];
    s32 sp18[2];

    sp20[0] = arg1;
    sp20[1] = arg2;
    sp18[0] = arg3;
    sp18[1] = arg4;
    matrixTransformOffsets(sp20, sp18, arg0, 2);
}
void func_1513555C(void *, void *, u8);
void func_151355B8(struct102 *, s32 *, u8);

void func_15135480(void *arg0, void *arg1, u8 arg2) {
    s32 *event;

    event = arg1;
    if (arg2 == 0x2D) {
        if (event[0] == *(s32 *)((u8 *)arg0 + 0x1C)) {
            *(s32 *)((u8 *)arg0 + 0x1C) = event[1];
            *((u8 *)arg0 + 0x18) = *((u8 *)event + 9);
        } else if (event[1] == *(s32 *)((u8 *)arg0 + 0x1C)) {
            *(s32 *)((u8 *)arg0 + 0x1C) = event[0];
            *((u8 *)arg0 + 0x18) = *((u8 *)event + 8);
        }
    }
    switch (*((u8 *)arg0 + 0x50)) {
    case 1:
        func_151355B8(arg0, event, arg2);
        break;
    case 2:
        func_1513555C(arg0, event, arg2);
        break;
    default:
        if (arg2 == 0) {
            if ((event[0] == *(s32 *)((u8 *)arg0 + 0x1C)) || (*((u8 *)event + 4) == *((u8 *)arg0 + 0x18))) {
                if (*(s32 *)((u8 *)arg0 + 0x1C)) {} // FAKE: second owner read keeps the owner load a coloured CSE (v0) right of event[0] in beq
                effectNodeDestroy(arg0);
            }
        }
        break;
    }
}

void func_1513555C(void *effect, void *event, u8 eventKind) {
    if (((eventKind == 0) || (eventKind == 0x12)) &&
        ((*(void **)event == *(void **)((u8 *)effect + 0x1C)) ||
         (*(u8 *)((u8 *)event + 4) == *(u8 *)((u8 *)effect + 0x18)))) {
        effectNodeDestroy(effect);
    }
}
/* Call context: effectNodeDestroy: unique active declaration in the allowed source */

void func_151355B8(struct102 *effect, s32 *event, u8 eventKind) {
    switch (eventKind) {
    case 0:
        if ((event[0] == *(s32 *)((s32)effect + 0x1C)) ||
            (*(u8 *)((s32)event + 4) == *(u8 *)((s32)effect + 0x18))) {
            effectNodeDestroy(effect);
        }
        break;
    case 3:
        if ((event[0] == *(s32 *)((s32)effect + 0x1C)) ||
            (*(u8 *)((s32)event + 4) == *(u8 *)((s32)effect + 0x18))) {
            s32 *p = (s32 *)((s32)effect + 0x10);
            *p &= ~1;
            *p = *p; // ORIG: the target stores the cleared flags twice (sw t6,0x10(a0) at 0x15135640 and again at 0x15135644)
        }
        break;
    }
}
s32 func_15135658(f32 *effect) {
    effect[0x1D] = 1.0f;
    return 1;
}
extern u8 D_800A3FB4;
extern u8 D_800A3FBC;
extern f32 D_800A45B4;

f32 func_15135670(s32 arg0) {
    return (f32)func_151422DC(0, &D_800A3FB4, 0, 0x7D0, 0x3E8,
                             &D_800A3FBC, 0xB7A) * D_800A45B4;
}
typedef struct {
    f32 x, y;
} Blood356D4Position;

typedef struct {
    Blood356D4Position position;
    f32 width, height;
    u8 texture;
    u8 pad11;
    s16 lifetime;
    u16 flags;
    s16 duration, period;
    u8 mode, red, green, blue, alpha, maximum;
    u8 endRed, endGreen, endBlue, endAlpha;
    s32 zero24, zero28, zero2C;
    s32 field30, field34, field38, field3C;
    u8 field40, field41;
    u8 pad42[0x16];
} Blood356D4Particle;

typedef struct {
    s16 owner;
    f32 growth, velocityX, velocityY, field10, field14;
} Blood356D4Motion;

typedef struct {
    u8 value[2];
} Blood356D4Kinds;

extern Blood356D4Kinds D_80089BA0;
extern s32 D_80089BA4;
extern Blood356D4Kinds D_80089BA8;

void *func_151356D4(Blood356D4Position *position, f32 size, f32 arg2, f32 arg3, u8 alpha, u8 endAlpha, s16 owner, s16 lifetime, s16 duration, s16 period, u8 arg10, s32 arg11) {
    void *result;
    Blood356D4Particle particle;
    Blood356D4Motion motion;
    Blood356D4Kinds kinds;
    s32 data;
    f32 scale;
    f32 count;
    Blood356D4Particle spark;
    Blood356D4Kinds sparkKinds;
    s32 flip;

    kinds = D_80089BA0;
    data = D_80089BA4;
    motion.owner = owner;
    motion.growth = (randomUnitFloat() * 100.0f + 100.0f) * size * 0.001f;
    motion.velocityX = randomUnitFloat() * 6.0f * position->x * 0.001f;
    motion.velocityY = randomUnitFloat() * 6.0f * position->y * 0.001f;
    motion.field10 = arg2;
    motion.field14 = arg3;
    particle.position = *position;
    particle.width = size;
    particle.height = size;
    particle.texture = kinds.value[randomU32() & 1];
    particle.lifetime = lifetime;
    flip = (randomU32() & 1) ? 2 : 0;
    particle.flags = ((particle.texture == 0x3A) ? ((randomU32() & 1) ? 4 : 0) : 0) | 9 | flip;
    particle.duration = duration;
    particle.period = period;
    particle.mode = 2;
    particle.red = 0xFF;
    particle.green = 0xFF;
    particle.blue = 0xFF;
    particle.maximum = 0xFF;
    particle.endRed = 0xFF;
    particle.endGreen = 0xFF;
    particle.endBlue = 0xFF;
    particle.zero24 = 0;
    particle.zero28 = 0;
    particle.zero2C = 0;
    particle.field40 = 0;
    particle.field41 = 9;
    particle.field30 = 7;
    particle.field34 = 0x3C;
    particle.field38 = 0x80;
    particle.field3C = 0x20;
    particle.alpha = alpha;
    particle.endAlpha = endAlpha;
    result = func_1515548C(&particle, 3, (s32)&data, 1, 0x18, arg10, arg11);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x70, &motion, 0x18);
        scale = (particle.width + particle.height) * 0.5f;
        count = (randomUnitFloat() * 300.0f + 100.0f) * size * 0.001f;
        spark.lifetime = 0x32;
        spark.flags = 9;
        spark.duration = 0x10;
        spark.period = 0xF;
        spark.mode = 3;
        spark.red = 0xFF;
        spark.green = 0xFF;
        spark.blue = 0xFF;
        spark.alpha = alpha;
        spark.maximum = 0xFF;
        spark.endRed = 0xFF;
        spark.endGreen = 0xFF;
        spark.endBlue = 0xFF;
        spark.endAlpha = endAlpha;
        spark.zero24 = 0;
        spark.zero28 = 0;
        spark.zero2C = 0;
        spark.field40 = 0;
        spark.field41 = 9;
        spark.field30 = 7;
        spark.field34 = 0x3C;
        spark.field38 = 0x40;
        spark.field3C = 0;
        spark.width = (randomUnitFloat() * 120.0f + 80.0f) * (size * scale) * 0.0001f;
        spark.height = (randomUnitFloat() * 120.0f + 80.0f) * (size * scale) * 0.0001f;
        while (count > 1.0f) {
            sparkKinds = D_80089BA8;
            {
                s16 angle;
                f32 cosine;
                f32 sine;
                f32 distance;

                angle = randomU32() & 0xFF;
                cosine = byteAngleSin(angle - 0x40);
                sine = byteAngleSin(angle);
                distance = (randomUnitFloat() * 300.0f + 1300.0f) * scale * 0.001f;
                spark.position.x = position->x + distance * sine;
                spark.position.y = position->y + distance * cosine;
            }
            spark.texture = sparkKinds.value[randomU32() & 1];
            spark.flags &= ~6;
            if (randomU32() & 1) {
                spark.flags |= 2;
            }
            if (randomU32() & 1) {
                spark.flags |= 4;
            }
            func_1515548C(&spark, 0, 0, 0, 0, arg10, arg11);
            count -= 1.0f;
        }
    }
    return result;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct {
    f32 x;
    f32 y;
} Blood135BF8Vec2;

typedef struct {
    s16 timer;
    f32 spin;
    Blood135BF8Vec2 velocity;
    f32 gravity;
    f32 spinScale;
} Blood135BF8Motion;

s32 func_15135BF8(u8 *effect) {
    s32 inBounds = 1;
    Blood135BF8Motion *motion;

    motion = (Blood135BF8Motion *)(effect + 0x70);
    if (motion->timer > 0) {
        motion->timer -= frameTicks;
        *(f32 *)(effect + 0x10) += motion->velocity.x * frameDelta;
        *(f32 *)(effect + 0x14) += motion->velocity.y * frameDelta;
        *(f32 *)(effect + 0x18) += motion->spin * frameDelta;
        *(f32 *)(effect + 0x1C) += motion->spin * frameDelta;
    } else {
        Blood135BF8Vec2 average;

        average = motion->velocity;
        *(f32 *)(effect + 0x14) += motion->velocity.y * frameDelta +
                                 motion->gravity * frameDelta * frameDelta * 0.5f;
        motion->velocity.y += motion->gravity * frameDelta;
        average.x += motion->velocity.x;
        average.y += motion->velocity.y;
        average.x *= 0.5f;
        average.y *= 0.5f;
        {
            f32 spin = fabsf(average.x) * motion->spinScale;

            *(f32 *)(effect + 0x18) += spin * frameDelta;
            *(f32 *)(effect + 0x1C) += spin * frameDelta;
        }
    }
    if (*(f32 *)(effect + 0x10) > 200.0f || *(f32 *)(effect + 0x10) < -200.0f ||
        *(f32 *)(effect + 0x14) > 200.0f || *(f32 *)(effect + 0x14) < -200.0f) {
        inBounds = 0;
    }
    return inBounds;
}
s32 func_15046460(Vec3f *, u16, f32, Game71820Hit *);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_151DB5D0(u8, void *, f32 *, f32, f32, f32, f32, s32, s32, s32,
                   s32, s32, u8, s32);
void *particleSpawn(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32,
                   f32, s32, s32, s32, s32, u8, s32);

void func_15135DD0(f32 *origin, f32 *target, f32 scatter, u8 arg3, s32 arg4) {
    Vec3f direction;
    s32 drops;
    Vec3f position;
    Game71820Hit hit;
    s32 count;
    Vec3f velocity;
    f32 speed;
    s16 life;
    u32 angle;

    hit.object = 0;
    hit.flags = 0;
    hit.active = 0;
    hit.field20 = 0;
    hit.height = -10000.0f;
    direction.x = target[0] - origin[0];
    direction.y = target[1] - origin[1];
    direction.z = target[2] - origin[2];
    position.x = origin[0];
    position.y = 10000.0f;
    position.z = origin[2];
    if (func_15046460(&position, 0, origin[1], &hit) != 0 && hit.active == 3) {
        drops = (randomU32() % 11) + 10;
        for (; drops > 0; drops--) {
            speed = ((randomUnitFloat() * 67.0f) + 86.0f) * 0.001f;
            velocity.x = direction.x * speed;
            velocity.y = direction.y * speed;
            velocity.z = direction.z * speed;
            life = (randomU32() % 52) + 0x63;
            func_151DB5D0(0, origin, &velocity.x, (randomUnitFloat() * 50.0f) + 30.0f, (randomUnitFloat() * 0) + 1.01f, // ORIG: the target multiplies the second random value by 0.0f (mtc1 zero,ft0 at 0x15135FAC; mul.s ft1,fs1,ft0 at 0x15135FBC) before adding 1.01f
                          1.0f, randomUnitFloat() * 0.041f, life, (randomU32() % 156) + 0x64, life,
                          0xFF / life, 1, arg3, arg4);
        }
    } else {
        {
            Vec3f offset;

            count = (randomU32() % 5) + 3;
            for (; count > 0; count--) {
                {
                    f32 offsetSpeed;
                    u32 offsetAngle;

                    offsetSpeed = ((randomUnitFloat() * 618.0f) + 201.0f) * 0.001f;
                    offsetAngle = randomU32();
                    yawPitchRadiusToVector(offsetAngle & 0xFF, (randomU32() & 0x7F) - 0x3F, scatter, &offset);
                    offset.x += direction.x * offsetSpeed;
                    offset.y += direction.y * offsetSpeed;
                    offset.z += direction.z * offsetSpeed;
                }
                particleSpawn(origin, &offset.x, randomUnitFloat() * 1.013f, (randomU32() % 21) + 0x14,
                              (randomU32() % 101) + 0x64, (randomUnitFloat() * 4.2000003f) + 1.9f,
                              (randomU32() % 3) + 3, 0, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg3, arg4);
            }
        }
        {
            Vec3f spread;

            count = (randomU32() % 11) + 10;
            for (; count > 0; count--) {
                {
                    f32 spreadSpeed;

                    spreadSpeed = randomUnitFloat() * 200.0f * 0.001f;
                    angle = randomU32();
                    yawPitchRadiusToVector(angle & 0xFF, (randomU32() & 0x7F) - 0x3F, scatter, &spread);
                    spread.x += direction.x * spreadSpeed;
                    spread.y += direction.y * spreadSpeed;
                    spread.z += direction.z * spreadSpeed;
                }
                func_151D9014(origin, &spread.x, 0, (randomUnitFloat() * 0.147f) + -0.30200002f,
                              (randomU32() % 52) + 0x1F, (randomU32() % 101) + 0x9B,
                              (randomUnitFloat() * 50.0f) + 50.0f, 0, 1.0f, 1.0f, 0, 0, 1, 0, arg3, arg4);
            }
        }
    }
}


typedef struct Blood364Actor {
    u8 unknown0[0x14];
    Vec3f position;
} Blood364Actor;

typedef struct Blood364Hit {
    f32 height;
    s16 vertices[9];
    u8 unknown16[2];
    s32 handle;
    u8 flags;
    u8 type;
    u8 unknown1E[2];
    void *surface;
} Blood364Hit;

void collisionHitFromState(void *, void *);
void func_151D9B8C(u8, f32, s32, void *, f32 *, s32, s32, s32, s32, u8, s32);
s32 collisionFindGround(f32 *, u16, f32, void *);

void func_15136404(Blood364Actor *actor, f32 radius, u8 kind, s32 mode) {
    f32 area;
    f32 count;
    Blood364Hit hit;
    Vec3f probe;
    Vec3f output;
    u32 random;

    if (actor != NULL) {
        area = 3.1415927f * radius * radius;
        count = ((randomUnitFloat() * 305.0f) + 108.0f) * 1e-6f * area;
        collisionHitFromState(&hit, actor);
        if (count > 1.0f) {
            do {
                random = randomU32();
                yawRadiusToXZOffset((s16)(random & 0xFF), randomUnitFloat() * radius, &probe.x, &probe.z);
                probe.x += actor->position.x;
                probe.z += actor->position.z;
                probe.y = actor->position.y + 500.0f;
                if (collisionFindGround(&probe.x, 0, actor->position.y - 5000.0f, &hit) != 0 && hit.type != 3) {
                    output.x = probe.x;
                    output.y = hit.height;
                    output.z = probe.z;
                    area = randomUnitFloat();
                    random = randomU32();
                    func_151D9B8C(0, area * 20.0f + 10.0f, ((random % 101) + 100) & 0xFF, hit.vertices,
                                  &output.x, (randomU32() % 201) + 400, 1, 1, 0, kind, mode);
                }
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
}

typedef struct {
    s32 values[4];
} Blood36698Kinds;

typedef struct {
    u8 kind;
    u8 pad01;
    s16 mode;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 scale14;
    f32 scale18;
    Vec3f position;
    Vec3f velocity;
    Vec3f scale;
    s32 flags;
    u8 field44;
    u8 field45;
    u8 unknown46[0x12];
} Blood36698Descriptor;

extern Blood36698Kinds D_80089BAC;
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32,
                    s32, s32, s32, s32, u8, s32, u8, s32);

void *func_15136698(f32 size, f32 growthRate, u8 arg2, u8 arg3, s16 lifetime, s32 arg5, void *position, u8 arg7, u8 arg8, u8 arg9, s32 arg10) {
    u8 *result;
    Blood36698Descriptor descriptor;
    f32 rate;
    Blood36698Kinds kinds;
    s32 option;
    s32 intensity;
    s32 mode;
    u32 random1;
    u32 random0;

    kinds = D_80089BAC;
    rate = growthRate;
    descriptor.kind = kinds.values[randomU32() & 3];
    if (arg7 != 0) {
        mode = 2;
    } else {
        mode = 1;
    }
    descriptor.mode = mode + 0x300;
    descriptor.field08 = 0;
    descriptor.field0C = 0;
    descriptor.color[0] = 0;
    descriptor.color[1] = 0;
    descriptor.color[2] = 0;
    descriptor.color[3] = 0xFF;
    descriptor.scale18 = size;
    descriptor.scale14 = size;
    descriptor.position = *(Vec3f *)position;
    descriptor.flags = 0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    if (lifetime == -1) {
        descriptor.lifetime = 0x12C;
    } else {
        descriptor.lifetime = lifetime + 0x20;
        descriptor.flags = 1;
    }
    descriptor.field44 = arg2;
    descriptor.field45 = arg3;
    if (arg8 != 0) {
        option = 3;
        intensity = 0xFF;
    } else {
        option = 0;
        intensity = 0;
    }
    random0 = randomU32();
    random1 = randomU32();
    result = func_1513D594((s32)&descriptor, 0, 0, 0x1A, 0,
                          (random1 & 1) + (random0 & 1),
                          randomU32() & 0xFF, 500.0f, 500.0f, 0,
                          arg5, option, intensity, 0, 4, arg9, arg10);
    if (result != 0) {
        func_10022EC0(result + 0x128, &rate, 4);
    }
    return result;
}

s32 func_151368A8(struct102 *effect) {
    s16 life = *(s16 *)((s32)effect + 0x1C);
    f32 *growth = (f32 *)((s32)effect + 0x128);

    if (life < 0x20) {
        s32 alpha = life * 8;
        if (alpha < *(u8 *)((s32)effect + 0x5C)) {
            *(u8 *)((s32)effect + 0x5C) = alpha;
        }
    }
    *(f32 *)((s32)effect + 0x2C) += *growth * frameDelta;
    *(f32 *)((s32)effect + 0x30) += *growth * frameDelta;
    return 1;
}
typedef struct {
    s32 field00;
    s16 field04;
    s8 field06;
    u8 pad07;
    s32 field08;
    s32 field0C;
    u8 bytes10[8];
    s32 field18;
    u8 tailPad[0xC];
} Blood6918Packet;


void func_15136918(f32 arg0, u8 arg1, u8 arg2, s16 lifetime, s16 arg4,
                   void *arg5, f32 *arg6, u8 arg7, s32 arg8) {
    Blood6918Packet packet;
    f32 *position;
    f32 scale;

    position = arg6;
    scale = arg0;
    packet.field06 = 0x55;
    packet.field00 = 0x300;
    packet.field08 = 0;
    packet.field0C = 0;
    packet.bytes10[0] = arg1;
    packet.bytes10[1] = arg2;
    packet.bytes10[2] = 0;
    packet.bytes10[3] = 0;
    packet.bytes10[4] = 0;
    packet.bytes10[5] = 0;
    packet.field18 = 0x280001;
    packet.bytes10[6] = 1;
    packet.bytes10[7] = 1;
    if (lifetime == -1) {
        packet.field04 = 0x12C;
    } else {
        packet.field00 = 0x301;
        packet.field04 = lifetime + 0x20;
    }
    func_1513C73C((s32) &packet.field00, 0xD, 0, (s32) arg5, position[0], position[1],
                  position[2], scale, scale, arg4, 0, 0, arg7, arg8);
}
s32 func_15136A1C(BloodState *effect) {
    s16 life = effect->unk1C;

    if (life < 0x20) {
        s32 alpha = life * 8;
        if (alpha < effect->unk28) {
            effect->unk28 = alpha;
        }
    }
    return 1;
}
extern f32 D_800A461C;
extern f32 D_800A4620;

void func_15136A50(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 arg5) {
    struct {
        s32 x;
        s32 y;
        s32 z;
        f32 scale;
        f32 speed;
        s16 amount;
        s8 kind;
        s8 count;
        s8 mode;
        s8 sentinel;
    } packet;

    packet.x = arg0;
    packet.y = arg1;
    packet.z = arg2;
    packet.scale = D_800A461C;
    packet.speed = D_800A4620;
    packet.amount = arg3;
    packet.kind = 5;
    packet.count = 5;
    packet.mode = 2;
    packet.sentinel = -1;

    func_15134908(&packet.x, 0, arg4, arg5);
}
void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32,
                   f32, s32, s32, s32, s32, u8, s32);
extern f32 D_800A4624;
extern f32 D_800A4628;
extern f32 D_800A462C;

void func_15136AE4(f32 x, f32 y, f32 z, f32 directionX, f32 directionY,
                   f32 directionZ, void *effect) {
    f32 position[3];
    f32 velocity[3];
    f32 speed;
    f32 random3;
    u32 random2;
    u32 random1;
    f32 random0;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    speed = ((randomUnitFloat() * 112.0f) + 247.0f) * D_800A4624;
    velocity[0] = -directionX * speed;
    velocity[1] = -directionY * speed;
    velocity[2] = -directionZ * speed;
    random0 = randomUnitFloat();
    random1 = randomU32();
    random2 = randomU32();
    random3 = randomUnitFloat();
    func_151D9014(position, velocity, 0, (random0 * D_800A4628) + D_800A462C,
                   (random1 & 0xF) + 0x19, (random2 % 101U) + 0x9B,
                   (random3 * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, *(u8 *)((u8 *)effect + 0xC),
                   *(u8 *)((u8 *)effect + 1));
}
typedef struct Blood36C3CActor {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[0x147];
    f32 unk14C;
    f32 unk150;
} Blood36C3CActor;

typedef struct {
    f32 offset[3];
    u16 kind;
    u8 style;
    u8 pad0F;
} BloodProfile;

typedef struct Blood36C3CHit {
    f32 height;
    u8 geometry[0x20];
} Blood36C3CHit;

typedef struct Blood36C3CSpray {
    s32 countBase;
    s32 countRange;
    Vec3f origin;
    s16 angleBase;
    s16 angleRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 maxDistance;
    f32 sizeBase;
    f32 sizeRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 kind;
} Blood36C3CSpray;

s32 func_15134070();
void func_1513A24C(Vec3f *, s32 *, f32 *, s32, f32, u8, u8, u8 *, void *,
                   u8, s32);
void func_15150D1C(Blood36C3CSpray *, u8, s32);
void func_151A9834(Vec3f *, f32, f32, void *, s32, u8, s8 *, u8, s32);
void func_151C61A0(s32, s32, u8, s32);
void func_1513A48C(Vec3i *, u8, s32);
extern s32 *D_80089A20[];
extern f32 D_800A3C30;
extern s32 D_800A3F14[];
extern s32 D_800A3F64[];
extern BloodProfile fragmentEffectProfiles[];
extern BloodProfile D_800A3FF8;
extern BloodProfile D_800A40C8;
extern BloodProfile D_800A40F8;
extern f32 D_800A4630;

void func_15136C3C(Blood36C3CActor *actor, u8 arg1, u8 arg2, u8 arg3, u8 arg4,
                   u8 arg5, u8 arg6, s32 arg7) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 halfHeight;
    Blood36C3CHit hit;
    s32 kind;
    Blood36C3CSpray spray;
    s8 heavy;

    if (actor == NULL) {
        return;
    }
    halfHeight = (actor->unk14C + actor->unk150) * 0.5f;
    func_1515C244(actor, &position, &unused0, &unused1);
    kind = func_15134070(actor);
    if (kind == 0x63) {
        return;
    }
    collisionHitFromState(&hit, actor);
    if (arg3 != 0) {
        func_1513A24C(&position, D_80089A20[kind], &D_800A3C30,
                      ((arg5 != 0) || ((kind == 4) && (actor->unk4 != 0x16)))
                          ? D_800A3F14[kind] - 2
                          : D_800A3F14[kind],
                      halfHeight, kind, D_800A3F64[kind], (u8 *)actor, &hit, arg6,
                      arg7);
    }
    if (fragmentEffectProfiles[kind].style == 2) {
        return;
    }
    if (arg1 != 0) {
        spray.countBase = 0xC;
        spray.countRange = 3;
        spray.origin = position;
        spray.angleBase = 0;
        spray.angleRange = 0xFF;
        spray.pitchBase = -0x40;
        spray.pitchRange = 0x45;
        spray.lifeBase = 0x96;
        spray.lifeRange = 0x64;
        spray.maxDistance = D_800A4630;
        spray.sizeBase = 25.0f;
        spray.sizeRange = 10.0f;
        if ((&D_800A3FF8 == &fragmentEffectProfiles[kind]) || (&D_800A40C8 == &fragmentEffectProfiles[kind]) ||
            (&D_800A40F8 == &fragmentEffectProfiles[kind])) {
            spray.kind = 1;
        } else {
            spray.kind = 0;
        }
        func_15150D1C(&spray, arg6, arg7);
    }
    if (arg2 != 0) {
        if ((&D_800A3FF8 == &fragmentEffectProfiles[kind]) || (&D_800A40C8 == &fragmentEffectProfiles[kind]) ||
            (&D_800A40F8 == &fragmentEffectProfiles[kind])) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        func_151A9834(&position, position.y - 300.0f, 300.0f, &hit,
                      (randomU32() % 6U) + 0x12, 0, &heavy, arg6, arg7);
    }
    if (arg4 != 0) {
        if ((&D_800A3FF8 == &fragmentEffectProfiles[kind]) || (&D_800A40C8 == &fragmentEffectProfiles[kind])) {
            func_151C61A0((s32)&position, (s32)&hit, arg6, arg7);
        } else {
            func_1513A48C((Vec3i *)&position, arg6, arg7);
        }
    }
}
void func_151DC034(void *, f32, u8, s16, u8, u8, s32);
u8 func_15137C64(Vec3f *, Vec3f *, Vec3f *, s32, s32, Vec3f *, Vec3f *, Vec3f *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_15145C90(s32);
extern u8 multiplayerActive;

void func_15136F50(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, u8 arg3, u8 arg4, s32 arg5) {
    Vec3f start;
    Vec3f end;
    Vec3f direction;
    Vec3f right;
    Vec3f up;
    u8 result;
    u8 spray;
    u8 decals;

    spray = 1;
    decals = 1;
    result = func_15137C64(&start, &end, &direction, (s32)&right, (s32)&up, arg0, arg1, arg2);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        spray = 0;
        decals = 0;
    }
    func_151DC034(&start, randomUnitFloat() * 192.0f + 192.0f, randomU32() % 101U + 0x9B,
                  (randomU32() & 7) + 0xF, arg3, arg4, arg5);
    {
        s32 count;
        f32 sinv;
        f32 cosv;
        Vec3f velocity;
        f32 scale;

        for (count = (randomU32() & 3) + 4; count > 0; count--) {
            scale = randomUnitFloat() * 0.0929f + 0.0643f;
            yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 50.0f, &cosv, &sinv);
            velocity.x = (direction.x * 100.0f + right.x * cosv + up.x * sinv) * scale;
            velocity.y = (direction.y * 100.0f + right.y * cosv + up.y * sinv) * scale;
            velocity.z = (direction.z * 100.0f + right.z * cosv + up.z * sinv) * scale;
            func_151DB5D0(arg3, &end, &velocity.x, randomUnitFloat() * 80.0f + 120.0f, 1.033618f, 0.959544f,
                          randomUnitFloat() * 0, randomU32() % 31U + 0x1E, randomU32() % 156U + 0x64, 0x2E, 5, 0,
                          arg4, arg5);
        }
    }
    if (spray != 0) {
        s16 i;
        f32 sin2;
        f32 cos2;
        Vec3f offset;

        i = (randomU32() & 3) + 4;
        while (i != 0) {
            yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 2 + 6.0f, &cos2, &sin2); // ORIG: mul.s by a materialised 2.0f at 0x15137298 (x * 2.0f folds to add.s)
            offset.x = right.x * cos2 + up.x * sin2;
            offset.y = right.y * cos2 + up.y * sin2;
            offset.z = right.z * cos2 + up.z * sin2;
            particleSpawn(&start.x, &offset.x, 0.0f, randomU32() % 6U + 8, 0xFF,
                          randomUnitFloat() * 1.3000001f + 1.9f, randomU32() % 3U + 4, 0, 1.0f, 1.0f, 1,
                          arg3, 0, 0x10, 0xF, 0, arg4, arg5);
            i--;
        }
    }
    if (decals != 0 && multiplayerActive != 0) {
        s32 k;
        f32 x;
        f32 y;
        f32 z;
        f32 sin3;
        f32 cos3;
        s16 vertices[9];
        Vec3f point;
        f32 dist;
        s32 object;

        k = (randomU32() & 3) + 3;
        while (k != 0) {
            yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 140.0f, &cos3, &sin3);
            x = direction.x * 100.0f + right.x * cos3 + up.x * sin3;
            y = direction.y * 100.0f + right.y * cos3 + up.y * sin3;
            z = direction.z * 100.0f + right.z * cos3 + up.z * sin3;
            if (func_150AC9C0(end.x, end.y, end.z, x, y, z, NULL, vertices, &point.x, &point.y, &point.z, &dist,
                              &object, NULL, 0.0f) != 0 &&
                func_15145C90(object) != 0 && dist < 1999.0f) {
                func_151D9B8C(arg3, randomUnitFloat() * 16.0f + 25.0f, (randomU32() % 156U + 0x64) & 0xFF, vertices,
                              &point.x, randomU32() % 101U + 0x64, 1, 1, 1, arg4, arg5);
            }
            k--;
        }
    }
}
typedef struct BloodImpactActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x6F];
    u8 flags74;
    u8 pad75[0x8F];
    u8 state104;
    u8 pad105[0x20];
    u8 state125;
    u8 pad126[0xA4];
    u8 count;
    u8 pad1CB[9];
    void *transforms;
} BloodImpactActor;

void func_15136F50(Vec3f *, Vec3f *, Vec3f *, u8, u8, s32);
void func_151C329C(void *, u8, s32);
void func_151C577C(Vec3f *, Vec3f *, Vec3f *, u8, u8, u8, u8, s32);

void func_15137610(BloodImpactActor *actor, Vec3f *position, Vec3f *arg2,
                   Vec3f *arg3, u8 arg4, s32 arg5) {
    s32 mode;

    if (actor != 0) {
        if (actor->transforms == 0 || (actor->flags74 & 0xF) == 0xF ||
            (s32)actor->count <= 0) {
            return;
        }
        mode = actor->kind;
        switch (mode) {
            case 5:
            case 0xAD:
            case 0xAE:
            case 0xAF:
                mode = 3;
                break;
            case 0x5B:
            case 0x70:
            case 0xA6:
            case 0xB2:
            case 0xB4:
                func_151036B4(position, arg4, arg5);
                mode = 2;
                break;
            case 0x28:
            case 0x77:
            case 0x8A:
            case 0x8C:
                if ((randomU32() & 1) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x42:
                if ((randomU32() & 3) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x5A:
            case 0x5F:
            case 0x74:
            case 0x75:
            case 0x7A:
            case 0x8D:
            case 0xB1:
                mode = actor->state125;
                if (mode == 0xFF) {
                    if ((randomU32() & 0x1F) == 0) {
                        mode = 1;
                        break;
                    }
                } else if (mode == 0 && actor->state104 == 0) {
                    mode = 1;
                    break;
                }
                return;
            default:
                if (actor->state125 == 0 && actor->state104 == 0) {
                    mode = 0;
                } else {
                    return;
                }
                break;
        }
    } else {
        mode = 0;
    }
    switch (mode) {
        case 1:
            func_151C577C(position, arg2, arg3, 1, 1, 1, arg4, arg5);
            return;
        case 2:
            func_151C329C(position, arg4, arg5);
            return;
        case 3:
            func_15136F50(position, arg2, arg3, 1, arg4, arg5);
            return;
        default:
        case 0:
            func_15136F50(position, arg2, arg3, 0, arg4, arg5);
            return;
    }
}
typedef struct Blood3783CHit {
    f32 height;
    u8 geometry[0x18];
    u8 flags;
    u8 pad1D[7];
} Blood3783CHit;

typedef void *(*Blood3783CSpawn)(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32,
                                 s32, s32, s32, f32, s32, s32, s32, s32);

s32 func_1514672C(f32 *);
void func_15145A50(void *);
void *func_151B5BF0(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s32, s32,
                    s32, f32, s32, s32, s32, s32);
void *func_151B6010(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s32, s32,
                    s32, f32, s32, s32, s32, s32);
extern f32 D_800A481C;
extern f32 D_800A4820;
extern f32 D_800A4824;


void func_1513783C(Blood36C3CActor *actor, u8 arg1, s32 arg2) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 halfHeight;
    Vec3f probe;
    Blood3783CHit hit;
    s32 kind;
    u8 heavy;
    Vec3f origin;
    Vec3f velocity;
    Vec3f rotation;
    Vec3f spin;
    Blood3783CSpawn spawn;

    if (actor == NULL) {
        return;
    }
    kind = func_15134070(actor);
    if (kind == 0x63) {
        return;
    }
    halfHeight = (actor->unk14C + actor->unk150) * 0.5f;
    func_1515C244(actor, &position, &unused0, &unused1);
    collisionHitFromState(&hit, actor);
    probe.x = position.x;
    probe.y = position.y + 100.0f;
    probe.z = position.z;
    if (func_1514672C(&probe.x) == 0) {
        return;
    }
    if (collisionFindGround(&probe.x, 0, probe.y - 500.0f, &hit) != 0) {
        if (hit.flags & 1) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        probe.y = hit.height;
    } else {
        heavy = 0;
        probe = position;
    }
    func_1513A24C(&position, D_80089A20[kind] + 2, &D_800A3C30,
                  D_800A3F14[kind] - 2, halfHeight, kind, D_800A3F64[kind],
                  (u8 *)actor, &hit, arg1, arg2);
    if (fragmentEffectProfiles[kind].style != 2) {
        func_1513A48C((Vec3i *)&position, arg1, arg2);
        if (heavy != 0) {
            func_15136698(((randomUnitFloat() * 25.0f) + 75.0f) * D_800A481C,
                          ((randomUnitFloat() * 106.0f) + 75.0f) * D_800A4820,
                          (randomU32() % 101U) + 0x9B,
                          (randomU32() % 101U) + 0x64,
                          (randomU32() % 56U) + 0xCB, (s32)hit.geometry,
                          &probe, 1, 1, arg1, arg2);
            if (randomU32() & 1) {
                spawn = func_151B5BF0;
            } else {
                spawn = func_151B6010;
            }
            origin.x = probe.x;
            velocity.x = 0.0f;
            origin.y = probe.y + 10.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
            origin.z = probe.z;
            rotation.x = randomUnitFloat() * 360.0f;
            rotation.y = randomUnitFloat() * 360.0f;
            rotation.z = randomUnitFloat() * 360.0f;
            spin.x = 0.0f;
            spin.y = 0.0f;
            spin.z = 0.0f;
            spawn(&origin, &velocity,
                  ((randomUnitFloat() * 101.0f) + 600.0f) * D_800A4824, &rotation,
                  &spin, 0.0f, 1000, 0xFF, 0xFF, 1.0f, 3, 0, arg1, arg2);
        }
    }
    func_15145A50(actor);
}
s32 vec3Normalize(Vec3f *, Vec3f *, f32 *, f32 *);
s32 func_15146078(void *, void *, void *);

u8 func_15137C64(Vec3f *start, Vec3f *end, Vec3f *direction,
                    s32 arg3, s32 arg4, Vec3f *from,
                    Vec3f *to, Vec3f *directionIn) {
    f32 unused0;
    f32 unused1;

    if (from != 0 && to != 0) {
        *start = *from;
        *end = *to;
    } else if (from != 0) {
        *start = *from;
        *end = *from;
    } else if (to != 0) {
        *start = *to;
        *end = *to;
    } else {
        return 0;
    }
    if (directionIn == 0) {
        direction->x = end->x - start->x;
        direction->y = end->y - start->y;
        direction->z = end->z - start->z;
        if (vec3Normalize(direction, direction, &unused0, &unused1) == 0) {
            return 0;
        }
    } else {
        *direction = *directionIn;
    }
    if (func_15146078(direction, (void *)arg3, (void *)arg4) == 0) {
        return 2;
    }
    return 1;
}
f32 randomUnitFloat();                                /* extern */
extern f32 D_800A4828;

s32 func_15137E10(void *effect) {
    *(f32 *)((u8 *)effect + 0x74) = (f32) (((randomUnitFloat() * 50.0f) + 580.0f) * D_800A4828);
    return 1;
}
typedef struct BloodStruct259 { u8 pad0[0x74]; f32 unk74; } struct259;
void func_15137F30(f32 *, f32 *, f32 *, f32 *, f32, struct259 *, f32 *, f32 *,
                   f32 *, f32 *, s16 *, u8 *, f32 *);
void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32,
                   f32, s32, s32, s32, s32, u8, s32);

void func_15137E60(void *arg0, void *arg1, void *arg2, void *arg3, f32 time,
                   u8 *trail) {
    f32 position[3];
    f32 direction[3];
    f32 vector[3];
    f32 value;
    s16 count;
    u8 alpha;
    f32 scale;

    func_15137F30(arg0, arg1, arg2, arg3, time, (struct259 *)trail, position, direction,
                   vector, &value, &count, &alpha, &scale);
    func_151D9014(position, vector, 0, value, count, alpha, scale, 0,
                   1.0f, 1.0f, 1, 0, 1, 0, trail[0xC], trail[1]);
}
extern f32 D_800A482C;

void func_15137F30(
    f32 *positionA, f32 *positionB, f32 *velocityA, f32 *velocityB,
    f32 time, struct259 *trail,
    f32 *startPosition, f32 *endPosition, f32 *velocity,
    f32 *value, s16 *count, u8 *alpha, f32 *scale)

{
    startPosition[0] = (velocityA[0] * time) + positionA[0];
    startPosition[1] = (velocityA[1] * time) + positionA[1];
    startPosition[2] = (velocityA[2] * time) + positionA[2];
    endPosition[0] = (velocityB[0] * time) + positionB[0];
    endPosition[1] = (velocityB[1] * time) + positionB[1];
    endPosition[2] = (velocityB[2] * time) + positionB[2];
    velocity[0] = (endPosition[0] - startPosition[0]) * trail->unk74;
    velocity[1] = (endPosition[1] - startPosition[1]) * trail->unk74;
    velocity[2] = (endPosition[2] - startPosition[2]) * trail->unk74;

    *value = ((randomUnitFloat() * 217.0f) + (-456.0f)) * D_800A482C;
    *count = (randomU32() % 31U) + 0x1E;
    *alpha = (randomU32() % 156U) + 0x64;
    *scale = (randomUnitFloat() * 35.0f) + 40.0f;
}
typedef struct {
    u8 pad_0[0x3B];
    u8 field_3B;
    u8 pad_3C[0x38];
    u8 field_74;
    u8 pad_75[0xD7];
    f32 field_14C;
    f32 field_150;
    u8 pad_154[0x80];
    u8 *field_1D4;
} Blood1380B4State;


/*
 * Descriptive role: actor_transform_effect_profile_offset.
 * Transforms the profile's first three floats through actorMatrices +0x300.
 * Returns zero without writing outPosition when actor +0x1D4 is null or
 * (+0x74 & 0xF) is 0xF; otherwise returns one. The descriptor's fourth word
 * contains packed selector/variant data, not another offset component.
 */
s32 func_151380B4(Blood1380B4State *actor, s32 effectProfileIndex, f32 *outPosition) {
    u8 *actorMatrices;

    actorMatrices = actor->field_1D4;
    if (actorMatrices == 0) {
        return 0;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return 0;
    }
    matrixTransformOffset(fragmentEffectProfiles[effectProfileIndex].offset, outPosition, (s32)(actorMatrices + 0x300));
    return 1;
}
extern BloodProfile D_800A4058;
extern BloodProfile D_800A4068;
extern u8 D_1000EBC4;
void *func_15134DAC(void *, s32);

void func_15138120(Blood1380B4State *actor, s32 profile, u8 arg2) {
    struct {
        u8 color;
        u8 pad01[3];
        Blood1380B4State *owner;
        s8 type;
        u8 pad09[3];
        f32 values[6];
        s8 mode;
        u8 pad25;
        s16 width;
        s16 height;
        s16 alpha;
        s16 sound;
        s8 count;
        s8 amount;
        s8 loop;
        u8 pad31[3];
        f32 scale;
        s8 byte38;
        s8 byte39;
    } packet;

    if (fragmentEffectProfiles[profile].style == 2) {
        return;
    }
    packet.color = actor->pad_0[0x3B];
    packet.owner = actor;
    if (arg2) {
        packet.type = 0xC;
    } else {
        packet.type = 1;
    }
    packet.mode = 2;
    packet.width = 0x28;
    packet.height = 0x10;
    packet.values[0] = 0.0f;
    packet.values[1] = 0.0f;
    packet.values[2] = 0.0f;
    packet.values[3] = 0.0f;
    packet.values[5] = 0.0f;
    packet.values[4] = 20.0f;
    if (&D_800A4058 == &fragmentEffectProfiles[profile] || &D_800A4068 == &fragmentEffectProfiles[profile]) {
        packet.alpha = (*(s32 *)((u8 *)actor + 0x94) & 0xE) ? 0x78 : 0xF0;
    } else {
        packet.alpha = 0x258;
    }
    packet.count = 5;
    if (fragmentEffectProfiles[profile].style == 0) {
        packet.amount = 5;
    } else {
        packet.amount = 6;
    }
    packet.loop = -1;
    packet.byte38 = 0;
    packet.byte39 = -1;
    packet.scale = 1.0f;
    packet.sound = (s16)func_1000FA64(0x4FE,
        (s16)(s32)*(f32 *)((u8 *)actor + 0x14),
        (s16)(s32)*(f32 *)((u8 *)actor + 0x18),
        (s16)(s32)*(f32 *)((u8 *)actor + 0x1C),
        0x5DC0, 0x258, 0x12C, &D_1000EBC4, 0x78, 0, 0, 0);
    func_15134DAC(&packet.color, 0);
}

typedef struct Blood382E0Packet {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    Vec3i position;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
    s16 field_32;
    s16 field_34;
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    u8 field_3C;
    u8 pad_3D[3];
    f32 field_40;
    s16 field_44;
    s16 field_46;
    s32 field_48;
} Blood382E0Packet;

void particleBurstEmit(s16 *, void *, s32, u8, s32); // PROTO: u8 4th parameter as in game_127060.c (func_151382E0 keeps its u8 arg3 in a3)
extern u8 D_800A3FE6[];
extern f32 D_800A4830;
extern f32 D_800A4834;
extern f32 D_800A4838;
extern f32 D_800A483C;
extern f32 D_800A4840;

void func_151382E0(f32 *position, s32 profile, void *hit, u8 arg3, s32 arg4) {
    Blood382E0Packet packet;
    s32 style;

    style = D_800A3FE6[profile * 0x10];
    if (style != 2) {
        packet.position = *(Vec3i *)position;
        packet.field_14 = D_800A4830;
        packet.field_2C = 0x12;
        packet.field_2E = 7;
        packet.field_02 = 0xFF;
        packet.field_00 = 0;
        packet.field_04 = -0x3F;
        packet.field_06 = 0x4E;
        packet.field_30 = 3;
        packet.field_32 = 3;
        packet.field_34 = 0x14;
        packet.field_36 = 0x1E;
        packet.field_38 = 0x9B;
        packet.field_3A = 0x64;
        packet.field_44 = 0x10;
        packet.field_46 = 0xF;
        packet.field_48 = 0;
        packet.field_18 = D_800A4834;
        packet.field_1C = D_800A4838;
        packet.field_20 = D_800A483C;
        packet.field_24 = 4.0f;
        packet.field_28 = 9.0f;
        packet.field_40 = D_800A4840;
        if (style == 1) {
            packet.field_3C = 1;
        } else {
            packet.field_3C = 0;
        }
        particleBurstEmit(&packet.field_00, &packet.position, (s32)hit, arg3, arg4);
    }
}

typedef struct {
    f32 first, second, width, height;
    Vec3f angles, scale, position, velocity;
    f32 field40, field44, field48, field4C;
    s32 flags;
    s16 life;
    u16 kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    Blood1380B4State *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
    u8 pad76[6];
} Blood38424Burst;
void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *coreNodeFind(void *, s32, s32);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern BloodProfile D_800A4018;
extern BloodProfile D_800A4028;
extern BloodProfile D_800A4038;

typedef struct {
    s32 value[3];
} Blood38424Ids3;

typedef struct {
    s32 value[4];
} Blood38424Ids4;

typedef struct {
    s32 value[2];
} Blood38424Ids2;

extern Blood38424Ids3 D_800A4118;
extern Blood38424Ids3 D_800A4124;
extern Blood38424Ids4 D_800A4130;
extern Blood38424Ids4 D_800A4140;
extern Blood38424Ids2 D_800A4150;
extern Blood38424Ids2 D_800A4158;

extern f32 D_800A4844;
extern f32 D_800A4848;
extern f32 D_800A484C;
extern f32 D_800A4850;
extern f32 D_800A4854;
extern f32 D_800A4858;
extern f32 D_800A485C;
extern f32 D_800A4860;
extern f32 D_800A4864;
extern f32 D_800A4868;

void func_15138424(Blood1380B4State *actor, f32 *position, s32 profile, void *hit, u8 arg4, s32 arg5) {
    Vec3f angles;
    Blood38424Burst burst;
    Vec3f first;
    Vec3f second;

    func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first.x, (s32)&first.y, (s32)&first.z,
                  (s32)&angles.x, (s32)&angles.y, (s32)&angles.z, (s32)&second.x,
                  (s32)&second.y, (s32)&second.z);
    burst.scale.x = 1.0f;
    burst.first = 20.0f;
    burst.second = D_800A4844;
    if (fragmentEffectProfiles[profile].style == 1) {
        burst.scale.y = 1.0f;
    } else {
        burst.scale.y = 0.0f;
    }
    if (fragmentEffectProfiles[profile].style == 2) {
        burst.scale.y = 2.0f;
    }
    burst.scale.z = 1.0f;
    burst.flags = 0x39E9;
    burst.field44 = 0.0f;
    burst.life = (randomU32() % 51U) + 0xFA;
    burst.kind = fragmentEffectProfiles[profile].kind;
    burst.height = ((*(f32 *)((u8 *)actor + 0x14C) + *(f32 *)((u8 *)actor + 0x150)) * 0.5f) *
                   ((&D_800A40C8 == &fragmentEffectProfiles[profile]) ? D_800A4848 : 1.0f);
    burst.width = burst.height;
    burst.field4C = ((randomUnitFloat() * 292.0f) + D_800A484C) * D_800A4850;
    burst.position = *(Vec3f *)position;
    yawPitchRadiusToVector(randomU32() & 0xFF, (randomU32() % 21U) - 0x53,
                  (randomUnitFloat() * 8.0f) + 9.0f, &burst.velocity);
    burst.angles = angles;
    burst.field40 = ((randomUnitFloat() * D_800A4854) + D_800A4858) * D_800A485C;
    burst.field48 = ((randomUnitFloat() * D_800A4860) + D_800A4864) * D_800A4868;
    burst.byte58 = 0;
    burst.word5C = 0;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 0xD;
    burst.colors[2] = 0;
    burst.colors[3] = 8;
    burst.colors[4] = 0;
    burst.colors[5] = 0;
    burst.colors[6] = 0;
    burst.colors[7] = 0;
    burst.colors[8] = 2;
    burst.variant = 1;
    burst.parent = actor;
    burst.parentKind = actor->pad_0[0x3B];
    burst.value72 = 0xC;
    burst.value74 = 0x15;
    effectSpawnWithParams(&burst, 3, 0xFF, (s32)hit, 0, arg4, arg5);
    if (&D_800A4018 == &fragmentEffectProfiles[profile]) {
        Blood38424Ids3 checks = D_800A4118;
        u8 i;
        u8 found;

        i = 0;
        found = 0;
        while (i < 3 && found == 0) {
            if (coreNodeFind(actor, checks.value[i], 0) != NULL) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found) {
            Blood38424Ids3 sounds = D_800A4124;

            burst.kind = sounds.value[i];
            func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
        }
    } else if (&D_800A4028 == &fragmentEffectProfiles[profile]) {
        Blood38424Ids4 masks = D_800A4130;
        u8 i;
        Blood38424Ids4 kinds = D_800A4140;

        for (i = 0; i < 4; i++) {
            if (!(*(s32 *)((u8 *)actor + 0x94) & masks.value[i])) {
                burst.kind = kinds.value[i];
                func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
            }
        }
    } else if (&D_800A4038 == &fragmentEffectProfiles[profile]) {
        Blood38424Ids2 masks = D_800A4150;
        u8 i;
        Blood38424Ids2 kinds = D_800A4158;

        for (i = 0; i < 2; i++) {
            if (!(*(s32 *)((u8 *)actor + 0x94) & masks.value[i])) {
                burst.kind = kinds.value[i];
                func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
            }
        }
    }
}
typedef struct Blood39578Particle {
    u8 pad0;
    u8 color;
    u8 pad2[0xA];
    u8 kind;
    u8 padD[3];
    f32 height;
    f32 bounce;
    f32 size0;
    f32 size1;
    u8 pad20[0x10];
    f32 mode;
    u8 pad34[4];
    Vec3f position;
    Vec3f velocity;
    Vec3f rotation;
    f32 acceleration;
    s32 flags;
} Blood39578Particle;

extern f32 D_800A486C;
extern f32 D_800A4870;

s32 func_151389A8(Blood39578Particle *particle, s32 arg1, s32 arg2,
                  s32 arg3, f32 floorHeight, s32 arg5) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = particle->bounce;
    particle->position.y = particle->height + floorHeight;
    particle->velocity.x *= bounce;
    particle->velocity.y *= -bounce;
    particle->velocity.z *= bounce;
    particle->rotation.x *= bounce;
    particle->rotation.y *= bounce;
    particle->rotation.z *= bounce;
    if (fabsf(particle->velocity.y) < 4.0f) {
        particle->velocity.x = 0.0f;
        particle->flags &= ~0x69;
        particle->velocity.y = 0.0f;
        particle->velocity.z = 0.0f;
        particle->rotation.x = 0.0f;
        particle->rotation.y = 0.0f;
        particle->rotation.z = 0.0f;
        particle->acceleration = 0.0f;
    }
    if (particle->mode != 2.0f) {
        position.x = particle->position.x;
        position.y = floorHeight;
        position.z = particle->position.z;
        if (particle->mode) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = randomUnitFloat();
        random = randomU32();
        func_151D9B8C((u8)mode,
            ((randomScale * D_800A486C) + D_800A4870) *
                ((particle->size0 + particle->size1) * 0.5f),
            ((random % 101U) + 0x64) & 0xFF, (void *)arg5, &position.x,
            (randomU32() % 101U) + 0x50, 1, 1, 0,
            particle->kind, particle->color);
        *(f32 *)((u8 *)particle + 0x2C) = 0.0f;
    }
    return 1;
}
s32 func_15134070(void *);
void func_15138120(Blood1380B4State *, s32, u8);
void func_151382E0(f32 *, s32, void *, u8, s32);
void func_15138424(Blood1380B4State *, f32 *, s32, void *, u8, s32);

typedef struct {
    f32 height;
    u8 geometry[0x20];
} BloodHitRecord;

void func_15138BC0(s32 arg0, u8 arg1, s32 arg2) {
    s32 profile;
    f32 position[3];
    u8 valid;
    Game71820Hit hit;

    profile = func_15134070((void *)arg0);
    if (profile != 0x63) {
        valid = func_151380B4((Blood1380B4State *)arg0, profile, position);
        func_15138120((Blood1380B4State *)arg0, profile, 1);
        if (valid != 0) {
            collisionHitFromState(&hit, (void *)arg0);
            func_151382E0(position, profile, &hit, arg1, arg2);
            func_15138424((Blood1380B4State *)arg0, position, profile, &hit, arg1, arg2);
        }
    }
}

void func_151382E0(f32 *, s32, void *, u8, s32);
void func_15138E98(Blood1380B4State *, f32 *, u8, void *, u8, s32);
void func_15139768(Blood1380B4State *, f32 *, f32, void *, u8, s32);
void func_15139D74(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513A6E0(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513ABB8(Blood1380B4State *, f32 *, u8, void *, u8, s32);
void func_1513B0F8(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513A594(Blood1380B4State *, s32, s32, u8, s32);

void func_15138C80(Blood1380B4State *actor, u8 arg1, s32 arg2) {
    s32 kind;
    Vec3f position;
    u8 valid;
    BloodHitRecord hit;

    kind = func_15134070(actor);
    if (kind != 0x63) {
        valid = func_151380B4(actor, kind, &position.x);
        func_15138120(actor, kind, 1);
        if (valid != 0) {
            collisionHitFromState(&hit, actor);
            func_151382E0(&position.x, kind, &hit, arg1, arg2);
            switch (kind) {
            case 16:
                func_1513B0F8(actor, &position.x, &hit, arg1, arg2);
                return;
            case 17:
                func_151036B4(&position.x, arg1, arg2);
                return;
            case 0:
            case 7:
                func_1513A6E0(actor, &position.x, &hit, arg1, arg2);
                return;
            case 3:
                func_15138E98(actor, &position.x, 1, &hit, arg1, arg2);
                return;
            case 5:
            case 6:
                func_15138E98(actor, &position.x, 0, &hit, arg1, arg2);
                return;
            case 15:
                func_15139768(actor, &position.x, 0.6f, &hit, arg1, arg2);
                return;
            case 2:
                func_15139768(actor, &position.x, 1.0f, &hit, arg1, arg2);
                return;
            case 4:
                func_1513A594(actor, (s32)&position.x, (s32)&hit, arg1, arg2);
                return;
            case 8:
            case 9:
                func_1513ABB8(actor, &position.x, kind == 9, &hit, arg1, arg2);
                return;
            case 10:
            case 11:
            case 14:
            case 18:
            case 19:
                return;
            case 1:
            case 12:
            case 13:
            default:
                func_15139D74(actor, &position.x, &hit, arg1, arg2);
                break;
            }
        }
    }
}
typedef struct BloodParticlePacket {
    f32 field0, field4, field8, fieldC;
    Vec3f angles, scale, position, velocity, field40;
    f32 field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58, pad59[3];
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    void *owner;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    s32 field78;
} BloodParticlePacket;

void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

extern u8 D_800A4160[];
extern s32 D_800A4168[];
extern s32 D_800A4178[];
extern Vec3f D_800A4188[];
extern Vec3f D_800A41B8;

void func_15138E98(Blood1380B4State *actor, f32 *position, u8 arg2, void *hit, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f angles;

    index = randomU32() % 6U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        void *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 100;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = actor;
        burst.field70 = actor->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(D_800A4160[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A4168[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x170, tag, 1);
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)position, arg4, arg5);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u8 j;
        u8 bit;
        BloodParticlePacket spray;
        u32 yaw;
        u32 pitch;

        func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        packet.angles = angles;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = actor;
        packet.field70 = actor->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A4160[index] & bit)) {
                packet.field56 = D_800A4178[j];
                matrixTransformOffset(&D_800A4188[j].x, &packet.position.x, (s32)(actor->field_1D4 + 0x300));
                yaw = randomU32();
                pitch = randomU32();
                yawPitchRadiusToVector((u8)yaw, (s16)(pitch % 35U - 0x54), randomUnitFloat() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field40.z = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field4C = randomUnitFloat() * 0.208f + -0.708f;
                packet.field54 = randomU32() % 101U + 60;
                effectSpawnWithParams(&packet, 3, 0xFF, (s32)hit, 0, arg4, arg5);
            }
        }
        if (arg2 == 0) {
            return;
        }
        spray.field0 = 1.0f;
        spray.field4 = 0.64900005f;
        spray.field8 = spray.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        spray.angles = angles;
        spray.scale.x = 1.0f;
        spray.scale.y = 1.0f;
        spray.scale.z = 1.0f;
        spray.field40.y = 0.0f;
        spray.field58 = 0;
        spray.field5C = 0;
        spray.field60 = 0xFF;
        spray.field62 = 0;
        spray.field64 = 0;
        spray.field65 = 0;
        spray.field66 = 0;
        spray.field67 = 0;
        spray.field6A = 1;
        spray.owner = actor;
        spray.field70 = actor->field_3B;
        spray.field72 = 0xC;
        spray.field74 = 0x15;
        spray.field50 = 0x1039E9;
        spray.field61 = 0xD;
        spray.field68 = 2;
        spray.field63 = 0xB;
        spray.field56 = 0x48;
        matrixTransformOffset(&D_800A41B8.x, &spray.position.x, (s32)(actor->field_1D4 + 0x300));
        yaw = randomU32();
        pitch = randomU32();
        yawPitchRadiusToVector((u8)yaw, (s16)(pitch % 16U - 0x3C), randomUnitFloat() * 7.1499996f + 10.889999f,
                      &spray.velocity);
        spray.field40.x = randomUnitFloat() * 48.158f + -24.079f;
        spray.field40.z = randomUnitFloat() * 48.158f + -24.079f;
        spray.field4C = randomUnitFloat() * 0.323f + -1.4210001f;
        spray.field54 = randomU32() % 61U + 100;
        effectSpawnWithParams(&spray, 3, 0xFF, (s32)hit, 0, arg4, arg5);
    }
}
extern f32 D_800A48F8;
extern f32 D_800A48FC;

s32 func_15139578(Blood39578Particle *particle, s32 arg1, s32 arg2,
                   s32 arg3, f32 floorHeight, s32 arg5) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = particle->bounce;
    particle->position.y = particle->height + floorHeight;
    particle->velocity.x *= bounce;
    particle->velocity.y *= -bounce;
    particle->velocity.z *= bounce;
    particle->rotation.x *= bounce;
    particle->rotation.y *= bounce;
    particle->rotation.z *= bounce;
    if (fabsf(particle->velocity.y) < 4.0f) {
        particle->velocity.x = 0.0f;
        particle->flags &= ~0x69;
        particle->velocity.y = 0.0f;
        particle->velocity.z = 0.0f;
        particle->rotation.x = 0.0f;
        particle->rotation.y = 0.0f;
        particle->rotation.z = 0.0f;
        particle->acceleration = 0.0f;
    }
    if (particle->mode != 2.0f) {
        position.x = particle->position.x;
        position.y = floorHeight;
        position.z = particle->position.z;
        if (particle->mode) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = randomUnitFloat();
        random = randomU32();
        func_151D9B8C((u8)mode,
            ((randomScale * D_800A48F8) + D_800A48FC) *
                ((particle->size0 + particle->size1) * 0.5f),
            ((random % 101U) + 100) & 0xFF, (void *)arg5, &position.x,
            (randomU32() % 144U) + 80, 1, 1, 0, particle->kind, particle->color);
    }
    return 1;
}

s32 func_151C5F44(f32 *, Vec3f *, f32, f32, u8, s16, f32, u8, void *, u8, s32);
extern u8 D_800A41C4[];
extern s32 D_800A41C8[];
extern s32 D_800A41D8[];
extern Vec3f D_800A41E8[];

void func_15139768(Blood1380B4State *actor, f32 *position, f32 scale, void *hit, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f angles;

    index = randomU32() & 3;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        void *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (actor->field_14C + actor->field_150) * 0.5f * scale;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = actor;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.field70 = actor->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (D_800A41C4[index] & mask) {
                burst.field56 = D_800A41C8[i];
                result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
                if (result != NULL) {
                    func_10022EC0((u8 *)result + 0x170, tag, 1);
                }
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    {
        s32 count;

        count = (randomU32() & 3) + 5;
        while (count > 0) {
            Vec3f direction;

            yawPitchRadiusToVector(randomU32() & 0xFF, randomU32() % 71U - 0x3C, randomUnitFloat() * 6.0f + 6.0f,
                          &direction);
            func_151C5F44(position, &direction, randomUnitFloat() * 0.117000006f + -0.19700001f, 0.950865f,
                          randomU32() % 66U + 0xBE, randomU32() % 45U + 0x2C, randomUnitFloat() * 20.0f + 50.0f,
                          0, hit, arg4, arg5);
            count--;
        }
    }
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u8 j;
        u8 bit;

        func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (actor->field_14C + actor->field_150) * 0.5f * scale;
        packet.angles = angles;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = actor;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.field70 = actor->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A41C4[index] & bit)) {
                packet.field56 = D_800A41D8[j];
                matrixTransformOffset(&D_800A41E8[j].x, &packet.position.x, (s32)(actor->field_1D4 + 0x300));
                yawPitchRadiusToVector(randomU32() & 0xFF, randomU32() % 35U - 0x54, randomUnitFloat() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field40.z = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field4C = randomUnitFloat() * 0.208f + -0.708f;
                packet.field54 = randomU32() % 101U + 60;
                effectSpawnWithParams(&packet, 3, 0xFF, (s32)hit, 0, arg4, arg5);
            }
        }
    }
}

extern u8 D_800A4218[];
extern s32 D_800A421C[];
extern s32 D_800A4228[];
extern Vec3f D_800A4234[];

void func_15139D74(Blood1380B4State *actor, f32 *position, void *hit, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f angles;

    index = randomU32() % 3U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        void *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x190;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = actor;
        burst.field70 = actor->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 3; i++, mask <<= 1) {
            if (!(D_800A4218[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A421C[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg3, arg4);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x170, tag, 1);
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)position, arg3, arg4);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        packet.angles = angles;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = actor;
        packet.field70 = actor->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 3; j++, bit <<= 1) {
            if (!(D_800A4218[index] & bit)) {
                packet.field56 = D_800A4228[j];
                matrixTransformOffset(&D_800A4234[j].x, &packet.position.x, (s32)(actor->field_1D4 + 0x300));
                yaw = randomU32();
                pitch = randomU32();
                yawPitchRadiusToVector((u8)yaw, (s16)(pitch % 35U - 0x54), randomUnitFloat() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field40.z = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field4C = randomUnitFloat() * 0.208f + -0.708f;
                packet.field54 = randomU32() % 101U + 60;
                effectSpawnWithParams(&packet, 3, 0xFF, (s32)hit, 0, arg3, arg4);
            }
        }
    }
}

typedef struct BloodA24CDescriptor {
    s32 count, countRange;
    Vec3f position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 magnitude, magnitudeRange, field24, field28;
    s16 lifetime, lifetimeRange;
    f32 size, sizeRange, spread, probability;
    u8 variant;
    u8 pad41[3];
} BloodA24CDescriptor;

typedef struct BloodA24CHeader {
    s32 tag;
    u16 value;
    u8 kind, pad7;
    s32 mode;
} BloodA24CHeader;

typedef struct BloodA24CLookup {
    u16 values[4];
} BloodA24CLookup;

void func_15133E3C(s32, u8);
void func_1515080C(BloodA24CDescriptor *, s32 *, f32 *, s32,
                   void *, s32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
extern BloodA24CLookup D_800A4258;
extern f32 D_800A4938, D_800A493C, D_800A4940;
extern f32 D_800A4944, D_800A4948, D_800A494C;
extern s32 currentLevel;

void func_1513A24C(Vec3f *position, s32 *arg1, f32 *arg2, s32 arg3,
                   f32 size, u8 profile, u8 variant, u8 *actor, void *hit,
                   u8 arg9, s32 arg10) {
    BloodA24CDescriptor descriptor;
    BloodA24CHeader header;
    s32 mode;

    descriptor.count = 0x28;
    descriptor.countRange = 0;
    descriptor.position = *position;
    descriptor.size = 1 * size;
    descriptor.angle = 0;
    descriptor.angleRange = 0xFF;
    descriptor.lifetime = 0x1E0;
    descriptor.lifetimeRange = 0xF0;
    descriptor.variant = variant;
    descriptor.sizeRange = 0 * size; // ORIG: the target multiplies size by a materialised 0.0f (mtc1 zero,ft2 at 0x1513A274; mul.s ft3,ft2,fa0 at 0x1513A2BC), as it does 1.0f for size at 0x1513A2AC
    header.tag = 4;
    mode = -1;
    descriptor.pitch = -0x40;
    descriptor.pitchRange = 0xC;
    descriptor.magnitudeRange = 5.0f;
    descriptor.probability = 1.0f;
    descriptor.magnitude = 13.0f;
    descriptor.field24 = D_800A4938;
    descriptor.field28 = D_800A493C;
    descriptor.spread = D_800A4940;
    if (profile != 1) {
        if (profile != 0xD) {
            if (profile == 0x13 && currentLevel == 0x3C) {
                descriptor.probability = 0.0f;
            }
        } else {
            descriptor.pitch = -0x2E;
            descriptor.pitchRange = 0x14;
            descriptor.magnitude = 15.0f;
            descriptor.magnitudeRange = 8.0f;
            descriptor.field24 = D_800A4944;
            descriptor.field28 = D_800A4948;
            descriptor.spread = D_800A494C;
        }
    } else {
        BloodA24CLookup lookup;
        u8 index;

        lookup = D_800A4258;
        index = actor[0x128];
        if (index >= 4) {
            index = 3;
        }
        header.value = lookup.values[index];
        header.kind = 6;
        header.mode = 3;
        mode = 1;
    }
    {
        s32 enabled;

        if (multiplayerActive != 0) {
            enabled = 1;
        } else {
            enabled = 0;
        }
        func_1515080C(&descriptor, arg1, arg2, arg3, &header, 0xC,
                      6, 1, mode, hit, 5.0f, 1, enabled, arg9, arg10);
    }
    func_15133E3C(0, 0x45);
}

typedef struct {
    s32 field_0;
    s32 field_4;
    Vec3i position;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    f32 field_30;
    f32 field_34;
    f32 field_38;
} BloodA48CConfig;

void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
extern u8 D_800A4260[];
extern u8 D_800A4264[];

void func_1513A48C(Vec3i *position, u8 arg1, s32 arg2) {
    BloodA48CConfig config;

    config.field_0 = 8;
    config.field_4 = 4;
    config.position = *position;
    config.field_14 = 0;
    config.field_16 = 0xFF;
    config.field_18 = -0x37;
    config.field_1A = 0x20;
    config.field_2C = 0x28;
    config.field_2E = 0x14;
    config.field_30 = 0.07f;
    config.field_34 = 0.07f;
    config.field_1C = 10.0f;
    config.field_20 = 9.0f;
    config.field_24 = -1.0040001f;
    config.field_28 = 0.254f;
    config.field_38 = 23.446001f;
    func_15152190(&config, D_800A4260, D_800A4264, 1, 0.0f, 1,
                  (s32)arg1, arg2);
}
void func_1513A594(Blood1380B4State *actor, s32 position, s32 hit, u8 arg3, s32 arg4) {
    func_1513A5E0(position, arg3, arg4);
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
}

typedef struct {
    s32 field_0;
    s32 field_4;
    Vec3i position;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    f32 field_30;
    f32 field_34;
    f32 field_38;
} BloodA5E0Config;

void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
extern u8 D_800A4268[];
extern u8 D_800A4270[];

void func_1513A5E0(s32 position, u8 arg1, s32 arg2) {
    BloodA5E0Config config;

    config.field_0 = 7;
    config.field_4 = 7;
    config.position = *(Vec3i *)position;
    config.field_14 = 0;
    config.field_16 = 0xFF;
    config.field_18 = -0x32;
    config.field_1A = 0x1B;
    config.field_1C = 4.0f;
    config.field_20 = 4.0f;
    config.field_2C = 0x19;
    config.field_2E = 0x28;
    config.field_30 = 0.0201f;
    config.field_34 = 0.0201f;
    config.field_24 = -0.43f;
    config.field_28 = 0.272f;
    config.field_38 = 20.187f;
    func_15152190(&config, D_800A4268, D_800A4270, 2, 0.0f, 1,
                  arg1, arg2);
}
extern u8 D_800A4278[];
extern s32 D_800A4280[];
extern s32 D_800A4290[];
extern Vec3f D_800A42A0[];

void func_1513A6E0(Blood1380B4State *actor, f32 *position, void *hit, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f angles;

    index = randomU32() % 6U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        void *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = actor;
        burst.field70 = actor->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(D_800A4278[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A4280[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg3, arg4);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x170, tag, 1);
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)position, arg3, arg4);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        packet.angles = angles;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = actor;
        packet.field70 = actor->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A4278[index] & bit)) {
                packet.field56 = D_800A4290[j];
                matrixTransformOffset(&D_800A42A0[j].x, &packet.position.x, (s32)(actor->field_1D4 + 0x300));
                yaw = randomU32();
                pitch = randomU32();
                yawPitchRadiusToVector((u8)yaw, (s16)(pitch % 35U - 0x54), randomUnitFloat() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field40.z = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field4C = randomUnitFloat() * 0.208f + -0.708f;
                packet.field54 = randomU32() % 101U + 60;
                effectSpawnWithParams(&packet, 3, 0xFF, (s32)hit, 0, arg3, arg4);
            }
        }
    }
}

extern u8 D_800A42D0[];
extern s32 D_800A42D4[][2];
extern s32 D_800A42E4[][2];
extern Vec3f D_800A42F4[][2];

void func_1513ABB8(Blood1380B4State *actor, f32 *position, u8 variant, void *hit, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f angles;

    index = randomU32() % 3U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        void *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = actor;
        burst.field70 = actor->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
            if (!(D_800A42D0[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A42D4[variant][i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x170, tag, 1);
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)position, arg4, arg5);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
        packet.angles = angles;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = actor;
        packet.field70 = actor->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 2; j++, bit <<= 1) {
            if (!(D_800A42D0[index] & bit)) {
                packet.field56 = D_800A42E4[variant][j];
                matrixTransformOffset(&D_800A42F4[variant][j].x, &packet.position.x, (s32)(actor->field_1D4 + 0x300));
                yaw = randomU32();
                pitch = randomU32();
                yawPitchRadiusToVector((u8)yaw, (s16)(pitch % 35U - 0x54), randomUnitFloat() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field40.z = randomUnitFloat() * 30.746002f + -15.373001f;
                packet.field4C = randomUnitFloat() * 0.208f + -0.708f;
                packet.field54 = randomU32() % 101U + 60;
                effectSpawnWithParams(&packet, 3, 0xFF, (s32)hit, 0, arg4, arg5);
            }
        }
    }
}

void func_1513B0B8(BloodState *effect, s32 event, u8 eventKind) {
    s32 *counter = &effect->unk170;

    if (eventKind == 0x45) {
        if (--*counter < 0) {
            effect->flags60 |= 0x80;
        }
    }
}

extern u8 D_800A4324[];
extern s32 D_800A4328[];
extern s32 D_800A4330[];
extern f32 D_800A4338[][3];
void func_1513B0F8(Blood1380B4State *actor, f32 *position, void *hit, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f rotation;
    BloodParticlePacket spawn;
    u8 i;
    u8 mask;
    u8 bit;
    u8 tag;
    u32 yaw;
    u32 pitch;
    f32 first[3];
    f32 second[3];
    BloodParticlePacket drop;

    func_151036B4((Vec3i *)position, arg3, arg4);
    {
        u32 random = randomU32();

        index = random % 3;
    }
    tag = 0xC;
    spawn.field0 = 1.0f;
    spawn.field4 = 1.0f;
    spawn.field8 = spawn.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
    spawn.angles.x = 0.0f;
    spawn.angles.y = 0.0f;
    spawn.angles.z = 0.0f;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position.x = 0.0f;
    spawn.position.y = 0.0f;
    spawn.position.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.field40.x = 0.0f;
    spawn.field40.y = 0.0f;
    spawn.field40.z = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0x101900;
    spawn.field54 = 100;
    spawn.field58 = 5;
    spawn.field5C = 0;
    spawn.field60 = 0xFF;
    spawn.field61 = 0;
    spawn.field62 = 0;
    spawn.field63 = 0;
    spawn.field64 = 0;
    spawn.field65 = 0;
    spawn.field66 = 0;
    spawn.field67 = 0;
    spawn.field68 = 5;
    spawn.field6A = 1;
    spawn.owner = actor;
    spawn.field70 = actor->field_3B;
    spawn.field72 = 0xC;
    spawn.field74 = 0x15;
    for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
        if (D_800A4324[index] & mask) {
            void *particle;

            spawn.field56 = D_800A4328[i];
            particle = func_15132A4C(&spawn, 3, 0xFF, 1, arg3, arg4);
            if (particle != NULL) {
                func_10022EC0((u8 *)particle + 0x170, &tag, 1);
            }
        }
    }
    if (actor->field_1D4 == NULL) {
        return;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1503F404((s32)(actor->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                  (s32)&rotation.x, (s32)&rotation.y, (s32)&rotation.z,
                  (s32)&second[0], (s32)&second[1], (s32)&second[2]);
    drop.field0 = 1.0f;
    drop.field4 = 0.64900005f;
    drop.field8 = drop.fieldC = (actor->field_14C + actor->field_150) * 0.5f;
    drop.angles = rotation;
    drop.scale.x = 1.0f;
    drop.scale.y = 2.0f;
    drop.scale.z = 1.0f;
    drop.field40.y = 0.0f;
    drop.field58 = 0;
    drop.field5C = 0;
    drop.field60 = 0xFF;
    drop.field62 = 0;
    drop.field64 = 0;
    drop.field65 = 0;
    drop.field66 = 0;
    drop.field67 = 0;
    drop.field6A = 1;
    drop.owner = actor;
    drop.field70 = actor->field_3B;
    drop.field72 = 0xC;
    drop.field74 = 0x15;
    drop.field50 = 0x1039E9;
    drop.field61 = 0xD;
    drop.field68 = 2;
    drop.field63 = 9;
    for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
        if (!(D_800A4324[index] & bit)) {
            u32 random;

            drop.field56 = D_800A4330[i];
            matrixTransformOffset(D_800A4338[i], &drop.position.x, (s32)(actor->field_1D4 + 0x300));
            yaw = randomU32();
            pitch = randomU32();
            yawPitchRadiusToVector((u8)yaw, (pitch % 35U) - 0x54, (randomUnitFloat() * 6.12f) + 3.0f, &drop.velocity);
            drop.field40.x = (randomUnitFloat() * 30.746002f) + -15.373001f;
            drop.field40.z = (randomUnitFloat() * 30.746002f) + -15.373001f;
            drop.field4C = (randomUnitFloat() * 0.208f) + -0.708f;
            random = randomU32();
            drop.field54 = (random % 101U) + 0x3C;
            effectSpawnWithParams(&drop, 3, 0xFF, (s32)hit, 0, arg3, arg4);
        }
    }
}

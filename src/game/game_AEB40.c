#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_AEB40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void func_100226F0(void *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, f32);
s32 func_1508114C(struct127 *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *, s32 *, s32 *, s32 *, s16 *);
s32 func_15081C20(Vec3f *, Vec3f *, struct127 *, Vec3f *, Vec3f *, f32 *, f32 *);
extern s32 (*D_80086C90[])(struct127 *, struct127 *, s32);
extern f32 D_8009CBE0;
extern u8 *placedObjects;
extern struct127 actors[];

typedef struct GameAEB40Descriptor {
    u16 flags;
    u8 field_2;
    u8 state;
    u8 model;
    u8 pad5;
    s16 x;
    s16 y;
    s16 z;
    u8 angle;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u8 field_10;
    u8 field_11;
    u8 pad12;
    u8 field_13;
    s16 field_14;
    u8 pad16[2];
    u32 flags_18;
    u8 field_1C;
    u8 field_1D;
    u8 pad1E[2];
    f32 field_20;
    f32 field_24;
    u8 uniqueId;
    u8 actionList;
    u8 pad2A[2];
    u16 field_2C;
    u8 field_2E;
    u8 field_2F;
} GameAEB40Descriptor;

typedef struct GameAEB40MaskView {
    u8 pad0[0x208];
    u16 mask;
} GameAEB40MaskView;

extern GameAEB40Descriptor *actorDescriptors;

/* Player data record (struct126 plus its tail) that actor +0x31C points at. */
typedef struct GameAEB40PlayerData {
    u8 pad0[0x56];
    u8 field_56;
    u8 pad57[0x2D];
    u8 field_84;
    u8 pad85[0x115];
    s8 field_19A;
    u8 pad19B[0xF];
    s16 hits;
    u8 pad1AC;
    u8 alerted;
    u8 pad1AE;
    u8 field_1AF;
    s8 field_1B0;
    u8 pad1B1;
    u8 field_1B2;
    u8 pad1B3[5];
    f32 field_1B8;
    u8 pad1BC[4];
} GameAEB40PlayerData;

typedef struct GameAEB40Extra {
    f32 field_0;
    f32 field_4;
    u8 field_8;
    u8 field_9;
} GameAEB40Extra;

/* Model defaults record behind modelInfoTable[]. */
typedef struct GameAEB40ModelInfo {
    u8 pad0[2];
    s16 field_2;
    u8 autoModelCount;
    u8 modelListIndex;
    s16 field_6;
    u8 pad8[6];
    u16 radius;
    u8 pad10[2];
    u8 field_12;
    u8 pad13[0x16];
    u8 field_29;
    u16 field_2A;
    u8 pad2C[7];
    s8 field_33;
    s32 field_34;
    u8 extraModelCount;
    u8 field_39;
    u8 pad3A;
    u8 field_3B;
    u8 field_3C;
} GameAEB40ModelInfo;

/* The part of the shared actor (struct127) these functions touch that types.h does not declare. */
typedef struct GameAEB40Actor {
    /* 0x000 */ s32 interaction_state;
    /* 0x004 */ u8 model;
    /* 0x005 */ u8 field_5;
    /* 0x006 */ u8 animationModel;
    /* 0x007 */ u8 pad7[9];
    /* 0x010 */ u16 field_10;
    /* 0x012 */ u8 pad12[2];
    /* 0x014 */ f32 x;
    /* 0x018 */ f32 y;
    /* 0x01C */ f32 z;
    /* 0x020 */ u8 pad20[4];
    /* 0x024 */ f32 gravity;
    /* 0x028 */ u8 pad28[4];
    /* 0x02C */ f32 oldX;
    /* 0x030 */ f32 oldY;
    /* 0x034 */ f32 oldZ;
    /* 0x038 */ s16 field_38;
    /* 0x03A */ u8 pad3A;
    /* 0x03B */ u8 uniqueId;
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ f32 yaw;
    /* 0x044 */ u8 pad44[0x14];
    /* 0x058 */ s32 field_58;
    /* 0x05C */ s32 field_5C;
    /* 0x060 */ u8 pad60[5];
    /* 0x065 */ u8 parent;
    /* 0x066 */ u8 field_66;
    /* 0x067 */ u8 pad67;
    /* 0x068 */ u8 field_68;
    /* 0x069 */ u8 field_69;
    /* 0x06A */ u8 pad6A[0xC];
    /* 0x076 */ u16 field_76;
    /* 0x078 */ u16 field_78;
    /* 0x07A */ u16 field_7A;
    /* 0x07C */ u8 pad7C[0x14];
    /* 0x090 */ s16 field_90;
    /* 0x092 */ s16 field_92;
    /* 0x094 */ u32 hiddenPartMask;
    /* 0x098 */ u8 pad98[0x13];
    /* 0x0AB */ u8 field_AB;
    /* 0x0AC */ u8 field_AC;
    /* 0x0AD */ u8 padAD[5];
    /* 0x0B2 */ s16 field_B2;
    /* 0x0B4 */ u8 padB4[0x14];
    /* 0x0C8 */ f32 field_C8;
    /* 0x0CC */ u8 padCC[6];
    /* 0x0D2 */ s16 field_D2;
    /* 0x0D4 */ s16 field_D4;
    /* 0x0D6 */ s16 field_D6;
    /* 0x0D8 */ u8 padD8[0xC];
    /* 0x0E4 */ s16 field_E4;
    /* 0x0E6 */ s16 field_E6;
    /* 0x0E8 */ s16 field_E8;
    /* 0x0EA */ u8 padEA[0xE];
    /* 0x0F8 */ u32 flags;
    /* 0x0FC */ u8 padFC[5];
    /* 0x101 */ u8 field_101;
    /* 0x102 */ u8 pad102[0x21];
    /* 0x123 */ u8 field_123;
    /* 0x124 */ u8 pad124;
    /* 0x125 */ u8 field_125;
    /* 0x126 */ u8 pad126;
    /* 0x127 */ u8 field_127;
    /* 0x128 */ u8 field_128;
    /* 0x129 */ u8 pad129[0x12];
    /* 0x13B */ u8 field_13B;
    /* 0x13C */ u8 pad13C[3];
    /* 0x13F */ u8 field_13F;
    /* 0x140 */ u8 field_140;
    /* 0x141 */ u8 pad141[3];
    /* 0x144 */ GameAEB40Descriptor *descriptor;
    /* 0x148 */ u8 pad148[4];
    /* 0x14C */ f32 field_14C;
    /* 0x150 */ f32 field_150;
    /* 0x154 */ f32 field_154;
    /* 0x158 */ f32 field_158;
    /* 0x15C */ u8 pad15C[4];
    /* 0x160 */ s16 field_160;
    /* 0x162 */ u8 pad162[0x67];
    /* 0x1C9 */ u8 representationOverride;
    /* 0x1CA */ u8 field_1CA;
    /* 0x1CB */ u8 pad1CB;
    /* 0x1CC */ f32 field_1CC;
    /* 0x1D0 */ u8 field_1D0;
    /* 0x1D1 */ u8 pad1D1[0xC];
    /* 0x1DD */ u8 field_1DD;
    /* 0x1DE */ u8 field_1DE;
    /* 0x1DF */ u8 field_1DF;
    /* 0x1E0 */ u8 field_1E0;
    /* 0x1E1 */ u8 field_1E1;
    /* 0x1E2 */ u8 field_1E2;
    /* 0x1E3 */ u8 pad1E3;
    /* 0x1E4 */ u8 field_1E4;
    /* 0x1E5 */ u8 field_1E5;
    /* 0x1E6 */ u8 field_1E6;
    /* 0x1E7 */ u8 pad1E7[0x15];
    /* 0x1FC */ u8 field_1FC;
    /* 0x1FD */ u8 pad1FD[0x12];
    /* 0x20F */ u8 field_20F;
    /* 0x210 */ u8 field_210;
    /* 0x211 */ u8 field_211;
    /* 0x212 */ u8 field_212;
    /* 0x213 */ u8 pad213[0xE];
    /* 0x221 */ s8 field_221;
    /* 0x222 */ u8 pad222[2];
    /* 0x224 */ s16 field_224;
    /* 0x226 */ u8 pad226[0xC];
    /* 0x232 */ u8 field_232;
    /* 0x233 */ u8 pad233[9];
    /* 0x23C */ u8 field_23C;
    /* 0x23D */ u8 field_23D;
    /* 0x23E */ u8 field_23E;
    /* 0x23F */ u8 pad23F[7];
    /* 0x246 */ u8 field_246;
    /* 0x247 */ u8 field_247;
    /* 0x248 */ u8 field_248;
    /* 0x249 */ u8 pad249[0x17];
    /* 0x260 */ GameAEB40Extra *field_260;
    /* 0x264 */ u8 pad264[0xC];
    /* 0x270 */ f32 field_270;
    /* 0x274 */ u8 pad274[0x14];
    /* 0x288 */ u8 field_288;
    /* 0x289 */ u8 pad289[3];
    /* 0x28C */ void *buffers[7][2];
    /* 0x2C4 */ u8 *modelList;
    /* 0x2C8 */ u8 autoModelCount;
    /* 0x2C9 */ u8 modelCount;
    /* 0x2CA */ u8 pad2CA;
    /* 0x2CB */ s8 field_2CB;
    /* 0x2CC */ s32 field_2CC;
    /* 0x2D0 */ void *field_2D0;
    /* 0x2D4 */ u8 pad2D4[0x2D];
    /* 0x301 */ u8 field_301;
    /* 0x302 */ u8 pad302[2];
    /* 0x304 */ void *viewObjects[4];
    /* 0x314 */ void *field_314;
    /* 0x318 */ u8 pad318[4];
    /* 0x31C */ GameAEB40PlayerData *nested;
    /* 0x320 */ u8 pad320[0xC];
} GameAEB40Actor;

typedef struct {
    struct127 *actor;
    f32 dist;
    Vec3f hit;
    Vec3f center;
    Vec3f normal;
    Vec3f start;
    Vec3f direction;
    s16 surface[9];
    u16 joint;
    u8 priority;
    u8 type;
    u8 sphereIndex;
    u8 pad5B;
    u8 *placedObject;
    s32 field_60;
} HitAEB40;

void func_15081690(struct127 *owner, f32 startX, f32 startY, f32 startZ, f32 dirX, f32 dirY, f32 dirZ, HitAEB40 *result, f32 maxDist, s32 skipWorld, s32 skipActors, s32 skipSpheres, s8 filterIndex, s32 filterArg, s32 skipMask) {
    f32 sp124;
    f32 worldX;
    f32 worldY;
    f32 worldZ;
    f32 dist;
    f32 sp110;
    s32 priority;
    s32 joint;
    s16 localCenter[3];
    struct127 *actor;
    s32 i;
    s32 bestSlot;
    s32 ownerSlot;
    s32 sphereResult;
    u8 childOf[0x19];
    Vec3f hit;
    Vec3f normal;
    Vec3f center;
    Vec3f start;
    Vec3f direction;
    s32 sphereIndex;
    s32 placedObjectIndex;

    start.x = startX;
    start.y = startY;
    start.z = startZ;
    direction.x = dirX;
    direction.y = dirY;
    direction.z = dirZ;
    result->dist = -1.0f;
    result->actor = NULL;
    result->type = 0;
    result->start = start;
    bestSlot = -1;
    result->direction = direction;
    result->placedObject = NULL;
    result->field_60 = 0;
    if (maxDist == 0.0f) {
        maxDist = D_8009CBE0;
    }
    if (owner != NULL) {
        ownerSlot = owner->unk124 - 1;
    } else {
        ownerSlot = -1;
    }
    func_100226F0(childOf, 0x19);
    for (i = 0; i < 0x19; i++) {
        actor = &actors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->linkedActorSlot != 0) {
            childOf[actor->linkedActorSlot - 1] = i + 1;
        }
    }
    if (skipWorld == 0 && func_150AC9C0(startX, startY, startZ, dirX, dirY, dirZ, &sp124, result->surface, &worldX, &worldY, &worldZ, &dist, &placedObjectIndex, &result->field_60, 0.0f) != 0 && dist < maxDist) {
        result->dist = dist;
        result->type = 1;
        result->hit.x = worldX;
        result->hit.y = worldY;
        result->hit.z = worldZ;
        result->normal = result->hit;
        if (placedObjectIndex != -1) {
            result->placedObject = placedObjectIndex * 0xA0 + placedObjects;
        } else {
            result->placedObject = NULL;
        }
    }
    if (skipActors != 0) {
        return;
    }
    for (i = 0; i != 0x19; i++) {
        if ((1 << i) & skipMask) {
            continue;
        }
        if (ownerSlot == i) {
            continue;
        }
        actor = &actors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->unk5 == 3) {
            continue;
        }
        if (actor == owner) {
            continue;
        }
        if (!(actor->unkF8 & 0x40)) {
            continue;
        }
        if (filterIndex != -1 && D_80086C90[filterIndex](actor, owner, filterArg) == 0) {
            continue;
        }
        if (skipSpheres == 0) {
            sphereResult = func_1508114C(actor, &start, &direction, &hit, &normal, &center, &dist, &sphereIndex, &joint, &priority, localCenter);
            if (sphereResult > 0 && dist < maxDist && (result->dist == -1.0f || dist < result->dist) && bestSlot != childOf[i]) {
                result->dist = dist;
                result->actor = actor;
                bestSlot = i + 1;
                result->priority = priority;
                result->joint = joint;
                result->hit = hit;
                result->center = center;
                result->sphereIndex = sphereIndex;
                result->normal = normal;
                result->type = 3;
            }
            if (sphereResult != -1) {
                continue;
            }
        }
        if (func_15081C20(&start, &direction, actor, &hit, &normal, &dist, &sp110) != 0 && dist < maxDist && (result->dist == -1.0f || dist < result->dist) && bestSlot != childOf[i]) {
            result->dist = dist;
            result->actor = actor;
            bestSlot = i + 1;
            result->hit = hit;
            result->normal = normal;
            result->type = 2;
        }
    }
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
s32 vec3Normalize(Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_15081C20(Vec3f *rayStart, Vec3f *rayDir, struct127 *actor, Vec3f *entry, Vec3f *normal, f32 *entryDist, f32 *normalDist) {
    Vec3f world;

    world.x = actor->x_position;
    world.y = actor->y_position + (f32)actor->unkD6;
    world.z = actor->z_position;
    {
        Vec3f origin;
        Vec3f direction;
        Vec3f center;
        f32 scale = actor->unkDC;
        f32 inverse = actor->unkE0;

        origin.x = rayStart->x;
        origin.y = rayStart->y * scale;
        origin.z = rayStart->z;
        direction.x = rayDir->x;
        direction.y = rayDir->y * scale;
        direction.z = rayDir->z;
        if (vec3Normalize(&direction, &direction, NULL, NULL) == 0) {
            return 0;
        }
        center.x = world.x;
        center.y = world.y * scale;
        center.z = world.z;
        if (func_151452C4(&origin, &direction, &center, (f32)actor->unkD2,
                           entry, normal, entryDist, normalDist) == 0) {
            return 0;
        }
        entry->y *= inverse;
        normal->y *= inverse;
        {
            Vec3f delta;

            delta.x = entry->x - rayStart->x;
            delta.y = entry->y - rayStart->y;
            delta.z = entry->z - rayStart->z;
            *entryDist = vec3Length(&delta);
            delta.x = normal->x - rayStart->x;
            delta.y = normal->y - rayStart->y;
            delta.z = normal->z - rayStart->z;
            *normalDist = vec3Length(&delta);
        }
    }
    return 1;
}
void func_1507DF10(void *, s32);
extern u8 multiplayerActive;

void func_15081E0C(struct127 *actor, u16 priority, u8 far) {
    if (multiplayerActive == 0) {
        if (actor->health != 0) {
            actor->health = 7;
        }
        if ((far == 0) || (priority != 0xA)) {
            func_1507DF10(actor, priority);
        }
    }
}
extern s32 currentLevel;

void func_150D728C(void *, void *, void *, u8, s32);
s32 func_150EB484(void *, void *, void *);
void func_15104608(f32, f32, f32, s32);
void func_1506AC8C(void *, s32, s32);
void func_151D3480(void *, void *, void *, u8, u8, s32);
void directionToYawPitch(void *, f32 *, f32 *);
void func_150B5C38(void *, s32, s32);
void func_150B6754(u8, s32);
void func_1507DE4C(void *);
void actorPlaySoundDefaultVolume(s32, void *);
void func_15138C80(void *, u8, s32);
void actorPlaySound(s32, void *);
void func_15137610(void *, void *, void *, void *, u8, s32);
void func_150D7120(void *, u8, s32);
s32 func_1505D024(void *, s32, u16, s32);
extern u8 D_80099AC4[];
extern f32 D_8009CC28;

s32 func_15081E78(struct127 *attacker, HitAEB40 *hit, u32 weapon) {
    s32 sound;
    f32 yaw;
    f32 pitch;
    u8 doEffect;
    struct127 *target;
    s32 effect;
    s32 noFlinch;
    s32 far;

    doEffect = 1;
    if (attacker->playerData != NULL) {
        attacker->playerData->hits++;
    }
    if (hit->type == 0) {
        return 0;
    }
    if (hit->type == 1) {
        s32 sfx;

        switch (weapon) {
            case 18:
                sfx = 4;
                break;
            case 6:
                sfx = 0;
                break;
            case 2:
                sfx = 1;
                break;
            case 7:
                sfx = 5;
                break;
            case 11:
                sfx = 3;
                break;
            case 12:
                sfx = 2;
                break;
            case 13:
                sfx = -1;
                func_150D728C(hit->surface, &hit->hit, &hit->direction, 0xFF, 1);
                break;
            case 5:
                if (currentLevel == 14) {
                    Vec3f out;
                    Vec3f front;
                    Vec3f back;

                    front.x = hit->hit.x + hit->direction.x * 5.0f;
                    front.y = hit->hit.y + hit->direction.y * 5.0f;
                    front.z = hit->hit.z + hit->direction.z * 5.0f;
                    back.x = hit->hit.x - hit->direction.x * 5.0f;
                    back.y = hit->hit.y - hit->direction.y * 5.0f;
                    back.z = hit->hit.z - hit->direction.z * 5.0f;
                    func_150EB484(&front, &back, &out);
                }
                /* fallthrough */
            case 9:
            case 10:
                sfx = -1;
                func_15104608(hit->hit.x, hit->hit.y, hit->hit.z, attacker->unk124);
                func_1506AC8C(attacker, 2, 0);
                break;
            default:
                sfx = 5;
                break;
        }
        if (sfx != -1) {
            func_151D3480(&hit->hit, &hit->direction, hit->surface, sfx, 0xFF, 1);
        }
        return 1;
    }
    target = hit->actor;
    if (weapon == 5 || weapon == 9 || weapon == 10) {
        func_1506AC8C(attacker, 3, 0);
    }
    if (target->health == 0) {
        noFlinch = 1;
    } else {
        noFlinch = 0;
    }
    if ((target->immune != 0 || target->stunned != 0) && noFlinch == 0) {
        return 2;
    }
    far = 0;
    sound = D_80099AC4[weapon];
    if (weapon == 7 && currentLevel == 0x2B) {
        sound = 0x27;
    }
    directionToYawPitch(&hit->direction, &yaw, &pitch);
    if (hit->type == 2) {
        if (target->id == 0x94) {
            doEffect = 0;
            func_150B5C38(&hit->hit, 0xFF, 1);
            func_150B6754(0xFF, 1);
        }
    } else if (hit->type == 3) {
        if (multiplayerActive == 0 && (target->id == MODEL_ZOMBIE_DARK_SUIT || target->id == MODEL_ZOMBIE_PURPLE_DRESS) && 1000.0f < hit->dist) {
            far = 1;
        }
        if (hit->priority == 10 && (target->playerData == NULL || ((GameAEB40PlayerData *)target->playerData)->alerted == 0) && far == 0) {
            if (weapon != 2 && weapon != 18 && weapon != 11 && weapon != 12) {
                func_1507DE4C(target);
                if (target->playerData != NULL) {
                    ((GameAEB40PlayerData *)target->playerData)->alerted = 1;
                }
                if (target->id == MODEL_SHC_SOLDIER_VARIANT && hit->sphereIndex == 0 && hit->center.y < hit->hit.y - 5.5f) {
                    actorPlaySoundDefaultVolume((randomU32() & 7) + 0x2E3, target);
                }
                func_15138C80(target, 0xFF, 1);
                sound = 0x20;
                if ((target->id == MODEL_ZOMBIE_DARK_SUIT || target->id == MODEL_ZOMBIE_PURPLE_DRESS) && target->unk2EC != 0) {
                    sound = 0x3D;
                }
                actorPlaySound(0xAA, target);
            } else {
                actorPlaySound(0x107, target);
            }
            if (weapon != 11 && weapon != 12 && target->health != 0) {
                target->health = 1;
            }
        } else if (target->id == MODEL_ZOMBIE_DARK_SUIT || target->id == MODEL_ZOMBIE_PURPLE_DRESS) {
            func_15081E0C(target, hit->priority, far);
        }
        switch (weapon) {
            case 2:
                effect = 0x2A;
                break;
            case 18:
                effect = 0x22;
                break;
            case 12:
                effect = 0x6B;
                break;
            case 11:
                effect = 0x6D;
                break;
            default:
                effect = 0;
                break;
        }
        if (effect != 0 && target->health < 2) {
            struct127 spawn;

            spawn.x_position = hit->hit.x;
            spawn.y_position = hit->hit.y;
            spawn.z_position = hit->hit.z;
            spawn.pitchDegrees = pitch;
            spawn.yawDegrees = yaw + 180.0f;
            spawn.rollDegrees = 0.0f;
            spawn.xz_scale = target->xz_scale;
            spawn.y_scale = target->y_scale;
            func_150335C8(&spawn, target, effect, hit->joint, 1, 0);
            if (hit->priority == 10) {
                sound = 0x20;
            }
        }
    }
    if (doEffect) {
        func_15137610(hit->actor, &hit->hit, &hit->normal, &hit->direction, 0xFF, 1);
    }
    if (weapon == 13) {
        func_150D7120(&hit->hit, 0xFF, 1);
    }
    if (noFlinch == 0) {
        func_1505D024(target, sound | 0x80000, (yaw - 90.0f) * D_8009CC28, attacker - actors);
    }
    return 2;
}
s32 func_150A6360(GameRenderView *, f32 *, f32, f32, f32, f32, f32, f32);
s32 actorSpawnFromDescriptor(GameAEB40Descriptor *, s32, s32, s32, s32);
extern s8 playerActorCount;
extern f32 D_8009CC30, D_8009CC34, D_8009CC38, D_8009CC3C;
extern u8 frameSteps;
extern u8 *descriptorActorSlots;
extern s16 *D_800D2110;
extern GameAEB40MaskView D_800D2138;
extern f32 viewFloatMatrices[][16];
extern s32 maxPlayerIndex;

s32 func_150825C0(s32 descriptorIndex, s32 unused) {
    s32 x;
    s32 view;
    u8 flags;
    u8 mode;
    u8 allowed;
    f32 dx, dz, rangeSq;
    s32 rejected;
    u16 *timer;
    s32 remaining;
    s32 decrement;
    s32 i;

    if (descriptorActorSlots[descriptorIndex] != 0) {
        return 0;
    }
    if (actorDescriptors[descriptorIndex].field_2 == 1) {
        return 0;
    }
    x = actorDescriptors[descriptorIndex].x;
    if (x == 0x7FFF) {
        return 0;
    }
    timer = (u16 *)D_800D2110 + descriptorIndex; // FAKE: u16 view of the s16 timer table steers the load order of the timer address
    if (*timer != 0) {
        decrement = frameSteps;
        remaining = *timer;
        if (decrement >= remaining) {
            *timer = 0;
        } else {
            *timer = remaining - decrement;
        }
        return 0;
    }
    flags = actorDescriptors[descriptorIndex].flags;
    if (descriptorIndex >= 5) {
        mode = flags & 6;
        if (mode != 0) {
            if (mode == 2) {
                rangeSq = D_8009CC30;
            } else if (mode == 4) {
                rangeSq = D_8009CC34;
            } else {
                rangeSq = D_8009CC38;
            }
            rejected = 1;
            for (i = 0; i < playerActorCount; i++) {
                if (actors[i].interaction_state == 0) {
                    continue;
                }
                if (actors[i].playerIndex == 0xFF) {
                    continue;
                }
                if ((1 << actors[i].playerIndex) & D_800D2138.mask) {
                    dx = actors[i].x_position - (f32)x;
                    dz = actors[i].z_position - (f32)actorDescriptors[descriptorIndex].z;
                    dx *= dx;
                    dz *= dz;
                    if (dx + dz <= rangeSq) {
                        rejected = 0;
                        break;
                    }
                }
            }
            if (rejected) {
                return 0;
            }
        }
    }
    if (flags & 8) {
        allowed = 1;
        view = 0;
        if (maxPlayerIndex >= 0) {
            do {
                if (func_150A6360(&renderViews[view], viewFloatMatrices[view],
                        (f32)actorDescriptors[descriptorIndex].x,
                        (f32)(actorDescriptors[descriptorIndex].y + 150),
                        (f32)actorDescriptors[descriptorIndex].z, 150.0f, 150.0f, D_8009CC3C) != 0) {
                    allowed = 0;
                }
                view++;
            } while (maxPlayerIndex >= view);
        }
        if (allowed == 0) {
            return 0;
        }
    }
    return actorSpawnFromDescriptor(&actorDescriptors[descriptorIndex], descriptorIndex, 0, 0, 0);
}
s32 func_150825C0(s32, s32);

extern u8 actorDescriptorCount;
extern u8 D_800D2101;

void func_1508295C(s32 arg0, s32 arg1, s32 arg2) {
    s32 current;
    s32 end;
    s32 start;

    if (arg2 != 0) {
        start = 0;
        end = D_800D2101;
    } else {
        start = D_800D2101;
        end = actorDescriptorCount;
    }
    current = start;
    if (start < end) {
        do {
            func_150825C0(current, arg1);
            current++;
        } while (current != end);
    }
}

void func_150829D8(GameAEB40Actor *actor) {
    actor->flags &= 0xF7FFFFFD;
    actor->flags |= 4;
    if ((actor->nested != NULL) && (actor->nested->field_56 == 0)) {
        switch (currentLevel) {
            case 0:
            case 10:
            case 14:
            case 18:
            case 19:
            case 25:
            case 27:
            case 44:
            case 60:
            case 61:
            case 66:
            case 67:
            case 68:
                break;
            default:
                actor->flags |= 2;
                break;
        }
    }
}
void actorResetSlot(void *);
u8 *actorAllocateSlot(void);
void actorLoadRepresentationResources(GameAEB40Descriptor *spawnRecord, s32 unused, s32 arg2);
void *func_10003C40(s32, s32, s32, s32);
void func_1506160C(GameAEB40Actor *, u8, u8, u8, u8);
s32 func_151E5F64(s32);
void actorApplyCharacterDefaults(GameAEB40Actor *actor, s32 modelIndex, GameAEB40Descriptor *spawnRecord);
void actorAssignModel(s32 slot, s32 model, s32 unused);
s32 func_150838EC(GameAEB40Actor *actor, s32 animation, s32 arg2, f32 arg3);
s32 func_1503DA9C(GameAEB40Actor *, s32, s32, s32);
s32 actorStartActionList(GameAEB40Actor *, s32, f32, s32);
s32 func_150859AC(s16, s16);
void func_15083384(GameAEB40Actor *actor, s32 appearance);
void func_150832AC(GameAEB40Actor *actor);
s32 modelFindSoundTableIndex(s32 model);
s32 actorEffectsSetup(struct127 *);
void func_15084C30(GameAEB40Actor *actor);
extern s8 D_8008FE44[];
extern s8 D_800D2130;
extern s16 D_800D2132;
extern u8 D_800C67F0;
extern u8 extendedMemoryActive;
extern u8 D_800A7230[];
extern u8 modelUnloadCountdowns[];

s32 actorSpawnFromDescriptor(GameAEB40Descriptor *descriptor, s32 descriptorIndex, s32 arg2, s32 arg3, s32 forcedSlot) {
    s32 model;
    GameAEB40Actor *actor;
    s32 index;

    if (descriptorActorSlots[descriptorIndex] & ~0x80) {
        return 0;
    }
    model = descriptor->model;
    if (forcedSlot != 0) {
        actor = (GameAEB40Actor *)&actors[forcedSlot - 1];
        actorResetSlot(actor);
    } else if (descriptorIndex != -1 && descriptorIndex < playerActorCount) {
        actor = (GameAEB40Actor *)&actors[descriptorIndex];
        actorResetSlot(actor);
    } else {
        actor = (GameAEB40Actor *)actorAllocateSlot();
    }
    index = (struct127 *)actor - actors;
    if (index == 25) {
        return 0;
    }
    if (descriptorIndex != -1) {
        if (descriptor->flags & 0x21) {
            descriptorActorSlots[descriptorIndex] = index + 1;
        } else {
            descriptorActorSlots[descriptorIndex] = index + 0x81;
        }
        actor->field_13F = descriptorIndex;
        if (descriptorIndex < playerActorCount) {
            actor->field_127 = descriptorIndex;
        } else {
            actor->field_127 = 0xFF;
        }
    }
    actor->descriptor = descriptor;
    actorLoadRepresentationResources(descriptor, actor->field_13F, arg3);
    if (index < playerActorCount || model == 0x98 || model == 0x28) {
        actor->nested = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->nested, 0x1C0);
        actor->nested->field_1B8 = 5.0f;
    }
    actor->uniqueId = descriptor->uniqueId;
    actor->field_1D0 = 2;
    actor->field_14C = descriptor->field_20;
    actor->field_150 = descriptor->field_24;
    actor->field_154 = descriptor->field_20;
    actor->field_158 = descriptor->field_24;
    actor->interaction_state = descriptor->state;
    actor->x = descriptor->x;
    actor->y = descriptor->y;
    actor->z = descriptor->z;
    actor->field_212 = 0xFF;
    actor->field_20F = 0xFF;
    actor->field_210 = 0xFF;
    actor->field_211 = 0xFF;
    actor->field_128 = 0xFF;
    actor->oldX = actor->x;
    actor->oldY = actor->y;
    actor->field_1CC = actor->y;
    actor->oldZ = actor->z;
    if ((descriptor->flags & 6) || (descriptor->flags & 4) || (descriptor->flags & 2)) {
        func_1506160C(actor, 4, 0, 0, 0);
    }
    actor->field_232 = descriptor->field_D;
    if (descriptorIndex < playerActorCount && D_8008FE44[descriptorIndex] == -2) {
        actor->nested->field_84 = 1;
        actor->field_232 = 1;
    }
    {
        s32 count;
        s32 i;
        s32 found;
        s32 kind;
        GameAEB40Extra *extra;
        s32 n;
        s32 mode;

        if (actor->field_127 != 0xFF) {
            actor->field_128 = func_151E5F64(actor->field_127);
            actor->nested->field_19A = D_800D2130;
            actor->nested->field_1AF = 0x40;
            actor->nested->field_1B0 = -1;
        }
        actor->field_1CA = descriptor->field_E & 0xF;
        actor->field_1E5 = descriptor->field_F;
        actor->field_1E6 = actor->field_1E5;
        actor->field_221 = 1;
        actor->field_23C = descriptor->field_1C;
        actor->field_23D = descriptor->field_1D;
        actor->field_76 = descriptor->angle << 8;
        actor->field_7A = actor->field_76;
        actor->field_78 = actor->field_76;
        actor->yaw = (actor->field_76 + 0x4000) * 0.0054931640625f;
        actor->field_140 = arg2;
        actor->gravity = 6.0f;
        actor->flags = descriptor->flags_18;
        if (actor->flags & 0x200000) {
            actor->field_224 = actor->y;
        }
        if (actor->flags & 0x10000000) {
            actor->field_38 = actor->y - 500.0f;
        }
        if (actor->flags & 0x800000) {
            D_800C67F0 = 1;
        }
        actor->field_1E4 = descriptor->field_11;
        actor->field_66 = descriptor->field_10;
        actor->field_1DD = 0x78;
        actor->field_1DE = 0x78;
        actor->field_1DF = 0x78;
        actor->field_1E0 = 0xFF;
        actor->field_1E1 = 0xFF;
        actor->field_1E2 = 0xFF;
        actor->field_23E = 4;
        actor->field_246 = 1;
        actor->field_247 = 0x64;
        actor->field_248 = 0x64;
        actor->field_1FC |= 2;
        actorApplyCharacterDefaults(actor, model, descriptor);
        kind = descriptor->field_13;
        n = kind & 0x7F;
        kind &= 0x80;
        actor->field_92 = (kind << 8) | n;
        actor->field_90 = descriptor->field_14;
        actorAssignModel(index, model, 1);
        if (model != 0xFF) {
            func_150838EC(actor, 0, 0, 1.0f);
        } else {
            actor->field_5 = 3;
        }
        if (actor->flags & 0x4000) {
            func_1503DA9C(actor, actor->model, 0, 0);
        }
        if (descriptor->actionList) {
            actorStartActionList(actor, descriptor->actionList, 1.0f, 0);
        }
        if (actor->field_127 != 0xFF) {
            actor->field_1CA = func_150859AC(actor->field_127, 4);
            actor->field_B2 = D_800D2132;
            func_150829D8(actor);
            func_15083384(actor, func_150859AC(index, 1));
        }
        mode = actor->field_66 & 0xC;
        if (mode == 8 || mode == 0xC) {
            func_150832AC(actor);
        } else {
            actor->field_314 = 0;
        }
        actor->field_288 = modelFindSoundTableIndex(model);
        if (multiplayerActive != 0) {
            n = func_151E5F64(actor->field_127);
            if (n >= 4) {
                n = 3;
            }
            if (model == 0x3B) {
                actor->field_68 = n + 1;
            } else if (model == 0x77) {
                actor->field_68 = n + 0x10;
            }
        }
        if (extendedMemoryActive == 0 && currentLevel != 0x1D && descriptor->field_2E == 0xFF) {
            count = actor->modelCount;
            if (count == 0) {
                count = 1;
            }
            for (i = 0; i < count; i++) {
                modelUnloadCountdowns[actor->modelList[i]] = 0xFF;
            }
        }
        if (currentLevel == 0x1D) {
            actor->field_66 &= ~0x20;
        }
        actorEffectsSetup((struct127 *)actor);
        kind = actorGetOverrideOrBaseModel(actor);
        found = 0;
        for (i = 0; i < 2; i++) {
            if (kind == D_800A7230[i * 8]) {
                found = 1;
                break;
            }
        }
        if (found) {
            extra = func_10003C40(0xC, 1, 0, 2);
            actor->field_260 = extra;
            if (extra != NULL) {
                extra->field_8 = 0;
                extra->field_9 = 0xFF;
                extra->field_0 = 0.0f;
                extra->field_4 = 1.0f;
            }
        }
        func_15084C30(actor);
    }
    return index + 1;
}
void *effectAttachmentViewBufferCreate(s32);

void func_150832AC(GameAEB40Actor *actor) {
    GameAEB40Descriptor *descriptor;
    s32 i;
    u8 temp;
    s32 mode;

    descriptor = actor->descriptor;
    if (descriptor != NULL) {
        temp = descriptor->field_2F;
        if (temp == 0) {
            mode = (actor->field_127 == 0) ? 5 : 3;
        } else {
            mode = temp;
        }
        for (i = 0; i <= maxPlayerIndex; i++) {
            actor->viewObjects[i] = effectAttachmentViewBufferCreate(mode);
        }
        if (actor->viewObjects[i - 1] != 0) {
            actor->field_301 = mode;
        }
        actor->field_314 = effectAttachmentSharedCreate();
    }
}

void func_15083384(GameAEB40Actor *actor, s32 appearance) {
    s32 command = -1;

    switch (appearance) {
    case 37:
    case 38:
        if (actor->nested != 0) {
            actor->nested->field_1B2 = 1;
        }
        break;
    case 9:
        actor->hiddenPartMask |= 2;
        break;
    case 13:
        command = 0x76;
        break;
    case 14:
        command = 0x78;
        break;
    case 15:
        command = 0x77;
        actor->hiddenPartMask |= 2;
        break;
    case 29:
    case 30:
    case 31:
    case 32: {
        s32 group = appearance - 29;

        actor->hiddenPartMask = 0x1E;
        if (group < 2) {
            actor->hiddenPartMask &= ~0x14;
        } else {
            actor->hiddenPartMask &= ~8;
        }
        if (group >> 1) {
            actor->hiddenPartMask &= ~2;
        }
    }
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28: {
        s32 group = (appearance - 17) >> 2;

        actor->hiddenPartMask = 0x3E;
        switch (group) {
        case 0: actor->hiddenPartMask &= ~4; break;
        case 1: actor->hiddenPartMask &= ~8; break;
        case 2: actor->hiddenPartMask &= ~0x10; break;
        }
        switch (appearance - (group << 2) - 17) {
        case 1: actor->hiddenPartMask &= ~2; break;
        case 2: actor->hiddenPartMask &= ~0x20; break;
        case 3: actor->hiddenPartMask &= ~0x22; break;
        }
    }
        break;
    }
    if (command != -1) {
        actorStartActionList(actor, command, 0.0f, 0);
    }
}
typedef struct {
    u8 *entries;
    u8 count;
    u8 pad5[3];
} GameAEB40EntryList;

extern GameAEB40EntryList actionLists[];
s32 func_15083AC8(GameAEB40Actor *, s32, s32, s32, s32, s32, s32, s32, f32);
s32 func_15030AF4(GameAEB40Actor *, s32, s32, s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);

s32 actorStartActionList(GameAEB40Actor *actor, s32 actionList, f32 arg2, s32 arg3) {
    u8 *entry;
    s32 index;
    s32 result;
    u8 *entries;

    actionList -= 1;
    result = 0;
    entries = actionLists[actionList].entries;
    for (index = 0; index < actionLists[actionList].count; index++) {
        entry = entries + index * 0x10;
        if (entry[3] == 0) {
            result = func_15083AC8(actor, entry[1], entry[0], 0,
                                    entry[2], entry[4], entry[5], entry[6], arg2);
        } else {
            s32 special;

            if (entry[3] == 2) {
                special = entry[6];
            } else {
                special = -1;
            }
            result = func_15030AF4(actor, entry[0], entry[1], entry[7],
                                   entry[4], entry[5], arg3, actionList + 1,
                                   entry[2], entry + 8, special,
                                   entry[0xE], entry[0xF]);
        }
    }
    return result;
}

void func_150302F0(void *, s32);
struct127 *findActorById(s32);
void actorDestroy(u8 *, s32);

void actorStopActionList(struct127 *actor, s32 actionList) {
    s32 i;
    u8 *entry;
    u8 *entries;
    GameAEB40EntryList *list;
    struct127 *child;

    func_150302F0(actor, actionList);
    actionList -= 1;
    list = &actionLists[actionList];
    entries = list->entries;
    for (i = 0; i < list->count; i++) {
        entry = entries + i * 0x10;
        if (entry[3] == 0) {
            child = findActorById(entry[0]);
            if (child != NULL && child->linkedActorSlot == (actor - actors) + 1) {
                actorDestroy((u8 *)child, 0);
            }
        }
    }
}
extern GameAEB40ModelInfo *modelInfoTable[];
extern u16 modelAnimationCounts[];
s32 func_1502B020(s32, s32, s32, s32);
s32 actorGetAnimationModelRepresentative(GameAEB40Actor *);

/* Semantic role: actor_assign_model.
 * Writes the mutable model byte at +4, handles model 0xFF, applies related
 * defaults, and updates the animation-model byte. A nonzero bank-0F route count
 * gates caching the resolved bank-02 ROM/archive address at +0x58; zero leaves
 * that cache unchanged.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actorAssignModel(s32 slot, s32 model, s32 unused) {
    GameAEB40Actor *actor;

    actor = (GameAEB40Actor *)&actors[slot];
    actor->model = model;
    if (model == 0xFF) {
        actor->field_E4 = 0;
        actor->field_E6 = 0;
        actor->field_E8 = 0;
        actor->field_D2 = 0x46;
        actor->field_D4 = 0x46;
        actor->field_D6 = 0;
        actor->field_160 = 0;
        actor->field_C8 = 0.0f;
    } else {
        GameAEB40ModelInfo *p;

        actor->field_C8 = (f32)modelInfoTable[model]->field_6;
        actorSetScale((u8 *)actor, actor->field_14C, actor->field_150);
        p = modelInfoTable[model];
        actor->field_5 = p->field_12;
    }
    actor->animationModel = actorGetAnimationModelRepresentative(actor);
    if (modelAnimationCounts[actor->animationModel] != 0) {
        actor->field_58 = func_1502B020(0, 2, 2, actor->animationModel);
    }
}
void actorStartAnimation(GameAEB40Actor *, u16, f32, f32, f32, f32, s32);
extern void *modelDataTable[];

s32 func_150838EC(GameAEB40Actor *actor, s32 animation, s32 arg2, f32 arg3) {
    u8 index;

    index = actor->model;
    if (modelDataTable[index] == 0) {
        return 0;
    }
    if (modelAnimationCounts[index] == 0) {
        return 0;
    }
    actor->field_2D0 = func_10003C40(0x3E0, 1, 2, 0);
    if (actor->field_2D0 == 0) {
        return 1;
    }
    func_100226F0(actor->field_2D0, 0x40);
    actorStartAnimation(actor, animation, arg3, 0.0f, 0.0f, 0.0f, arg2);
    return 0;
}
extern u8 *D_80086CAC[];

/* Semantic role: actor_apply_character_defaults (shared, not character-specific).
 * See docs/evidence/assets/naming/character_semantic_naming.md; keep the linked symbol stable.
 */
void actorApplyCharacterDefaults(GameAEB40Actor *actor, s32 modelIndex, GameAEB40Descriptor *spawnRecord) {
    u16 spawnOverride;
    s32 value;
    GameAEB40ModelInfo *defaults;

    value = modelIndex;
    if (value != 0xFF) {
        defaults = modelInfoTable[value];
        if (spawnRecord != 0) {
            spawnOverride = spawnRecord->field_2C;
            value = spawnOverride;
            if (spawnOverride == 0) {
                actor->field_10 = defaults->field_2A;
            } else if (value == 1) {
                actor->field_10 = 0;
            } else {
                actor->field_10 = spawnOverride;
            }
            if (currentLevel == 0x1D) {
                actor->field_10 = 0x3E8;
            }
        } else {
            actor->field_10 = 0;
        }
        actor->field_13B = defaults->field_39;
        actor->field_2CB = defaults->field_33;
        actor->field_2CC = defaults->field_34;
        actor->field_5 = defaults->field_12;
        actor->field_68 = defaults->field_3B;
        actor->field_69 = defaults->field_3C;
        actor->field_160 = defaults->field_2;
        if (defaults->autoModelCount != 0) {
            actor->modelList = D_80086CAC[defaults->modelListIndex];
            actor->autoModelCount = defaults->autoModelCount;
        }
        actor->modelCount =
            actor->autoModelCount + defaults->extraModelCount;
        if (defaults->field_29 != 0) {
            func_15036C70((struct Game64120InitState *)actor);
        }
    }
}
s32 modelLoadAnimationData(s32, s32);
s32 modelLoadCharacterDefaults(s32, s32);
void actorResetOpacity(void *);
extern u8 D_800C35EA;
extern u8 cutsceneTrackedActorsOnly;

s32 func_15083AC8(GameAEB40Actor *arg0, s32 arg1, s32 model, s32 arg3,
    s32 arg4, s32 arg5, s32 arg6, s32 animation, f32 arg8) {
    GameAEB40Actor *parent;
    GameAEB40Actor *actor;
    s32 mode;
    s32 i;
    s32 restore;

    parent = arg0; // FAKE: redundant alias of the parameter reserves the extra frame home the target has
    modelLoadCharacterDefaults(model, 0);
    modelLoadAnimationData(model, 0);
    actor = (GameAEB40Actor *)actorAllocateSlot();
    actor->uniqueId = 0xFF - ((struct127 *)actor - actors);
    actor->field_AB = arg3;
    actor->interaction_state = arg4;
    actorResetOpacity(actor);
    actor->field_232 = 1;
    actor->field_1CA = 1;
    actor->field_125 = 0xFF;
    actor->parent = ((struct127 *)parent - actors) + 1;
    actor->field_5C = arg1;
    actor->field_123 = 1;
    actor->model = model;
    actor->field_66 = parent->field_66;
    actor->field_66 &= ~0x10;
    actor->field_66 = actor->field_66; // ORIG: target stores the cleared flag byte to +0x66 a second time (sb t0,0x66(s2) at 0x15083BA4 after the one at 0x15083BA0)
    actor->field_1DD = parent->field_1DD;
    actor->field_1DE = parent->field_1DE;
    actor->field_1DF = parent->field_1DE;
    actor->field_1E0 = parent->field_1E0;
    actor->field_1E1 = parent->field_1E1;
    actor->field_1E2 = parent->field_1E2;
    if (arg6 == 0) {
        actor->field_14C = 1.0f;
        actor->field_150 = 1.0f;
        actor->field_154 = 1.0f;
        actor->field_158 = 1.0f;
    } else {
        actor->field_14C = parent->field_14C;
        actor->field_150 = parent->field_150;
        actor->field_154 = parent->field_154;
        actor->field_158 = parent->field_158;
    }
    actor->field_101 = arg6;
    actor->field_AC = arg5;
    modelLoadCharacterDefaults(model, 0);
    if (arg5 & 1) {
        actor->flags |= 0x4000;
        actor->field_270 = actor->field_14C * (f32)(u32)modelInfoTable[model]->radius;
    }
    mode = 0;
    if (arg5 & 2) {
        mode = 1;
    }
    for (i = 0; i <= maxPlayerIndex; i++) {
        actor->viewObjects[i] = effectAttachmentViewBufferCreate(1);
    }
    if (actor->viewObjects[i - 1] != NULL) {
        actor->field_301 = 1;
    }
    actor->field_314 = effectAttachmentSharedCreate();
    if (D_800C35EA == 1) {
        restore = 1;
    } else {
        restore = 0;
    }
    if (restore) {
        cutsceneTrackedActorsOnly = 0;
    }
    actorApplyCharacterDefaults(actor, model, 0);
    actorAssignModel((struct127 *)actor - actors, model, 1);
    func_150838EC(actor, animation, mode, arg8);
    if (restore) {
        cutsceneTrackedActorsOnly = 1;
    }
    return (s32)actor;
}

s32 findFreeDescriptorId(void) {
    s32 id;
    s32 i;

    id = 1;
    i = 0;
    if (actorDescriptorCount > 0) {
        do {
            if (id == actorDescriptors[i].uniqueId) {
                id += 1;
                i = 0;
            }
            i += 1;
        } while (i < actorDescriptorCount);
    }
    if (id >= 0x100) {
        id = 0xFF;
    }
    return id;
}

s32 findDescriptorIndexById(u8 uniqueId) {
    s32 i;

    if (uniqueId == 0) {
        return -1;
    }
    for (i = 0; i < actorDescriptorCount; i++) {
        if (actorDescriptors[i].uniqueId == uniqueId) {
            return &actorDescriptors[i] - actorDescriptors;
        }
    }
    return -1;
}

struct127 *findActorByUniqueId(u8 uniqueId) {
    struct127 *actor;
    s32 i;

    if (uniqueId == 0) {
        return NULL;
    }
    actor = actors;
    for (i = 0; i < 0x1A; i++, actor++) {
        if (actor->interaction_state != 0 && actor->unique_id == uniqueId) {
            return actor;
        }
    }
    return NULL;
}

s32 findActorIndexByUniqueId(u8 uniqueId) {
    struct127 *actor;

    actor = findActorByUniqueId(uniqueId);
    if (actor != NULL) {
        return actor - actors;
    }
    return -1;
}
struct127 *findActorBySpawnIndex(s32);

s32 findActorIndexBySpawnIndex(s32 spawnIndex) {
    struct127 *actor;

    actor = findActorBySpawnIndex(spawnIndex);
    if (actor != NULL) {
        return actor - actors;
    }
    return -1;
}
void func_10004074(s32);
void func_10023A10(void *, void *, s32);
extern u16 modelVertexCounts[];
extern void *modelStreamBase[];
extern u8 modelSharedBufferRefCounts[];

/* Model-buffer view of the actor: the parent slot at +0x65, descriptor at +0x144, buffers at +0x28C (integer addresses here), model list at +0x2C4. */
typedef struct GameAEB40ModelActor {
    u8 pad0[0x65];
    u8 parent;
    u8 pad66[0xDE];
    u8 *config;
    u8 pad148[0x144];
    s32 buffers[7][2];
    u8 *models;
    u8 pad2C8[0x64];
} GameAEB40ModelActor;

s32 func_15084044(GameAEB40ModelActor *actor, s32 arg1) {
    u8 *config;
    s32 mode;
    s32 model;
    void **shared;
    s32 i;
    s32 failed;
    s32 size;

    if (actor->parent != 0) {
        config = ((GameAEB40ModelActor *)&actors)[actor->parent - 1].config;
    } else {
        config = actor->config;
    }
    model = actor->models[arg1];
    if (config != NULL) {
        mode = config[0x10] & 3;
    } else {
        mode = 0;
    }
    if (model == 0) {
        mode = 2;
    }
    shared = &modelStreamBase[model];
    if (actor->buffers[arg1][0] != 0 && actor->buffers[arg1][1] != 0) {
        return 0;
    }
    if (*shared == NULL) {
        return 0;
    }
    failed = 0;
    if (mode == 0) {
        actor->buffers[arg1][0] = actor->buffers[arg1][1] = (s32)*shared;
        modelSharedBufferRefCounts[model] += 2;
    } else if (mode == 1) {
        if (actor->buffers[arg1][0] == 0 || actor->buffers[arg1][0] == (s32)*shared) {
            if (modelSharedBufferRefCounts[model] != 0) {
                size = modelVertexCounts[model] << 4;
                actor->buffers[arg1][0] = (s32)func_10003C40(size, 1, 2, 2);
                if (actor->buffers[arg1][0] == 0) {
                    failed = 1;
                } else if (actor->buffers[arg1][0] != 0) {
                    func_10023A10(*shared, (void *)actor->buffers[arg1][0], size);
                } else {
                    actor->buffers[arg1][0] = (s32)*shared;
                }
            } else {
                actor->buffers[arg1][0] = actor->buffers[arg1][1] = (s32)*shared;
                modelSharedBufferRefCounts[model] += 2;
            }
        }
        actor->buffers[arg1][1] = actor->buffers[arg1][0];
    } else if (mode == 2) {
        for (i = 0; i < 2; i++) {
            if (actor->buffers[arg1][i] == 0 || actor->buffers[arg1][i] == (s32)*shared ||
                (i == 1 && actor->buffers[arg1][0] == actor->buffers[arg1][1])) {
                if (modelSharedBufferRefCounts[model] != 0) {
                    size = modelVertexCounts[model] << 4;
                    actor->buffers[arg1][i] = (s32)func_10003C40(size, 1, 2, 2);
                    if (actor->buffers[arg1][i] == 0) {
                        failed = 1;
                        if (i == 1) {
                            if (actor->buffers[arg1][0] != (s32)*shared) {
                                func_10004074(actor->buffers[arg1][0]);
                            } else {
                                modelSharedBufferRefCounts[model] -= 1;
                            }
                            actor->buffers[arg1][0] = 0;
                        }
                        break;
                    }
                    if (actor->buffers[arg1][i] != 0) {
                        func_10023A10(*shared, (void *)actor->buffers[arg1][i], size);
                    } else {
                        actor->buffers[arg1][i] = (s32)*shared;
                    }
                } else {
                    actor->buffers[arg1][i] = (s32)*shared;
                    modelSharedBufferRefCounts[model] += 1;
                }
            }
        }
    }
    return failed;
}
void func_150843AC(GameAEB40Actor *, s32);

void func_1508434C(GameAEB40Actor *actor) {
    s32 index;
    s32 count;

    count = actor->modelCount;
    if (count == 0) {
        count = 1;
    }
    index = 0;
    if (count > 0) {
        do {
            func_150843AC(actor, index);
            index += 1;
        } while (index != count);
    }
}
void func_100043B4(void *, s32);

void func_150843AC(GameAEB40Actor *actor, s32 slot) {
    s32 i;
    void *resource;
    u8 resource_index;

    if ((actor->buffers[slot][0] != 0) ||
        (actor->buffers[slot][1] != 0)) {
        resource_index = actor->modelList[slot];
        for (i = 0; i < 2; i++) {
            resource = actor->buffers[slot][i];
            if (resource == 0) {
                continue;
            }
            if (resource != modelStreamBase[resource_index]) {
                func_100043B4(resource, 3);
            } else {
                modelSharedBufferRefCounts[resource_index] -= 1;
            }
            actor->buffers[slot][i] = 0;
        }
    }
}

/* Semantic role: actor_load_representation_resources.
 * Load bank-11 defaults and bank-0F routes for the spawn model's representation
 * list. The second parameter is unused here; arg2 is forwarded without assigning it a role.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void actorLoadRepresentationResources(GameAEB40Descriptor *spawnRecord, s32 unused, s32 arg2) {
    s32 modelCount;
    s32 modelOffset;
    GameAEB40ModelInfo *defaults;
    u8 *modelEntry;
    u8 *modelIndices;
    u8 modelIndex;

    modelIndex = spawnRecord->model;
    if (modelIndex != 0xFF) {
        modelLoadCharacterDefaults(modelIndex, arg2);
        defaults = modelInfoTable[modelIndex];
        modelIndices = &spawnRecord->model;
        modelCount = defaults->autoModelCount;
        if (modelCount == 0) {
            modelCount = 1;
        } else {
            modelIndices = D_80086CAC[defaults->modelListIndex];
        }
        modelOffset = 0;
        modelEntry = modelIndices;
        modelCount += defaults->extraModelCount;
        if (modelCount > 0) {
            do {
                modelLoadCharacterDefaults(*modelEntry, arg2);
                modelLoadAnimationData(*modelEntry, arg2);
                modelOffset++;
                modelEntry++;
            } while (modelOffset != modelCount);
        }
    }
}
extern u32 modelVertexSegments[];
extern s32 modelSupportTriangles[];
extern s32 modelSavedTexCoords[];

void func_15084558(GameAEB40Actor *actor) {
    void *route;
    u8 *resource;
    s32 self;
    u8 *list;
    s32 count;
    s32 model;
    s32 i;
    s32 j;
    s32 k;
    u8 n;
    s32 freeShared;
    s32 freeRoute;
    s32 freeDefaults;
    GameAEB40Actor *other;
    u8 *entries;
    u32 *slot;

    model = actor->model;
    if (model != 0xFF && modelStreamBase[model] != NULL) {
        count = actor->modelCount;
        list = actor->modelList;
        func_1508434C(actor);
        for (i = 0; i < count; i++) {
            self = (struct127 *)actor - actors;
            freeShared = 1;
            freeRoute = 1;
            freeDefaults = 1;
            for (j = 0; j < i; j++) { // ORIG: body-less j < i scan the target keeps as an empty unrolled IV loop (0x84610-0x84648)
                if (list[j] == list[i]) {} // FAKE: dead compare keeps the list+j pointer IV (v0) and list+i address (s0) of the empty scan alive
            }
            for (j = 0; j < 25; j++) {
                if (j != self) {
                    other = (GameAEB40Actor *)&actors[j];
                    if (other->interaction_state != 0 && other->model != 0xFF && other->field_5 != 2) {
                        n = other->modelCount;
                        entries = other->modelList;
                        for (k = 0; k < n; k++) {
                            if (entries[k] == list[i]) {
                                freeShared = 0;
                            }
                            if (modelDataTable[entries[k]] == modelDataTable[list[i]] && modelDataTable[entries[k]] != NULL) {
                                freeRoute = 0;
                            }
                            if (modelInfoTable[entries[k]] == modelInfoTable[list[i]] && modelInfoTable[entries[k]] != NULL) {
                                freeDefaults = 0;
                            }
                        }
                    }
                }
            }
            if (freeRoute) {
                if (modelDataTable[list[i]] != NULL) {
                    route = modelDataTable[list[i]];
                    func_100043B4((u8 *)route - 0x10, 3);
                    for (k = 0; k < 187; k++) {
                        if (route == modelDataTable[k]) {
                            modelDataTable[k] = NULL;
                        }
                    }
                }
            }
            if (freeDefaults) {
                resource = (u8 *)modelInfoTable[list[i]];
                if (resource != NULL) {
                    resource -= 0x10;
                    func_100043B4(resource, 3);
                    modelInfoTable[list[i]] = NULL;
                }
            }
            if (freeShared) {
                if (modelStreamBase[list[i]] != NULL) {
                    slot = &modelVertexSegments[model];
                    if (*slot != 0) {
                        func_10004074(*slot);
                        *slot = 0;
                        func_10004074(modelSupportTriangles[model]);
                        modelSupportTriangles[model] = 0;
                    }
                    if (modelSavedTexCoords[model] != 0) {
                        func_10004074(modelSavedTexCoords[model]);
                        modelSavedTexCoords[model] = 0;
                    }
                }
            }
        }
    }
}
/* Semantic role: actor_get_override_or_base_representation_model.
 * Override selector zero uses the first model, not the applied ordinal at +1C8.
 * Nonzero selectors are one-based; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
s32 actorGetOverrideOrBaseModel(void *actor) {
    u8 representationOverrideSelector;

    representationOverrideSelector = *(u8 *)((u8 *)actor + 0x1C9);
    if (representationOverrideSelector != 0) {
        return *(*(u8 **)((u8 *)actor + 0x2C4) + representationOverrideSelector - 1);
    }
    return **(u8 **)((u8 *)actor + 0x2C4);
}
/* Semantic role: actor_get_override_or_last_automatic_model.
 * A nonzero override selects its one-based entry; otherwise use the last
 * automatic entry, or entry zero when the automatic count is zero.
 * Optionally output that ordinal; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
u8 actorGetOverrideOrLastAutomaticModel(GameAEB40Actor *actor, s32 *outIndex) {
    s32 index;

    if (actor->representationOverride) {
        index = actor->representationOverride - 1;
    } else if (actor->autoModelCount) {
        index = actor->autoModelCount - 1;
    } else {
        index = 0;
    }
    if (outIndex) {
        *outIndex = index;
    }
    return actor->modelList[index];
}
void func_1510D720(s32);

typedef struct GameAEB40ModelResource {
    u32 field_0;
    s32 field_4;
    u32 field_8;
} GameAEB40ModelResource;

extern GameAEB40ModelResource *modelTextureEntries[];
extern u16 modelTextureEntryCounts[];

void func_15084A18(void) {
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    GameAEB40ModelResource *entry;
    GameAEB40Actor *actor;

    for (i = 0; i < 0xBB; i++) {
        if (modelUnloadCountdowns[i] == 0xFF || modelUnloadCountdowns[i] == 0) {
            continue;
        }
        if (modelUnloadCountdowns[i] == 1 && modelStreamBase[i] != NULL && modelVertexSegments[i] == 0) {
            for (n = 0; n < 0x19; n++) {
                actor = (GameAEB40Actor *)&actors[n];
                if (actor->interaction_state != 0) {
                    for (j = 0; j < actor->modelCount; j++) {
                        for (k = 0; k < 2; k++) {
                            if (actor->buffers[j][k] == modelStreamBase[i]) {
                                actor->buffers[j][k] = NULL;
                            }
                        }
                        if (i == actor->modelList[j]) {
                            func_150843AC(actor, j);
                        }
                    }
                }
            }
            entry = modelTextureEntries[i];
            for (k = 0; k < modelTextureEntryCounts[i]; k++) {
                if (entry[k].field_0 >= 0x10000000U) {
                    func_1510D720(entry[k].field_4);
                }
            }
            func_10004074((s32)((u8 *)modelStreamBase[i] - 0x38));
            modelSharedBufferRefCounts[i] = 0;
            modelStreamBase[i] = NULL;
        }
        modelUnloadCountdowns[i]--;
    }
}

void func_15084C30(GameAEB40Actor *actor) {
    struct197 *animState;
    f32 value;

    if (actor->model == 0x94) {
        animState = actor->field_2D0;
        value = (f32)(randomU32() % (u32)(s32)animState->unk18);
        animState->unk8 = value;
    }
}
extern u8 modelSoundTableCount;
extern u16 modelSoundTableModelIds[];

s32 modelFindSoundTableIndex(s32 model) {
    s32 i;
    s32 result;

    result = 0;
    for (i = 0; i < modelSoundTableCount; i++) {
        if (model == modelSoundTableModelIds[i]) {
            result = i;
            break;
        }
    }
    return result;
}

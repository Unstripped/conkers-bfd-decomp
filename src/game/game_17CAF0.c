#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_17CAF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15150400
 * - func_1515080C
 * - func_15152520
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_15144A74(void *, void *);                  /* extern */
s32 func_15144E80(void *, void *, void *, void *);  /* extern */
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);      /* extern */

void func_1514F640(s32 arg0, u8 *arg1) {

    *(s8 *)arg1 = 2;
    *(f32 *)((u8 *)arg1 + 0x28) = (f32) *(f32 *)(arg0 + 0x20);
    if ((func_15144E80((void *)(arg0 + 0xC), arg1 + 0x10, arg1 + 0x1C, (arg1 + 4)) != 0) && (func_15144A74((arg1 + 4), (void *)arg0) < 0.0f)) {
        *(f32 *)((u8 *)arg1 + 4) = (f32) -*(f32 *)((u8 *)arg1 + 4);
        *(f32 *)((u8 *)arg1 + 8) = (f32) -*(f32 *)((u8 *)arg1 + 8);
        *(f32 *)((u8 *)arg1 + 0xC) = (f32) -*(f32 *)((u8 *)arg1 + 0xC);
    }
}
s32 func_15146078(void *, void *, void *);

s32 func_1514F6E8(void *arg0) {
    f32 *third;
    f32 *first;
    f32 *second;
    s32 flags;

    flags = *(u8 *)arg0;
    third = (f32 *)((u8 *)arg0 + 4);
    if (!(flags & 1)) {
        if (vec3Normalize(third, third, 0, 0) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 1;
        *(f32 *)((u8 *)arg0 + 4) *= 1000.0f;
        flags = *(u8 *)arg0;
        *(f32 *)((u8 *)arg0 + 8) *= 1000.0f;
        *(f32 *)((u8 *)arg0 + 0xC) *= 1000.0f;
    }
    if (!(flags & 2)) {
        if ((flags = func_15146078((u8 *)arg0 + 4, (u8 *)arg0 + 0x10,
                          (u8 *)arg0 + 0x1C)) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 6;
        flags = *(u8 *)arg0;
    }
    first = (f32 *)((u8 *)arg0 + 0x10);
    if (!(flags & 4)) {
        if (vec3Normalize(first, first, 0, 0) == 0) {
            return 0;
        }
        second = (f32 *)((u8 *)arg0 + 0x1C);
        if (vec3Normalize(second, second, 0, 0) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 4;
    }
    return 1;
}
f32 randomUnitFloat(void);

void func_1514F808(u8 *arg0, f32 magnitude, f32 *outDirection) {
    f32 second;
    f32 first;

    yawRadiusToXZOffset((s16)(randomU32() & 0xFF), *(f32 *)(arg0 + 0x28) * randomUnitFloat(), &first, &second);
    outDirection[0] = (*(f32 *)(arg0 + 0x4) + (*(f32 *)(arg0 + 0x1C) * second + *(f32 *)(arg0 + 0x10) * first)) * magnitude;
    outDirection[1] = (*(f32 *)(arg0 + 0x8) + (*(f32 *)(arg0 + 0x20) * second + *(f32 *)(arg0 + 0x14) * first)) * magnitude;
    outDirection[2] = (*(f32 *)(arg0 + 0xC) + (*(f32 *)(arg0 + 0x24) * second + *(f32 *)(arg0 + 0x18) * first)) * magnitude;
}

typedef struct {
    u8 pad_0[0xC];
    f32 field_C;
    u8 field_10;
} Game17CAF0Emitter;

typedef struct Game17CAF0SpreadConfig {
    s32 countBase, countRange;
    Vec3f position;
    f32 speedBase, speedRange;
    f32 sizeBase, sizeRange;
    f32 durationBase, durationRange;
    s32 lifeBase, lifeRange;
    f32 field34, field38, field3C, field40;
    s16 field44, field46, field48, field4A, field4C, field4E;
    s8 field50;
} Game17CAF0SpreadConfig;

void func_151A2AD4(Vec3f *, Vec3f *, f32, f32, s32, f32, f32, f32, f32,
                  s16, s16, s16, s16, s16, s16, s8, u8, s32);

void func_1514F8F8(Game17CAF0SpreadConfig *config, Vec3f *base,
                   Vec3f *axis0, Vec3f *axis1,
                   f32 spread, u8 arg5, s32 arg6) {
    s32 count;
    Vec3f velocity;
    struct { f32 first, second; } cone;
    f32 speed;

    base->x *= 1000.0f;
    base->y *= 1000.0f;
    base->z *= 1000.0f;
    count = (randomU32() % ((u32)config->countRange + 1)) + config->countBase;
    while (count != 0) {
        speed = randomUnitFloat() * config->speedRange + config->speedBase;
        yawRadiusToXZOffset((s16)(randomU32() & 0xFF), randomUnitFloat() * spread, &cone.first, &cone.second);
        velocity.x = (axis0->x * cone.first + axis1->x * cone.second + base->x) * speed;
        velocity.y = (axis0->y * cone.first + axis1->y * cone.second + base->y) * speed;
        velocity.z = (axis0->z * cone.first + axis1->z * cone.second + base->z) * speed;
        func_151A2AD4(&config->position, &velocity,
            randomUnitFloat() * config->sizeRange + config->sizeBase,
            randomUnitFloat() * config->durationRange + config->durationBase,
            (randomU32() % ((u32)config->lifeRange + 1)) + config->lifeBase,
            config->field34, config->field38, config->field3C, config->field40,
            config->field44, config->field46, config->field48, config->field4A,
            config->field4C, config->field4E, config->field50, arg5, arg6);
        count--;
    }
}



void func_1514FB98(void *emitter, u8 arg1, s32 arg2) {
    Vec3f sp34;
    Vec3f sp28;

    if (func_15146078(emitter, &sp34, &sp28) != 0) {
        func_1514F8F8((Game17CAF0SpreadConfig *)&((Game17CAF0Emitter *)emitter)->field_10, emitter, &sp34, &sp28,
                      ((Game17CAF0Emitter *)emitter)->field_C,
                      arg1, arg2);
    }
}
void func_1514FBFC(void *emitter, u8 arg1, s32 arg2) {
    struct {
        f32 out_2C;
        f32 out_30;
        Vec3f third;
        f32 out_40;
        f32 out_44;
        Vec3f second;
        f32 out_54;
        f32 out_58;
        Vec3f first;
    } locals;

    if (func_15144E80((u8 *) emitter + 0xC, &locals.first, &locals.second, &locals.third)) {
        vec3Normalize(&locals.first.x, &locals.first.x, &locals.out_58, &locals.out_54);
        vec3Normalize(&locals.second.x, &locals.second.x, &locals.out_44, &locals.out_40);
        vec3Normalize(&locals.third.x, &locals.third.x, &locals.out_30, &locals.out_2C);
        if (func_15144A74(&locals.third, emitter) < 0.0f) {
            locals.third.x = -locals.third.x;
            locals.third.y = -locals.third.y;
            locals.third.z = -locals.third.z;
        }
        func_1514F8F8(
            (Game17CAF0SpreadConfig *) ((u8 *) emitter + 0x24),
            &locals.third,
            &locals.first,
            &locals.second,
            *(f32 *) ((u8 *) emitter + 0x20),
            arg1,
            arg2);
    }
}
typedef struct {
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
} Game17CAF0RangeConfig;

void func_151A2A14(s32, s16, s16, f32, f32, f32, s32, f32, f32, f32,
                    f32, s16, s16, s16, s16, s16, s16, s8, u8, s32);

void func_1514FCE8(s16 *arg0, u8 arg1, s32 arg2) {
    Game17CAF0RangeConfig *config;
    s32 count;

    config = (Game17CAF0RangeConfig *)arg0;
    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    while (count != 0) {
        func_151A2A14((s32)&config->position,
            (s16)((randomU32() % (u32)(config->firstRange + 1)) + config->firstBase),
            (s16)((randomU32() % (u32)(config->secondRange + 1)) + config->secondBase),
            (randomUnitFloat() * config->field20) + config->field1C,
            (randomUnitFloat() * config->field28) + config->field24,
            (randomUnitFloat() * config->field30) + config->field2C,
            (randomU32() % (u32)(config->field38 + 1)) + config->field34,
            config->field3C, config->field40, config->field44, config->field48,
            config->field4C, config->field4E, config->field50,
            config->field52, config->field54, config->field56,
            config->field58, arg1, arg2);
        count--;
    }
}
void func_1514F640(s32, u8 *);
typedef struct {
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 speedBase;
    f32 speedRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 pad26[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 pad30;
    u8 kind;
    u8 pad32[2];
    f32 variantChance;
    u8 flag;
    u8 pad39[3];
    f32 flagChance;
} Game17CAF0ParticleConfig;
void func_1514FF44(void *, Game17CAF0ParticleConfig *, s32, u8, s32);

void func_1514FEFC(s32 arg0, Game17CAF0ParticleConfig *config, s32 arg2, u8 arg3, s32 arg4) {
    u8 sp24[0x30];

    func_1514F640(arg0, sp24 + 4);
    func_1514FF44(sp24 + 4, config, arg2, arg3, arg4);
}

void func_1514F808(u8 *, f32, f32 *);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void func_1514FF44(void *arg0, Game17CAF0ParticleConfig *config, s32 arg2, u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    if (func_1514F6E8(arg0) != 0) {
        count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
        if (count != 0) {
            do {
                func_1514F808(arg0,
                    randomUnitFloat() * config->directionRange + config->directionBase,
                    direction);
                func_151D9014(&config->position.x, direction, config->kind,
                    randomUnitFloat() * config->speedRange + config->speedBase,
                    (randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                    (randomU32() % (u32)(config->alphaRange + 1)) + config->alphaBase,
                    randomUnitFloat() * config->sizeRange + config->sizeBase,
                    randomUnitFloat() < config->variantChance,
                    1.4f, 1.4f, 1, (void *)arg2, config->flag,
                    randomUnitFloat() < config->flagChance, arg3, arg4);
                count--;
            } while (count != 0);
        }
    }
}

void yawPitchRadiusToVector(s16, s16, f32, void *);

void func_15150178(s16 *arg0, Game17CAF0ParticleConfig *config, s32 arg2, u8 arg3, s32 arg4) {
    s32 count;
    Vec3f direction;

    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            yawPitchRadiusToVector(
                (s16)(arg0[0] + (randomU32() % (u32)(arg0[1] + 1))),
                (s16)(arg0[2] + (randomU32() % (u32)(arg0[3] + 1))),
                randomUnitFloat() * config->directionRange + config->directionBase,
                &direction);
            func_151D9014(&config->position.x, &direction.x, config->kind,
                randomUnitFloat() * config->speedRange + config->speedBase,
                config->lifeBase + (randomU32() % (u32)(config->lifeRange + 1)),
                config->alphaBase + (randomU32() % (u32)(config->alphaRange + 1)),
                randomUnitFloat() * config->sizeRange + config->sizeBase,
                randomUnitFloat() < config->variantChance,
                1.4f, 1.4f, 1, (void *)arg2, config->flag,
                randomUnitFloat() < config->flagChance, arg3, arg4);
            count--;
        } while (count != 0);
    }
}
typedef struct R5BPacket {
    f32 field00, field04, field08, field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 field40, field44, field48, field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58;
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68;
    s8 field69;
    u8 field6A, pad6B;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    s16 pad76;
    s32 field78;
} R5BPacket;

typedef struct R5BBurstConfig {
    s32 countBase, countRange;
    Vec3f position;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
    s32 field34;
    f32 variantChance, field3C, field40, field44;
    s32 *indices;
    f32 *scales;
    u32 indexCount;
    f32 radius;
    u8 flags, variant;
    u8 pad5A[2];
    s32 size;
    void *data;
} R5BBurstConfig;

void *func_10003C40(s32, s32, s32, s32);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

#ifdef NON_MATCHING
void func_15150400(R5BBurstConfig *arg0, s16 *arg1, u8 arg2, s32 arg3) {
    s32 count;
    R5BPacket packet;
    s16 yaw;
    s16 pitch;
    void *result;

    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field44 = 0.0f;
    packet.field50 = ((arg0->flags & 1) ? 0x800 : 0) | 0x21E9 | 0x10000;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field62 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field69 = -1;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    packet.field78 = 0;
    count = randomU32() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(arg1[1] + 1) + arg1[0];
            pitch = randomU32() % (u32)(arg1[3] + 1) + arg1[2];
            if (randomUnitFloat() < arg0->variantChance) {
                packet.field61 = 0xD;
                packet.field63 = arg0->variant;
            } else {
                packet.field61 = 8;
                packet.field63 = 0;
            }
            packet.field04 = randomUnitFloat() * arg0->field40 + arg0->field3C;
            packet.angles.x = randomUnitFloat() * 360.0f;
            packet.angles.y = randomUnitFloat() * 360.0f;
            packet.angles.z = randomUnitFloat() * 360.0f;
            yawPitchRadiusToVector(yaw, pitch, randomUnitFloat() * arg0->speedRange + arg0->speedBase,
                          &packet.velocity);
            packet.field40 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field48 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field4C = randomUnitFloat() * arg0->durationRange + arg0->durationBase;
            packet.field54 = randomU32() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            yawPitchRadiusToVector(yaw, pitch, arg0->radius, &packet.position);
            packet.position.x += arg0->position.x;
            packet.position.y += arg0->position.y;
            packet.position.z += arg0->position.z;
            {
                u32 index;

                index = randomU32() % arg0->indexCount;
                packet.field56 = arg0->indices[index];
                packet.field0C = (arg0->sizeBase + randomUnitFloat() * arg0->sizeRange) * arg0->scales[index];
                packet.field08 = packet.field0C;
                packet.field00 = arg0->field44 * packet.field0C;
            }
            result = effectSpawnWithParams(&packet, (arg0->flags & 1) ? 3 : 0, 0xFF, arg0->field34, arg0->size, arg2, arg3);
            if (arg0->size > 0 && result != NULL) {
                func_10022EC0((u8 *)result + 0x170, arg0->data, arg0->size);
            }
            count--;
        } while (count != 0);
    }
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_17CAF0/func_15150400.s")
#endif
#ifdef NON_MATCHING
typedef struct R5BSpawnConfig {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange;
    f32 durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter, variantChance;
    u8 variant;
} R5BSpawnConfig;

extern f32 D_800A5FF8;

void func_1515080C(R5BSpawnConfig *arg0, s32 *arg1, f32 *arg2, s32 arg3, void *arg4, s32 arg5,
                   u8 arg6, u8 arg7, s8 arg8, s32 arg9, f32 arg10, u8 arg11, u8 arg12,
                   u8 arg13, s32 arg14) {
    u8 *used;
    R5BPacket packet;
    s32 count;
    s16 yaw;
    s16 pitch;
    s32 modeA;
    s32 modeB;
    s32 modeC;
    s32 i;
    void *result;

    used = func_10003C40(arg3, 2, 2, 1);
    if (used != NULL) {
        for (i = 0; i < arg3; i++) {
            used[i] = 0;
        }
        { // block scope: .bgnb as1 barrier keeps `move s8,s5` ahead of the loads
        s32 remaining;
        remaining = arg3;
        packet.field00 = 1.0f;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.field04 = D_800A5FF8;
        packet.field44 = 0.0f;
        if (arg11 != 0) {
            modeA = 0x4000;
        } else {
            modeA = 0;
        }
        if (arg7 != 0) {
            modeB = 0x80;
        } else {
            modeB = 0;
        }
        if (arg12 != 0) {
            modeC = 0x100000;
        } else {
            modeC = 0;
        }
        packet.field50 = modeC | 0x68 | modeB | 0x3900 | 0x10000 | modeA;
        count = randomU32() % (u32)(arg0->countRange + 1) + arg0->countBase;
        if (arg3 < count) {
            count = arg3;
        }
        packet.field58 = arg6;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 2;
        packet.field6A = 0;
        packet.field6C = 0;
        packet.field70 = 0;
        packet.field72 = 12;
        packet.field74 = 21;
        packet.field69 = arg8;
        if (count != 0) {
            do {
              { // block scope: .bgnb/.endb as1 barrier keeps the target's jal nop slot
                s32 slot;
                s32 found;
                u32 skip;

                slot = 0;
                found = 0;
                yaw = randomU32() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
                pitch = randomU32() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
                yawPitchRadiusToVector(yaw, pitch, randomUnitFloat() * arg0->speedRange + arg0->speedBase,
                              &packet.velocity);
                yawPitchRadiusToVector(yaw, pitch, arg10, &packet.position);
                packet.position.x += arg0->position.x;
                packet.position.y += arg0->position.y;
                packet.position.z += arg0->position.z;
                packet.angles.x = randomUnitFloat() * 360.0f;
                packet.angles.y = randomUnitFloat() * 360.0f;
                packet.angles.z = randomUnitFloat() * 360.0f;
                packet.field40 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
                packet.field48 = randomUnitFloat() * (2.0f * arg0->jitter) - arg0->jitter;
                packet.field4C = randomUnitFloat() * arg0->durationRange + arg0->durationBase;
                packet.field54 = randomU32() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
                skip = randomU32() % (u32)remaining;
                slot = 0; // FAKE: constant-propagates slot into the IV init
                do {
                    while (used[slot] != 0) {
                        slot++;
                    }
                    if (skip != 0) {
                        skip--;
                        slot++;
                        if (slot >= arg3) {
                            slot = 0;
                        }
                    } else {
                        found = 1;
                    }
                } while (found == 0);
                packet.field56 = arg1[slot];
                packet.field0C = (arg0->sizeBase + randomUnitFloat() * arg0->sizeRange) * arg2[slot];
                packet.field08 = packet.field0C;
                used[slot] = 1;
                remaining--;
              }
                if (randomUnitFloat() < arg0->variantChance) {
                    packet.field50 |= 1;
                    packet.field63 = arg0->variant;
                    packet.field61 = 0xD;
                } else {
                    packet.field50 &= ~1;
                    packet.field63 = 0;
                    packet.field61 = 8;
                }
                result = effectSpawnWithParams(&packet, 3, 0xFF, arg9, arg5, arg13, arg14);
                if (arg4 != NULL && result != NULL) {
                    func_10022EC0((u8 *)result + 0x170, arg4, arg5);
                }
                count--;
            } while (count != 0);
        }
        }
    }
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_17CAF0/func_1515080C.s")
#endif
typedef struct Game150D1CConfig {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} Game150D1CConfig;
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_15145C90(s32);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void func_15150D1C(Game150D1CConfig *config, u8 arg1, s32 arg2) {
    s32 count;
    Vec3f direction;
    s16 triangle[9];
    Vec3f point;
    f32 distance;
    s32 surface;

    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            yawPitchRadiusToVector((s16)((randomU32() % (u32)(config->angleRange + 1)) + config->angleBase),
                (s16)((randomU32() % (u32)(config->pitchRange + 1)) + config->pitchBase),
                100.0f, &direction);
            if (func_150AC9C0(config->origin.x, config->origin.y, config->origin.z,
                    direction.x, direction.y, direction.z, 0, triangle,
                    &point.x, &point.y, &point.z, &distance, &surface, 0, 0.0f) != 0 &&
                func_15145C90(surface) != 0 && distance < config->maxDistance) {
                func_151D9B8C(config->kind, randomUnitFloat() * config->sizeRange + config->sizeBase,
                    (randomU32() % 156U) + 100, triangle, &point.x,
                    (randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                    1, 1, 1, arg1, arg2);
            }
            count--;
        } while (count != 0);
    }
}

typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    f32 speedBase, speedRange;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 directionBase, directionRange, jitter;
    f32 sizeBase, sizeRange, scale;
    u8 kind, pad3D;
    s16 lifeBase, lifeRange;
} Game150F90Config;

void *func_1518A3C0(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, f32, u8, s16, u8, s32, u8, s32);

void func_15150F90(Game150F90Config *config, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f jitter;
    f32 width;
    s32 count;
    Vec3f angles;
    Vec3f direction;

    width = config->jitter + config->jitter;
    jitter.y = 0.0f;
    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            angles.x = randomUnitFloat() * 360.0f;
            angles.y = randomUnitFloat() * 360.0f;
            angles.z = randomUnitFloat() * 360.0f;
            yawPitchRadiusToVector(
                (s16)((randomU32() % (u32)(config->angleRange + 1)) + config->angleBase),
                (s16)((randomU32() % (u32)(config->pitchRange + 1)) + config->pitchBase),
                randomUnitFloat() * config->directionRange + config->directionBase,
                &direction);
            jitter.x = randomUnitFloat() * width - config->jitter;
            jitter.z = randomUnitFloat() * width - config->jitter;
            func_1518A3C0(&config->position, &angles,
                randomUnitFloat() * config->speedRange + config->speedBase,
                &direction, &jitter,
                randomUnitFloat() * config->sizeRange + config->sizeBase,
                config->scale, config->kind,
                (randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                arg1, 0, arg2, arg3);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase;
    s16 countRange;
    Vec3f position;
    Vec3f normal;
    u8 triangle[0x14];
    f32 spread;
    u8 field34;
    u8 field35;
    u16 field36;
    s16 field38;
    s16 field3A;
    f32 scaleBase;
    f32 scaleRange;
    s32 flags;
    u8 lifeBase;
    u8 lifeRange;
    u8 pad4A[2];
    f32 durationBase;
    f32 durationRange;
    f32 speedBase;
    f32 speedRange;
    u8 field5C;
    u8 field5D;
    u8 pad5E[2];
    s32 field60;
    s32 field64;
    s16 field68;
    s16 field6A;
    f32 field6C;
    f32 jitter;
} Game1511FCConfig;

typedef struct {
    u8 field0;
    u8 field1;
    s16 field2;
    s16 field4;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    f32 size[3];
    s32 flags;
    u8 life;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} Game1511FCPacket;

typedef struct {
    Vec3f velocity;
    f32 duration;
    f32 field10;
    f32 jitterX;
    f32 field18;
    f32 jitterZ;
} Game1511FCMotion;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
extern u8 defaultVertexColors[];

void func_151511FC(Game1511FCConfig *config, u8 arg1, s32 arg2) {
    void *result;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    Game1511FCPacket packet;
    Game1511FCMotion motion;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    packet.field54 = config->field68;
    packet.field56 = config->field6A;
    packet.field0 = config->field34;
    packet.field1 = config->field35;
    packet.field2 = config->field36;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.colour[0] = 0xFF;
    packet.colour[1] = 0xFF;
    packet.colour[2] = 0xFF;
    packet.colour[3] = 0xFF;
    packet.position = config->position;
    packet.size[0] = 1.0f;
    packet.size[1] = 1.0f;
    packet.size[2] = 1.0f;
    packet.flags = config->flags | 0x08000000;
    packet.field45 = 0xFF;
    packet.field46 = config->field5C;
    packet.field47 = config->field5D;
    motion.field10 = config->field6C;
    if (func_15144E80(config->triangle, &basis1, &basis2, &basis3) != 0) {
        vec3Normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        vec3Normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        vec3Normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (func_15144A74(&basis3, &config->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        motion.field18 = 0.0f;
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
        if (count != 0) {
            do {
                random = randomU32();
                yawRadiusToXZOffset((s16)(random & 0xFF), randomUnitFloat() * config->spread, &first, &second);
                speed = randomUnitFloat() * config->speedRange + config->speedBase;
                packet.field4 = randomUnitFloat() * (f32)config->field3A + (f32)config->field38;
                packet.scale[1] = randomUnitFloat() * config->scaleRange + config->scaleBase;
                packet.scale[0] = packet.scale[1];
                packet.rotation.x = randomUnitFloat() * 360.0f;
                packet.rotation.y = randomUnitFloat() * 360.0f;
                packet.rotation.z = randomUnitFloat() * 360.0f;
                packet.life = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                motion.duration = randomUnitFloat() * config->durationRange + config->durationBase;
                motion.jitterX = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
                motion.jitterZ = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
                result = func_1513D2F0(&packet, defaultVertexColors, 0x19, 0, 0, 0x17,
                                       (randomU32() & 1) * 2 + (randomU32() & 1),
                                       config->field60, config->field64, 0x20, arg1, arg2);
                if (result != NULL) {
                    func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
                }
                count--;
            } while (count != 0);
        }
    }
}
typedef struct {
    Vec3f position;
    s16 life, enabled;
    s32 active;
    u8 field14, fade, pad16[2];
    s32 field18;
} Game151A38Spawn;

typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    u8 pad14[4];
    u8 red, green, blue, alpha;
    s16 field1C, field1E;
} Game151A38Motion;

typedef struct {
    Vec3f position;
    Vec3f normal;
    s16 triangle[9];
    u8 pad2A[2];
    f32 spread;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad57;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad73;
    s32 field74, field78;
    s32 flags[8];
    s16 field9C, field9E;
    s32 fieldA0;
} Game151670Config;

void func_15151670(Game151670Config *config, u8 arg1, s32 arg2) {
    Game151A38Spawn spawn;
    Game151A38Motion motion;
    u8 kind;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    kind = arg1; // FAKE: kind copies the parameter; using arg1 directly changes codegen (fdiff 1)
    if (func_15144E80(config->triangle, &basis1, &basis2, &basis3) != 0) {
        vec3Normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        vec3Normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        vec3Normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (func_15144A74(&basis3, &config->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        spawn.active = 1;
        spawn.enabled = config->enabled;
        motion.green = config->green;
        motion.blue = config->blue;
        motion.red = config->red;
        motion.field1C = config->field9C;
        motion.field1E = config->field9E;
        spawn.position = config->position;
        spawn.field18 = config->fieldA0;
        count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
        if (count != 0) {
            do {
                random = randomU32();
                yawRadiusToXZOffset((s16)(random & 0xFF), randomUnitFloat() * config->spread,
                              &first, &second);
                speed = randomUnitFloat() * config->speedRange + config->speedBase;
                motion.alpha = randomU32() % (u32)(config->alphaRange + 1) + config->alphaBase;
                spawn.fade = randomU32() % (u32)(config->fadeRange + 1) + config->fadeBase;
                spawn.life = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
                motion.size = randomUnitFloat() * config->sizeRange + config->sizeBase;
                motion.growth = randomUnitFloat() * config->growthRange + config->growthBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                func_15147DA0(&spawn, &motion, 0, config->callbacks[0], config->callbacks[1],
                             config->callbacks[2], config->callbacks[3], config->callbacks[4],
                             config->callbacks[5], config->field74, config->field78,
                             config->flags, 0, kind, arg2);
                count--;
            } while (count != 0);
        }
    }
}

typedef struct {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[8];
    s16 field80, field82;
    s32 field84;
} Game151A38Config;

void func_15151A38(Game151A38Config *config, u8 arg1, s32 arg2) {
    Game151A38Spawn spawn;
    Game151A38Motion motion;
    f32 speed;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 sinePitch;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.active = 1;
    spawn.enabled = config->enabled;
    motion.green = config->green;
    motion.blue = config->blue;
    motion.red = config->red;
    spawn.position = config->position;
    motion.field1C = config->field80;
    motion.field1E = config->field82;
    spawn.field18 = config->field84;
    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            sinePitch = byteAngleSin(pitch);
            cosinePitch = byteAngleSin(pitch - 64);
            sineYaw = byteAngleSin(yaw);
            cosineYaw = byteAngleSin(yaw - 64);
            speed = randomUnitFloat() * config->speedRange + config->speedBase;
            motion.alpha = randomU32() % (u32)(config->alphaRange + 1) + config->alphaBase;
            spawn.fade = randomU32() % (u32)(config->fadeRange + 1) + config->fadeBase;
            spawn.life = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            motion.size = randomUnitFloat() * config->sizeRange + config->sizeBase;
            horizontal = speed * sinePitch;
            motion.growth = randomUnitFloat() * config->growthRange + config->growthBase;
            motion.velocity.x = horizontal * cosineYaw;
            motion.velocity.y = -speed * cosinePitch;
            motion.velocity.z = horizontal * sineYaw;
            func_15147DA0(&spawn, &motion, 0, config->callbacks[0], config->callbacks[1],
                         config->callbacks[2], config->callbacks[3], config->callbacks[4],
                         config->callbacks[5], config->field58, config->field5C,
                         config->flags, 0, arg1, arg2);
            count--;
        } while (count != 0);
    }
}

typedef struct Game154884Descriptor {
    f32 field00, field04, field08, field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 field40, field44, field48, field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58;
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    u8 unknown76[6];
} Game154884Descriptor;

typedef struct Game151D6CConfig {
    s32 countBase, countRange;
    Vec3f position;
    Vec3f normal;
    u8 triangle[0x14];
    f32 spread;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
} Game151D6CConfig;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15151D6C(Game151D6CConfig *config, s32 *indices, f32 *scales, u32 indexCount, u8 arg4, s32 arg5) {
    s32 count;
    Game154884Descriptor packet;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 second;
    f32 first;
    f32 speed;
    u32 random;

    if (func_15144E80(config->triangle, &basis1, &basis2, &basis3) == 0) {
        return;
    }
    vec3Normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
    vec3Normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
    vec3Normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
    if (func_15144A74(&basis3, &config->normal) < 0.0f) {
        basis3.x = -basis3.x;
        basis3.y = -basis3.y;
        basis3.z = -basis3.z;
    }
    basis3.x *= 1000.0f;
    basis3.y *= 1000.0f;
    basis3.z *= 1000.0f;
    packet.field00 = 1.0f;
    packet.field04 = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.position = config->position;
    packet.field44 = 0.0f;
    packet.field50 = 0x29E8;
    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field61 = 8;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    if (count != 0) {
        do {
            speed = randomUnitFloat() * config->speedRange + config->speedBase;
            random = randomU32();
            yawRadiusToXZOffset((s16)(random & 0xFF), randomUnitFloat() * config->spread, &first, &second);
            packet.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
            packet.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
            packet.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
            packet.angles.x = randomUnitFloat() * 360.0f;
            packet.angles.y = randomUnitFloat() * 360.0f;
            packet.angles.z = randomUnitFloat() * 360.0f;
            {
                u32 index;

                index = randomU32() % indexCount;
                packet.field56 = indices[index];
                packet.field0C = (config->sizeBase + randomUnitFloat() * config->sizeRange) * scales[index];
                packet.field08 = packet.field0C;
            }
            packet.field40 = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
            packet.field48 = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
            packet.field4C = randomUnitFloat() * config->durationRange + config->durationBase;
            packet.field54 = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            func_15132A4C(&packet, 3, 0xFF, 0, arg4, arg5);
            count--;
        } while (count != 0);
    }
}

typedef struct Game152190Config {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
} Game152190Config;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15152190(Game152190Config *config, s32 *indices, f32 *scales, u32 indexCount,
                   f32 radius, u8 arg5, u8 arg6, s32 arg7) {
    u32 flags;
    Game154884Descriptor packet;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.field00 = 1.0f;
    packet.field04 = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field44 = 0.0f;
    if (arg5 != 0) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    packet.field50 = flags | 0x29E8;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field61 = 8;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            packet.angles.x = randomUnitFloat() * 360.0f;
            packet.angles.y = randomUnitFloat() * 360.0f;
            packet.angles.z = randomUnitFloat() * 360.0f;
            yawPitchRadiusToVector(yaw, pitch, randomUnitFloat() * config->speedRange + config->speedBase,
                          &packet.velocity);
            packet.field40 = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
            packet.field48 = randomUnitFloat() * (2.0f * config->jitter) - config->jitter;
            packet.field4C = randomUnitFloat() * config->durationRange + config->durationBase;
            packet.field54 = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            yawPitchRadiusToVector(yaw, pitch, radius, &packet.position);
            packet.position.x += config->position.x;
            packet.position.y += config->position.y;
            packet.position.z += config->position.z;
            {
                u32 index;

                index = randomU32() % indexCount;
                packet.field56 = indices[index];
                packet.field0C = (config->sizeBase + randomUnitFloat() * config->sizeRange) * scales[index];
                packet.field08 = packet.field0C;
            }
            func_15132A4C(&packet, 3, 0xFF, 0, arg6, arg7);
            count--;
        } while (count != 0);
    }
}

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Game17CAF0Color;

typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, jitter, sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    s32 field34, field38, field3C;
    f32 field40, field44, scaleBase, scaleRange;
    Vec3f velocityBase, velocityRange;
    Game17CAF0Color firstColor, secondColor;
    u8 flags, mode;
    s16 field72, field74;
} Game152520Config;

typedef struct {
    u8 flags, field01, field02;
    s8 field03, field04;
    u8 pad05;
    s16 life;
    s32 field08, field0C, field10, field14, field18;
    s32 field1C, field20, field24, field28;
    u8 field2C, field2D, pad2E[2];
    Game17CAF0Color firstColor, secondColor;
    u8 field38, pad39[3];
    s32 field3C;
    u8 field40, field41, pad42[2];
    Vec3f position;
    u8 pad50[4];
    s16 field54, field56;
} Game152520Descriptor;

typedef struct {
    Vec3f angles;
    f32 scale;
    Vec3f direction, velocity;
    f32 size, jitter;
    u8 mode, pad31[3];
} Game152520Motion;

s32 func_15157898(s32, s32, s32, f32, s32, s32, s32, u8, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15152520 CURRENT (1067) */
void func_15152520(Game152520Config *arg0, s32 arg1, s32 arg2) {
    u8 priority;
    /* The 0x38-byte motion copy includes the descriptor's first four bytes. */
    struct {
        Game152520Motion motion;
        Game152520Descriptor descriptor;
    } packet;
    s32 count;
    u32 randomPitch;

    priority = arg1;
    packet.descriptor.field38 = 0;
    packet.descriptor.flags = arg0->flags | 2;
    packet.descriptor.field01 = 0;
    packet.descriptor.field02 = 1;
    packet.descriptor.field03 = -1;
    packet.descriptor.field04 = -1;
    packet.descriptor.field08 = arg0->field34;
    packet.descriptor.field0C = arg0->field38;
    packet.descriptor.field24 = 0x80;
    packet.descriptor.field28 = 0x20;
    packet.descriptor.field10 = 0;
    packet.descriptor.field14 = 0x220405;
    packet.descriptor.field18 = 0x40200;
    packet.descriptor.field2C = 0;
    packet.descriptor.field2D = 8;
    packet.descriptor.field1C = 1;
    packet.descriptor.field20 = 0x38;
    packet.descriptor.field3C = 0;
    packet.descriptor.field40 = 0;
    packet.descriptor.field41 = 2;
    packet.descriptor.position = arg0->position;
    packet.motion.jitter = arg0->jitter;
    packet.descriptor.firstColor = arg0->firstColor;
    packet.descriptor.secondColor = arg0->secondColor;
    packet.descriptor.field54 = arg0->field72;
    packet.descriptor.field56 = arg0->field74;
    packet.motion.mode = arg0->mode;
    count = randomU32() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            packet.descriptor.life = randomU32() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            packet.motion.angles.x = randomUnitFloat() * 360.0f;
            packet.motion.angles.y = randomUnitFloat() * 360.0f;
            packet.motion.angles.z = randomUnitFloat() * 360.0f;
            packet.motion.scale = randomUnitFloat() * arg0->scaleRange + arg0->scaleBase;
            arg1 = randomU32();
            randomPitch = randomU32();
            yawPitchRadiusToVector(
                (s16)((u32)arg1 % (u32)(arg0->yawRange + 1) + arg0->yawBase),
                (s16)(randomPitch % (u32)(arg0->pitchRange + 1) + arg0->pitchBase),
                randomUnitFloat() * arg0->speedRange + arg0->speedBase,
                &packet.motion.direction);
            packet.motion.velocity.x = randomUnitFloat() * arg0->velocityRange.x + arg0->velocityBase.x;
            packet.motion.velocity.y = randomUnitFloat() * arg0->velocityRange.y + arg0->velocityBase.y;
            packet.motion.velocity.z = randomUnitFloat() * arg0->velocityRange.z + arg0->velocityBase.z;
            packet.motion.size = randomUnitFloat() * arg0->sizeRange + arg0->sizeBase;
            func_15157898((s32)&packet.descriptor, (s32)&packet, arg0->field3C,
                randomUnitFloat() * arg0->field44 + arg0->field40,
                0, 0, 0, priority, arg2);
            count--;
        } while (count != 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15152520 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_17CAF0/func_15152520.s")

typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, field24;
    f32 scaleBase, scaleRange;
    s8 colorIndex;
    u8 pad31;
    s16 lifeBase, lifeRange;
    u8 pad36[2];
    f32 field38, field3C, field40, field44, field48;
} Game152874Config;

typedef struct {
    Vec3f position, direction;
    f32 field18, field1C;
    Game17CAF0Color color;
    s32 lifetime;
    f32 field28, field2C, field30;
} Game152874Packet;

void *func_150CCEB0(Game152874Packet *, u8, u8);
extern void (*D_8008AC60[])(Game17CAF0Color *);

void func_15152874(Game152874Config *config, u8 arg1, s32 arg2) {
    u8 mode;
    Game152874Packet packet;
    s32 count;
    u32 randomPitch;
    u8 priority;

    mode = arg1; // FAKE: mode copies the parameter; using arg1 directly changes codegen (fdiff 1, with the priority copy)
    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    packet.position = config->position;
    packet.field18 = config->field24;
    packet.field30 = config->field48;
    priority = arg2; // FAKE: priority narrows and copies the parameter; using arg2 directly changes codegen (fdiff 1, with the mode copy)
    if (count != 0) {
        do {
            arg2 = randomU32(); // FAKE: the parameter arg2 is reused for the yaw random draw; a separate local gives fdiff 1
            randomPitch = randomU32();
            yawPitchRadiusToVector(
                ((u32)arg2 % (u32)(config->angleRange + 1)) + config->angleBase,
                (randomPitch % (u32)(config->pitchRange + 1)) + config->pitchBase,
                randomUnitFloat() * config->speedRange + config->speedBase,
                &packet.direction);
            packet.field1C = randomUnitFloat() * config->scaleRange + config->scaleBase;
            packet.lifetime = (randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase;
            packet.field28 = randomUnitFloat() * config->field40 + config->field38;
            packet.field2C = randomUnitFloat() * config->field44 + config->field3C;
            if (config->colorIndex != -1) {
                D_8008AC60[config->colorIndex](&packet.color);
            } else {
                packet.color.red = 0xFF;
                packet.color.green = 0xFF;
                packet.color.blue = 0xFF;
                packet.color.alpha = 0xFF;
            }
            func_150CCEB0(&packet, mode, priority);
            count--;
        } while (count != 0);
    }
}
extern u8 D_800A5FE0[];

void func_15152ABC(Game17CAF0Color *arg0) {
    struct {
        u8 *color;
        u8 *unused;
    } locals;

    locals.color = (((randomU32() % 5U) & 0xFF) * 3) + D_800A5FE0;
    arg0->alpha = (randomU32() % 101U) + 0x9B;
    arg0->red = locals.color[0];
    arg0->green = locals.color[1];
    arg0->blue = locals.color[2];
}
typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    f32 sizeBase, sizeRange, spreadBase, spreadRange, speedBase, speedRange;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    s32 burstBase, burstRange;
    s16 lifeBase, lifeRange;
    u16 kind;
    u8 field42, field43, field44;
    u8 colorBase[4], colorRange[4], fadeBase[4], fadeRange[4];
    u8 field55, field56, field57, field58;
    u8 pad59[3];
    s32 flags, mode;
    s16 duration, period, repeat;
    u8 field6A, pad6B;
    f32 scale;
    s8 field70, field71;
} Game152B38Config;

typedef struct {
    Vec3f position;
    s16 lifetime;
    u16 kind;
    s32 flags;
    s8 mode, count;
} Game152B38Spawn;

typedef struct {
    f32 size;
    Vec3f velocity;
    f32 spread;
    u8 field14, field15, field16, field17, field18, field19, field1A;
    u8 field1B, field1C, field1D, field1E, field1F, field20, field21;
    s32 flags, mode;
    s16 duration, period, repeat;
    u8 field32;
    f32 scale;
    s8 field38, field39;
} Game152B38Motion;

void *func_1515C2F0(void *, void *, s32, s32, u8, s32);

void func_15152B38(Game152B38Config *config, u8 arg1, s32 arg2) {
    s32 count;
    Game152B38Spawn spawn;
    Game152B38Motion motion;
    Game152B38Motion *motionPtr;

    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    spawn.position = config->position;
    spawn.kind = config->kind;
    spawn.flags = 10;
    motion.field14 = config->field42;
    motion.field15 = config->field43;
    motion.field16 = config->field44;
    motion.field20 = config->field57;
    motion.field21 = config->field58;
    motion.flags = config->flags;
    motion.mode = config->mode;
    motion.duration = config->duration;
    motion.period = config->period;
    motion.field38 = config->field70;
    motion.field39 = config->field71;
    motion.repeat = config->repeat;
    motion.field32 = config->field6A;
    motion.scale = config->scale;
    motionPtr = &motion; // FAKE: pointer copy of the motion local passed to func_1515C2F0; passing &motion gives fdiff 1
    if (count != 0) {
        do {
            spawn.count = randomU32() % (u32)(config->burstRange + 1) + config->burstBase;
            spawn.lifetime = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            motion.size = randomUnitFloat() * config->sizeRange + config->sizeBase;
            motion.spread = randomUnitFloat() * config->spreadRange + config->spreadBase;
            yawPitchRadiusToVector(
                randomU32() % (u32)(config->yawRange + 1) + config->yawBase,
                randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase,
                randomUnitFloat() * config->speedRange + config->speedBase,
                &motion.velocity);
            motion.field17 = config->colorBase[0] + randomU32() % (u32)(config->colorRange[0] + 1);
            motion.field18 = config->colorBase[1] + randomU32() % (u32)(config->colorRange[1] + 1);
            motion.field19 = config->colorBase[2] + randomU32() % (u32)(config->colorRange[2] + 1);
            motion.field1A = config->colorBase[3] + randomU32() % (u32)(config->colorRange[3] + 1);
            motion.field1B = config->fadeBase[0] + randomU32() % (u32)(config->fadeRange[0] + 1);
            motion.field1C = config->fadeBase[1] + randomU32() % (u32)(config->fadeRange[1] + 1);
            motion.field1D = config->fadeBase[2] + randomU32() % (u32)(config->fadeRange[2] + 1);
            motion.field1E = config->fadeBase[3] + randomU32() % (u32)(config->fadeRange[3] + 1);
            motion.field1F = config->field55 + randomU32() % (u32)(config->field56 + 1);
            func_1515C2F0(&spawn, NULL, (s32)motionPtr, 0, arg1, arg2);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, red, pad3A[2];
    s32 callbacks[6];
    u8 blue, alpha;
} Game152F70Config;
typedef struct {
    Vec3f position;
    s16 life, enabled;
    s32 active;
    u8 field14, fade, pad16[2];
    u8 unknown18[4]; /* func_15147A80 copies the complete 0x1C-byte descriptor. */
} Game152F70Spawn;
typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    u8 pad14[4];
    Game17CAF0Color color;
    u8 pad1C[4];
} Game152F70Motion;
typedef struct {
    s32 words[7];
    u8 callback, endCallback, pad1E[2];
} Game152F70Flags;

void func_15152F70(Game152F70Config *config, u8 arg1) {
    Game152F70Spawn spawn;
    Game152F70Motion motion;
    f32 speed;
    Game152F70Flags flags;
    f32 sinePitch;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.active = 1;
    spawn.enabled = 1;
    motion.color.green = config->green;
    motion.color.blue = config->blue;
    motion.color.red = config->red;
    motion.color.alpha = config->alpha;
    spawn.position = config->position;
    flags.words[0] = 0;
    flags.words[1] = 1;
    flags.words[2] = 0x160600;
    flags.words[3] = 3;
    flags.words[4] = 16;
    flags.words[5] = 128;
    flags.words[6] = 32;
    flags.callback = 0;
    flags.endCallback = 9;
    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            sinePitch = byteAngleSin(pitch);
            cosinePitch = byteAngleSin(pitch - 64);
            sineYaw = byteAngleSin(yaw);
            cosineYaw = byteAngleSin(yaw - 64);
            speed = randomUnitFloat() * config->speedRange + config->speedBase;
            spawn.fade = randomU32() % (u32)(config->fadeRange + 1) + config->fadeBase;
            spawn.life = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            motion.size = randomUnitFloat() * config->sizeRange + config->sizeBase;
            motion.growth = randomUnitFloat() * config->growthRange + config->growthBase;
            motion.velocity.x = (speed * sinePitch) * cosineYaw;
            motion.velocity.y = -speed * cosinePitch;
            motion.velocity.z = (speed * sinePitch) * sineYaw;
            func_15147DA0(&spawn, &motion, 0, config->callbacks[0], config->callbacks[1],
                         config->callbacks[2], config->callbacks[3], config->callbacks[4],
                         config->callbacks[5], 0, 0, &flags, 0, (u8)arg1, 1);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    Vec3f position;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange;
    s16 lifeBase, lifeRange, sizeBase, sizeRange;
    s8 mode;
    u8 kind;
    s16 fadeBase, fadeRange, field2E;
    s16 field30, field32, field34, field36;
    s32 flags;
    u8 color, alpha;
} Game153298Config;

typedef struct {
    s32 flags;
    u8 pad04[8];
    s16 field0C, field0E;
    s16 x, y, z, velocityX, velocityZ;
    u8 pad1A[2];
    s8 fractionX, fractionY, fractionZ, mode;
    s16 velocityY, size, field24, field26, life;
    s8 fade;
    u8 pad2B;
    Game17CAF0Color color;
    s8 field30, field31, field32;
    u8 pad33;
    s16 kind;
} Game153298Packet;

void func_15153298(Game153298Config *config, u8 arg1, s32 arg2) {
    Game153298Packet packet;
    f32 speed;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 sinePitch;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.x = (s32)config->position.x;
    packet.y = (s32)config->position.y;
    packet.z = (s32)config->position.z;
    packet.fractionX = (u16)(s32)(config->position.x * 256.0f);
    packet.fractionY = (u16)(s32)(config->position.y * 256.0f);
    packet.fractionZ = (u16)(s32)(config->position.z * 256.0f);
    packet.color.red = config->color;
    packet.color.green = config->color;
    packet.color.blue = config->color;
    packet.field30 = 0;
    packet.field31 = 0;
    packet.field32 = 0;
    packet.color.alpha = config->alpha;
    packet.mode = config->mode;
    packet.kind = config->kind;
    packet.field0C = 0;
    packet.field0E = config->field2E;
    packet.flags = config->flags;
    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            sinePitch = byteAngleSin(pitch);
            cosinePitch = byteAngleSin(pitch - 64);
            sineYaw = byteAngleSin(yaw);
            cosineYaw = byteAngleSin(yaw - 64);
            speed = randomUnitFloat() * config->speedRange + config->speedBase;
            packet.life = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            horizontal = speed * sinePitch;
            packet.velocityX = (s32)(horizontal * cosineYaw);
            packet.velocityY = (s32)(-speed * cosinePitch);
            packet.velocityZ = (s32)(horizontal * sineYaw);
            packet.size = randomU32() % (u32)(config->sizeRange + 1) + config->sizeBase;
            packet.fade = randomU32() % (u32)(config->fadeRange + 1) + config->fadeBase;
            packet.field24 = randomU32() % (u32)(config->field32 + 1) + config->field30;
            packet.field26 = randomU32() % (u32)(config->field36 + 1) + config->field34;
            func_15167D84(&packet, 0, 0, -1, arg1, arg2);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase, countRange;
    u8 kind, pad05;
    u16 variant;
    s32 flags, field0C;
    s16 lifeBase, lifeRange;
    s32 field14, field18;
    u8 colors[7], alphaBase, alphaRange, field25;
    s16 field26, field28, field2A;
    f32 size, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, growthBase, growthRange;
    s32 flags5C;
    s8 modes[2];
    u8 mode62, mode63, spawnKind, pad65[3];
    f32 extra;
} Game153634Config;

/* The spawn helper copies the full 0x70-byte packet. */
typedef struct {
    s32 flags, field04;
    u16 variant;
    s16 life;
    s32 field0C, field10;
    u8 colors[8], field1C, kind;
    s16 field1E, field20, field22;
    f32 size, width, height;
    Vec3f position;
    u8 pad3C[0xC];
    Vec3f velocity;
    f32 growth;
    s32 flags58, field5C;
    u8 mode60, mode61;
    s8 modes[2];
    u8 pad64[2], priority, pad67[9];
} Game153634Packet;

void *func_10022EC0(void *, const void *, u32);

void func_15153634(Game153634Config *config, u8 arg1, u8 arg2, s32 arg3) {
    Game153634Packet packet;
    f32 extra;
    f32 speed;
    f32 cosineYaw;
    f32 sinePitch;
    f32 cosinePitch;
    f32 sineYaw;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;
    u8 *result;

    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    extra = config->extra;
    packet.kind = config->kind;
    packet.variant = config->variant;
    packet.field04 = config->field0C;
    packet.flags = config->flags;
    packet.field0C = 0;
    packet.colors[0] = config->colors[0];
    packet.colors[1] = config->colors[1];
    packet.colors[2] = config->colors[2];
    packet.colors[3] = config->colors[3];
    packet.colors[4] = config->colors[4];
    packet.colors[5] = config->colors[5];
    packet.colors[6] = config->colors[6];
    packet.position = config->position;
    packet.flags58 = config->flags5C;
    packet.field1C = config->field25;
    packet.modes[0] = config->modes[0];
    packet.modes[1] = config->modes[1];
    packet.field1E = config->field26;
    packet.field20 = config->field28;
    packet.mode60 = config->mode62;
    packet.mode61 = config->mode63;
    packet.field22 = config->field2A;
    packet.size = config->size;
    packet.priority = arg1;
    if (count != 0) {
        do {
            yaw = (randomU32() % (u32) (config->yawRange + 1)) + config->yawBase;
            pitch = (randomU32() % (u32) (config->pitchRange + 1)) + config->pitchBase;
            sinePitch = byteAngleSin(pitch);
            cosinePitch = byteAngleSin(pitch - 0x40);
            sineYaw = byteAngleSin(yaw);
            cosineYaw = byteAngleSin(yaw - 0x40);
            speed = (randomUnitFloat() * config->speedRange) + config->speedBase;
            packet.life = (randomU32() % (u32) (config->lifeRange + 1)) + config->lifeBase;
            packet.field10 = (randomU32() % (u32) (config->field18 + 1)) + config->field14;
            packet.height = (randomUnitFloat() * config->sizeRange) + config->sizeBase;
            horizontal = speed * sinePitch;
            packet.width = packet.height;
            packet.velocity.x = horizontal * cosineYaw;
            packet.velocity.y = -speed * cosinePitch;
            packet.velocity.z = horizontal * sineYaw;
            packet.growth = (randomUnitFloat() * config->growthRange) + config->growthBase;
            packet.colors[7] = (randomU32() % (u32) (config->alphaRange + 1)) + config->alphaBase;
            result = func_15130280(&packet, config->spawnKind, NULL, 4, arg2, arg3);
            if (result != NULL) {
                func_10022EC0((u8 *) result + 0xA8, &extra, 4U);
            }
            count -= 1;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, sizeBase, sizeRange;
    Game17CAF0Color firstColor, secondColor;
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 variant;
    f32 scaleBase, scaleRange;
    u8 modeBase, modeRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} Game1539B4Config;

typedef struct {
    Vec3f position, direction;
    f32 speed, size;
    Game17CAF0Color firstColor, secondColor;
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart, fadeRate;
} Game1539B4Packet;

void *streakSpawn(s32, u8, s32, u8, s32);

void func_151539B4(Game1539B4Config *config, u8 arg1) {
    Game1539B4Packet packet;
    Game1539B4Packet *p = &packet;
    s32 count;
    s16 yaw, pitch;
    f32 pitchSin, pitchCos, yawSin;
    f32 radius;

    count = randomU32() % (u32)(config->countRange + 1) + config->countBase;
    p->position = config->position;
    p->firstColor.red = config->firstColor.red;
    p->firstColor.green = config->firstColor.green;
    p->firstColor.blue = config->firstColor.blue;
    p->firstColor.alpha = config->firstColor.alpha;
    p->secondColor.red = config->secondColor.red;
    p->secondColor.green = config->secondColor.green;
    p->secondColor.blue = config->secondColor.blue;
    p->secondColor.alpha = config->secondColor.alpha;
    p->flags = config->flags;
    p->variant = config->variant;
    p->fadeStart = config->fadeStart;
    p->fadeRate = config->fadeRate;
    if (count != 0) {
        do {
            yaw = randomU32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = randomU32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            pitchSin = byteAngleSin(pitch);
            pitchCos = byteAngleSin(pitch - 0x40);
            yawSin = byteAngleSin(yaw);
            radius = byteAngleSin(yaw - 0x40);
            p->direction.x = (10.0f * pitchSin) * radius;
            p->direction.y = -10.0f * pitchCos;
            p->direction.z = (10.0f * pitchSin) * yawSin;
            p->speed = randomUnitFloat() * config->speedRange + config->speedBase;
            p->size = randomUnitFloat() * config->sizeRange + config->sizeBase;
            p->lifetime = randomU32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            p->scale = randomUnitFloat() * config->scaleRange + config->scaleBase;
            p->mode = randomU32() % (u32)(config->modeRange + 1) + config->modeBase;
            streakSpawn((s32)p, config->kind, 0, arg1, 0);
            count--;
        } while (count != 0);
    }
}
void func_1514F640(s32, u8 *);
typedef struct {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange;
    f32 scaleBase, scaleRange;
    f32 directionBase, directionRange;
    s16 countBase, countRange;
    s16 variantBase, variantRange;
    s16 lifeBase, lifeRange;
    s16 modeBase, modeRange;
    u8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} Game153CCCConfig;

void func_15153CCC(void *, Game153CCCConfig *, void *, u8, s32);

void func_15153C84(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    u8 sp24[0x30];

    func_1514F640(arg0, sp24 + 4);
    func_15153CCC(sp24 + 4, (Game153CCCConfig *)arg1, (void *)arg2, arg3, arg4);
}

void *particleSpawn(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, void *, s16, s16, s32, u8, s32);

void func_15153CCC(void *arg0, Game153CCCConfig *config, void *arg2, u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    if (func_1514F6E8(arg0) != 0) {
        count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
        if (count != 0) {
            do {
                func_1514F808(arg0, randomUnitFloat() * config->directionRange + config->directionBase, direction);
                particleSpawn(&config->position.x, direction,
                    randomUnitFloat() * config->scaleRange + config->scaleBase,
                    (randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                    (randomU32() % (u32)(config->modeRange + 1)) + config->modeBase,
                    randomUnitFloat() * config->magnitudeRange + config->magnitudeBase,
                    (randomU32() % (u32)(config->variantRange + 1)) + config->variantBase,
                    randomUnitFloat() < config->chance, 1.7f, 1.7f, 1,
                    config->kind, arg2, config->field3C, config->field3E,
                    config->field40, arg3, arg4);
                count--;
            } while (count != 0);
        }
    }
}


typedef struct Game17CAF0AngleRanges {
    s16 yawBase, yawRange;
    s16 pitchBase, pitchRange;
} Game17CAF0AngleRanges;

void particleBurstEmit(Game17CAF0AngleRanges *angleRanges, Game153CCCConfig *config, void *arg2,
                   u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    count = (randomU32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            yawPitchRadiusToVector((s16)((randomU32() % (u32)(angleRanges->yawRange + 1)) + angleRanges->yawBase),
                (s16)((randomU32() % (u32)(angleRanges->pitchRange + 1)) + angleRanges->pitchBase),
                randomUnitFloat() * config->directionRange + config->directionBase, direction);
            particleSpawn(&config->position.x, direction,
                randomUnitFloat() * config->scaleRange + config->scaleBase,
                (s16)((randomU32() % (u32)(config->lifeRange + 1)) + config->lifeBase),
                (randomU32() % (u32)(config->modeRange + 1)) + config->modeBase,
                randomUnitFloat() * config->magnitudeRange + config->magnitudeBase,
                (randomU32() % (u32)(config->variantRange + 1)) + config->variantBase,
                randomUnitFloat() < config->chance, 1.7f, 1.7f, 1,
                config->kind, arg2, config->field3C, config->field3E, config->field40,
                arg3, arg4);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    f32 elapsed, duration, size, alpha, decay;
    u8 mode;
    u8 pad15[3];
} Game1541B8Extra;

void *func_10022EC0(void *, const void *, u32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_800A6004, D_800A6008, D_800A600C;
extern f32 D_800A6010, D_800A6014, D_800A6018;

void *func_151541B8(void *position, f32 duration, f32 size, f32 alpha,
                    f32 arg4, u8 arg5, s32 arg6) {
    void *result;
    Game154884Descriptor descriptor;
    Game1541B8Extra extra;
    s8 mode;

    if (duration <= 0.0f) {
        return 0;
    }
    extra.elapsed = 0.0f;
    extra.duration = duration;
    extra.size = size;
    extra.alpha = alpha;
    extra.decay = alpha / (duration * duration);
    if (arg4) {
        mode = 1;
    } else {
        mode = 0;
    }
    extra.mode = mode;
    descriptor.field08 = 0.0f;
    descriptor.field0C = arg4;
    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    if (arg4) {
        descriptor.angles.x = 0.0f;
    } else {
        descriptor.angles.x = randomUnitFloat() * 360.0f;
    }
    descriptor.angles.y = randomUnitFloat() * 360.0f;
    if (arg4) {
        descriptor.angles.z = 0.0f;
    } else {
        descriptor.angles.z = randomUnitFloat() * 360.0f;
    }
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.position = *(Vec3f *)position;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    if (arg4) {
        descriptor.field40 = 0.0f;
    } else {
        descriptor.field40 = randomUnitFloat() * D_800A6004 + D_800A6008;
    }
    if (arg4) {
        descriptor.field44 = randomUnitFloat() * D_800A600C + D_800A6010;
    } else {
        descriptor.field44 = 0.0f;
    }
    if (arg4) {
        descriptor.field48 = 0.0f;
    } else {
        descriptor.field48 = randomUnitFloat() * D_800A6014 + D_800A6018;
    }
    descriptor.field4C = 0.0f;
    descriptor.field50 = 0x100140;
    descriptor.field56 = 0x54;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = (u32)alpha;
    descriptor.field61 = 0xF;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 0xFF;
    descriptor.field54 = 0x12C;
    result = func_15132A4C(&descriptor, 0, 0, 0x18, arg5, arg6);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x170, &extra, 0x18U);
    }
    return result;
}
extern f32 frameDelta;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_1515452C(u8 *arg0) {
    f32 size;
    u8 *payload;

    payload = (void *)(arg0 + 0x170);
    size = *(f32 *)((u8 *)arg0 + 0x178) * sqrtf(*(f32 *)((u8 *)arg0 + 0x170));
    *(f32 *)((u8 *)arg0 + 0x18) = size;
    if (!(*(u8 *)((u8 *)arg0 + 0x184) & 1)) {
        *(f32 *)((u8 *)arg0 + 0x1C) = size;
    }
    {
        f32 elapsed = *(f32 *)payload;
    *(s8 *)((u8 *)arg0 + 0x70) = (s8) (u32) (*(f32 *)((u8 *)payload + 0xC) - (*(f32 *)((u8 *)payload + 0x10) * elapsed * elapsed));
    *(f32 *)payload += frameDelta;
    if (*(f32 *)((u8 *)payload + 4) < *(f32 *)payload) {
        return 0;
    }
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * frameDelta;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * frameDelta;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * frameDelta;
    return 1;
    }
}
s32 func_151C5F44(s32, f32 *, f32, f32, u8, s16, f32, u8, s32, u8, s32);

typedef struct {
    s16 field00;
    s16 field02;
    s32 field04;
    s16 field08;
    s16 field0A;
    s16 field0C;
    s16 field0E;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    u8 field25;
    s16 field26;
    s16 field28;
    u8 pad2A[2];
    f32 field2C;
    f32 field30;
    f32 field34;
    s32 field38;
} Game17CAF0Packet;

void func_15154684(s16 *arg0, u8 arg1, s32 arg2) {
    Game17CAF0Packet *packet = (Game17CAF0Packet *)arg0;
    f32 direction[3];
    s32 count;

    count = (randomU32() % (u32)(packet->field02 + 1)) + packet->field00;
    if (count > 0) {
        do {
            yawPitchRadiusToVector((s16)(randomU32() & 0xFF),
                (s16)((randomU32() % (u32)(packet->field0E + 1)) + packet->field0A),
                (randomUnitFloat() * packet->field14) + packet->field10, direction);
            func_151C5F44(packet->field04, direction,
                (randomUnitFloat() * packet->field1C) + packet->field18,
                packet->field20,
                (randomU32() % (u32)(packet->field25 + 1)) + packet->field24,
                (randomU32() % (u32)(packet->field28 + 1)) + packet->field26,
                randomUnitFloat() * packet->field30 + packet->field2C,
                randomUnitFloat() < packet->field34, packet->field38, arg1, arg2);
            count--;
        } while (count > 0);
    }
}

void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_800A601C, D_800A6020, D_800A6024, D_800A6028, D_800A602C;

void *func_15154884(Vec3f *position, f32 duration, f32 size,
                    f32 alpha, u8 arg4, s32 arg5) {
    u8 *result;
    Game154884Descriptor descriptor;
    f32 payload[5];
    f32 random;

    if (duration <= 0.0f) {
        return 0;
    }
    payload[0] = duration;
    payload[1] = size;
    payload[3] = 0.0f;
    descriptor.field08 = 0.0f;
    descriptor.field0C = 0.0f;
    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    payload[2] = alpha;
    payload[4] = D_800A601C / duration;
    descriptor.angles.x = randomUnitFloat() * 360.0f;
    descriptor.angles.y = randomUnitFloat() * 360.0f;
    random = randomUnitFloat();
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.angles.z = random * 360.0f;
    descriptor.position = *position;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    random = randomUnitFloat();
    descriptor.field44 = 0.0f;
    descriptor.field40 = (random * D_800A6020) + D_800A6024;
    descriptor.field48 = randomUnitFloat() * D_800A6028 + D_800A602C;
    descriptor.field4C = 0.0f;
    descriptor.field50 = 0x140;
    descriptor.field56 = 0x55;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = 0xFF;
    descriptor.field61 = 0x12;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 0xFF;
    descriptor.field54 = 0x12C;
    result = func_15132A4C(&descriptor, 0, 0, 0x14, arg4, arg5);
    if (result != 0) {
        func_10022EC0((u8 *) result + 0x170, payload, 0x14);
    }
    return result;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);

s32 func_15154A88(u8 *arg0) {
    f32 scale;
    u8 *timer;

    timer = arg0 + 0x170;
    scale = func_15047D60(*(f32 *)(arg0 + 0x17C));
    *(f32 *)(arg0 + 0x18) = *(f32 *)(arg0 + 0x1C) = *(f32 *)(timer + 4) * scale;
    arg0[0x70] = (u32)(((u32)*(f32 *)(timer + 8) & 0xFF) * scale);
    *(f32 *)timer -= frameDelta;
    if (*(f32 *)timer <= 0.0f) {
        return 0;
    }
    *(f32 *)(timer + 0xC) += *(f32 *)(timer + 0x10) * frameDelta;
    *(f32 *)(arg0 + 0x20) += *(f32 *)(arg0 + 0x50) * frameDelta;
    *(f32 *)(arg0 + 0x24) += *(f32 *)(arg0 + 0x54) * frameDelta;
    *(f32 *)(arg0 + 0x28) += *(f32 *)(arg0 + 0x58) * frameDelta;
    return 1;
}

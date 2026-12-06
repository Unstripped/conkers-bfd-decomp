#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E6A10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B963C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_8009FDD4;
extern f32 D_8009FDD8;
extern f32 D_8009FDDC;
extern f32 frameDelta;

s32 func_150B9560(void *effect) {
    f32 *p = (f32 *)((u8 *)effect + 0x110);
    f32 scale;

    if (*(s16 *)((u8 *)effect + 0x1C) < 0x50) {
        *p += D_8009FDD4 * frameDelta;
        *(f32 *)((u8 *)effect + 0x38) -= *p;
    }
    if (*(s16 *)((u8 *)effect + 0x1C) >= 0x73) {
        scale = D_8009FDD8;
        *(f32 *)((u8 *)effect + 0x2C) *= scale;
        *(f32 *)((u8 *)effect + 0x30) *= scale;
    } else if (*(s16 *)((u8 *)effect + 0x1C) < 0x41) {
        *(f32 *)((u8 *)effect + 0x30) += D_8009FDDC;
    }
    return 1;
}
typedef struct GameE6A10Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
    u8 pad29[0x33];
    s8 field_5C;
} GameE6A10Object;

s32 func_150B95FC(GameE6A10Object *effect) {
    s16 value = effect->field_1C;

    if (value < 0x20) {
        effect->field_5C = value * 8;
    }

    return 1;
}
s32 func_150B961C(GameE6A10Object *effect) {
    s16 value = effect->field_1C;

    if (value < 0x40) {
        effect->field_28 = value * 4;
    }

    return 1;
}
typedef struct D9SActor {
    s32 id;
    u8 pad04[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 state;
    f32 speed;
    u8 pad40[0x36];
    u16 yaw;
} D9SActor;

typedef struct D9SObject {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    f32 radius;
    u8 pad14[0xC];
    Vec3f position;
    u8 pad2C[0xC];
    Vec3f origin;
    Vec3f velocity;
    u8 pad50[0x10];
    s32 flags;
    s16 field64;
    u8 pad66[0xB];
    u8 field71;
    u8 pad72;
    u8 field73;
    u8 pad74;
    u8 field75;
    u8 pad76[2];
    u8 field78;
    u8 pad79[0x97];
    f32 ground;
    u8 field114[0x14];
    s32 field128;
    u8 pad12C[0x20];
    s32 field14C;
    u8 pad150[0x18];
    s32 field168;
} D9SObject;

typedef struct D9SDescriptor {
    u8 kind;
    u8 field01;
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
    Vec3f acceleration;
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[8];
    s32 field50;
    s16 field54;
    s16 field56;
} D9SDescriptor;

typedef struct D9SParticle {
    u8 pad000[0x128];
    f32 field128[2];
} D9SParticle;

typedef struct D9SBurst {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 field7C, field7D, pad7E[2];
    s16 field80, field82;
    s32 field84;
} D9SBurst;

void *findActorByUniqueId(u8);
s32 collisionFindGround(f32 *, u16, f32, void *);
f32 randomUnitFloat(void);
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void func_15151A38(D9SBurst *, u8, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *followTargetActor;
extern f32 followTargetPosition[];
extern void *proximityTargetActor;
extern s32 D_80088740;
extern f32 D_8009FDE0;
extern f32 D_8009FDE4;
extern f32 D_8009FDE8;
extern f32 D_8009FDEC;
extern f32 D_8009FDF0;
extern f32 D_8009FDF4;
extern f32 D_8009FDF8;
extern f32 D_8009FDFC;
extern u8 defaultVertexColors[];

s32 func_150B963C(D9SObject *effect) {
    f32 distSq;
    Vec3f p;

    if (proximityTargetActor == NULL || ((D9SActor *)proximityTargetActor)->id == 0 || ((D9SActor *)proximityTargetActor)->state != 1) {
        proximityTargetActor = findActorByUniqueId(1);
    }
    if (proximityTargetActor != NULL) {
        p.x = ((D9SActor *)proximityTargetActor)->position.x;
        p.y = ((D9SActor *)proximityTargetActor)->position.y;
        p.z = ((D9SActor *)proximityTargetActor)->position.z;
        distSq = (effect->origin.x - p.x) * (effect->origin.x - p.x) + (effect->origin.y - p.y) * (effect->origin.y - p.y) + (effect->origin.z - p.z) * (effect->origin.z - p.z);
        if (distSq < effect->radius * effect->radius + D_8009FDE0) {
            if (((D9SActor *)proximityTargetActor)->speed > 15.0f && (randomU32() & 1)) {
                f32 sine;
                f32 cosine;

                sine = byteAngleSin(((D9SActor *)proximityTargetActor)->yaw >> 8);
                cosine = byteAngleSin((((D9SActor *)proximityTargetActor)->yaw >> 8) + 0x40);
                effect->field71 = 1;
                effect->flags |= 0x7D;
                effect->field73 = 1;
                effect->field75 = 1;
                effect->field78 = 0;
                effect->velocity.x = ((D9SActor *)proximityTargetActor)->speed * sine * D_8009FDE4;
                effect->velocity.y = randomUnitFloat() * 15.0f + 10.0f;
                effect->velocity.z = ((D9SActor *)proximityTargetActor)->speed * cosine * D_8009FDE8;
                effect->field64 = 300;
                effect->flags |= 0x80;
                effect->position.x = 0.0f;
                effect->position.y = 0.0f;
                effect->position.z = 0.0f;
                return 1;
            } else {
                Vec3f pos;

                pos.x = effect->origin.x;
                pos.y = effect->origin.y + 100.0f;
                pos.z = effect->origin.z;
                if (collisionFindGround(&pos.x, 0, effect->origin.y - 2000.0f, &effect->ground) != 0) {
                    pos.y = effect->ground;
                    {
                        D9SDescriptor descriptor;
                        D9SParticle *object;
                        f32 rate;

                        descriptor.field54 = 0x19;
                        descriptor.field56 = 0xA;
                        descriptor.kind = 4;
                        descriptor.field01 = 0;
                        descriptor.mode = 0x3B02;
                        descriptor.lifetime = (randomU32() % 31U) + 0x28;
                        descriptor.field08 = 0;
                        descriptor.field0C = 0;
                        descriptor.color[0] = 0xFF;
                        descriptor.color[1] = 0xFF;
                        descriptor.color[2] = 0xFF;
                        descriptor.color[3] = 0xFF;
                        descriptor.scale14 = descriptor.scale18 = (randomUnitFloat() * 25.0f + 25.0f) * D_8009FDEC;
                        descriptor.position = pos;
                        descriptor.flags = 0x0C5C0001;
                        descriptor.field44 = 0xFF;
                        descriptor.field45 = 0xFF;
                        descriptor.field46 = 0;
                        descriptor.field47 = 7;
                        descriptor.velocity.x = 0.0f;
                        descriptor.velocity.y = 0.0f;
                        descriptor.velocity.z = 0.0f;
                        descriptor.acceleration.x = 0.0f;
                        descriptor.acceleration.y = 0.0f;
                        descriptor.acceleration.z = 0.0f;
                        rate = (randomUnitFloat() * 80.0f + 50.0f) * D_8009FDF0;
                        descriptor.field50 = effect->field128;
                        object = func_1513D594((s32)&descriptor, (s32)defaultVertexColors, 0x18, 0, 0,
                                               (randomU32() & 1) * 2 + (randomU32() & 1),
                                               randomU32() & 0xFF, 500.0f, 500.0f, 0,
                                               (s32)effect->field114, effect->field14C, effect->field168, 0, 8,
                                               effect->field0C, effect->field01);
                        if (object != NULL) {
                            func_10022EC0(object->field128, &rate, 8);
                        }
                    }
                }
            }
            {
                D9SBurst burst;

                burst.position = effect->origin;
                burst.sizeBase = 3.0f;
                burst.sizeRange = D_8009FDF4;
                burst.growthBase = D_8009FDF8;
                burst.growthRange = D_8009FDFC;
                burst.speedBase = 5.0f;
                burst.speedRange = 7.0f;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawBase = 0;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x40;
                burst.pitchRange = 0x1E;
                burst.fadeBase = 3;
                burst.fadeRange = 3;
                burst.lifeBase = 0x1E;
                burst.lifeRange = 0x14;
                burst.green = 1;
                burst.enabled = 0x21;
                burst.red = 0x48;
                burst.callbacks[0] = 1;
                burst.callbacks[1] = 0;
                burst.callbacks[2] = 0;
                burst.callbacks[3] = 0;
                burst.callbacks[4] = 0;
                burst.callbacks[5] = 0;
                burst.blue = 0;
                burst.alphaBase = 0x9A;
                burst.alphaRange = 0x65;
                burst.field58 = effect->field14C;
                burst.field5C = effect->field168;
                burst.flags[0] = 0;
                burst.flags[1] = 0x220005;
                burst.flags[2] = 0x1D0600;
                burst.flags[3] = 1;
                burst.flags[4] = 0x3B;
                burst.flags[5] = 0x80;
                burst.flags[6] = 0x20;
                burst.field7C = 0;
                burst.field7D = 7;
                burst.field80 = 0xA;
                burst.field82 = 0x19;
                burst.field84 = effect->field128;
                func_15151A38(&burst, effect->field0C, effect->field01);
            }
            func_10010F88(D_80088740, 0x61A8, 0, 0, 0, effect->origin.x, effect->origin.y, effect->origin.z, 1000, 4000);
            return 0;
        }
    }
    if (followTargetActor == NULL || ((D9SActor *)followTargetActor)->id == 0 || ((D9SActor *)followTargetActor)->state != 1) {
        followTargetActor = findActorByUniqueId(1);
    }
    if (followTargetActor != NULL) {
        followTargetPosition[0] = ((D9SActor *)followTargetActor)->position.x;
        followTargetPosition[1] = ((D9SActor *)followTargetActor)->position.y + 50.0f;
        followTargetPosition[2] = ((D9SActor *)followTargetActor)->position.z;
    }
    effect->position.x += 0.2f * (followTargetPosition[0] - effect->position.x);
    effect->position.y += 0.2f * (followTargetPosition[1] - effect->position.y);
    effect->position.z += 0.2f * (followTargetPosition[2] - effect->position.z);
    return 1;
}
typedef struct {
    u8 pad0[0x18];
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
} GameE6A10TransformCommand;

void matrixBuildFixedLookAt(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

s32 func_150B9D14(void *matrix, GameE6A10TransformCommand *command) {
    matrixBuildFixedLookAt(matrix, command->field_18, command->field_1C, command->field_2C,
        command->field_30, command->field_34, command->field_38, command->field_3C,
        command->field_40, command->field_20, command->field_24, command->field_28);
    return 1;
}

typedef struct GameE6A10SpawnPacket {
    s32 kind;
    s16 duration;
    u8 count;
    u8 pad_7;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    s16 pad_16;
    s32 flags;
    u8 pad_1C[8];
} GameE6A10SpawnPacket;

void func_150B9D8C(void *effect) {
    s32 unused0;
    s32 unused1;
    GameE6A10SpawnPacket packet;
    s32 random2;

    if (*(s16 *)((u8 *)effect + 0x98) == -1) {
        s32 random1;
        s32 random0;

        packet.count = 4;
        packet.field_8 = 0;
        packet.field_C = 0;
        packet.kind = 0x11;
        packet.duration = 0x64;
        packet.field_10 = 0xFF;
        packet.field_11 = *(s32 *)((u8 *)effect + 0x90);
        packet.field_12 = 0;
        packet.field_13 = 0;
        packet.field_14 = 0;
        packet.field_15 = 0xFF;
        packet.flags = 0x30001;
        random0 = randomU32();
        random1 = randomU32();
        random2 = randomU32();
        func_1513C4EC(&packet, 0, 2, 0, (f32) *(s16 *)((u8 *)effect + 0x9C),
            (f32) (*(s16 *)((u8 *)effect + 0xA6) + 2),
            (f32) *(s16 *)((u8 *)effect + 0xA0), ((f32) *(s16 *)((u8 *)effect + 0xA2)), ((f32) *(s16 *)((u8 *)effect + 0xA2)),
            random0 & 0xFF, ((random2 & 1) * 2) + (random1 & 1),
            3, 0xFF, 0, *(u8 *)((u8 *)effect + 0xC), *(u8 *)((u8 *)effect + 1));
    }
}

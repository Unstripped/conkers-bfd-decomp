#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_125A50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150F892C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game125A50Particle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game125A50Particle;

typedef struct Game125A50Position {
    u8 pad0[0x14];
    Vec3f position14;
} Game125A50Position;

/* The raw callee consumes only a0-a2; incoming a3 is not saved before its call. */
void func_15152B38(void *, u8, s32);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A1C60;
extern f32 D_800A1C64;
extern f32 D_800A1C68;
extern f32 D_800A1C6C;

void func_150F85A0(s32 arg0, Game125A50Position *arg1, s32 arg2) {
    Vec3f position;

    position.x = arg1->position14.x;
    position.y = arg1->position14.y + 50.0f;
    position.z = arg1->position14.z;
    {
        GameLightDescriptor light;
        s32 coordinates[3];
        Game125A50Particle descriptor;

        light.flags = 3;
        light.updateIndex = -1;
        light.lifetime = (randomU32() % 9U) + 5;
        coordinates[0] = (s32) position.x;
        light.typeIndex = 0;
        coordinates[1] = (s32) position.y;
        coordinates[2] = (s32) position.z;
        lightEffectCreate(&light, coordinates, (randomU32() % 31U) + 0x5A,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
        descriptor.field0 = 8;
        descriptor.field4 = 0xC;
        descriptor.position8 = position;
        descriptor.field14 = D_800A1C60;
        descriptor.field18 = D_800A1C64;
        descriptor.field1C = D_800A1C68;
        descriptor.field20 = D_800A1C6C;
        descriptor.field24 = 15.0f;
        descriptor.field28 = 30.0f;
        descriptor.field2C = 0;
        descriptor.field2E = 0xFF;
        descriptor.field30 = -0x40;
        descriptor.field32 = 0x50;
        descriptor.field34 = 3;
        descriptor.field38 = 1;
        descriptor.field3C = 0x14;
        descriptor.field3E = 0xF;
        descriptor.field40 = 1;
        descriptor.fields42[0] = 4;
        descriptor.fields42[1] = 2;
        descriptor.fields42[2] = 3;
        descriptor.fields42[3] = 0xFF;
        descriptor.fields42[4] = 0xFF;
        descriptor.fields42[5] = 0xFF;
        descriptor.fields42[6] = 0xFF;
        descriptor.fields42[7] = 0;
        descriptor.fields42[8] = 0;
        descriptor.fields42[9] = 0;
        descriptor.fields42[10] = 0;
        descriptor.fields42[11] = 0xFF;
        descriptor.fields42[12] = 0xFF;
        descriptor.fields42[13] = 0xFF;
        descriptor.fields42[14] = 0xFF;
        descriptor.fields42[15] = 0;
        descriptor.fields42[16] = 0;
        descriptor.fields42[17] = 0;
        descriptor.fields42[18] = 0;
        descriptor.fields42[19] = 0xFF;
        descriptor.fields42[20] = 0;
        descriptor.fields42[21] = 3;
        descriptor.fields42[22] = 0x24;
        descriptor.field5C = 0x200005;
        descriptor.field60 = 0x60600;
        descriptor.field64 = 8;
        descriptor.field66 = 0x1F;
        descriptor.field68 = 1;
        descriptor.field6A = 0;
        descriptor.field6C = 1.0f;
        descriptor.fields70[0] = -1;
        descriptor.fields70[1] = 0;
        descriptor.fields70[2] = -1;
        descriptor.fields70[3] = -1;
        func_15152B38(&descriptor, 0xFF, 1);
    }
}

void func_150F884C(s32 arg0, s32 arg1) {
    s32 sp18[2];

    sp18[0] = arg1;
    func_151494E0(&sp18[0], 0x3F);
}
struct Game125A50Owner;
extern void func_150F892C(struct Game125A50Owner *arg0);

typedef struct Game125A50Item {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x6E - 0x16];
    u8 active;
} Game125A50Item;

typedef struct Game125A50Group {
    s32 id;
    u8 key;
    u8 flags;
    s16 timer;
    u8 count;
    u8 pad9[3];
    Game125A50Item *items[8];
    f32 rate2C;
    f32 rate30;
    f32 rate34;
    f32 rate38;
    s16 timer3C;
    u8 pad3E[2];
    f32 x;
    f32 z;
    f32 radius;
} Game125A50Group;

typedef struct Game125A50Owner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x28 - 0xD];
    Game125A50Group group;
} Game125A50Owner;

typedef struct Game125A50Message {
    s32 id;
    u8 key;
} Game125A50Message;

void func_150F887C(Game125A50Owner *arg0, Game125A50Message *arg1, u8 arg2) {
    Game125A50Group *group = &arg0->group;

    if (arg2 == 0x42) {
        if (group->key == arg1->key) {
            u8 i;

            for (i = 0; i < 7; i++) {
                group->items[i]->active = 1;
            }
            group->items[7]->active = 0;
            group->count = 7;
        }
    } else if (arg2 == 0x3F) {
        if (group->id == arg1->id) {
            func_150F892C(arg0);
        }
    }
}

typedef struct D11CSceneActor {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x84 - 0x5];
    u16 id;
    u8 pad86[0x222 - 0x86];
    u8 field222;
    u8 pad223[0x32C - 0x223];
} D11CSceneActor;

/* The 8-byte descriptor func_151D8868 takes (game_129EE0.c Game129EE0Descriptor). */
typedef struct D11CEventDesc {
    u8 flags;
    u8 pad1;
    s16 timer;
    u8 level;
    u8 playerMask;
    s8 updateIndex;
    u8 pad7;
} D11CEventDesc;

/* effectSpawnWithParams source (velocity at 0x34, flags at 0x50, index at 0x56 as in game_15F680.c). */
typedef struct D11CSparkDesc {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    Vec3f position;
    Vec3f velocity;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 flags;
    s16 field54;
    u16 index;
    u8 field58;
    u8 pad59[3];
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62[7];
    u8 pad69;
    u8 field6A;
    u8 pad6B;
    s32 field6C;
    u8 field70;
    u8 pad71;
    s16 field72;
    s16 field74;
    u8 pad76[2];
    s32 field78;
} D11CSparkDesc;

/* func_15130280 spawn block. */
typedef struct D11CDebrisDesc {
    s32 field0;
    s32 field4;
    s16 field8;
    s16 fieldA;
    s32 fieldC;
    s32 field10;
    u8 field14[7];
    u8 field1B;
    u8 pad1C;
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f field3C;
    Vec3f velocity;
    f32 field54;
    u32 flags;
    s32 field5C;
    u8 field60;
    u8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    u8 field65;
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} D11CDebrisDesc;

extern u8 actors[];
extern s32 frameTicks;
extern f32 frameDelta;
extern Vec3f D_800A5480;
f32 randomUnitFloat(void);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(D11CEventDesc *, s32, u8, s32);
void func_151C329C(Vec3f *, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *effectSpawnWithParams(void *, s32, s32, s32, s32, u8, s32);
void *func_151DB5D0(u8, f32 *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

void func_150F892C(Game125A50Owner *owner) {
    Game125A50Group *group;
    s32 count;

    count = 0;
    {
        s32 i;
        D11CSceneActor *actor;

        actor = (D11CSceneActor *)actors;
        for (i = 0; i < 25; i++, actor++) {
            if (actor->type == 0x98 && actor->id == 0x1EB && actor->field222 == 0) {
                count++;
            }
        }
    }
    group = &owner->group;
    if (count == 0) {
        return;
    }
    if (group->count < 7) {
        group->timer -= frameTicks * count;
        if (group->timer < 0) {
            D11CEventDesc event;

            func_10010F88((randomU32() % 3) + 0x2B3, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                          group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
            group->items[group->count]->active = 1;
            group->count++;
            group->items[group->count]->active = 0;
            func_15164F0C(7, 0, NULL, owner->fieldC, owner->field1);
            event.flags = 1;
            event.timer = 0x19;
            event.playerMask = 1;
            event.level = 8;
            event.updateIndex = -1;
            func_151D8868(&event, 0, owner->fieldC, owner->field1);
            group->timer = (randomU32() % 31) + 70;
        }
    }
    group->timer3C -= frameTicks * count;
    if (group->timer3C < 0) {
        D11CEventDesc event;

        event.flags = 1;
        event.timer = (randomU32() % 21) + 10;
        event.playerMask = 1;
        event.level = (randomU32() & 3) + 1;
        event.updateIndex = -1;
        func_151D8868(&event, 0, owner->fieldC, owner->field1);
        func_10010F88((randomU32() & 3) + 0x6D6, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                      group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
        group->timer3C = (randomU32() % 151) + 150;
    }
    group->rate38 += (0.020000001f + randomUnitFloat() * 0.025f) * (frameDelta * count);
    if (group->rate38 > 1.0f) {
        s16 dir;
        Vec3f position;

        dir = (group->flags & 1) ? -1 : 1;
        do {
            yawRadiusToXZOffset((randomU32() % 126 - 220) * dir, group->radius, &position.x, &position.z);
            position.y = randomUnitFloat() * 150.0f + 30.0f;
            position.x += group->x;
            position.z += group->z;
            func_151C329C(&position, owner->fieldC, owner->field1);
            group->rate38 -= 1.0f;
        } while (group->rate38 > 1.0f);
    }
    group->rate34 += (0.020000001f + randomUnitFloat() * 0.060000002f) * (frameDelta * count);
    if (group->rate34 > 1.0f) {
        s16 dir;
        D11CSparkDesc spark;
        s16 n;
        s16 yaw;

        dir = (group->flags & 1) ? -1 : 1;
        spark.field0 = 1.0f;
        spark.field4 = 1.0f;
        spark.field1C = 1.0f;
        spark.field20 = 1.0f;
        spark.field24 = 1.0f;
        spark.flags = 0x39E8;
        spark.index = 0x86;
        spark.field58 = 0;
        spark.field5C = 0;
        spark.field60 = 0xFF;
        spark.field61 = 8;
        spark.field62[0] = 0;
        spark.field62[1] = 0;
        spark.field62[2] = 0;
        spark.field62[3] = 0;
        spark.field62[4] = 0;
        spark.field62[5] = 0;
        spark.field62[6] = 0;
        spark.field6A = 2;
        spark.field6C = 0;
        spark.field70 = 0;
        spark.field72 = 0xC;
        spark.field74 = 0x15;
        spark.field78 = 0;
        spark.field44 = 0.0f;
        do {
            n = (randomU32() % 7) + 5;
            yaw = (randomU32() % 126 - 220) * dir;
            yawRadiusToXZOffset(yaw, group->radius, &spark.position.x, &spark.position.z);
            spark.position.y = randomUnitFloat() * 150.0f + 30.0f;
            spark.position.x += group->x;
            spark.position.z += group->z;
            for (; n > 0; n--) {
                spark.field54 = (randomU32() & 0xF) + 0x23;
                spark.field8 = spark.fieldC = randomUnitFloat() * 0.012f + 0.005f;
                spark.field10 = randomUnitFloat() * 360.0f;
                spark.field14 = randomUnitFloat() * 360.0f;
                spark.field18 = randomUnitFloat() * 360.0f;
                yawPitchRadiusToVector((randomU32() & 0xF) + (yaw - 7), randomU32() % 37 - 0x3F,
                                       randomUnitFloat() * 8.0f + 10.0f, &spark.velocity);
                spark.field40 = randomUnitFloat() * 32.41f + -16.205f;
                spark.field48 = randomUnitFloat() * 32.41f + -16.205f;
                spark.field4C = randomUnitFloat() * 0.337f + -1.177f;
                effectSpawnWithParams(&spark, 3, 1, 0, 0, 0xFF, 1);
            }
            group->rate34 -= 1.0f;
        } while (group->rate34 > 1.0f);
    }
    group->rate30 += (0.055000003f + randomUnitFloat() * 0.05f) * (frameDelta * count);
    if (group->rate30 > 1.0f) {
        s16 dir;
        D11CDebrisDesc debris;
        s32 n;
        s16 yaw;

        dir = (group->flags & 1) ? -1 : 1;
        debris.field1D = 0x86;
        debris.field8 = 0x4404;
        debris.field0 = 0x200005;
        debris.field4 = 0x9F0600;
        debris.fieldC = 0;
        debris.field10 = 0;
        debris.field14[0] = 0xFF;
        debris.field14[1] = 0xFF;
        debris.field14[2] = 0xFF;
        debris.field14[3] = 0xFF;
        debris.field14[4] = 0xFF;
        debris.field14[5] = 0xFF;
        debris.field14[6] = 0xFF;
        debris.field3C = D_800A5480;
        debris.field1E = 8;
        debris.field20 = 0x1F;
        debris.field22 = 1;
        debris.flags = 0x1C207;
        debris.field60 = 6;
        debris.field61 = 5;
        debris.field62 = -1;
        debris.field63 = -1;
        debris.field64 = -1;
        debris.field65 = 0;
        debris.field5C = 0;
        debris.field66 = 0xFF;
        debris.field68 = 0;
        debris.field24 = 1.0f;
        debris.field6C = 0.0f;
        do {
            n = (randomU32() % 13) + 7;
            yaw = (randomU32() % 126 - 220) * dir;
            yawRadiusToXZOffset(yaw, group->radius, &debris.position.x, &debris.position.z);
            debris.position.y = randomUnitFloat() * 150.0f + 30.0f;
            debris.position.x += group->x;
            debris.position.z += group->z;
            for (; n > 0; n--) {
                debris.fieldA = (randomU32() % 21) + 30;
                debris.field1B = (randomU32() % 156) + 100;
                debris.field28 = debris.field2C = randomUnitFloat() * 110.0f + 70.0f;
                debris.flags &= ~0xC0;
                debris.flags |= ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0);
                yawPitchRadiusToVector(randomU32() % 9 + (yaw - 4), (randomU32() & 7) - 0x10,
                                       randomUnitFloat() * 10.0f + 6.0f, &debris.velocity);
                debris.field54 = randomUnitFloat() * 0.268f + -0.38700002f;
                func_15130280(&debris, 1, NULL, 0, 0xFF, 1);
            }
            group->rate30 -= 1.0f;
        } while (group->rate30 > 1.0f);
    }
    group->rate2C += (0.33600003f + randomUnitFloat() * 0.126f) * (frameDelta * count);
    if (group->rate2C > 1.0f) {
        s16 dir;

        dir = (group->flags & 1) ? -1 : 1;
        do {
            s16 yaw;
            Vec3f position;
            Vec3f velocity;
            s32 pad;

            yaw = (randomU32() % 126 - 220) * dir;
            yawRadiusToXZOffset(yaw, group->radius, &position.x, &position.z);
            position.y = randomUnitFloat() * 150.0f + 30.0f;
            position.x += group->x;
            position.z += group->z;
            yawPitchRadiusToVector(randomU32() % 9 + yaw - 4, (randomU32() & 7) - 0x10,
                                   randomUnitFloat() * 6.0f + 4.0f, &velocity);
            func_151DB5D0(8, &position.x, &velocity.x, randomUnitFloat() * 200.0f + 200.0f, 1.025439f, 0.938816f,
                          randomUnitFloat() * 0.20700002f + -0.16900001f, randomU32() % 21 + 35,
                          randomU32() % 121 + 100, 50, 5, 0, 0xFF, 1);
            group->rate2C -= 1.0f;
        } while (group->rate2C > 1.0f);
    }
}

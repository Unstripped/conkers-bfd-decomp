#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1ED0F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151C0698
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s32 maxPlayerIndex;
extern s8 playerActorCount;
extern f32 D_800AA97C;
extern f32 D_800AA980;
extern f32 D_800AA984;
extern f32 D_800AA988;
extern f32 D_800AA98C;

typedef struct Game1ED0F0Burst {
    s32 countBase, countRange;
    Vec3f position;
    f32 field14, field18, field1C, field20, field24, field28;
    s32 field2C, field30;
    f32 field34, field38, field3C, field40;
    s16 fields44[6];
    s8 field50;
} Game1ED0F0Burst;

void func_151BFC40(Game1ED0F0Burst *burst, f32 *scale) {
    s32 firstShift;
    s32 secondShift;

    burst->countBase = 3;
    firstShift = (maxPlayerIndex >= 2) ? 1 : 0;
    burst->countRange = (s32) (4 >> firstShift);
    *scale = 494.0f;
    burst->field14 = (f32) D_800AA97C;
    burst->field18 = (f32) D_800AA980;
    burst->field1C = 45.0f;
    burst->field20 = 53.0f;
    burst->field24 = 203.0f;
    burst->field28 = 414.0f;
    burst->field2C = 7;
    secondShift = ((maxPlayerIndex >= 2) || (playerActorCount >= 8)) ? 1 : 0;
    burst->field30 = (s32) (3 >> secondShift);
    burst->field34 = 15.0f;
    burst->field38 = (f32) D_800AA984;
    burst->field3C = (f32) D_800AA988;
    burst->field40 = (f32) D_800AA98C;
    burst->fields44[0] = 0x19;
    burst->fields44[1] = 0xF;
    burst->fields44[2] = 0x64;
    burst->fields44[3] = 0x64;
    burst->fields44[4] = 0xC;
    burst->fields44[5] = 0x14;
    burst->field50 = ((maxPlayerIndex >= 2) || (playerActorCount >= 8)) ? -1 : 0;
}
void func_151BFC40(Game1ED0F0Burst *, f32 *);
void func_151C0418(f32 *, u8, s32);
void func_1514FB98(void *, u8, s32);

void func_151BFDA0(void *position, f32 *normal, u8 spawnBurst, u8 screen, s32 layer) {
    struct {
        Vec3f velocity;
        f32 scale;
        Game1ED0F0Burst config;
    } effect;

    func_151C0418(position, screen, layer);
    func_151C04F8(position, screen, layer);
    func_151C05A4(position, screen, layer);
    func_151C05F0(position, screen, layer);
    if (spawnBurst) {
        effect.velocity.x = -normal[0];
        effect.velocity.y = -normal[1];
        effect.velocity.z = -normal[2];
        func_151BFC40(&effect.config, &effect.scale);
        effect.config.position = *(Vec3f *)position;
        func_1514FB98(&effect, screen, layer);
    }
}
s32 triangleGetBasis(void *, void *, void *, void *);
void func_151C0644(s32, u8, s32);
void func_151C0360(s32, s32, u8, s32);
void func_1514FBFC(void *, u8, s32);

void func_151BFE84(void *triangle, void *position, Vec3f *velocity,
                   u8 spawnBurst, u8 screen, s32 layer) {
    typedef struct { s16 values[9]; } Triangle;
    typedef struct {
        Vec3f velocity;
        Triangle triangle;
        f32 scale;
        Game1ED0F0Burst config;
    } Upper;
    typedef struct {
        Vec3f velocity;
        f32 scale;
        Game1ED0F0Burst config;
    } Lower;

    func_151C0418(position, screen, layer);
    func_151C04F8(position, screen, layer);
    func_151C05A4(position, screen, layer);
    func_151C05F0(position, screen, layer);
    if (triangle != 0 && spawnBurst) {
        Vec3f first;
        Vec3f second;
        Vec3f third;

        if (triangleGetBasis(triangle, &first, &second, &third) != 0 && third.y < 0.0f) {
            func_151C0644((s32)position, screen, layer);
        }
    }
    if (triangle != 0 && spawnBurst) {
        func_151C0360((s32)triangle, (s32)position, screen, layer);
    }
    if (spawnBurst) {
        if (triangle != 0) {
            Upper upper;

            upper.velocity.x = -velocity->x;
            upper.velocity.y = -velocity->y;
            upper.velocity.z = -velocity->z;
            upper.triangle = *(Triangle *)triangle;
            upper.config.position = *(Vec3f *)position;
            func_151BFC40(&upper.config, &upper.scale);
            func_1514FBFC(&upper, screen, layer);
        } else {
            Lower lower;

            lower.velocity.x = -velocity->x;
            lower.velocity.y = -velocity->y;
            lower.velocity.z = -velocity->z;
            func_151BFC40(&lower.config, &lower.scale);
            lower.config.position = *(Vec3f *)position;
            func_1514FB98(&lower, screen, layer);
        }
    }
}


typedef struct {
    s16 angleBase, angleRange, pitchBase, pitchRange;
    Game1ED0F0Burst burst;
} Game1C0098Config;

typedef struct {
    f32 height;
    u8 surface[0x20];
} Game1C0098Hit;

void func_1514FCE8(s16 *, u8, s32);
void collisionHitFromState(Game1C0098Hit *, void *);
s32 collisionFindGround(Vec3f *, u16, f32, Game1C0098Hit *);
extern f32 D_800AA990, D_800AA994, D_800AA998;

void func_151C0098(Vec3f *origin, void *surface, u8 spawnBurst, u8 screen, s32 layer) {
    Game1C0098Config config;
    Vec3f start;
    Game1C0098Hit hit;
    Vec3f position;

    func_151C0418(&origin->x, screen, layer);
    func_151C04F8(&origin->x, screen, layer);
    func_151C05A4(&origin->x, screen, layer);
    func_151C05F0(&origin->x, screen, layer);
    if (spawnBurst) {
        config.angleBase = 0;
        config.angleRange = 0xFF;
        config.pitchBase = -0x40;
        config.pitchRange = 0x47;
        config.burst.countBase = 6;
        config.burst.countRange = 4;
        config.burst.position = *origin;
        config.burst.field14 = 23.0f;
        config.burst.field18 = 30.0f;
        config.burst.field1C = 45.0f;
        config.burst.field20 = 53.0f;
        config.burst.field2C = 7;
        config.burst.field30 = 3;
        config.burst.fields44[0] = 0x19;
        config.burst.fields44[1] = 0xF;
        config.burst.fields44[2] = 0x64;
        config.burst.fields44[3] = 0x64;
        config.burst.fields44[4] = 0xC;
        config.burst.fields44[5] = 0x14;
        config.burst.field50 = 0;
        config.burst.field24 = 203.0f;
        config.burst.field28 = 414.0f;
        config.burst.field34 = 15.0f;
        config.burst.field38 = D_800AA990;
        config.burst.field3C = D_800AA994;
        config.burst.field40 = D_800AA998;
        func_1514FCE8(&config.angleBase, screen, layer);
    }
    if (spawnBurst && surface != 0) {
        start.x = origin->x;
        start.y = origin->y + 100.0f;
        start.z = origin->z;
        collisionHitFromState(&hit, surface);
        if (collisionFindGround(&start, 0, origin->y - 1000.0f, &hit) != 0) {
            position.x = start.x;
            position.y = hit.height;
            position.z = start.z;
            func_151C0360((s32)hit.surface, (s32)&position, screen, layer);
            func_151C0644((s32)origin, screen, layer);
        }
    }
}
s32 func_151C02E4(void *candidate, void *self, s32 excludeCount, void **excluded) {
    u8 i;

    for (i = 0; i < excludeCount; i++) {
        if (candidate == excluded[i]) {
            return 0;
        }
    }
    if (candidate == self) {
        return 0;
    }
    if (*(s32 *)candidate == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)candidate + 4) == 0xFF) {
        return 0;
    }
    return 1;
}
void func_150E7FEC(f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151C0360(s32 surface, s32 position, u8 screen, s32 layer) {
    f32 randomUnitFloat(void);
    struct { f32 scale; u32 value; u32 duration; } random;

    random.scale = randomUnitFloat();
    random.value = randomU32();
    random.duration = randomU32();
    func_150E7FEC((random.scale * 75.0f) + 75.0f,
                  ((random.value % 56U) + 0xC8) & 0xFF,
                  surface, position,
                  (random.duration % 205U) + 0x12B,
                  1, 1, 0, 0, 0, (s32)screen, 0);
}
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151C0418(f32 *origin, u8 screen, s32 layer) {
    GameLightDescriptor descriptor;
    Vec3i position;

    descriptor.flags = 3;
    descriptor.updateIndex = -1;
    descriptor.lifetime = (randomU32() % 11U) + 0x14;
    descriptor.typeIndex = 0;
    position.x = origin[0];
    position.y = origin[1];
    position.z = origin[2];
    lightEffectCreate(&descriptor, &position.x,
                   (randomU32() % 121U) + 0x3C,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, screen, layer);
}
void *func_151541B8(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, s32 arg6);

f32 randomUnitFloat(void);

void func_151C04F8(f32 *position, u8 screen, s32 layer) {
    struct { f32 scale; u32 duration; } random;

    random.scale = randomUnitFloat();
    random.duration = randomU32();
    func_151541B8(position, (random.scale * 4.0f) + 14.0f, 1.1820899f,
                  (f32)((random.duration % 56U) + 0xC8), 0.0f, screen, layer);
}
void func_151D5334(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_151C05A4(f32 *position, u8 screen, s32 layer) {
    func_151D5334(position, 800.0f, 2000.0f, 0.0005f, 5, screen, layer);
}
void func_151C05F0(f32 *position, u8 screen, s32 layer) {
    func_151D5404(position, 800.0f, 2000.0f, 0.0005f, 0xF, 0x14, screen, layer);
}
void func_150E83AC(s32, s16, u8, s32);

void func_151C0644(s32 position, u8 screen, s32 layer) {
    func_150E83AC(position, (s16) ((randomU32() % 62U) + 0x78), screen, layer);
}
typedef struct D10OGunState {
    u8 pad0[0x130];
    Vec3f aim;
    Vec3f muzzle;
    u8 pad148[0x4F];
    u8 aiming;
} D10OGunState;

typedef struct D10OOwner {
    u8 pad0[0x23D];
    u8 cameraIndex;
} D10OOwner;

typedef struct D10OShooter {
    u8 pad0[4];
    u8 type;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x45];
    u8 unk65;
    u8 pad66[0xE];
    u8 unk74;
    u8 pad75[0x15F];
    s32 transform;
    u8 pad1D8[0x140];
    D10OOwner *owner;
    D10OGunState *gun;
} D10OShooter;

typedef struct D10OQuery {
    s32 words[4];
} D10OQuery;

typedef struct D10OTrace {
    s32 field00;
    f32 distance;
    Vec3f position;
    Vec3f position14;
    Vec3f position20;
    Vec3f start;
    Vec3f normal;
    u16 surface[9];
    s16 field56;
    u8 field58;
    u8 field59;
    u8 field5A;
    u8 pad5B;
    u8 *hit;
    s32 field60;
} D10OTrace;

typedef struct D10OTraceHit {
    f32 height;
    u16 surface[9];
    u8 pad16[2];
    s32 field18;
    u8 type;
    u8 subtype;
    u8 pad1E[2];
    void *hit;
} D10OTraceHit;

typedef struct D10OEffectPacket {
    f32 field0, field4, field8, fieldC;
    f32 angle[3], scale[3], position[3], velocity[3], acceleration[3];
    f32 field4C;
    s32 flags;
    s16 duration, kind;
    u8 field58, pad59[3];
    s32 field5C;
    u8 color[9], pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[6];
} D10OEffectPacket;

typedef struct D10OShotState {
    D10OTrace trace;
    f32 lifetime;
    f32 speed;
    void *object;
    D10OQuery query;
    void *positionNode;
    void *positionTarget;
    u8 pad88[0xA];
    u8 kind;
    u8 pad93;
    f32 timer;
    Vec3f effectPosition;
    D10OTraceHit effectData;
    u8 flags;
    u8 padC9[3];
    s32 filter;
} D10OShotState;

typedef struct D10OShotSub {
    u8 pad0[0x80];
    s32 light;
    s32 unk84;
    s32 unk88;
    void *unk8C;
    u16 sound;
} D10OShotSub;

extern u8 multiplayerActive;
extern s32 currentLevel;
extern Vec3f D_800AA930;
extern Vec3f D_800AA93C;
extern Vec3f D_800AA948;
extern f32 D_800AA99C;
extern f32 D_800AA9A0;
extern f32 D_800AA9A8;
extern f32 D_800AA9AC;
extern f32 D_800AA9B0;
extern f32 D_800AA9B4;
extern f32 D_800AA9B8;
extern f32 D_800AA9BC;
void func_151C1798();
s32 func_151C196C();
void func_151C1860(f32 *, u8, s32);
f32 cameraViewYawDegrees(s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void actorGetFacingBasis(void *, void *, void *, void *, f32);
s32 func_151D5B6C(void *, void *, void *, s8, s32);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void directionToYawPitch(void *, f32 *, f32 *);
s32 func_151B8908(void *);
s32 func_151B8400(void *);
void *actorBloodTrailCreate(s32, u8, s32);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, Vec3f *, u8, s32, s16, u8, s32);
void func_15103254(s16, u8, f32, Vec3f *, u8, u8, s32);
s32 func_151C110C(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6);

void func_151C0698(D10OShooter *actor, D10OShooter *target, D10OQuery *query, u8 kind, u8 screen, s32 layer) {
    D10OTrace trace;
    f32 hitDistance;
    Vec3f hitPos;
    D10OTraceHit traceHit;
    u8 useTarget;
    Vec3f origin;
    Vec3f facing;
    Vec3f targetPos;
    Vec3f targetDir;
    s32 filter;

    hitDistance = 0.0f;
    if (multiplayerActive) {
        if (actor->transform != 0) {
            func_151C1798(actor, &origin);
        } else {
            origin.x = actor->x;
            origin.y = actor->y + 65.0f;
            origin.z = actor->z;
        }
    } else {
        Vec3f *muzzle;
        D10OOwner *owner;

        owner = actor->owner;
        muzzle = &actor->gun->muzzle;
        if (owner != NULL) {
            if (actor->unk65 != 0) {
                origin.x = muzzle->x;
                origin.y = muzzle->y + -13.0f;
                origin.z = muzzle->z;
            } else if (actor->gun->aiming != 0) {
                f32 angle;

                angle = cameraViewYawDegrees(owner->cameraIndex) * D_800AA99C;
                origin.x = func_15047C00(angle) * 25.0f + muzzle->x;
                origin.y = muzzle->y;
                origin.z = muzzle->z - func_15047D60(angle) * 25.0f;
            } else if (actor->transform != 0) {
                func_151C1798(actor, &origin);
            } else {
                origin.x = actor->x;
                origin.y = actor->y + 65.0f;
                origin.z = actor->z;
            }
        } else if (actor->transform != 0) {
            func_151C1798(actor, &origin);
        } else {
            origin.x = actor->x;
            origin.y = actor->y + 65.0f;
            origin.z = actor->z;
        }
    }
    if ((actor->gun != NULL && actor->gun->aiming != 0) || target != NULL) {
        D10OShooter *source;
        Vec3f *muzzle;

        if (target != NULL) {
            source = target;
        } else {
            source = actor;
        }
        muzzle = &source->gun->muzzle;
        targetPos = *muzzle;
        targetDir.x = source->gun->aim.x;
        targetDir.y = source->gun->aim.y;
        targetDir.z = source->gun->aim.z;
        useTarget = 1;
    } else {
        Vec3f side;

        actorGetFacingBasis(actor, &facing, &side, NULL, 0.0f);
        useTarget = 0;
        facing.x *= D_800AA9A0;
        facing.y *= D_800AA9A0;
        facing.z *= D_800AA9A0;
    }
    if (currentLevel == 0x24) {
        filter = 0;
    } else {
        filter = func_151D5B6C(useTarget ? &targetPos : &origin, useTarget ? &targetDir : &facing, actor, 3, (s32)query);
    }
    if (func_151C196C(&trace, &origin, useTarget ? NULL : &facing, useTarget ? &targetPos : NULL,
                      useTarget ? &targetDir : NULL, actor, query, &hitPos, &hitDistance, &traceHit,
                      filter) != 0) {
        struct {
            D10OEffectPacket packet;
            D10OShotState state;
        } effect;
        void *node;

        effect.state.filter = filter;
        effect.state.positionNode = NULL;
        effect.state.trace = trace;
        effect.state.positionTarget = NULL;
        effect.packet.field0 = 1.0f;
        effect.packet.field4 = 1.0f;
        effect.packet.field8 = 0.047000002f;
        effect.packet.fieldC = 0.047000002f;
        effect.packet.angle[0] = 0.0f;
        effect.packet.angle[1] = 0.0f;
        effect.packet.angle[2] = 0.0f;
        effect.packet.scale[0] = 1.0f;
        effect.packet.scale[1] = 1.0f;
        effect.packet.scale[2] = 1.0f;
        *(Vec3f *)effect.packet.position = origin;
        effect.packet.field4C = 0.0f;
        effect.packet.flags = 0x500920;
        effect.packet.duration = 0x12C;
        effect.packet.kind = 0x2F;
        effect.packet.field58 = 1;
        effect.state.object = actor;
        effect.state.query = *query;
        effect.state.timer = hitDistance * D_800AA9A8;
        effect.state.effectPosition = hitPos;
        effect.state.flags = (hitDistance ? 1 : 0) | 0; // FAKE: value context gives the ternary cfe's hidden temp (sw 88(sp)); a direct ternary stores into the field in each arm
        effect.state.effectData = traceHit;
        effect.state.speed = 200.0f;
        effect.packet.velocity[0] = effect.state.trace.normal.x * 200.0f;
        effect.packet.velocity[1] = effect.state.trace.normal.y * 200.0f;
        effect.packet.velocity[2] = effect.state.trace.normal.z * 200.0f;
        directionToYawPitch(effect.packet.velocity, &effect.packet.angle[1], &effect.packet.angle[0]);
        effect.packet.angle[2] = 0.0f;
        effect.packet.acceleration[0] = 0.0f;
        effect.packet.acceleration[1] = 0.0f;
        effect.packet.acceleration[2] = 0.0f;
        effect.state.lifetime = effect.state.trace.distance * D_800AA9AC;
        effect.packet.field5C = 0;
        effect.state.kind = kind;
        effect.packet.color[0] = 0xFF;
        effect.packet.color[1] = 0xA;
        effect.packet.color[2] = 0;
        effect.packet.color[3] = 0;
        effect.packet.color[4] = 0;
        effect.packet.color[5] = 0;
        effect.packet.color[6] = 0;
        effect.packet.color[7] = 0;
        effect.packet.color[8] = 2;
        effect.packet.field6A = 2;
        effect.packet.field6C = 0;
        effect.packet.field70 = 0;
        effect.packet.field72 = 1;
        effect.packet.field74 = 0xFF;
        node = effectSpawn(&effect, 3, 0xFF, 0xD0, screen, layer);
        if (node != NULL) {
            D10OShotSub *sub;
            GameLightDescriptor light;
            Vec3i lightPos;

            sub = (D10OShotSub *)((u8 *)node + 0x170);
            func_10022EC0(sub, &effect.state, 0xD0);
            light.flags = 2;
            light.updateIndex = -1;
            light.lifetime = 0x12C;
            light.typeIndex = 0;
            lightPos.x = origin.x;
            lightPos.y = origin.y;
            lightPos.z = origin.z;
            sub->light = lightEffectCreate(&light, &lightPos.x, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, screen, layer);
            sub->unk84 = func_151B8908(node);
            sub->sound = func_1000FA64((randomU32() % 3U) + 0x2EE, origin.x, origin.y, origin.z, 0x7530, 0x3E8,
                                       0x1F4, (void *)func_151C110C, (s32)node, 0, 4, 0);
            sub->unk88 = func_151B8400(node);
            if (maxPlayerIndex < 2 && playerActorCount < 4) {
                sub->unk8C = actorBloodTrailCreate((s32)node, screen, layer);
            } else {
                sub->unk8C = 0;
            }
        } else {
            if (effect.state.positionNode != NULL) {
                effectNodeDestroy(effect.state.positionNode);
            }
            if (effect.state.positionTarget != NULL) {
                effectNodeDestroy(effect.state.positionTarget);
            }
        }
        if (actor->transform != 0 && (actor->unk74 & 0xF) != 0xF && actor->type != 0x77 && actor->type != 0x28) {
            Vec3f offsetA;
            Vec3f offsetB;
            Vec3f offsetC;
            f32 sizes[2];
            Vec3f outA;
            Vec3f outB;
            f32 *sources[2];
            f32 *dests[2];

            offsetA = D_800AA930;
            offsetB = D_800AA93C;
            offsetC = D_800AA948;
            sizes[0] = randomUnitFloat() * 10.0f + 25.0f;
            sizes[1] = randomUnitFloat() * D_800AA9B0 + D_800AA9B4;
            sources[0] = &offsetA.x;
            sources[1] = &offsetB.x;
            dests[0] = &outA.x;
            dests[1] = &outB.x;
            matrixTransformOffsets(sources, dests, actor->transform + 0x240, 2);
            func_15102B38(actor, 9, &offsetA, &offsetC, sizes, (randomU32() % 3U) + 8, (randomU32() % 56U) + 0xC8,
                          randomUnitFloat() * 204.0f + D_800AA9B8, &outA, 0xFF, 0, -1, screen, layer);
            func_15103254((randomU32() % 3U) + 8, (randomU32() % 56U) + 0xC8, randomUnitFloat() * 204.0f + D_800AA9BC,
                          &outB, 0xFF, screen, layer);
            func_151C1860(&outB.x, screen, layer);
        }
    }
}
s32 func_151C110C(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x18);
    if ((temp_v1 != 0) && (*arg2 != 0)) {
        *(s16 *)((u8 *)arg0 + 2) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x38);
        *(s16 *)((u8 *)arg0 + 4) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x3C);
        *(s16 *)((u8 *)arg0 + 6) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x40);
        return 0;
    }
    *arg6 = 0;
    return 0;
}
typedef struct {
    u8 pad00[0xE];
    s16 x, y, z;
} Game1ED0F0PositionShort;

typedef struct {
    u8 pad00[0x14];
    Game1ED0F0PositionShort *position;
} Game1ED0F0PositionNode;

typedef struct {
    u8 pad00[0x40];
    Vec3f position;
} Game1ED0F0PositionTarget;

typedef struct {
    u8 pad00[8];
    Vec3f origin;
    u8 pad14[0x24];
    Vec3f velocity;
    u8 triangle[0x15];
    u8 endKind;
    u8 pad5A[0xA];
    f32 lifetime;
    f32 speed;
    void *object;
    u8 query[0x10];
    Game1ED0F0PositionNode *positionNode;
    Game1ED0F0PositionTarget *positionTarget;
    u8 pad88[0xA];
    u8 kind;
    u8 pad93;
    f32 timer;
    Vec3f effectPosition;
    u8 effectData[0x24];
    u8 flags;
    u8 padC9[3];
    s32 filter;
} Game1ED0F0UpdateState;

typedef struct {
    u8 pad00;
    u8 layer;
    u8 pad02[0xA];
    u8 screen;
    u8 pad0D[0x2B];
    Vec3f position;
    Vec3f velocity;
    u8 pad50[0x120];
    Game1ED0F0UpdateState state;
} Game1ED0F0UpdateActor;

typedef struct {
    void *surface;
    u8 pad04[4];
    Vec3f position;
    u8 pad14[0x45];
    u8 status;
    u8 pad5A[0xA];
} Game1ED0F0Collision;

void func_15055A2C(s32, f32, f32, f32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_151C1654(void *, s32, s32, u8, s32);
void func_151BFDA0(void *, f32 *, u8, u8, s32);
void func_151BFE84(void *, void *, Vec3f *, u8, u8, s32);
void func_151ABE40(void *, void *, s32, s32, s32);
extern f32 frameDelta;
extern s32 (*D_800E0930)(void *, f32 *, f32 *);

s32 func_151C1180(Game1ED0F0UpdateActor *actor) {
    Game1ED0F0UpdateState *state;
    f32 scale;
    Vec3f delta;

    state = &actor->state;
    if (state->lifetime < frameDelta) {
        scale = state->speed * state->lifetime;
    } else {
        scale = state->speed * frameDelta;
    }
    delta.x = state->velocity.x * scale;
    delta.y = state->velocity.y * scale;
    delta.z = state->velocity.z * scale;
    if (D_800E0930 != NULL) {
        Vec3f callbackHit;

        if (D_800E0930(&actor->position, &delta.x, &callbackHit.x) != 0) {
            func_15055A2C(0, callbackHit.x, callbackHit.y, callbackHit.z, 0);
            func_151C1654(&callbackHit, (s32)&state->velocity, (s32)state->object, state->kind, 0);
            func_151BFDA0(&callbackHit, &state->velocity.x, (u8)!(state->flags & 1),
                          actor->screen, actor->layer);
            return 0;
        }
    }
    if (scale != 0) {
        Game1ED0F0Collision hit;

        func_15081690(state->object, actor->position.x, actor->position.y, actor->position.z,
                      delta.x, delta.y, delta.z, &hit, scale, 1, 0, 1, 3,
                      (s32)state->query, state->filter);
        if (hit.status >= 2) {
            func_15055A2C(1, hit.position.x, hit.position.y, hit.position.z, 0);
            func_151C1654(&hit.position, (s32)&state->velocity, (s32)state->object, state->kind, 0);
            func_151C0098(&hit.position, hit.surface, (u8)!(state->flags & 1),
                          actor->screen, actor->layer);
            return 0;
        }
    }
    actor->position.x += actor->velocity.x * frameDelta;
    actor->position.y += actor->velocity.y * frameDelta;
    actor->position.z += actor->velocity.z * frameDelta;
    if (state->flags & 1) {
        scale = state->timer;
        if (scale > 0.0f) {
            state->timer = scale - frameDelta;
            if (state->timer <= 0.0f) {
                func_151ABE40(&state->effectPosition, state->effectData, 2, actor->screen, actor->layer);
            }
        }
    }
    state->lifetime -= frameDelta;
    if (state->lifetime <= 0.0f) {
        if (state->endKind == 1) {
            func_15055A2C(0, state->origin.x, state->origin.y, state->origin.z, 0);
            func_151C1654(&state->origin, (s32)&state->velocity, (s32)state->object, state->kind,
                          (s32)state->triangle);
            func_151BFE84(state->triangle, &state->origin, &actor->velocity,
                          (u8)!(state->flags & 1), actor->screen, actor->layer);
        }
        return 0;
    }
    if (state->positionNode != NULL) {
        Game1ED0F0PositionNode *node = state->positionNode;

        node->position->x = actor->position.x;
        node->position->y = actor->position.y;
        node->position->z = actor->position.z;
    }
    if (state->positionTarget != NULL) {
        state->positionTarget->position = actor->position;
    }
    return 1;
}
void func_1000FD38(s32 (*)(void *, s32, s32 *, s32, s32, s32, s16 *), s32, s32);

typedef struct { u8 pad0[0x110]; s32 unk110; } Game1ED0F0Obj88;
typedef struct { u8 pad0[0x80]; void *positionNode; void *positionTarget; Game1ED0F0Obj88 *unk88; void *unk8C; } Game1ED0F0Sub170;
void func_151C1570(void *effect) {
    Game1ED0F0Sub170 *sub = (Game1ED0F0Sub170 *)((u8 *)effect + 0x170);

    if (sub->positionNode != NULL) {
        effectNodeDestroy(sub->positionNode);
    }
    if (sub->positionTarget != NULL) {
        effectNodeDestroy(sub->positionTarget);
    }
    if (sub->unk88 != NULL) {
        s32 *p = &sub->unk88->unk110;

        *p = 0;
    }
    if (sub->unk8C != NULL) {
        effectNodeDestroy(sub->unk8C);
    }
    func_1000FD38(func_151C110C, (s32)effect, 0);
}
void func_151C1570(void *arg0);

void func_151C15FC(void *effect) {
    func_151C1570(effect);
    modelEffectDestroy(effect);
}
void func_151C1628(void *effect) {
    func_151C1570(effect);
    func_1513259C(effect);
}
void func_151D40D4(void *, s32, s32, s32, s32, s32, s32, s32);
void func_151D42E8(void *, s32, s32, s32, s32);
extern void (*D_800E0934)(s32, s32, s32);

void func_151C1654(void *position, s32 velocity, s32 object, u8 kind, s32 triangle) {
    if (D_800E0934 != 0) {
        D_800E0934((s32)((Vec3f *)position)->x,
                   (s32)((Vec3f *)position)->y,
                   (s32)((Vec3f *)position)->z);
    }
    switch (kind) {
    case 1:
        func_151D42E8(position, velocity, object, triangle, 0x24);
        return;
    case 2:
        func_151D42E8(position, velocity, object, triangle, 0x25);
        return;
    case 3:
        func_151D40D4(position, velocity, object, 0, triangle, 0x16, 0x26, 0);
        return;
    default:
    case 0:
        func_151D40D4(position, velocity, object, 0, triangle, 0x16, 0x15, 0);
        return;
    }
}

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x1CF];
    s32 transform;
} Game1ED0F0Object;

void matrixTransformOffset(f32 *, f32 *, s32); /* extern */
extern u8 D_800AA954[];
extern Vec3f D_800AA958[];

void func_151C1798(Game1ED0F0Object *object, f32 *out) {
    s32 index;
    u8 type;

    type = object->type;
    if (type != 0x28) {
        if (type != 0x77) {
            index = 0;
        } else {
            index = 1;
        }
    } else {
        index = 2;
    }
    matrixTransformOffset(&D_800AA958[index].x, out,
                  (D_800AA954[index] << 6) + object->transform);
}
void func_151C1814(u8 *effect, u8 *payload, u8 code) {
    s32 messageActor;
    u8 *state;

    state = (void *)(effect + 0x170);
    if (code == 0x2D) {
        messageActor = *(s32 *)payload;
        if (messageActor == *(s32 *)((u8 *)state + 0x6C)) {
            *(s32 *)((u8 *)state + 0x6C) = (s32) *(s32 *)((u8 *)payload + 4);
            return;
        }
        if (*(s32 *)((u8 *)payload + 4) == *(s32 *)((u8 *)state + 0x6C)) {
            *(s32 *)((u8 *)state + 0x6C) = messageActor;
        }
    }
}
void func_151C1860(f32 *origin, u8 screen, s32 layer) {
    GameLightDescriptor descriptor;
    Vec3i position;

    descriptor.flags = 3;
    descriptor.updateIndex = -1;
    descriptor.lifetime = (randomU32() % 5U) + 5;
    descriptor.typeIndex = 0;
    position.x = origin[0];
    position.y = origin[1];
    position.z = origin[2];
    lightEffectCreate(&descriptor, &position.x,
                   (randomU32() % 11U) + 5,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, screen, layer);
}
s32 func_151C02E4(void *arg0, void *arg1, s32 arg2, void **arg3);

void func_151C1940(void *arg0, void *arg1, s32 *exclusions) {
    func_151C02E4(arg0, arg1, *exclusions, (void **)((u8 *)exclusions + 4));
}
typedef struct {
    u16 values[9];
} Game1ED0F0Surface;

typedef struct {
    s32 field00;
    f32 distance;
    Vec3f position;
    Vec3f position14;
    Vec3f position20;
    Vec3f start;
    Vec3f normal;
    Game1ED0F0Surface surface;
    s16 field56;
    u8 field58;
    u8 field59;
    u8 field5A;
    u8 pad5B;
    u8 *hit;
    s32 field60;
} Game1ED0F0Trace;

typedef struct {
    f32 height;
    Game1ED0F0Surface surface;
    u8 pad16[2];
    s32 field18;
    u8 type, subtype;
    u8 pad1E[2];
    void *hit;
} Game1ED0F0TraceHit;

void func_151C1D5C(void *, Vec3f *, Vec3f *, Game1ED0F0Trace *, f32, s32, s32, s32,
                   s8, s32, Vec3f *, f32 *, Game1ED0F0TraceHit *, s32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
extern f32 D_800AA9C0;

s32 func_151C196C(Game1ED0F0Trace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, Game1ED0F0TraceHit *arg9, s32 arg10) {
    u8 again = 1;
    u8 hit = 0;
    f32 distance;

    if (arg3 != NULL && arg4 != NULL) {
        arg0->start = *arg3;
        arg0->normal = *arg4;
        func_151C1D5C(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 0, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 == 0) {
            if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
                arg0->start = *arg1;
                arg0->normal = *arg4;
            } else {
                again = 0;
            }
        } else if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
            arg0->start = *arg1;
            arg0->normal.x = arg0->position.x - arg1->x;
            arg0->normal.y = arg0->position.y - arg1->y;
            arg0->normal.z = arg0->position.z - arg1->z;
            if (vec3Normalize(&arg0->normal.x, &arg0->normal.x, &arg0->distance, NULL) == 0) {
                return 0;
            }
        }
    } else {
        arg0->start = *arg1;
        arg0->normal = *arg2;
    }
    if (again) {
        func_151C1D5C(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 1, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 != 0) {
            hit = 1;
        }
    }
    if (hit == 0) {
        distance = D_800AA9C0;
        arg0->field00 = 0;
        arg0->distance = distance;
        arg0->start = *arg1;
        arg0->normal = *((arg4 != NULL) ? arg4 : arg2);
        arg0->position.x = arg0->start.x + arg0->normal.x * distance;
        arg0->position.y = arg0->start.y + arg0->normal.y * distance;
        arg0->position.z = arg0->start.z + arg0->normal.z * distance;
        arg0->position14 = arg0->position;
        arg0->position20 = arg0->position;
        arg0->field56 = 0;
        arg0->field58 = 0;
        arg0->field59 = 0;
        arg0->field5A = 0;
        arg0->hit = NULL;
        arg0->field60 = 0;
    }
    return 1;
}

void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_151C1D5C(void *arg0, Vec3f *arg1, Vec3f *arg2, Game1ED0F0Trace *arg3,
                   f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s8 arg8, s32 arg9, Vec3f *arg10,
                   f32 *arg11, Game1ED0F0TraceHit *arg12, s32 arg13) {
    f32 epsilon;
    Vec3f position;
    f32 distance;
    s32 again;

    distance = 0.0f;
    *arg11 = 0.0f;
    position = *arg1;
    epsilon = 0.1f;
    do {
        func_15081690(arg0, position.x, position.y, position.z,
                       arg2->x, arg2->y, arg2->z, arg3, arg4,
                       arg5, arg6, arg7, arg8, arg9, arg13);
        distance += arg3->distance;
        if (arg3->hit != 0) {
            u8 *hit = arg3->hit;
            if ((hit[0x4F] & 0x60) == 0x40) {
                position.x = arg3->position.x + arg3->normal.x * epsilon;
                position.y = arg3->position.y + arg3->normal.y * epsilon;
                position.z = arg3->position.z + arg3->normal.z * epsilon;
                *arg10 = arg3->position;
                *arg11 = distance;
                distance += epsilon;
                arg12->height = arg3->position.y;
                arg12->surface = arg3->surface;
                arg12->field18 = arg3->field60;
                arg12->type = 7;
                arg12->subtype = 3;
                arg12->hit = hit;
                again = 1;
            } else {
                again = 0;
            }
        } else {
            again = 0;
        }
    } while (again != 0);
    arg3->start = *arg1;
    arg3->distance = distance;
}
typedef struct {
    s8 field_0;
    s8 pad1;
    s16 field_2;
    s8 field_4;
    s8 field_5;
    s8 field_6;
} Game1ED0F0EventPacket;

void *func_151D8868(s8 *, s32, u8, s32);

void func_151C1FB8(void *actor) {
    Game1ED0F0EventPacket packet;

    if (*(void **)((u8 *)actor + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (randomU32(actor) & 7) + 0xD;
        packet.field_5 = 1 << *(u8 *)((u8 *)*(void **)((u8 *)actor + 0x318) + 0x23D);
        packet.field_4 = (randomU32(actor) % 3U) + 6;
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}

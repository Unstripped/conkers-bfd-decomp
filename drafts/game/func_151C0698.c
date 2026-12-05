// func_151C0698 (src/game/game_1ED0F0.c): stage 3: full=433 text=437 reloc=0 shape=43; frame 0x308, s0 only, every stack offset matches, but 8 instructions short (9200 vs 9232 bytes); entry/origin section matches up to the aiming arm; next: target layout = locals declared in nested blocks in textual order (muzzle 0x234/owner 0x230 in the non-multiplayer else, 'f32 angle' inside the aiming arm: its .endb keeps the origin.z store out of the b slot, source 0x228, side 0x218, effect/node/sub(0xC4) in the func_151C196C-success block, light/lightPos in node!=NULL, offsets in the last if); 'source = target ? target : actor' as if/else; useTarget t0 vs v1 and the post-trace effect setup not yet compared
typedef struct D10LGunState {
    u8 pad0[0x130];
    Vec3f aim;
    Vec3f muzzle;
    u8 pad148[0x4F];
    u8 aiming;
} D10LGunState;

typedef struct D10LOwner {
    u8 pad0[0x23D];
    u8 cameraIndex;
} D10LOwner;

typedef struct D10LShooter {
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
    D10LOwner *owner;
    D10LGunState *gun;
} D10LShooter;

typedef struct D10LQuery {
    s32 words[4];
} D10LQuery;

typedef struct D10LTrace {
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
} D10LTrace;

typedef struct D10LTraceHit {
    f32 height;
    u16 surface[9];
    u8 pad16[2];
    s32 field18;
    u8 type;
    u8 subtype;
    u8 pad1E[2];
    void *hit;
} D10LTraceHit;

typedef struct D10LEffectPacket {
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
} D10LEffectPacket;

typedef struct D10LShotState {
    D10LTrace trace;
    f32 lifetime;
    f32 speed;
    void *object;
    D10LQuery query;
    void *positionNode;
    void *positionTarget;
    u8 pad88[0xA];
    u8 kind;
    u8 pad93;
    f32 timer;
    Vec3f effectPosition;
    D10LTraceHit effectData;
    u8 flags;
    u8 padC9[3];
    s32 filter;
} D10LShotState;

typedef struct D10LShotSub {
    u8 pad0[0x80];
    s32 light;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    u16 sound;
} D10LShotSub;

extern u8 multiplayerActive;
extern s32 currentLevel;
extern s32 maxPlayerIndex;
extern Vec3f D_800AA930;
extern Vec3f D_800AA93C;
extern Vec3f D_800AA948;
extern f32 D_800AA99C;
extern f32 D_800AA9A0;
extern f32 D_800AA9A4;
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
s32 actorBloodTrailCreate(void *, u8, s32);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, Vec3f *, u8, s32, s16, u8, s32);
void func_15103254(s16, u8, f32, Vec3f *, u8, u8, s32);
s32 func_151C110C(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6);

void func_151C0698(D10LShooter *actor, D10LShooter *target, D10LQuery *query, u8 kind, u8 screen, s32 layer) {
    D10LTrace trace;
    f32 hitDistance;
    Vec3f hitPos;
    D10LTraceHit traceHit;
    u8 useTarget;
    Vec3f origin;
    Vec3f facing;
    Vec3f targetPos;
    Vec3f targetDir;
    s32 filter;
    Vec3f *muzzle;
    D10LOwner *owner;
    f32 angle;
    D10LShooter *source;
    D10LShotSub *sub;
    Vec3f side;
    struct {
        D10LEffectPacket packet;
        D10LShotState state;
    } effect;
    void *node;
    s32 pad;
    GameLightDescriptor light;
    Vec3i lightPos;
    Vec3f offsetA;
    Vec3f offsetB;
    Vec3f offsetC;
    f32 sizes[2];
    Vec3f outA;
    Vec3f outB;
    f32 *sources[2];
    f32 *dests[2];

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
        owner = actor->owner;
        muzzle = &actor->gun->muzzle;
        if (owner != NULL) {
            if (actor->unk65 != 0) {
                origin.x = muzzle->x;
                origin.y = muzzle->y + -13.0f;
                origin.z = muzzle->z;
            } else if (actor->gun->aiming != 0) {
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
        if (target != NULL) {
            source = target;
        } else {
            source = actor;
        }
        targetPos = source->gun->muzzle;
        targetDir.x = source->gun->aim.x;
        targetDir.y = source->gun->aim.y;
        targetDir.z = source->gun->aim.z;
        useTarget = 1;
    } else {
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
                      filter) == 0) {
        return;
    }
    effect.state.filter = filter;
    effect.state.positionNode = NULL;
    effect.state.trace = trace;
    effect.state.positionTarget = NULL;
    effect.packet.field0 = 1.0f;
    effect.packet.field4 = 1.0f;
    effect.packet.field8 = D_800AA9A4;
    effect.packet.fieldC = D_800AA9A4;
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
    effect.state.flags = (hitDistance != 0.0f) ? 1 : 0;
    effect.state.effectData = traceHit;
    effect.state.speed = 200.0f;
    effect.packet.velocity[0] = effect.state.trace.normal.x * 200.0f;
    effect.packet.velocity[1] = effect.state.trace.normal.y * 200.0f;
    effect.packet.velocity[2] = effect.state.trace.normal.z * 200.0f;
    directionToYawPitch(effect.packet.velocity, &effect.packet.angle[1], &effect.packet.angle[0]);
    effect.packet.angle[2] = 0.0f;
    effect.state.lifetime = effect.state.trace.distance * D_800AA9AC;
    effect.packet.field5C = 0;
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
    effect.packet.acceleration[0] = 0.0f;
    effect.packet.acceleration[1] = 0.0f;
    effect.packet.acceleration[2] = 0.0f;
    effect.state.kind = kind;
    node = effectSpawn(&effect, 3, 0xFF, 0xD0, screen, layer);
    if (node != NULL) {
        sub = (D10LShotSub *)((u8 *)node + 0x170);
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
            sub->unk8C = actorBloodTrailCreate(node, screen, layer);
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

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1FC830.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151CF380
 * - func_151CFA4C
 * - func_151D014C
 * - func_151D09A8
 * - actorTransformTableOffset
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1FC830RibbonOffset {
    f32 x;
    f32 z;
} Game1FC830RibbonOffset;

typedef struct Game1FC830RibbonPoint {
    Vec3f position;
    u8 padC[8];
    f32 width;
    Game1FC830RibbonOffset offset;
    f32 directionX;
    f32 directionZ;
} Game1FC830RibbonPoint;

typedef struct Game1FC830RibbonTarget {
    u8 pad0[0x1D4];
    s32 active;
} Game1FC830RibbonTarget;

typedef struct Game1FC830Ribbon {
    u8 pad0[0x25];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x55];
    u8 buffers[0x10];
    Game1FC830RibbonPoint *points;
    Game1FC830RibbonTarget **target;
} Game1FC830Ribbon;

void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern s32 renderModePresets[][2];
extern s32 textureLutMode;

Gfx *func_151CF380(Game1FC830Ribbon *ribbon, Gfx *gdl, s16 viewIndex) {
    Game1FC830RibbonTarget **state;
    Vec3f next;
    Vec3f first;
    s32 index;
    s32 previous;
    Game1FC830RibbonPoint *points;
    u8 flag;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstWidth;
    f32 nextWidth;
    Game1FC830RibbonOffset nextOffset;
    Game1FC830RibbonOffset firstOffset;
    Vtx_t *vtx;

    if (ribbon->count < 2) {
        return gdl;
    }
    state = ribbon->target;
    points = ribbon->points;
    if (*state != NULL && (*state)->active == 0) {
        return gdl;
    }
    doubleBufferAcquire(ribbon->buffers, viewIndex, (ribbon->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    flag = 1;
    gdl = effectGfxSetEnvColor(gdl, 0xED, 0xD2, 0x85, 0xC8, &flag);
    gdl = effectGfxSetGeometryMode(gdl, 0x200005, 0x1F0600);
    gdl = effectGfxSetCombine(gdl, 0x54, &flag);
    gdl = effectGfxSetOtherMode(gdl, textureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, renderModePresets[1][0] | renderModePresets[1][1], &flag);
    previous = ribbon->tail - 1;
    if (previous < 0) {
        previous = ribbon->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = ribbon->capacity - 1;
    }
    first = points[previous].position;
    firstWidth = points[previous].width;
    firstX = firstWidth * points[previous].directionX;
    firstZ = firstWidth * points[previous].directionZ;
    firstOffset = points[previous].offset;
    next = points[index].position;
    nextWidth = points[index].width;
    nextX = nextWidth * points[index].directionX;
    nextZ = nextWidth * points[index].directionZ;
    nextOffset = points[index].offset;
    vtx->ob[0] = first.x + firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z + firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = first.x - firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z - firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->ob[0] = next.x + nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z + nextOffset.z + nextZ;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z - nextOffset.z + nextZ;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 1, 3, 2, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = ribbon->capacity - 1;
        }
        if (previous != ribbon->head) {
            first = points[previous].position;
            firstWidth = points[previous].width;
            firstX = firstWidth * points[previous].directionX;
            firstZ = firstWidth * points[previous].directionZ;
            next = points[index].position;
            nextWidth = points[index].width;
            nextX = nextWidth * points[index].directionX;
            nextZ = nextWidth * points[index].directionZ;
            nextOffset = points[index].offset;
            firstOffset = points[previous].offset;
        }
    } while (previous != ribbon->head);
    return gdl;
}
void effectOwnerLinkMessage(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151CF844(void *effect, s32 arg1, u8 arg2) {
    void *actorRef;

    actorRef = *(void **)((u8 *)effect + 0x98);
    if (*(s32 *)actorRef != 0) {
        effectOwnerLinkMessage(arg1, (s32) arg2, (s32) actorRef, (s32) actorRef + 4, (s32) effect);
    }
}

f32 randomUnitFloat(void);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
f32 cameraViewYawDegrees(s32);
s32 cameraGetPosition(s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800AB020;
extern f32 D_800AB024;
extern Game71820Hit D_800D9860;

void func_151CF898(void *actor, f32 arg1, f32 arg2) {
    void *entity;
    Vec3f position;
    f32 *camera;
    f32 yaw;
    f32 angle;
    f32 distance;
    struct {
        Vec3f position;
        f32 extra;
    } effect;
    void *result;

    entity = *(void **)((u8 *)actor + 0x318);
    if (entity != 0 && randomUnitFloat() < D_800AB020) {
        camera = (f32 *)cameraGetPosition(*(u8 *)((u8 *)entity + 0x23D));
        yaw = cameraViewYawDegrees(*(u8 *)((u8 *)entity + 0x23D));
        angle = ((randomUnitFloat() * 80.0f) + (yaw - 40.0f)) * D_800AB024;
        distance = randomUnitFloat() * 2000.0f;
        position.x = camera[0] - (func_15047D60(angle) * distance);
        position.y = arg1;
        position.z = camera[2] - (func_15047C00(angle) * distance);
        if (collisionFindGround(&position, 0, arg2, &D_800D9860) != 0) {
            position.y = D_800D9860.height;
            effect.position = position;
            effect.extra = 0.0f;
            result = effectTimedCreate((s16)((randomU32() % 131U) + 0x33), -1, 0x20, -1, 1, 0, 0x10, 0xFF, 1);
            if (result != 0) {
                func_10022EC0((u8 *)result + 0x28, &effect, 0x10);
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151CFA4C.s")

void func_151D0024(void *actor) {
    struct {
        void *object;
        u8 objectType;
    } packet;

    packet.object = actor;
    packet.objectType = *(u8 *)((u8 *)actor + 0x3B);
    func_151494E0(&packet, 0x18);
}
void *func_10022EC0(void *, const void *, u32);

void func_151D0058(void *actor, u8 arg1, u8 arg2, s32 arg3) {
    struct {
        void *object;
        u8 object_type;
        u8 pad_5;
        u16 animation;
        f32 value;
        u8 random;
        u8 type;
        u8 pad_E[2];
        u32 pad_10;
    } packet;
    void *result;

    packet.object = actor;
    packet.object_type = *(u8 *)((u8 *)actor + 0x3B);
    packet.value = (*(f32 *)((u8 *)actor + 0x150) +
                    *(f32 *)((u8 *)actor + 0x14C)) * 0.5f;
    packet.type = (u8)arg1;
    packet.random = (randomU32() % 56U) + 0xC8;
    packet.animation = *(u16 *)((u8 *)actor + 0x84);
    result = effectTimedCreate(0x12C, -1, 0x61, 4, 0, 0x31, 0x10, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x10);
    }
}
void func_151D0128(u8 *effect) {
    u8 *actor;

    actor = *(u8 **)(effect + 0x28);
    if (*(u16 *)(actor + 0x84) != *(u16 *)(effect + 0x2E)) {
        *(s16 *)(effect + 0xE) = -1;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151D014C.s")
/* Call context: effectNodeDestroy: unique active declaration in the allowed source */

void func_151D08F0(void *effect, u8 *payload, u8 code) {
    u8 *target;
    s32 messageActor;

    target = (u8 *)effect + 0x28;
    if ((code == 0) || (code == 0x18)) {
        messageActor = *(s32 *)payload;
        if ((messageActor == *(s32 *)target) ||
            (*(u8 *)(target + 4) == *(u8 *)(payload + 4))) {
            effectNodeDestroy(effect);
        }
    } else if (code == 0x2D) {
        if (*(s32 *)payload == *(s32 *)target) {
            *(s32 *)target = *(s32 *)(payload + 4);
            *(u8 *)(target + 4) = *(u8 *)(payload + 9);
            return;
        }
        if (*(s32 *)(payload + 4) == *(s32 *)target) {
            *(s32 *)target = *(s32 *)payload;
            *(u8 *)(target + 4) = *(u8 *)(payload + 8);
        }
    }
}
typedef struct D8APParticleConfig {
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
    u8 field30;
    u8 kind;
    u8 pad32[2];
    f32 variantChance;
    u8 flag;
    u8 pad39[3];
    f32 flagChance;
} D8APParticleConfig;

typedef struct D8APSprayConfig {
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
} D8APSprayConfig;

typedef struct D8APEmitter {
    u8 flags;
    u8 pad1[3];
    Vec3f direction;
    Vec3f first;
    Vec3f second;
    f32 radius;
} D8APEmitter;

typedef struct D8APDescriptor {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    Vec3f position;
    Vec3f base;
    Vec3f velocity;
    f32 field54;
    s32 flags58;
    s32 field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} D8APDescriptor;

extern Vec3f D_800A5480;
extern Vec3f D_800AAF84;
extern Vec3f D_800AAF90;
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
void collisionHitFromState(Game71820Hit *, void *);
void func_1514FF44(void *, D8APParticleConfig *, s32, u8, s32);
void func_15153CCC(void *, D8APSprayConfig *, void *, u8, s32);
s32 func_1514F6E8(void *);
void func_1514F808(u8 *, f32, f32 *);
void *func_151CEAAC(void *, s32, u8, u8, s32);

void func_151D09A8(void *effect, u8 arg1, s32 arg2) {
    Vec3f origin;
    Vec3f offset;
    Game71820Hit hit;
    D8APEmitter emitter;

    if (*(s32 *)((u8 *)effect + 0x1D4) != 0) {
        {
        f32 *sources[2];
        f32 *targets[2];

        sources[0] = &D_800AAF84.x;
        sources[1] = &D_800AAF90.x;
        targets[0] = &origin.x;
        targets[1] = &offset.x;
        matrixTransformOffsets(sources, targets, *(s32 *)((u8 *)effect + 0x1D4) + 0x80, 2);
        offset.x -= origin.x;
        offset.y -= origin.y;
        offset.z -= origin.z;
        }
        collisionHitFromState(&hit, effect);
        emitter.flags = 0;
        emitter.direction = offset;
        emitter.first = emitter.second = D_800A5480;
        {
            D8APParticleConfig dust;

            dust.position = origin;
            dust.countBase = 6;
            dust.countRange = 8;
            dust.directionBase = 0.04f;
            dust.directionRange = 0.03f;
            dust.lifeBase = 30;
            dust.lifeRange = 30;
            dust.speedBase = -1.4670001f;
            dust.speedRange = 0.75600004f;
            dust.alphaBase = 155;
            dust.alphaRange = 100;
            dust.sizeBase = 403.0f;
            dust.sizeRange = 455.0f;
            dust.field30 = 1;
            dust.kind = 2;
            dust.variantChance = 0.0f;
            dust.flag = 1;
            dust.flagChance = 0.0f;
            emitter.radius = 750.0f;
            func_1514FF44(&emitter, &dust, (s32)&hit, arg1, arg2);
        }
        {
            D8APSprayConfig spray;

            spray.position = origin;
            spray.magnitudeBase = 10.0f;
            spray.magnitudeRange = 25.0f;
            spray.scaleBase = 1.253f;
            spray.scaleRange = 0.823f;
            spray.directionBase = 0.035f;
            spray.directionRange = 0.031999998f;
            spray.countBase = 15;
            spray.countRange = 8;
            spray.variantBase = 3;
            spray.variantRange = 2;
            spray.lifeBase = 30;
            spray.lifeRange = 25;
            spray.modeBase = 155;
            spray.modeRange = 100;
            spray.chance = 0.0f;
            spray.field3C = 16;
            spray.field3E = 15;
            spray.field40 = 0;
            spray.kind = 2;
            emitter.radius = 750.0f;
            func_15153CCC(&emitter, &spray, &hit, arg1, arg2);
        }
        if (func_1514F6E8(&emitter) != 0) {
            s32 count;
            D8APDescriptor packet;
            void *spawned;

            emitter.radius = 1000.0f;
            count = randomU32() % 6 + 5;
            packet.field1D = 0x3E;
            packet.kind = 0x2203;
            packet.flags = 0x200005;
            packet.field4 = 0;
            packet.fieldC = 0;
            packet.field10 = 0;
            packet.color0[0] = 0;
            packet.color0[1] = 0;
            packet.color0[2] = 0;
            packet.color0[3] = 0xFF;
            packet.color1[0] = 0;
            packet.color1[1] = 0;
            packet.color1[2] = 0;
            packet.color1[3] = 0;
            packet.field1C = 0xFF;
            packet.position = origin;
            packet.base = D_800A5480;
            packet.field22 = 1;
            packet.flags58 = 0xC007;
            packet.field24 = 1.0f;
            packet.duration = randomU32() % 11 + 40;
            packet.field1E = 1;
            packet.field20 = 0xFF;
            packet.field60 = 6;
            packet.field61 = 8;
            packet.field64 = -1;
            packet.field62 = -1;
            packet.field63 = -1;
            packet.field65 = 11;
            packet.field5C = 0;
            packet.field66 = 0xFF;
            packet.field68 = 0;
            packet.size1 = 0.0f;
            packet.size0 = 0.0f;
            packet.field6C = 10000.0f;
            while (count != 0) {
                f32 speed;

                speed = randomUnitFloat() * 0.04f + 0.049999997f;
                func_1514F808((u8 *)&emitter, speed, &packet.velocity.x);
                packet.field54 = randomUnitFloat() * 1.34f + -2.329f;
                spawned = func_15130280(&packet, 1, NULL, 4, arg1, arg2);
                if (spawned != NULL) {
                    *(void **)((u8 *)spawned + 0xA8) = func_151CEAAC(NULL, (s32)spawned, 0, arg1, arg2);
                }
                count--;
            }
        }
    }
}
void func_151D0ED8(void *effect) {
    void **linkedEffect = (void **)((u8 *)effect + 0xA8);

    if (*linkedEffect != 0) {
        effectNodeDestroy((void *)*linkedEffect);
    }
}

void func_151D0F08(void *effect) {
    func_151D0ED8(effect);
    func_1513173C(effect);
}
void func_151D0F34(void *effect) {
    func_151D0ED8(effect);
    func_1513175C(effect);
}

typedef s32 (*Game1FC830PositionCallback)(void *, Vec3f *);
extern Game1FC830PositionCallback D_8008FC30[];

typedef struct Game1FC830ParticlePacket {
    void *object;
    u8 object_type;
    u8 pad5[3];
    s32 spawned;
    Vec3f previousPosition;
    Vec3f currentPosition;
    Vec3f delta;
    f32 speed;
    u8 callbackIndex;
    u8 pad35[3];
    u8 tail_pad[4];
} Game1FC830ParticlePacket;

void func_151D0F60(void *actor, u8 callbackIndex, u8 arg2, s32 arg3) {
    Game1FC830ParticlePacket packet;
    void *result;

    packet.object = actor;
    packet.object_type = *(u8 *)((u8 *)actor + 0x3B);
    packet.spawned = 0;
    if (D_8008FC30[callbackIndex](actor, &packet.currentPosition) == 0) {
        packet.currentPosition = D_800A5480;
    }
    packet.previousPosition = packet.currentPosition;
    packet.delta = D_800A5480;
    packet.speed = 0.0f;
    packet.callbackIndex = callbackIndex;
    result = effectTimedCreate(0x12C, -1, 0x5F, -1, 0, 0x48, 0x38, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x38);
    }
}
s32 func_151D1074(void *actor, Vec3f *position) {
    position->x = *(f32 *)((u8 *)actor + 0x14);
    position->y = *(f32 *)((u8 *)actor + 0x180) + 8.0f;
    position->z = *(f32 *)((u8 *)actor + 0x1C);
    return 1;
}
s32 actorTransformTableOffset(s32 arg0, s32 arg1, u8 arg2);

void func_151D10A4(s32 actor, s32 position) {
    actorTransformTableOffset(actor, position, 0);
}
void func_151D10C4(s32 actor, s32 position) {
    actorTransformTableOffset(actor, position, 1);
}
typedef struct {
    u8 pad_0[0x1D4];
    void *matrix;
} Game1FC830State;

void matrixTransformOffset(f32 *, f32 *, s32);
extern Vec3f D_800AAF9C[];

s32 actorTransformTableOffset(s32 actor, s32 position, u8 index) {
    if (((Game1FC830State *)actor)->matrix == NULL) {
        return 0;
    }
    matrixTransformOffset(&D_800AAF9C[index].x, (f32 *)position, (s32)((Game1FC830State *)actor)->matrix);
    return 1;
}
s32 func_1510F8CC(s32);
void func_151D13E0();
void func_151D1448(u8 *);

void func_151D1138(void *effect) {
    Game1FC830ParticlePacket *packet;
    void *actor;
    u8 failed;
    s32 mode;

    packet = (Game1FC830ParticlePacket *)((u8 *)effect + 0x28);
    actor = packet->object;
    failed = 0;
    if (*(s32 *)actor == 0 || packet->object_type != *((u8 *)actor + 0x3B)) {
        *(s16 *)((u8 *)effect + 0xE) = -1;
        return;
    }
    packet->previousPosition = packet->currentPosition;
    if (D_8008FC30[packet->callbackIndex](actor, &packet->currentPosition) == 0) {
        failed = 1;
        packet->currentPosition = packet->previousPosition;
    }
    packet->delta.x = packet->currentPosition.x - packet->previousPosition.x;
    packet->delta.y = packet->currentPosition.y - packet->previousPosition.y;
    packet->delta.z = packet->currentPosition.z - packet->previousPosition.z;
    packet->speed = vec3Length(&packet->delta);
    mode = func_1510F8CC(*(s32 *)((u8 *)actor + 0x184));
    if (packet->speed > 300.0f || packet->speed <= 0.0f ||
        *(f32 *)((u8 *)actor + 0x28) != 0.0f || *((u8 *)actor + 0xAD) != 0 ||
        mode == 5 || mode == 6 || mode == 9 || mode == 13 || mode == 14) {
        failed = 1;
    }
    if (failed != 0) {
        func_151D13E0(effect);
        return;
    }
    if (packet->spawned == 0) {
        func_151D1448(effect);
    }
}

void func_151D1328(s32 effect, s32 arg1, u8 arg2) {
    effectOwnerLinkMessage(arg1, (s32) arg2, effect + 0x28, effect + 0x2C, effect);
}
void func_151D13E0();

void func_151D1368() {
    func_151D13E0();
}

void func_151D1388(void *effect) {
    func_151D1368(effect);
    effectNodeDestroyWithViewBuffers(effect);
}

void func_151D13B4(void *effect) {
    func_151D1368(effect);
    effectNodeFreeWithViewBuffers(effect);
}
typedef struct Game1FC830ActorState {
    s32 active;
} Game1FC830ActorState;

typedef struct Game1FC830Actor {
    u8 pad0[0x1C];
    s16 timer;
    u16 flags;
    u8 pad20[0x10];
    s8 mode;
    u8 pad31[0x67];
    Game1FC830ActorState *state;
} Game1FC830Actor;

typedef struct Game1FC830ActorLink {
    u8 pad0[8];
    Game1FC830Actor *actor;
} Game1FC830ActorLink;

typedef struct Game1FC830ActorContext {
    u8 pad0[0x28];
    Game1FC830ActorLink link;
} Game1FC830ActorContext;

void func_151D13E0(Game1FC830ActorContext *effect) {
    Game1FC830ActorState *state;
    Game1FC830ActorLink *link;

    link = &effect->link;
    if (link->actor != 0) {
        state = link->actor->state;
        link->actor->mode = 0;
        link->actor->flags &= 0xFFFD;
        link->actor->flags |= 8;
        link->actor->flags |= 1;
        link->actor->timer = 0x28;
        state->active = 0;
        link->actor = 0;
    }
}
extern s32 maxPlayerIndex;
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void func_151D1448(u8 *effect) {
    u8 *link;
    struct {
        Vec3f position;
        s16 type;
        s16 subtype;
        s32 mode;
        u8 flag;
        u8 value;
        u8 pad_16[2];
        s32 reserved;
        u8 *object;
        f32 zero;
        u8 color;
        u8 pad_25[3];
        f32 range;
        f32 width;
        f32 height;
        f32 extent;
        f32 source_value;
    } packet;
    u8 *state;
    u8 *result;

    link = effect + 0x28;
    state = *(u8 **)link;
    packet.object = effect;
    packet.color = 0xFF;
    packet.zero = 0.0f;
    if (state[4] == 0x25) {
        packet.range = 800.0f;
        packet.width = 36.0f;
        packet.height = 50.0f;
        packet.extent = 200.0f;
    } else {
        if (maxPlayerIndex > 0) {
            packet.range = 260.0f;
        } else {
            packet.range = 500.0f;
        }
        packet.width = 40.0f;
        packet.height = 40.0f;
        packet.extent = 180.0f;
    }
    packet.source_value = *(f32 *)(*(u8 **)link + 0x14C);
    packet.value = 0x19;
    packet.position = *(Vec3f *)(link + 0x18);
    packet.type = 0x12C;
    packet.subtype = 0x36;
    packet.mode = 0x13;
    packet.flag = 6;
    packet.reserved = 0;
    result = func_15147A80(&packet, (void *)0x20, 0x28, 0, 0x11, 0x12, 0, 0, 0, effect[0xC], effect[1]);
    if (result != 0) {
        func_10022EC0(*(void **)(result + 0x98), &packet.object, 0x20);
        *(u8 **)(link + 8) = result;
    }
}

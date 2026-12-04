#include "types.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_191C30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15164F0C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);

typedef struct Game191C30Motion {
    Vec3f points[4];
    f32 firstDuration, holdDuration, secondDuration;
} Game191C30Motion;

/* vectors[0..1]: oscillation amplitudes, vectors[2..3]: phase speeds (func_1516489C). */
typedef struct Game191C30Header {
    u8 flags;
    s8 updateCallback;
    s8 scaleCallback;
    u8 pad03;
    s16 duration;
    u8 owner, pad07;
    Vec3f vectors[4];
} Game191C30Header;

typedef struct Game191C30Payload {
    Vec3f firstVelocity[4], secondVelocity[4], points[4];
    f32 firstDuration, holdDuration, secondDuration, elapsed;
} Game191C30Payload;

typedef struct Game191C30Signs {
    u8 x, y, z;
} Game191C30Signs;

typedef struct Game191C30Falloff {
    Vec3f position;
    f32 radius;
    f32 range;
    f32 scale;
} Game191C30Falloff;

typedef struct Game191C30Object {
    u8 pad00[0x10];
    Game191C30Header header;
    Vec3f phases[2];
    Game191C30Signs positive[2];
    u8 pad66[2];
    Game191C30Payload payload;
    Game191C30Falloff falloff;
} Game191C30Object;

void *func_15164780(Game191C30Header *header, s32 extraSize, u8 arg2, s32 row) {
    Game191C30Object *object;
    struct108 *camera;
    struct127 *actor;
    struct126 *player;

    camera = &cameras[header->owner];
    actor = camera->targetActor;
    if (actor != NULL) {
        player = actor->playerData;
        if ((player != NULL) && (player->unk198 != 0)) {
            return NULL;
        }
    }
    object = func_15167A68(0x39, row, extraSize + 0x68, 1, arg2, 1);
    if (object == NULL) {
        return NULL;
    }
    func_10022EC0(&object->header, header, sizeof(Game191C30Header));
    object->positive[0].x = 1;
    object->positive[0].y = 1;
    object->positive[0].z = 1;
    object->positive[1].x = 1;
    object->positive[1].y = 1;
    object->positive[1].z = 1;
    object->phases[0].x = 0.0f;
    object->phases[0].y = 0.0f;
    object->phases[0].z = 0.0f;
    object->phases[1].x = 0.0f;
    object->phases[1].y = 0.0f;
    object->phases[1].z = 0.0f;
    return object;
}
void func_15164888(Game191C30Object *object) {
    object->header.flags |= 2;
}
f32 func_15047D60(f32);
f32 wrapAngle(f32);
extern s32 (*D_8008B390[])(Game191C30Object *);
extern f32 (*D_8008B394[])(Game191C30Object *);
extern f32 frameDelta;
extern s32 frameTicks;
extern f32 cameraOscillationOffsets[][6];

void func_1516489C(Game191C30Object *object) {
    s32 pad;
    u8 done;
    u8 kill;
    f32 scale;
    Game191C30Signs prevA;
    Game191C30Signs prevB;

    done = 0;
    kill = 0;
    if (object->header.flags & 1) {
        object->header.duration -= frameTicks;
        if (object->header.duration < 0) {
            kill = 1;
        }
    }
    if (!kill && object->header.updateCallback != -1 && !D_8008B390[object->header.updateCallback](object)) {
        kill = 1;
    }
    if (kill != 0) {
        func_15164888(object);
    }
    prevA = object->positive[0];
    prevB = object->positive[1];
    scale = 1.0f;
    if (object->header.flags & 4) {
        if (object->header.scaleCallback != -1) {
            scale = D_8008B394[object->header.scaleCallback](object);
        }
    }
    if (object->header.vectors[2].x != 0.0f) {
        object->phases[0].x = wrapAngle(object->header.vectors[2].x * frameDelta + object->phases[0].x);
        object->positive[0].x = object->phases[0].x < 3.1415927f;
        if ((object->header.flags & 2) && (prevA.x != object->positive[0].x)) {
            object->header.vectors[2].x = 0.0f;
            object->phases[0].x = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][0] += func_15047D60(object->phases[0].x) * object->header.vectors[0].x * scale;
    }
    if (object->header.vectors[2].y != 0.0f) {
        object->phases[0].y = wrapAngle(object->header.vectors[2].y * frameDelta + object->phases[0].y);
        object->positive[0].y = object->phases[0].y < 3.1415927f;
        if ((object->header.flags & 2) && (prevA.y != object->positive[0].y)) {
            object->header.vectors[2].y = 0.0f;
            object->phases[0].y = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][1] += func_15047D60(object->phases[0].y) * object->header.vectors[0].y * scale;
    }
    if (object->header.vectors[2].z != 0.0f) {
        object->phases[0].z = wrapAngle(object->header.vectors[2].z * frameDelta + object->phases[0].z);
        object->positive[0].z = object->phases[0].z < 3.1415927f;
        if ((object->header.flags & 2) && (prevA.z != object->positive[0].z)) {
            object->header.vectors[2].z = 0.0f;
            object->phases[0].z = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][2] += func_15047D60(object->phases[0].z) * object->header.vectors[0].z * scale;
    }
    if (object->header.vectors[3].x != 0.0f) {
        object->phases[1].x = wrapAngle(object->header.vectors[3].x * frameDelta + object->phases[1].x);
        object->positive[1].x = object->phases[1].x < 3.1415927f;
        if ((object->header.flags & 2) && (prevB.x != object->positive[1].x)) {
            object->header.vectors[3].x = 0.0f;
            object->phases[1].x = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][3] += func_15047D60(object->phases[1].x) * object->header.vectors[1].x * scale;
    }
    if (object->header.vectors[3].y != 0.0f) {
        object->phases[1].y = wrapAngle(object->header.vectors[3].y * frameDelta + object->phases[1].y);
        object->positive[1].y = object->phases[1].y < 3.1415927f;
        if ((object->header.flags & 2) && (prevB.y != object->positive[1].y)) {
            object->header.vectors[3].y = 0.0f;
            object->phases[1].y = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][4] += func_15047D60(object->phases[1].y) * object->header.vectors[1].y * scale;
    }
    if (object->header.vectors[3].z != 0.0f) {
        object->phases[1].z = wrapAngle(object->header.vectors[3].z * frameDelta + object->phases[1].z);
        object->positive[1].z = object->phases[1].z < 3.1415927f;
        if ((object->header.flags & 2) && (prevB.z != object->positive[1].z)) {
            object->header.vectors[3].z = 0.0f;
            object->phases[1].z = 0.0f;
        }
        cameraOscillationOffsets[object->header.owner][5] += func_15047D60(object->phases[1].z) * object->header.vectors[1].z * scale;
    }
    if (object->header.vectors[2].x == 0.0f && object->header.vectors[2].y == 0.0f && object->header.vectors[2].z == 0.0f &&
        object->header.vectors[3].x == 0.0f && object->header.vectors[3].y == 0.0f && object->header.vectors[3].z == 0.0f) {
        done = 1;
    }
    if (done != 0) {
        effectNodeDestroy(object);
    }
}
void func_100226F0(void *, s32);

void func_15164EE4(void) {
    func_100226F0(cameraOscillationOffsets, 0x60);
}
void *func_15165628(Game191C30Motion *motion, u8 owner, s8 scaleCallback, s32 extraSize, u8 arg4, s32 row);

void *func_15164F0C(u8 kind, u8 owner, Game191C30Falloff *falloff, u8 arg3, s32 row) {
    switch (kind) {
    case 7: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 12.0f;
        motion.points[0].z = 9.0f;
        motion.points[1].x = 0.5f;
        motion.points[1].y = 0.19999999f;
        motion.points[1].z = 0.29999998f;
        motion.points[2].x = 1.156f;
        motion.points[2].y = 0.96400005f;
        motion.points[2].z = 0.45800003f;
        motion.points[3].x = 2.2786f;
        motion.points[3].y = 1.9194f;
        motion.points[3].z = 1.525f;
        motion.firstDuration = 4.0f;
        motion.holdDuration = 10.0f;
        motion.secondDuration = 16.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 0: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 4.0f;
        motion.points[0].z = 7.0f;
        motion.points[1].x = 0.78059995f;
        motion.points[1].y = 0.28689998f;
        motion.points[1].z = 0.88879997f;
        motion.points[2].x = 0.666f;
        motion.points[2].y = 1.194f;
        motion.points[2].z = 1.01f;
        motion.points[3].x = 0.4353f;
        motion.points[3].y = 0.58669996f;
        motion.points[3].z = 0.7097f;
        motion.firstDuration = 6.0f;
        motion.holdDuration = 17.0f;
        motion.secondDuration = 48.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 1: {
        Game191C30Motion motion;

        motion.points[0].x = 20.0f;
        motion.points[0].y = 19.0f;
        motion.points[0].z = 53.0f;
        motion.points[1].x = 0.0f;
        motion.points[1].y = 0.0f;
        motion.points[1].z = 1.4778f;
        motion.points[2].x = 0.60200006f;
        motion.points[2].y = 1.021f;
        motion.points[2].z = 1.1910001f;
        motion.points[3].x = 0.0f;
        motion.points[3].y = 0.0f;
        motion.points[3].z = 2.905f;
        motion.firstDuration = 3.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 30.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 2: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 7.0f;
        motion.points[0].z = 6.0f;
        motion.points[1].x = 1.0029f;
        motion.points[1].y = 0.49769998f;
        motion.points[1].z = 1.4305999f;
        motion.points[2].x = 0.65400004f;
        motion.points[2].y = 1.062f;
        motion.points[2].z = 0.321f;
        motion.points[3].x = 0.5169f;
        motion.points[3].y = 0.77279997f;
        motion.points[3].z = 0.17559999f;
        motion.firstDuration = 2.0f;
        motion.holdDuration = 27.0f;
        motion.secondDuration = 15.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 3: {
        Game191C30Motion motion;

        motion.points[0].x = 7.0f;
        motion.points[0].y = 11.0f;
        motion.points[0].z = 5.0f;
        motion.points[1].x = 0.4321f;
        motion.points[1].y = 0.6329f;
        motion.points[1].z = 0.8082f;
        motion.points[2].x = 0.27600002f;
        motion.points[2].y = 0.53900003f;
        motion.points[2].z = 0.439f;
        motion.points[3].x = 1.6726999f;
        motion.points[3].y = 0.49469998f;
        motion.points[3].z = 0.98939997f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 15.0f;
        motion.secondDuration = 12.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 4: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 17.0f;
        motion.points[0].z = 4.0f;
        motion.points[1].x = 0.7614f;
        motion.points[1].y = 1.5706999f;
        motion.points[1].z = 1.2667999f;
        motion.points[2].x = 0.587f;
        motion.points[2].y = 0.906f;
        motion.points[2].z = 0.40300003f;
        motion.points[3].x = 1.1592f;
        motion.points[3].y = 0.69729996f;
        motion.points[3].z = 1.3464f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 3.0f;
        motion.secondDuration = 45.0f;
        return func_15165628(&motion, owner, 0, 0, arg3, row);
    }
    case 5: {
        Game191C30Motion motion;
        Game191C30Object *object;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        object = func_15165628(&motion, owner, 1, sizeof(Game191C30Falloff), arg3, row);
        if (object != NULL) {
            func_10022EC0(&object->falloff, falloff, sizeof(Game191C30Falloff));
        }
        return object;
    }
    case 6: {
        Game191C30Motion motion;
        Game191C30Object *object;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        object = func_15165628(&motion, owner, 1, sizeof(Game191C30Falloff), arg3, row);
        if (object != NULL) {
            func_10022EC0(&object->falloff, falloff, sizeof(Game191C30Falloff));
        }
        return object;
    }
    }
}

void *func_15165628(Game191C30Motion *motion, u8 owner, s8 scaleCallback, s32 extraSize, u8 arg4, s32 row) {
    Game191C30Header header;
    Game191C30Payload payload;
    f32 firstInverse;
    f32 secondInverse;
    Game191C30Object *result;

    if (!motion->firstDuration || !motion->secondDuration) {
        return NULL;
    }
    firstInverse = 1.0f / motion->firstDuration;
    secondInverse = 1.0f / motion->secondDuration;
    header.flags = 4;
    header.updateCallback = 0;
    header.duration = 300;
    header.owner = owner;
    header.scaleCallback = scaleCallback;
    header.vectors[0].x = 0.0f;
    header.vectors[0].y = 0.0f;
    header.vectors[0].z = 0.0f;
    header.vectors[1].x = 0.0f;
    header.vectors[1].y = 0.0f;
    header.vectors[1].z = 0.0f;
    header.vectors[2].x = 0.0f;
    header.vectors[2].y = 0.0f;
    header.vectors[2].z = 0.0f;
    header.vectors[3].x = 0.0f;
    header.vectors[3].y = 0.0f;
    header.vectors[3].z = 0.0f;
    payload.firstVelocity[0].x = motion->points[0].x * firstInverse;
    payload.firstVelocity[0].y = motion->points[0].y * firstInverse;
    payload.firstVelocity[0].z = motion->points[0].z * firstInverse;
    payload.firstVelocity[1].x = motion->points[1].x * firstInverse;
    payload.firstVelocity[1].y = motion->points[1].y * firstInverse;
    payload.firstVelocity[1].z = motion->points[1].z * firstInverse;
    payload.firstVelocity[2].x = motion->points[2].x * firstInverse;
    payload.firstVelocity[2].y = motion->points[2].y * firstInverse;
    payload.firstVelocity[2].z = motion->points[2].z * firstInverse;
    payload.firstVelocity[3].x = motion->points[3].x * firstInverse;
    payload.firstVelocity[3].y = motion->points[3].y * firstInverse;
    payload.firstVelocity[3].z = motion->points[3].z * firstInverse;
    payload.secondVelocity[1].x = motion->points[0].x * secondInverse;
    payload.secondVelocity[1].y = motion->points[0].y * secondInverse;
    payload.secondVelocity[1].z = motion->points[0].z * secondInverse;
    payload.secondVelocity[0].x = motion->points[1].x * secondInverse;
    payload.secondVelocity[0].y = motion->points[1].y * secondInverse;
    payload.secondVelocity[0].z = motion->points[1].z * secondInverse;
    payload.secondVelocity[3].x = motion->points[2].x * secondInverse;
    payload.secondVelocity[3].y = motion->points[2].y * secondInverse;
    payload.secondVelocity[3].z = motion->points[2].z * secondInverse;
    payload.secondVelocity[2].x = motion->points[3].x * secondInverse;
    payload.secondVelocity[2].y = motion->points[3].y * secondInverse;
    payload.secondVelocity[2].z = motion->points[3].z * secondInverse;
    payload.points[0] = motion->points[0];
    payload.points[1] = motion->points[1];
    payload.points[2] = motion->points[2];
    payload.points[3] = motion->points[3];
    payload.firstDuration = motion->firstDuration;
    payload.holdDuration = motion->holdDuration;
    payload.secondDuration = motion->secondDuration;
    payload.elapsed = 0.0f;
    result = func_15164780(&header, extraSize + sizeof(Game191C30Payload), arg4, row);
    if (result != NULL) {
        func_10022EC0(&result->payload, &payload, sizeof(Game191C30Payload));
    }
    return result;
}

s32 func_151658DC(Game191C30Object *object) {
    s32 result = 1;
    Game191C30Payload *p = &object->payload;

    p->elapsed += frameDelta;
    if (p->elapsed < p->firstDuration) {
        object->header.vectors[0].x = p->firstVelocity[0].x * p->elapsed;
        object->header.vectors[0].y = p->firstVelocity[0].y * p->elapsed;
        object->header.vectors[0].z = p->firstVelocity[0].z * p->elapsed;
        object->header.vectors[1].x = p->firstVelocity[1].x * p->elapsed;
        object->header.vectors[1].y = p->firstVelocity[1].y * p->elapsed;
        object->header.vectors[1].z = p->firstVelocity[1].z * p->elapsed;
        object->header.vectors[2].x = p->firstVelocity[2].x * p->elapsed;
        object->header.vectors[2].y = p->firstVelocity[2].y * p->elapsed;
        object->header.vectors[2].z = p->firstVelocity[2].z * p->elapsed;
        object->header.vectors[3].x = p->firstVelocity[3].x * p->elapsed;
        object->header.vectors[3].y = p->firstVelocity[3].y * p->elapsed;
        object->header.vectors[3].z = p->firstVelocity[3].z * p->elapsed;
    } else if (p->elapsed < p->firstDuration + p->holdDuration) {
        object->header.vectors[0] = p->points[0];
        object->header.vectors[1] = p->points[1];
        object->header.vectors[2] = p->points[2];
        object->header.vectors[3] = p->points[3];
    } else if (p->elapsed < p->firstDuration + p->holdDuration + p->secondDuration) {
        f32 t = p->elapsed - (p->firstDuration + p->holdDuration);
        object->header.vectors[0].x = p->points[0].x - p->secondVelocity[1].x * t;
        object->header.vectors[0].y = p->points[0].y - p->secondVelocity[1].y * t;
        object->header.vectors[0].z = p->points[0].z - p->secondVelocity[1].z * t;
        object->header.vectors[1].x = p->points[1].x - p->secondVelocity[0].x * t;
        object->header.vectors[1].y = p->points[1].y - p->secondVelocity[0].y * t;
        object->header.vectors[1].z = p->points[1].z - p->secondVelocity[0].z * t;
        object->header.vectors[2].x = p->points[2].x - p->secondVelocity[3].x * t;
        object->header.vectors[2].y = p->points[2].y - p->secondVelocity[3].y * t;
        object->header.vectors[2].z = p->points[2].z - p->secondVelocity[3].z * t;
        object->header.vectors[3].x = p->points[3].x - p->secondVelocity[2].x * t;
        object->header.vectors[3].y = p->points[3].y - p->secondVelocity[2].y * t;
        object->header.vectors[3].z = p->points[3].z - p->secondVelocity[2].z * t;
    } else {
        result = 0;
    }
    return result;
}
f32 func_15165BB0(Game191C30Object *, Vec3f *, f32, f32, f32);

f32 func_15165B80(Game191C30Object *object) {
    return func_15165BB0(object, &object->falloff.position, object->falloff.radius, object->falloff.range, object->falloff.scale);
}
s32 cameraGetPosition(s32);

f32 func_15165BB0(Game191C30Object *object, Vec3f *position, f32 radius, f32 range, f32 scale) {
    f32 length;
    Vec3f delta;
    f32 result;
    Vec3f *camera;

    camera = (Vec3f *)cameraGetPosition(object->header.owner);
    delta.x = position->x - camera->x;
    delta.y = position->y - camera->y;
    delta.z = position->z - camera->z;
    length = vec3Length(&delta);
    if (length < radius) {
        result = 1.0f;
    } else if ((radius + range) < length) {
        result = 0.0f;
    } else {
        result = 1.0f - ((length - radius) * scale);
    }
    return result;
}

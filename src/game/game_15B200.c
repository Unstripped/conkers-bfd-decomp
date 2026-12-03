#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15B200.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512DD50
 * - cameraUpdateSpringTarget
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_150AD930(f32 *);         /* extern */

typedef struct D8BCCameraSetup {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 vertical;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ s16 z;
    /* 0x16 */ s16 distance;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 mode;
    /* 0x20 */ u32 speed;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
} D8BCCameraSetup;

typedef struct D8BCCamera {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ Vec3f origin;
    /* 0x10 */ Vec3f direction;
    /* 0x1C */ f32 inverse;
    /* 0x20 */ f32 speed;
    /* 0x24 */ f32 vertical;
    /* 0x28 */ f32 acceleration;
    /* 0x2C */ f32 maximum;
} D8BCCamera;

void func_1512DD50(u8 *arg0) {
    D8BCCamera *camera;
    f32 z;
    f32 x;
    f32 y;
    f32 tmp;
    f32 a;
    f32 b;
    Vec3f vector;
    f32 d;
    D8BCCameraSetup *setup;

    camera = (D8BCCamera *)(arg0 + 0x870);
    setup = (D8BCCameraSetup *)(arg0 + 0x6FC);
    x = setup->x;
    y = setup->y;
    z = setup->z;
    tmp = setup->distance;
    a = setup->unk24 * tmp;
    b = setup->unk28 * tmp;
    tmp = a;
    a = setup->unk2C * a;
    d = -tmp * setup->unk30;
    camera->origin.x = x - a;
    camera->origin.y = y - b;
    camera->origin.z = z - d;
    vector.x = 2.0f * a;
    vector.y = 2.0f * b;
    vector.z = 2.0f * d;
    tmp = 1.0f / func_150AD930(&vector.x);
    camera->inverse = tmp;
    camera->direction.x = tmp * vector.x;
    camera->direction.y = tmp * vector.y;
    camera->direction.z = tmp * vector.z;
    camera->speed = setup->speed;
    camera->vertical = setup->vertical;
    camera->mode = setup->mode;
    camera->acceleration = 0.0f;
    camera->maximum = 0.0f;
}

typedef struct Game15B200Camera {
    u8 mode;
    u8 unknown1[3];
    Vec3f origin;
    Vec3f direction;
    f32 inverse;
    f32 speed;
    f32 vertical;
    f32 acceleration;
    f32 maximum;
    f32 accelerationVelocity;
    f32 maximumVelocity;
    Vec3f target;
} Game15B200Camera;

typedef struct Game15B200Actor {
    u8 unknown0[0x23C];
    u8 immediate;
    u8 unknown23D[0x7F];
    Vec3f anchor;
    u8 unknown2C8[0x30];
    Vec3f position;
    u8 unknown304[0xBC];
    Vec3f velocity;
    u8 unknown3CC[0x3E8];
    f32 timestep;
    u8 unknown7B8[0xB8];
    Game15B200Camera camera;
} Game15B200Actor;

f32 sqrtf(f32);
__pragma(1, sqrtf);
void springApproach(f32 *, f32, f32 *, f32, f32, f32);
extern f32 D_800A3710;
extern f32 D_800A3714;

void cameraUpdateSpringTarget(Game15B200Actor *actor) {
    Game15B200Camera *camera;
    s32 mode;
    Vec3f offset;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 distance;
    f32 speed;
    s32 pad[3];
    f32 dz;

    camera = &actor->camera;
    x = camera->origin.x;
    dx = x - actor->anchor.x;
    y = camera->origin.y;
    dy = y - actor->anchor.y;
    z = camera->origin.z;
    dz = z - actor->anchor.z;
    distance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    camera->target.x = x;
    camera->target.x += camera->direction.x * distance;
    camera->target.y = y;
    camera->target.y += camera->direction.y * distance;
    camera->target.z = z;
    camera->target.z += camera->direction.z * distance;
    offset.y = camera->vertical;
    mode = camera->mode;
    switch (mode) {
        case 0:
            offset.x = camera->speed * camera->direction.z;
            offset.z = camera->speed * -camera->direction.x;
            break;
        case 1:
            offset.x = camera->speed * -camera->direction.z;
            offset.z = camera->speed * camera->direction.x;
            break;
        case 2:
            offset.x = camera->speed * camera->direction.x;
            offset.z = camera->speed * camera->direction.z;
            break;
        case 3:
            offset.x = camera->speed * -camera->direction.x;
            offset.z = camera->speed * -camera->direction.z;
            break;
    }
    camera->target.x += offset.x;
    camera->target.y += offset.y;
    camera->target.z += offset.z;
    if (actor->immediate != 0) {
        actor->position.x = camera->target.x;
        actor->position.y = camera->target.y;
        actor->position.z = camera->target.z;
        camera->acceleration = 40.0f;
        camera->maximum = 40.0f;
        return;
    }
    springApproach(&camera->acceleration, 10.0f, &camera->accelerationVelocity, 0.6f, D_800A3710, actor->timestep);
    springApproach(&camera->maximum, 10.0f, &camera->maximumVelocity, 0.6f, D_800A3714, actor->timestep);
    springApproach(&actor->position.x, camera->target.x, &actor->velocity.x, camera->acceleration, camera->maximum, actor->timestep);
    springApproach(&actor->position.y, camera->target.y, &actor->velocity.y, camera->acceleration, camera->maximum, actor->timestep);
    springApproach(&actor->position.z, camera->target.z, &actor->velocity.z, camera->acceleration, camera->maximum, actor->timestep);
}

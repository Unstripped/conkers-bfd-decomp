#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_142560.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_151150B0(s32 unused) {

}
extern s32 frameTicks;

typedef struct Game142560Rotation {
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    u8 pad0C[0x30];
    s32 packedSpeed;
    u8 pad40[0x20];
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
} Game142560Rotation;

void func_151150BC(Game142560Rotation *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->deltaZ = ((object->packedSpeed >> 16) * frameTicks) * 0.00390625f;
    object->angleZ = object->angleZ + object->deltaZ;
    angle = object->angleZ;
    if (angle < 0.0f) {
        object->angleZ = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleZ = angle - fullTurn;
    }
}

void func_1511515C(Game142560Rotation *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->deltaY = ((object->packedSpeed >> 16) * frameTicks) * 0.00390625f;
    object->angleY = object->angleY + object->deltaY;
    angle = object->angleY;
    if (angle < 0.0f) {
        object->angleY = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleY = angle - fullTurn;
    }
}

void func_151151FC(Game142560Rotation *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->deltaX = ((object->packedSpeed >> 16) * frameTicks) * 0.00390625f;
    object->angleX = object->angleX + object->deltaX;
    angle = object->angleX;
    if (angle < 0.0f) {
        object->angleX = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleX = angle - fullTurn;
    }
}

void func_1511529C(s32 unused) {

}
extern f32 D_800A2F8C;

typedef struct Game142560Actor {
    u8 pad00[0x12];
    s16 y;
    u8 pad14[0x28];
    s32 sinkParams;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x2C];
    s32 homeY;
} Game142560Actor;

void func_151152A8(Game142560Actor *object) {
    if (object->homeY == 0) {
        object->homeY = object->y;
    }
    if (object->flags & 4) {
        if (object->homeY - object->y < (s16)object->sinkParams) {
            object->y -= (s16)(object->sinkParams >> 16) * frameTicks;
        }
    } else {
        object->y += (object->homeY - object->y) * D_800A2F8C * frameTicks;
    }
}
f32 func_15047D60(f32);
extern f32 D_800A2F90;
extern f32 D_800A2F94;
extern u8 actors[];

typedef struct Game142560Motion {
    f32 angle_x;
    u8 pad04[4];
    f32 angle_z;
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0x26];
    s32 packed;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x2C];
    s32 saved_y;
    s32 timer;
    s32 returning;
} Game142560Motion;

void func_15115368(Game142560Motion *actor) {
    s32 start;
    s32 delay;
    f32 elapsed;
    f32 dx;
    struct127 *player;
    s32 pad[2];
    s32 end;
    f32 phase;

    delay = (s8)(actor->packed >> 8);
    start = actor->packed >> 24;
    if (actor->flags & 4) {
        actor->timer += frameTicks;
    }
    end = start + delay;
    if (actor->timer <= start) {
        if (!(actor->flags & 4) && actor->timer != 0) {
            actor->timer = start;
        }
    } else if (actor->timer <= end) {
        if (!(actor->flags & 4)) {
            actor->timer = end;
        }
    } else {
        if (!(actor->flags & 4)) {
            actor->timer += frameTicks;
        }
        elapsed = actor->timer - start - delay;
        if (actor->returning == 0) {
            phase = elapsed * D_800A2F90;
            dx = func_15047D60(phase * 2);
            actor->angle_x = -3.0f * dx;
            dx = func_15047D60(phase * 3.0f);
            actor->angle_z = 2 * dx;
            if (elapsed > 10.0f) {
                s32 packed;

                if (actor->saved_y == 0) {
                    actor->saved_y = actor->y;
                }
                packed = actor->packed;
                actor->y -= (s8)(packed >> 16) * frameTicks;
                if ((packed & 0xFF) * 16 < actor->saved_y - actor->y) {
                    actor->flags &= 0xFF9E;
                    actor->flags |= 0x20;
                    actor->returning = 1;
                }
            }
        } else {
            f32 dz;

            player = (struct127 *)actors;
            dx = player->x_position - actor->x;
            dz = player->z_position - actor->z;
            dx *= dx;
            dz *= dz;
            {
                f32 dist;

                dist = dx + dz;
                if (D_800A2F94 < dist) {
                    actor->flags &= 0xFF9E;
                    actor->flags |= 1;
                    actor->y = actor->saved_y;
                    actor->saved_y = 0;
                    actor->returning = 0;
                    actor->timer = 0;
                }
            }
        }
    }
}

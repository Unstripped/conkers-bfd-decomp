#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1BBFC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game1BBFC0Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game1BBFC0Vertex;

typedef struct Game1BBFC0Motion {
    u8 unknown0[0x30];
    Vec3f velocity;
    f32 gravity;
    f32 drag;
    u8 unknown44[8];
    f32 blend;
} Game1BBFC0Motion;

typedef struct Game1BBFC0Beam {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
    u8 unknown104[0xC];
    Game1BBFC0Motion motion;
} Game1BBFC0Beam;

typedef struct Game1BBFC0Camera {
    u8 unknown0[0x2F8];
    Vec3f position;
    u8 unknown304[0x69C];
} Game1BBFC0Camera;

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern Game1BBFC0Camera *cameras;

void *func_1518EB10(Game1BBFC0Beam *beam, s16 cameraIndex) {
    Game1BBFC0Vertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

    doubleBufferAcquire(beam->buffers, cameraIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(beam->buffers[cameraIndex], beam->vertexTemplate, 0x40);
            func_10022EC0(beam->buffers[cameraIndex] + 0x40, beam->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    progress = beam->progress;
    dx = beam->end.x - beam->start.x;
    dy = beam->end.y - beam->start.y;
    dz = beam->end.z - beam->start.z;
    tip.x = beam->start.x + dx * progress;
    tip.y = beam->start.y + dy * progress;
    tip.z = beam->start.z + dz * progress;
    eye = &cameras[cameraIndex].position;
    dx = tip.x - beam->start.x;
    dy = tip.y - beam->start.y;
    dz = tip.z - beam->start.z;
    vx = beam->start.x - eye->x;
    vy = beam->start.y - eye->y;
    vz = beam->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = beam->start.x + nx;
    vertices->y = beam->start.y + ny;
    vertices->z = beam->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = beam->start.x - nx;
    vertices->y = beam->start.y - ny;
    vertices->z = beam->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}
extern f32 frameDelta;

s32 func_1518EF54(Game1BBFC0Beam *arg0) {
    Game1BBFC0Motion *motion = &arg0->motion;
    f32 dx;
    f32 dy;
    f32 dz;

    motion->velocity.x *= motion->drag;
    motion->velocity.y += motion->gravity * frameDelta;
    motion->velocity.z *= motion->drag;
    dx = motion->velocity.x * frameDelta;
    dy = motion->velocity.y * frameDelta;
    dz = motion->velocity.z * frameDelta;
    arg0->start.x += dx;
    arg0->start.y += dy;
    arg0->start.z += dz;
    arg0->end.x += dx;
    arg0->end.y += dy;
    arg0->end.z += dz;
    arg0->end.x = arg0->start.x + (arg0->end.x - arg0->start.x) * motion->blend;
    arg0->end.y = arg0->start.y + (arg0->end.y - arg0->start.y) * motion->blend;
    arg0->end.z = arg0->start.z + (arg0->end.z - arg0->start.z) * motion->blend;
    return 1;
}


s32 func_1518F058(void *arg0) {
    u8 *base = arg0;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_fv0;

    temp_fv0 = *(f32 *)(base + 0x150);
    *(f32 *)(base + 0x140) = (f32) (*(f32 *)(base + 0x140) * temp_fv0);
    *(f32 *)(base + 0x144) = (f32) ((*(f32 *)(base + 0x14C) * frameDelta) + *(f32 *)(base + 0x144));
    *(f32 *)(base + 0x148) = (f32) (*(f32 *)(base + 0x148) * temp_fv0);
    temp_fa0 = *(f32 *)(base + 0x140) * frameDelta;
    temp_fa1 = *(f32 *)(base + 0x144) * frameDelta;
    temp_ft4 = *(f32 *)(base + 0x148) * frameDelta;
    *(f32 *)(base + 0x34) = (f32) (*(f32 *)(base + 0x34) + temp_fa0);
    *(f32 *)(base + 0x38) = (f32) (*(f32 *)(base + 0x38) + temp_fa1);
    *(f32 *)(base + 0x3C) = (f32) (*(f32 *)(base + 0x3C) + temp_ft4);
    *(f32 *)(base + 0x40) = (f32) (*(f32 *)(base + 0x40) + temp_fa0);
    *(f32 *)(base + 0x44) = (f32) (*(f32 *)(base + 0x44) + temp_fa1);
    *(f32 *)(base + 0x48) = (f32) (*(f32 *)(base + 0x48) + temp_ft4);
    return 1;
}
s32 func_1518F108(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x30);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x154);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x2C);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (temp_fv0 - (temp_fv0 * temp_fv1));
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (temp_fa0 - (temp_fa0 * temp_fv1));
    if (*(s16 *)((u8 *)arg0 + 0x1C) < *(s16 *)((u8 *)arg0 + 0x158)) {
        *(s8 *)((u8 *)arg0 + 0x5C) = (s8) (*(s16 *)((u8 *)arg0 + 0x15A) * *(s16 *)((u8 *)arg0 + 0x1C));
    }
    return 1;
}
s32 func_1518F15C(void *arg0) {
    f32 temp_fv0;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x30);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (temp_fv0 - *(f32 *)((u8 *)arg0 + 0x154) * *(f32 *)((u8 *)arg0 + 0x30));
    if (*(s16 *)(0x1C + (u8 *)arg0) < *(s16 *)((u8 *)arg0 + (short) 0x158)) {
        *(s8 *)(0x5C + (u8 *)arg0) = (s8) (*(s16 *)((u8 *)arg0 + 0x15A) * *(s16 *)(0x1C + (u8 *)arg0));
    }
    return 1;
}

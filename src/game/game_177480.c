#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_177480.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1514A594
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];

typedef struct Game177480Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game177480Vertex;

typedef struct Game177480Owner {
    u8 pad0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 pad40[0x80];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game177480Owner;

void *func_15149FD0(Game177480Owner *arg0, s16 arg1) {
    Game177480Vertex *vertices;
    void *result;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    doubleBufferAcquire(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->templateData, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->templateData, 0x40);
        }
    } else {
        return 0;
    }
    offsetZ = cameraAngleSine[arg1] * arg0->scale;
    offsetX = cameraAngleCosine[arg1] * arg0->scale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(arg0->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)arg0->y;
    vertices[0].z = vertices[3].z = (s32)(arg0->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(arg0->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(arg0->y + arg0->height);
    vertices[1].z = vertices[2].z = (s32)(arg0->z + offsetZ);
    return result;
}
f32 randomUnitFloat();                                /* extern */
extern f32 D_800A5794;
extern f32 D_800A5798;
extern f32 D_800A579C;
extern s32 frameTicks;

typedef struct Game177480Interpolation {
    f32 high0, low0, target0;
    f32 split1, low1, high1, target1;
    s16 timer0, timer1;
    u8 pad20[0x18];
    f32 high2, low2, target2;
    s16 timer2;
} Game177480Interpolation;

typedef struct Game177480InterpolationOwner {
    u8 pad0[0x24];
    s32 integer;
    u8 pad28[4];
    f32 scale, height;
    u8 pad34[0xDC];
    Game177480Interpolation state;
} Game177480InterpolationOwner;

s32 func_1514A19C(Game177480InterpolationOwner *arg0) {
    Game177480Interpolation *state = &arg0->state;

    state->timer1 -= frameTicks;
    if (state->timer1 < 0) {
        state->timer1 = randomU32() % 6U;
        if (randomU32() & 3) {
            state->target1 = randomUnitFloat() * (state->split1 - state->low1) + state->low1;
        } else {
            state->target1 = randomUnitFloat() * (state->high1 - state->split1) + state->split1;
        }
    }
    arg0->height += (state->target1 - arg0->height) * D_800A5794;
    state->timer0 -= frameTicks;
    if (state->timer0 < 0) {
        state->timer0 = randomU32() % 17U;
        state->target0 = randomUnitFloat() * (state->high0 - state->low0) + state->low0;
    }
    arg0->scale += (state->target0 - arg0->scale) * D_800A5798;
    state->timer2 -= frameTicks;
    if (state->timer2 < 0) {
        state->timer2 = randomU32() % 15U;
        state->target2 = randomUnitFloat() * (state->high2 - state->low2) + state->low2;
    }
    arg0->integer += (s32)((state->target2 - arg0->integer) * D_800A579C);
    return 1;
}

extern f32 D_800A57A0;
extern f32 D_800A57A4;
extern f32 D_800A57A8;
extern f32 D_800A57AC;

s32 func_1514A380(void *arg0) {
    u8 *ext;
    s32 ok;

    ok = 1;
    ext = (u8 *)arg0 + 0x110;
    if (!(*(u8 *)((u8 *)arg0 + 0x74) & 2)) {
        *(f32 *)((u8 *)arg0 + 0x2C) += (*(f32 *)(ext + 8) - *(f32 *)((u8 *)arg0 + 0x2C)) * D_800A57A0;
        if ((*(f32 *)(ext + 8) * D_800A57A4) < *(f32 *)((u8 *)arg0 + 0x2C)) {
            *(u8 *)((u8 *)arg0 + 0x74) |= 2;
        } else {
            ok = 0;
        }
    }
    if (!(*(u8 *)((u8 *)arg0 + 0x74) & 8)) {
        *(f32 *)((u8 *)arg0 + 0x30) += (*(f32 *)(ext + 0x18) - *(f32 *)((u8 *)arg0 + 0x30)) * D_800A57A8;
        if ((*(f32 *)(ext + 0x18) * D_800A57AC) < *(f32 *)((u8 *)arg0 + 0x30)) {
            *(u8 *)((u8 *)arg0 + 0x74) |= 8;
        } else {
            ok = 0;
        }
    }
    if (ok) {
        effectGeneratedQuadSetCallbacks(arg0, *(u8 *)((u8 *)arg0 + 0x70), 4, *(u8 *)((u8 *)arg0 + 0x72), *(u8 *)((u8 *)arg0 + 0x73));
    }
    return 1;
}
s32 func_1514A498(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x30);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x144);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x2C);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (temp_fv0 - (temp_fv0 * temp_fv1));
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (temp_fa0 - (temp_fa0 * temp_fv1));
    if (*(s16 *)((u8 *)arg0 + 0x1C) < *(s16 *)((u8 *)arg0 + 0x156)) {
        *(s8 *)((u8 *)arg0 + 0x5C) = (s8) (*(s16 *)((u8 *)arg0 + 0x158) * *(s16 *)((u8 *)arg0 + 0x1C));
    }
    return 1;
}
extern f32 frameDelta;

typedef struct {
    f32 x, y, z;
} Vec3_1514A4EC;

typedef struct {
    u8 pad0[0x34];
    Vec3_1514A4EC pos;
    Vec3_1514A4EC prevPos;
    u8 pad4C[0x130 - 0x4C];
    f32 vel[3];
    f32 accel;
    f32 damping;
} Body_1514A4EC;

s32 func_1514A4EC(void *arg0) {
    Body_1514A4EC *body = arg0;
    f32 damping = body->damping;

    body->prevPos = body->pos;
    body->vel[0] *= damping;
    body->vel[1] += body->accel * frameDelta;
    body->vel[2] *= damping;
    body->pos.x += body->vel[0] * frameDelta;
    body->pos.y += body->vel[1] * frameDelta;
    body->pos.z += body->vel[2] * frameDelta;
    return 1;
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_1514A594 CURRENT (30) */
s32 func_1514A594(void *arg0) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    f32 temp_ft4;
    volatile f32 sp4;
    f32 temp_fv0;
    f32 currentX;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x140);
    *(f32 *)((u8 *)arg0 + 0x130) = (f32) (*(f32 *)((u8 *)arg0 + 0x130) * temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x134) = (f32) ((*(f32 *)((u8 *)arg0 + 0x13C) * frameDelta) + *(f32 *)((u8 *)arg0 + 0x134));
    *(f32 *)((u8 *)arg0 + 0x138) = (f32) (*(f32 *)((u8 *)arg0 + 0x138) * temp_fv0);
    temp_fv1 = frameDelta;
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x130) * temp_fv1;
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x134) * temp_fv1;
    temp_ft4 = *(f32 *)((u8 *)arg0 + 0x138) * temp_fv1;
    *(f32 *)((u8 *)arg0 + 0x34) = (f32) (*(f32 *)((u8 *)arg0 + 0x34) + temp_fa0);
    *(f32 *)((u8 *)arg0 + 0x38) = (f32) (*(f32 *)((u8 *)arg0 + 0x38) + temp_fa1);
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) (*(f32 *)((u8 *)arg0 + 0x3C) + temp_ft4);
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) (*(f32 *)((u8 *)arg0 + 0x40) + temp_fa0);
    currentX = *(f32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) + temp_fa1);
    *(f32 *)((u8 *)arg0 + 0x48) = (f32) (*(f32 *)((u8 *)arg0 + 0x48) + temp_ft4);
    sp4 = *(f32 *)((u8 *)arg0 + 0x54);
    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x38);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x3C);
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) (currentX + ((*(f32 *)((u8 *)arg0 + 0x40) - currentX) * sp4));
    *(f32 *)((u8 *)arg0 + 0x44) = (f32) (temp_fv0 + ((*(f32 *)((u8 *)arg0 + 0x44) - temp_fv0) * sp4));
    *(f32 *)((u8 *)arg0 + 0x48) = (f32) (temp_fv1 + ((*(f32 *)((u8 *)arg0 + 0x48) - temp_fv1) * sp4));
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1514A594 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_177480/func_1514A594.s")

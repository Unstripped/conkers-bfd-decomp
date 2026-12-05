#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1483E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - objectSwingUpdate
 * - func_1511B7D4
 * - func_1511BEBC
 * - func_1511CB44
 * - meshUvPulseFollowObject
 * - func_1511D9E4
 * - func_1511DF6C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800A3188;
extern f32 D_800A318C;
extern f32 D_800A3190;
extern f32 D_800A3194;

void func_1511AF30(void *state) {
    f32 scale = *(s32 *)((u8 *)state + 0x3C);
    f32 target;
    s32 roll;
    f32 diff;

    target = 75.0f * scale * D_800A3188;
    if (target != *(f32 *)((u8 *)state + 0x7C)) {
        diff = target - *(f32 *)((u8 *)state + 0x7C);
        if (fabsf(diff) < 1.0f) {
            *(f32 *)((u8 *)state + 0x7C) = target;
        } else {
            *(f32 *)((u8 *)state + 0x7C) += (diff < 0.0f) ? -1 : 1;
        }
        *(f32 *)((u8 *)state + 0x80) = 0.0f;
    } else {
        roll = randomU32() % 1000U;
        if (roll < 500) {
            *(f32 *)((u8 *)state + 0x84) = roll * 5.0f * scale * D_800A318C * D_800A3190;
        }
        diff = *(f32 *)((u8 *)state + 0x84) - *(f32 *)((u8 *)state + 0x80);
        *(f32 *)((u8 *)state + 0x80) += diff * D_800A3194;
    }
    *(f32 *)state = *(f32 *)((u8 *)state + 0x80) + *(f32 *)((u8 *)state + 0x7C);
}
typedef struct Game1483E0Mover {
    u8 pad0[0x10];
    s16 x;
    s16 pad12;
    s16 y;
    u8 pad16[0x3C - 0x16];
    s32 mode;
    u8 pad40[0x73 - 0x40];
    u8 state;
    u16 sound;
    u8 pad76[0x7C - 0x76];
    s32 home;
    s32 homeY;
    f32 speed;
} Game1483E0Mover;
extern u8 D_800C35EA;
extern s32 placedObjects;
extern f32 D_800A31B8;
s32 cutsceneObjectHasTrack(s32, s32);
void func_1511F990(void *, s32);
void func_15114D24(s32, s32, s32, s16, s32, s32);
void func_100111C8(u16);

void placedObjectSlideUpdate(Game1483E0Mover *mover) {
    f32 speed;
    f32 limit;
    s32 state;
    s32 mode;
    s32 targetX;
    s32 targetY;
    s32 step;
    s32 moveX;
    s32 moveY;
    s32 sound;

    limit = 7.0f;
    moveX = 0;
    moveY = 0;
    sound = 0;
    if (D_800C35EA == 1) {
        if (cutsceneObjectHasTrack(((s32)mover - placedObjects) / 0xA0, 0) != 0) {
            return;
        }
    }
    if (mover->home == 0) {
        mover->home = mover->x | 0x80000000;
        mover->homeY = mover->y;
    }
    targetX = (s16)mover->home;
    targetY = mover->homeY;
    mode = mover->mode & 0x3FF;
    if (mode >= 4 && mode < 7) {
        func_1511F990(mover, 1);
    }
    state = mover->state & 3;
    if (state == 3 || state == 2) {
        switch (mode) {
        case 0:
            targetX = -0x45;
            targetY = -0x78;
            if (state == 2) {
                sound = 0x4E;
            }
            moveX = 1;
            break;
        case 1:
            targetX = -0x45;
            targetY = 0x78;
            moveX = 1;
            break;
        case 2:
            targetX = 0x64;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 3:
            targetX = 0;
            break;
        case 4:
            limit = 15.0f;
            targetX = 0x10E;
            targetY = -0x756;
            moveY = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 5:
            targetY = 0x8C;
            if (state == 2) {
                sound = 0x4C1;
            }
            break;
        case 6:
            targetY = -0x8C;
            break;
        case 7:
            limit = 15.0f;
            targetX = -0x1004;
            targetY = 0x1A6;
            moveX = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        }
    } else {
        switch (mode) {
        case 4:
            limit = 15.0f;
            moveX = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        case 7:
            limit = 15.0f;
            moveY = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        }
    }
    if (sound != 0) {
        func_15114D24((s32)mover, sound, 0x7D00, 0x64, 0x9C4, 1);
    }
    speed = mover->speed;
    if (state == 0 || state == 3) {
        speed = 0.0f;
        mover->x = targetX;
        mover->y = targetY;
    }
    if (speed < limit) {
        speed += (limit - speed) * D_800A31B8;
    }
    if ((moveX != 0 || mover->y == targetY) && targetX != mover->x && (moveY == 0 || mover->y == targetY)) {
        step = targetX - mover->x;
        if ((f32)step < -speed) {
            step = -speed;
        } else if (speed < (f32)step) {
            step = speed;
        }
        mover->x = mover->x + step;
        if (targetX == mover->x) {
            speed = 0.0f;
            if (mode == 0) {
                func_15114D24((s32)mover, 0x4E, 0x7D00, 0x64, 0x9C4, 1);
            }
        }
    } else {
        if (targetY != mover->y) {
            step = targetY - mover->y;
            if ((f32)step < -speed) {
                step = -speed;
            } else if (speed < (f32)step) {
                step = speed;
            }
            mover->y = mover->y + step;
        } else if (state == 2 || state == 1) {
            if (state == 2) {
                state = 3;
            } else {
                state = 0;
            }
            mover->state &= 0xFFFC;
            mover->state |= state;
            if (mover->sound != 0) {
                func_100111C8(mover->sound);
                mover->sound = 0;
                func_15114D24((s32)mover, 0x4C8, 0x7D00, 0x64, 0x9C4, 1);
            }
        }
    }
    mover->speed = speed;
}
typedef struct Game1483E0Rotation {
    u8 pad0[8];
    f32 angle;
    u8 padC[0x30];
    s32 flags;
    u8 pad40[0x33];
    u8 mode;
    u8 pad74[8];
    f32 restitution, acceleration, velocity;
} Game1483E0Rotation;

f32 angleDeltaDegrees(f32, f32);
void func_15173C60(s32, s32);
void lightWaveSetBlend(s32, f32);
extern f32 D_800A31BC, D_800A31C0, D_800A31C4, D_800A31C8;
extern u8 levelJustLoaded;

void objectSwingUpdate(Game1483E0Rotation *object) {
    f32 velocity;
    f32 desired;
    f32 angle;
    f32 difference;
    f32 restitution;
    f32 acceleration;
    s32 mode;
    s32 sound;
    s32 target;
    f32 fraction;

    target = (s16)object->flags;
    mode = object->mode & 3;
    desired = target;
    angle = object->angle;
    velocity = object->velocity;
    if ((mode == 0) || (mode == 1)) {
        desired = 0.0f;
    }
    if ((mode == 0) || (mode == 3)) {
        angle = desired;
        velocity = 0.0f;
    }
    if ((angle != desired) || (velocity != 0.0f)) {
        restitution = object->restitution;
        if (restitution == 0.0f) {
            restitution = D_800A31BC;
        }
        acceleration = object->acceleration;
        if (acceleration == 0.0f) {} // FAKE: dead test adds a CFG node to acceleration and a 0.0f reference (f18 / f0 colouring)
        if (acceleration == 0.0f) {
            acceleration = 0.5f;
        }
        angle += velocity;
        difference = angleDeltaDegrees(angle, desired);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * restitution;
            if (fabsf(velocity) < acceleration * D_800A31C0) {
                velocity = 0.0f;
                angle = desired;
                if (desired == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                }
            }
        } else if (difference > 0.0f) {
            velocity += (acceleration - velocity) * D_800A31C4;
        } else {
            velocity -= (acceleration + velocity) * D_800A31C8;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        object->mode &= ~3;
        object->mode |= mode;
    }
    object->velocity = velocity;
    if ((levelJustLoaded != 0) || (angle != object->angle)) {
        object->angle = angle;
        sound = (object->flags >> 24) & 0xFF;
        if ((sound != 0) && (target != 0)) {
            fraction = fabsf((angle - target) / target);
            lightWaveSetBlend(sound - 1, fraction);
            func_15173C60((s32)((1.0f - fraction) * 255.0f), sound - 1);
        }
    }
}

f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u8 D_800A2F70;
extern u8 D_800A2F71[];
extern u8 drawBufferIndex;

typedef struct Game1483E0RotateVertex {
    s16 x, y, z;
    u8 pad06[0xA];
} Game1483E0RotateVertex;

typedef struct Game1483E0RotateMesh {
    u8 pad00[8];
    f32 angle;
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0xA];
    Game1483E0RotateVertex *buffers[2];
    Game1483E0RotateVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    s32 updates;
    f32 previous[2];
} Game1483E0RotateMesh;

void func_1511B7D4(Game1483E0RotateMesh *mesh) {
    u8 *pairs;
    s32 count;
    s32 dx;
    s32 dy;
    f32 angle;
    f32 sine;
    f32 cosine;
    s32 pad;
    s32 y;
    s32 x;
    s32 rotated_y;
    Game1483E0RotateMesh *neighbors[2];
    s32 z;

    count = 0;
    if (mesh->flags == 0) {
        pairs = D_800A2F71;
        count = D_800A2F70;
        neighbors[0] = (Game1483E0RotateMesh *)((u8 *)mesh - 0xA0);
        neighbors[1] = (Game1483E0RotateMesh *)((u8 *)mesh - 0x140);
    }
    if (mesh->previous[0] != neighbors[0]->angle || mesh->previous[1] != neighbors[1]->angle) {
        mesh->previous[0] = neighbors[0]->angle;
        mesh->previous[1] = neighbors[1]->angle;
        mesh->updates = 2;
    }
    if (mesh->updates != 0) {
        mesh->updates--;
        while (count--) {
            dx = neighbors[pairs[1]]->x - mesh->x;
            angle = -neighbors[pairs[1]]->angle * 0.017453292f;
            dy = neighbors[pairs[1]]->y - mesh->y;
            sine = func_15047D60(angle);
            cosine = func_15047C00(angle);
            x = mesh->source[pairs[0]].x;
            y = mesh->source[pairs[0]].y;
            z = mesh->source[pairs[0]].z;
            x -= dx;
            y -= dy;
            rotated_y = (s32)(y * cosine - x * sine);
            x = (s32)(y * sine + x * cosine);
            y = rotated_y;
            x += dx;
            y += dy;
            x += mesh->x;
            y += mesh->y;
            z += mesh->z;
            mesh->buffers[drawBufferIndex][pairs[0]].x = x;
            mesh->buffers[drawBufferIndex][pairs[0]].y = y;
            mesh->buffers[drawBufferIndex][pairs[0]].z = z;
            pairs += 2;
        }
    }
}

/* Call context: lightWaveGetBlend: unique active project prototype */
void lightWaveGetBlend(s32, f32 *);

void objectAlphaFromLightWave(void *object) {
    f32 blend;

    blend = 0.0f;
    lightWaveGetBlend(*(s32 *)((u8 *)object + 0x3C), &blend);
    *(u8 *)((u8 *)object + 0x8A) = (u32) (blend * 255.0f);
    if (*(u8 *)((u8 *)object + 0x8A) == 0) {
        *(s8 *)((u8 *)object + 0x8A) = 1;
    }
}
typedef struct Game1483E0Reference {
    u8 pad0[0x14];
    f32 x;
    u8 pad18[4];
    f32 z;
} Game1483E0Reference;

typedef struct Game1483E0UvVertex {
    s16 x, y, z;
    u8 unknown06[2];
    s16 s, t;
    u32 unknown0C;
} Game1483E0UvVertex;

typedef struct Game1483E0UvPair {
    s16 s, t;
} Game1483E0UvPair;

typedef struct Game1483E0State {
    u8 unknown00[0x10];
    s16 x, y, z;
    u16 count;
    u8 unknown18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 unknown2C[0x13];
    u8 reference_id;
    u8 unknown40[0x3C];
    Game1483E0UvPair *coords;
    Game1483E0Reference *reference;
} Game1483E0State;

void *func_10003C40(s32, s32, s32, s32);
extern f32 D_800A31D0;
extern f32 D_800A31D4;
extern f32 D_800A31D8;
extern f32 D_800A31DC;

void meshPlanarUvUpdate(Game1483E0State *mesh, f32 referenceX, f32 referenceZ,
                   f32 scaleS, f32 scaleT) {
    Game1483E0UvPair *coords;
    s32 i;
    f32 s_offset;
    f32 t_offset;
    f32 s_scale;
    f32 t_scale;

    if (mesh->coords == 0) {
        coords = func_10003C40(mesh->count * 4, 1, 0, 0);
        mesh->coords = coords;
        for (i = 0; i < mesh->count; i++) {
            coords[i].s = mesh->source[i].s;
            coords[i].t = mesh->source[i].t;
            mesh->buffers[0][i] = mesh->source[i];
            mesh->buffers[1][i] = mesh->source[i];
            mesh->buffers[0][i].x += mesh->x;
            mesh->buffers[0][i].y += mesh->y;
            mesh->buffers[0][i].z += mesh->z;
            mesh->buffers[1][i].x += mesh->x;
            mesh->buffers[1][i].y += mesh->y;
            mesh->buffers[1][i].z += mesh->z;
        }
    }

    coords = mesh->coords;
    s_offset = referenceX - ((f32)mesh->x + D_800A31D0);
    t_offset = referenceZ - ((f32)mesh->z + D_800A31D4);
    s_offset = -s_offset;
    s_offset *= D_800A31D8;
    t_offset *= D_800A31DC;
    s_offset -= 1024.0f;
    t_offset -= 1024.0f;
    s_scale = 1.0f;
    t_scale = 1.0f;
    if (scaleS != 1.0f) {
        s_scale = 1.0f / scaleS;
    }
    if (scaleT != 1.0f) {
        t_scale = 1.0f / scaleT;
    }
    for (i = 0; i < mesh->count; i++) {
        mesh->buffers[drawBufferIndex][i].s =
            (s16)(((f32)coords[i].s + s_offset) * s_scale + 1024.0f);
        mesh->buffers[drawBufferIndex][i].t =
            (s16)(((f32)coords[i].t + t_offset) * t_scale + 1024.0f);
    }
}


Game1483E0Reference *findActorByUniqueId(u8);
void meshPlanarUvUpdate(Game1483E0State *, f32, f32, f32, f32);

void meshPlanarUvUpdateFromReference(Game1483E0State *mesh) {
    Game1483E0Reference *reference;

    if (mesh->reference != 0) {
        reference = mesh->reference;
    } else {
        reference = findActorByUniqueId(mesh->reference_id);
    }
    if (reference != 0) {
        meshPlanarUvUpdate(mesh, reference->x, reference->z, 1.0f, 1.0f);
    }
}
f32 func_150484A0(f32, f32);                        /* extern */
extern f32 D_800A31E0;
extern void *cameras;

void func_1511BE5C(void *object) {
    *(f32 *)((u8 *)object + 4) = (f32) (func_150484A0((f32) *(s16 *)((u8 *)object + 0x10) - *(f32 *)((u8 *)cameras + 0x2F8), (f32) *(s16 *)((u8 *)object + 0x14) - *(f32 *)((u8 *)cameras + 0x300)) * D_800A31E0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1483E0/func_1511BEBC.s")
void func_1511C540(void) {

}
f32 func_15047D60(f32);                             /* extern */
f32 wrapAngle(f32);                             /* extern */
extern f32 D_800A31EC;
extern f32 D_800A31F0;
extern f32 frameDelta;

void func_1511C548(void *wave) {
    {
        f32 sineZ;
        f32 sineX;

        sineX = func_15047D60(*(f32 *)((u8 *)wave + 0x80));
        sineZ = func_15047D60(*(f32 *)((u8 *)wave + 0x84));
        *(f32 *)wave = sineX * 16.0f;
        *(f32 *)((u8 *)wave + 8) = sineZ * 16.0f;
        *(f32 *)((u8 *)wave + 0x80) += D_800A31EC * frameDelta;
        *(f32 *)((u8 *)wave + 0x84) += D_800A31F0 * frameDelta;
        *(f32 *)((u8 *)wave + 0x80) = wrapAngle(*(f32 *)((u8 *)wave + 0x80));
        *(f32 *)((u8 *)wave + 0x84) = wrapAngle(*(f32 *)((u8 *)wave + 0x84));
    }
    if ((*(f32 *)((u8 *)wave + 8) == 0.0f) && (*(f32 *)((u8 *)wave + 0x84) == 0.0f)) {
        *(f32 *)wave = 7.5f;
        *(f32 *)((u8 *)wave + 8) = 8.0f;
    }
}
typedef struct Game1483E0SoundSet {
    u16 id[3];
} Game1483E0SoundSet;

void func_10010F30(s32, s32, s32, s32, s32);
void func_150B2740(s32, s32);
void func_15170F4C(u8 *, u8, s32);
void D_1000EC24(void);
extern Game1483E0SoundSet D_800A2F84;
extern s32 frameTicks;
extern s32 currentLevel;

void func_1511C638(void *object) {
    s32 state;
    u8 *child;
    u8 *other;
    u16 first;
    u16 second;
    Game1483E0SoundSet sounds;

    state = *((u8 *)object + 0x73) & 3;
    child = (u8 *)object + 0xA0;
    if (currentLevel == 4) {
        other = (u8 *)object + 0x140;
    } else {
        other = NULL;
    }
    if (state == 1) {
        state = 0;
        *((u8 *)object + 0x8A) = 0;
        child[0x6E] = 0;
        if (other != NULL) {
            other[0x6E] = 0;
        }
        if (*(s32 *)((u8 *)object + 0x3C) != 0xFF) {
            func_15173C60(0, *(s32 *)((u8 *)object + 0x3C));
        }
    }
    if (levelJustLoaded != 0) {
        if (state == 3) {
            *((u8 *)object + 0x8A) = 0xFF;
            child[0x6E] = 1;
            if (other != NULL) {
                other[0x6E] = 1;
            }
        } else {
            *((u8 *)object + 0x8A) = 0;
            child[0x6E] = 0;
            if (other != NULL) {
                other[0x6E] = 0;
            }
        }
    }
    if (state == 2) {
        if (*(s32 *)((u8 *)object + 0x7C) < 0) {
            *(s32 *)((u8 *)object + 0x7C) += frameTicks;
        } else {
            if (*(s32 *)((u8 *)object + 0x80) == 0) {
                switch (*(s32 *)(child + 0x3C) & 0xFF) {
                case 1:
                    func_15170F4C(child, 0xFF, 0);
                    func_10010F30(0x2BE, 0x7FFF, 0x40, 0, 0);
                    break;
                case 0:
                    first = randomU32() % 3;
                    sounds = D_800A2F84;
                    second = ((randomU32() & 1) + first + 1) % 3;
                    first = sounds.id[first];
                    second = sounds.id[second];
                    func_10010F30(0x2B7, 0x7FFF, 0x40, 0, 0);
                    func_10010F30(first, 0x7FFF, 0xA, 0, 0);
                    func_10010F30(second, 0x7FFF, 0x36, 0, 0);
                    first = randomU32() % 5;
                    second = ((randomU32() & 3) + first + 1) % 5;
                    func_1000FA64((u16)(first + 0x2B1), *(s16 *)((u8 *)object + 0x10), *(s16 *)((u8 *)object + 0x12),
                                  *(s16 *)((u8 *)object + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x1001E, 0, 0x200, 0);
                    func_1000FA64((u16)(second + 0x2B1), *(s16 *)((u8 *)object + 0x10), *(s16 *)((u8 *)object + 0x12),
                                  *(s16 *)((u8 *)object + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x1001E, 0, 0, 0);
                    first = randomU32() % 5;
                    second = ((randomU32() & 3) + first + 1) % 5;
                    func_1000FA64((u16)(first + 0x2B1), *(s16 *)((u8 *)object + 0x10), *(s16 *)((u8 *)object + 0x12),
                                  *(s16 *)((u8 *)object + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x3C, 0, 0x300, 0);
                    func_1000FA64((u16)(second + 0x2B1), *(s16 *)((u8 *)object + 0x10), *(s16 *)((u8 *)object + 0x12),
                                  *(s16 *)((u8 *)object + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x3C, 0, 0x100, 0);
                    break;
                case 3:
                    func_150B2740((*(s32 *)(child + 0x3C) >> 8) & 0xFF, 0xFF);
                    break;
                case 2:
                    break;
                }
            }
            *((u8 *)object + 0x8A) = 0xFF;
            child[0x6E] = 1;
            if (other != NULL) {
                other[0x6E] = 1;
            }
            *(s32 *)((u8 *)object + 0x80) += frameTicks * 30;
            if (*(s32 *)((u8 *)object + 0x80) >= 0xFF) {
                *(s32 *)((u8 *)object + 0x80) = 0xFF;
                state = 3;
            }
            if (*(s32 *)((u8 *)object + 0x3C) != 0xFF) {
                func_15173C60(*(s32 *)((u8 *)object + 0x80), *(s32 *)((u8 *)object + 0x3C));
            }
            if (state == 3) {
                *(s32 *)((u8 *)object + 0x7C) = 0;
                *(s32 *)((u8 *)object + 0x80) = 0;
            }
        }
    }
    *((u8 *)object + 0x73) &= 0xFFFC;
    *((u8 *)object + 0x73) |= state;
}
extern f32 D_800A31F4;

void func_1511CB2C(s32 unused, f32 *out) {
    *out = D_800A31F4;
}
typedef struct D10HFlameVertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} D10HFlameVertex;

typedef struct D10HFlameCoord {
    s16 s, t;
} D10HFlameCoord;

typedef struct D10HFlameState {
    u8 *phases;
    u16 angle;
    u16 speed;
    f32 amplitude;
    struct CharacterFlamethrowerPanel *handle;
    u8 alphaPhase;
    u8 alphaBase;
    u8 pulsing;
    u8 phaseAdd;
    f32 rotation;
    D10HFlameCoord *coords;
} D10HFlameState;

typedef struct D10HFlameMesh {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    D10HFlameVertex *buffers[2];
    D10HFlameVertex *source;
    u8 pad2C[0x46];
    u8 kind;
    u8 pad73[9];
    D10HFlameState *state;
    u8 pad80[0xA];
    u8 alpha;
} D10HFlameMesh;

extern f32 D_800A31F8;
extern f32 D_800A31FC;
extern s32 D_800902D8;
void func_15094AB8(s32, s32, s32, f32, s32, s32);

void func_1511CB44(D10HFlameMesh *mesh) {
    D10HFlameVertex *dst;
    D10HFlameVertex *src;
    s32 i;
    D10HFlameState *state;
    f32 scale;
    f32 level;
    s32 pad0;
    s32 first;
    f32 wave;
    f32 y;
    f32 z;
    f32 squash;
    u16 speed;
    u16 half;
    u8 color;
    u8 angle;
    u8 phase;
    f32 floor;
    f32 depth;
    s32 pad1;
    s32 isLevel13;
    s32 pad2;
    f32 rotationSpeed;
    s32 sound;
    s32 mid;

    rotationSpeed = 0.0f;
    if (currentLevel == 4) {
        isLevel13 = 0;
    } else if (currentLevel == 0x13) {
        isLevel13 = 1;
        if (mesh->kind == 0xFE) {
            rotationSpeed = D_800A31F8;
            sound = 0x20;
            mid = 0x20;
        }
    } else {
        return;
    }
    func_1511CB2C((s32)mesh, &level);
    level -= mesh->z;
    if (mesh->state == NULL) {
        first = 1;
        mesh->state = func_10003C40(0x1C, 1, 0, 0);
        state = mesh->state;
        state->phases = func_10003C40(mesh->count, 1, 0, 0);
        if (rotationSpeed != 0.0f) {
            state->coords = func_10003C40(mesh->count * 4, 1, 0, 0);
            for (i = 0; i < mesh->count; i++) {
                state->coords[i].s = mesh->source[i].s - 0x2000;
                state->coords[i].t = mesh->source[i].t - 0x2000;
            }
            state->rotation = 0.0f;
        }
    } else {
        first = 0;
    }
    state = mesh->state;
    if (first) {
        if (!isLevel13) {
            state->speed = 0x1DA;
            state->phaseAdd = 0x6D;
            state->amplitude = 100.0f;
            scale = D_800A31FC;
        } else {
            scale = 1.0f;
            state->speed = 0x259;
            state->phaseAdd = 0x6D;
            state->amplitude = 36.0f;
        }
        state->angle = 0;
        dst = mesh->buffers[drawBufferIndex];
        src = mesh->source;
        for (i = 0; i < mesh->count; i++) {
            depth = level - mesh->source[i].z;
            state->phases[i] = depth * scale;
            dst->x = src->x + mesh->x;
            dst->z = src->z + mesh->z;
            dst++;
            src++;
        }
        state->pulsing = 0;
        state->alphaPhase = 0;
        if (currentLevel == 4) {
            if (mesh->kind != 0xF2) {
                if (mesh->kind == 0xF1) {
                    state->alphaBase = 0;
                } else {
                    state->alphaBase = 0x80;
                }
                state->pulsing = 1;
            }
        }
        if (isLevel13 == 1) {
            state->handle = func_15195FB0((struct CharacterFlamethrowerDispatch *)mesh, D_800902D8, 0, 0, 0, 0, 8);
        }
    }
    dst = mesh->buffers[drawBufferIndex];
    src = mesh->source;
    angle = state->angle >> 8;
    squash = 0.81f;
    floor = 12000.0f;
    for (i = 0; i < mesh->count; i++) {
        wave = func_150489B0(state->phases[i] + angle);
        y = (f32)(src->y + mesh->y) + wave * state->amplitude;
        if (!isLevel13) {
            z = src->z + mesh->z;
            if (z < floor) {
                wave += 1.0f;
                wave *= 0.5f;
                depth = (z - floor) * ((1.0f - squash) * wave + squash);
                z = floor + depth;
                dst->z = z;
            }
        }
        dst->y = y;
        if (state->pulsing == 0) {
            wave += 1.0f;
            color = 32.5f * wave + 190.0f;
            dst->color[0] = color;
            dst->color[1] = color;
            dst->color[2] = color;
        }
        dst++;
        src++;
    }
    speed = state->speed;
    if (!isLevel13) {
        phase = state->phaseAdd;
        half = state->speed >> 1;
        wave = func_150489B0((state->angle >> 8) + phase);
        speed = half + (wave + 1.0f) * 0.5f * half;
    }
    state->angle -= speed * frameTicks;
    if (state->pulsing != 0) {
        state->alphaPhase += frameTicks * 2;
        mesh->alpha = (func_150489B0(state->alphaPhase + state->alphaBase) + 1.0f) * 0.5f * 205.0f + 50.0f;
    }
    if (rotationSpeed != 0.0f) {
        func_15094AB8((s32)mesh->buffers[drawBufferIndex], (s32)state->coords, mesh->count, state->rotation, sound, mid);
        state->rotation += rotationSpeed;
        if (state->rotation >= 360.0f) {
            state->rotation -= 360.0f;
        } else if (state->rotation < 0.0f) {
            state->rotation += 360.0f;
        }
    }
}
typedef struct D8BNPulse {
    f32 scale;
    f32 step;
    u16 offset;
    u16 amplitude;
    u8 phase_add;
    u8 padD;
    u16 t_amplitude;
    u8 phase_base;
    u8 phase;
    u8 pad12[2];
} D8BNPulse;

typedef struct D8BNPulseTarget {
    u8 pad0[4];
    u16 angle;
} D8BNPulseTarget;

typedef struct D8BNPulseMesh {
    u8 pad00[0x16];
    u16 count;
    u8 pad18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    s16 *coords;
    f32 velocity;
    f32 position;
    u8 pad88[2];
    u8 alpha;
} D8BNPulseMesh;

extern D8BNPulse D_80089444[];

void meshUvPulseFollowObject(D8BNPulseMesh *mesh) {
    D8BNPulseTarget *target;
    void *object;
    s32 other;
    u8 phase_add;
    f32 t_scale;
    f32 s_scale;
    f32 diff;
    s32 s_offset;
    s32 amplitude;
    s32 offset;
    s32 t_delta;
    s32 i;
    s16 *coords;
    D8BNPulse *pulse;
    f32 scale;
    s32 first;
    s32 pad34;
    f32 step;
    s32 angle;
    s32 id;

    id = mesh->flags & 0xFF;
    object = placedObjectFindById(id);
    if (object == NULL) {
        return;
    }
    target = *(D8BNPulseTarget **)((u8 *)object + 0x7C);
    if (target == NULL) {
        return;
    }
    pulse = &D_80089444[(mesh->flags >> 8) & 0xFF];
    amplitude = pulse->amplitude;
    offset = pulse->offset;
    phase_add = pulse->phase_add;
    scale = pulse->scale;
    step = pulse->step;
    t_delta = pulse->t_amplitude;
    if (mesh->coords == NULL) {
        mesh->coords = coords = func_10003C40(mesh->count * 2, 1, 0, 0);
        for (i = 0; i < mesh->count; i++) {
            coords[i] = mesh->source[i].s;
        }
        i = 0;
        pulse->phase = 0;
        first = 1;
    } else {
        coords = mesh->coords;
        first = 0;
        i = 0;
    }
    angle = target->angle;
    s_scale = (func_150489B0(((angle >> 8) & 0xFF) + phase_add) + 1.0f) * 0.5f;
    t_scale = (func_15048A40(((angle >> 8) & 0xFF) + phase_add) + 0.5f) * 0.5f;
    if (first) {
        mesh->position = s_scale;
        mesh->velocity = 0.0f;
    } else {
        diff = (s_scale - mesh->position) * scale;
        if (diff > 0.0f) {
            mesh->velocity += step;
            if (diff < mesh->velocity) {
                mesh->velocity = diff;
            }
        } else {
            mesh->velocity -= step;
            if (mesh->velocity < diff) {
                mesh->velocity = diff;
            }
        }
        mesh->position += mesh->velocity;
    }
    s_offset = mesh->position * amplitude;
    s_offset += offset;
    t_delta = t_delta * t_scale;
    if (mesh->buffers[drawBufferIndex][0].t > 0x800) {
        t_delta -= 0x800;
    }
    for (i = 0; i < mesh->count; i++) {
        mesh->buffers[drawBufferIndex][i].s = coords[i] - s_offset;
        other = drawBufferIndex == 0;
        mesh->buffers[drawBufferIndex][i].t = mesh->buffers[other][i].t + t_delta;
    }
    pulse->phase += frameTicks * 2;
    mesh->alpha = (func_150489B0(pulse->phase + pulse->phase_base) + 1.0f) * 0.5f * 205.0f + 50.0f;
}
typedef struct Game1483E0WaveState {
    Game1483E0UvPair *coords;
    s32 field4;
    s32 field8;
} Game1483E0WaveState;

typedef struct Game1483E0WaveMesh {
    u8 pad0[0x16];
    u16 count;
    u8 pad18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    Game1483E0WaveState *wave;
    s32 phase;
} Game1483E0WaveMesh;

void func_1511A494(void *, void *, void *);

void meshUvWaveUpdate(Game1483E0WaveMesh *mesh) {
    f32 sine;
    s32 index;
    Game1483E0UvPair *coords;
    struct {
        s32 speed;
        s32 amplitude_t;
        s32 amplitude_s;
    } parameters;
    s16 s_delta;
    s16 t_delta;
    f32 cosine;
    u8 angle;
    Game1483E0WaveState *state;

    state = mesh->wave;
    if (state == NULL) {
        state = func_10003C40(0xC, 1, 0, 0);
        mesh->wave = state;
        state->field4 = 0;
        state->field8 = 0;
        coords = func_10003C40(mesh->count * 4, 1, 0, 0);
        state->coords = coords;
        for (index = 0; index < mesh->count; index++) {
            coords[index].s = mesh->source[index].s;
            coords[index].t = mesh->source[index].t;
        }
    } else {
        coords = mesh->wave->coords;
    }
    parameters.amplitude_s = mesh->flags & 0xFFF;
    parameters.amplitude_t = (mesh->flags >> 12) & 0xFFF;
    parameters.speed = (mesh->flags >> 24) & 0xFF;
    angle = mesh->phase >> 4;
    cosine = func_15048A40(angle);
    sine = func_150489B0(angle);
    mesh->phase += parameters.speed * frameTicks;
    s_delta = (f32)parameters.amplitude_s * sine;
    t_delta = (f32)parameters.amplitude_t * cosine;
    for (index = 0; index < mesh->count; index++) {
        mesh->buffers[drawBufferIndex][index].s = coords[index].s + s_delta;
        mesh->buffers[drawBufferIndex][index].t = coords[index].t + t_delta;
    }
    func_1511A494(mesh, &state->field4, &state->field8);
}
typedef struct Game1483E0Vertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} Game1483E0Vertex;
typedef struct Game1483E0Texcoord {
    s16 s, t;
} Game1483E0Texcoord;
typedef struct Game1483E0Mesh {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game1483E0Vertex *buffers[2];
    Game1483E0Vertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    Game1483E0Texcoord *coords;
    f32 phase;
} Game1483E0Mesh;
void *func_10003C40(s32, s32, s32, s32);
extern f64 D_800A3208;

void func_1511D9E4(Game1483E0Mesh *mesh) {
    Game1483E0Texcoord *coords;
    s32 i;
    s32 sound;
    s32 mid;
    f32 delta;
    Game1483E0Texcoord *existing;
    Game1483E0Texcoord *allocated;

    existing = mesh->coords;
    if (existing == NULL) {
        allocated = func_10003C40(mesh->count * 4, 1, 0, 0);
        mesh->coords = allocated;
        coords = allocated;
        for (i = 0; i < mesh->count; i++) {
            coords[i].s = mesh->source[i].s - 0x2000;
            coords[i].t = mesh->source[i].t - 0x2000;
        }
        for (i = 0; i < mesh->count; i++) {
            mesh->buffers[0][i].x = mesh->buffers[1][i].x = mesh->source[i].x + mesh->x;
            mesh->buffers[0][i].y = mesh->buffers[1][i].y = mesh->source[i].y + mesh->y;
            mesh->buffers[0][i].z = mesh->buffers[1][i].z = mesh->source[i].z + mesh->z;
        }
    } else {
        coords = existing;
    }
    sound = mesh->flags >> 24;
    mid = (mesh->flags >> 16) & 0xFF;
    delta = (f32)(s16)(mesh->flags & 0xFFFF) * D_800A3208;
    mesh->phase += delta * frameTicks;
    func_15094AB8((s32)mesh->buffers[drawBufferIndex], (s32)coords, mesh->count, mesh->phase, sound, mid);
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);
f32 func_15047C00(f32);                             /* extern */
extern f32 D_800A3210;
extern f32 D_800A3214;

void func_1511DBC4(void *object) {
    s32 mode;
    f32 *state;

    if (*(f32 **)((u8 *)object + 0x7C) == NULL) {
        state = func_10003C40(0x10, 1, 0, 0);
        *(f32 **)((u8 *)object + 0x7C) = state;
        state[0] = 0.0f;
        state[1] = 0.0f;
        state[2] = 0.0f;
        state[3] = D_800A3210;
    } else {
        state = *(f32 **)((u8 *)object + 0x7C);
    }
    mode = *(u8 *)((u8 *)object + 0x73) & 3;
    if (mode == 0) {
        *(f32 *)((u8 *)object + 8) = 0.0f;
    } else if (mode == 3) {
        *(f32 *)((u8 *)object + 8) = 90.0f;
        *(f32 *)((u8 *)object + 8) += func_15047C00(state[0] * D_800A3214) * 0.5f;
        state[0] += 3.0f * frameTicks;
    } else if (mode == 2) {
        if (*(f32 *)((u8 *)object + 8) == 0.0f) {
            state[1] = 0.0f;
            state[2] = 0.0f;
        }
        state[2] += state[3];
        state[1] += state[2];
        *(f32 *)((u8 *)object + 8) += state[1];
        if (*(f32 *)((u8 *)object + 8) >= 90.0f) {
            mode = 3;
            *(f32 *)((u8 *)object + 8) = 90.0f;
        }
    } else if (frameTicks < *(f32 *)((u8 *)object + 8)) {
        *(f32 *)((u8 *)object + 8) -= frameTicks;
    } else {
        *(f32 *)((u8 *)object + 8) = 0.0f;
        mode = 0;
    }
    *(u8 *)((u8 *)object + 0x73) &= ~3;
    *(u8 *)((u8 *)object + 0x73) |= mode;
}
void func_10010630(u16, void *, s32, s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);

void objectKindSoundPlay(u8 *object, u8 *actor) {
    s32 sound;
    s32 volume;
    s32 type_3B;
    s32 type_80;

    volume = 0x6590;
    type_3B = actor[4] == 0x3B;
    type_80 = actor[4] == 0x80;
    sound = 0;
    switch (*(u16 *)(object + 0x54)) {
    case 0x39:
    case 0x5C:
    case 0x5D:
    case 0x5E:
        if (type_3B) {
            func_10010630(0x542, actor, 0x6590, 100, 1000);
        } else if (type_80) {
            func_10010630(0x567, actor, 0x6590, 100, 1000);
        }
        sound = 0x2B0;
        break;
    case 0x3A:
        if (type_3B) {
            sound = (randomU32() & 1) + 0x53E;
        } else if (type_80) {
            sound = 0x567;
        } else {
            sound = 0x60A;
        }
        break;
    case 0x3B:
    case 0x51:
        sound = 0x181;
        break;
    case 0x3C:
    case 0x6A:
        sound = 0xB1;
        break;
    case 0x3D:
    case 0x6B:
        sound = 0x442;
        break;
    case 0x3E:
        sound = 0x444;
        break;
    case 0x46:
        sound = 0x2F0;
        break;
    case 0x47:
        sound = 0x4A3;
        break;
    case 0x50:
    case 0x55:
        sound = (randomU32() & 1) + 0xB;
        break;
    case 0x52:
    case 0x58:
        sound = 0x510;
        break;
    case 0x53:
        sound = 0x2AF;
        if (type_80) {
            func_10010558(0x567, actor, 0x7D00, 100, 1000, 30);
        }
        break;
    case 0x56:
        if (type_80) {
            func_10010630(0x567, actor, 0x6590, 100, 1000);
        }
        sound = 0x5AE;
        break;
    case 0x57:
    case 0x6D:
    case 0x6E:
        sound = 0x51;
        volume = 0x2328;
        break;
    case 0x64:
    case 0x65:
        sound = 0x629;
        volume = 0x7FFF;
        break;
    }
    if (sound != 0) {
        func_10010630(sound, actor, volume, 100, 1000);
    }
}
typedef struct D9AQBobState {
    /* 0x00 */ u16 phaseX;
    /* 0x02 */ u16 phaseY;
    /* 0x04 */ u16 mode;
    /* 0x06 */ u16 wobblePhase;
    /* 0x08 */ f32 wobbleAmp;
    /* 0x0C */ f32 baseScale;
} D9AQBobState;

typedef struct D9AQBobObject {
    /* 0x00 */ f32 bobX;
    /* 0x04 */ f32 spin;
    /* 0x08 */ u8 pad8[0x8];
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ s16 z;
    /* 0x16 */ u8 pad16[0x2];
    /* 0x18 */ f32 bobY;
    /* 0x1C */ u8 pad1C[0x10];
    /* 0x2C */ f32 scaleX;
    /* 0x30 */ f32 scaleY;
    /* 0x34 */ f32 scaleZ;
    /* 0x38 */ u8 pad38[0x1C];
    /* 0x54 */ u16 type;
    /* 0x56 */ u8 pad56[0x18];
    /* 0x6E */ u8 unk6E;
    /* 0x6F */ u8 pad6F[0xD];
    /* 0x7C */ D9AQBobState *state;
    /* 0x80 */ s32 collectorId;
    /* 0x84 */ s32 teamFilter;
} D9AQBobObject;

typedef struct D9AQActorModel {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ u8 unk84;
    /* 0x085 */ u8 pad85[0x12A];
    /* 0x1AF */ s8 unk1AF;
} D9AQActorModel;

typedef struct D9AQActor {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ f32 x;
    /* 0x018 */ f32 y;
    /* 0x01C */ f32 z;
    /* 0x020 */ u8 pad20[0x1B];
    /* 0x03B */ u8 id;
    /* 0x03C */ u8 pad3C[0xEB];
    /* 0x127 */ u8 unk127;
    /* 0x128 */ u8 unk128;
    /* 0x129 */ u8 pad129[0x53];
    /* 0x17C */ f32 unk17C;
    /* 0x180 */ u8 pad180[0x4A];
    /* 0x1CA */ u8 health;
    /* 0x1CB */ u8 pad1CB[0x135];
    /* 0x300 */ u8 unk300;
    /* 0x301 */ u8 pad301[0x1B];
    /* 0x31C */ D9AQActorModel *model;
    /* 0x320 */ u8 pad320[0xC];
} D9AQActor;

extern u8 actors[];
extern s8 playerActorCount;
extern f32 D_800A32F0;
extern f32 D_800A32F4;
extern f32 D_800A32F8;
extern f32 D_800A32FC;
extern f32 D_800A3300;
extern f32 D_800A3304;
extern f32 D_800A3308;
extern f32 D_800A330C;
extern f32 D_800A3310;
extern f32 D_800A3314;
extern f32 D_800A3318;
void func_100226F0(void *, s32);
void *flagNodeData(s32);
void *coreNodeFind(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_151D6970(s32, s32);

void func_1511DF6C(D9AQBobObject *obj) {
    D9AQBobState *state;
    s32 node;
    f32 radius;
    s32 blocked;
    s16 height;
    s16 unused1;
    s16 unused2;
    s32 i;
    D9AQActor *actor;
    void *flag;
    f32 dist2;
    f32 scale;
    f32 y;

    if (obj->state == NULL) {
        state = obj->state = func_10003C40(0x10, 1, 0, 0);
        func_100226F0(state, 0x10);
        state->baseScale = obj->scaleX;
        obj->scaleZ = 0.0f;
        obj->scaleY = 0.0f;
        obj->scaleX = 0.0f;
    } else {
        state = obj->state;
    }
    blocked = 0;
    node = -1;
    switch (obj->type) {
    case 0x54:
        node = 0x17;
        if (currentLevel == 0x2D) {
            flag = flagNodeData(0xBA);
            if (flag != NULL) {
                s32 count = *(s32 *)((u8 *)flag + 0x1FE4);
                if (count <= 0) {
                    blocked = 1;
                }
            }
        }
        /* fallthrough */
    default:
        obj->spin += frameTicks * D_800A32F0;
        y = func_15047C00(state->phaseX * D_800A32F4); // FAKE: sine held in y (shared f32 local) puts the constant first in mul.s; a separate local grows the frame 0x78 -> 0x80
        obj->bobX = 8.0f * y;
        y = func_15047C00(state->phaseY * D_800A32F8);
        obj->bobY = 12.0f * y;
        state->phaseX += frameTicks * D_800A32FC;
        state->phaseY += frameTicks * D_800A3300;
        break;
    case 0x59:
    case 0x5A:
        break;
    }
    if (state->mode < 3 && !blocked) {
        for (i = 0; i < playerActorCount; i++) {
            actor = &((D9AQActor *)actors)[i];
            if (actor->active == 0 || actor->health <= 0 || actor->unk127 == 0xFF) {
                continue;
            }
            if (actor->unk300 == 0) {
                continue;
            }
            if ((obj->teamFilter == 1 && actor->unk128 != 0) || (obj->teamFilter == 2 && actor->unk128 == 0) ||
                (obj->teamFilter == 3 && (actor->unk128 & 1))) {
                continue;
            }
            if (node != -1 && coreNodeFind(actor, node, 0) != NULL) {
                continue;
            }
            radius = 100.0f;
            dist2 = (obj->x - actor->x) * (obj->x - actor->x) + (obj->z - actor->z) * (obj->z - actor->z);
            scale = (actor->model->unk1AF & 0xFF) * 0.015625f;
            if (actor->model->unk84 != 0) {
                scale *= D_800A3304;
            }
            radius *= scale;
            if (dist2 < radius * radius) {
                func_1507C3E0(actor, &height, &unused1, &unused2);
                y = obj->y;
                if (y < actor->unk17C && actor->y < y + radius && y - radius < actor->y + height) {
                    obj->collectorId = actor->id;
                    state->mode = 3;
                    objectKindSoundPlay((u8 *)obj, (u8 *)actor);
                    func_151D6970((s32)actor, (s32)obj);
                    break;
                }
            }
        }
    }
    if (state->mode == 0) {
        obj->scaleZ += D_800A3308 * state->baseScale;
        if (state->baseScale <= obj->scaleZ) {
            obj->scaleZ = state->baseScale;
            state->wobblePhase = 0;
            state->mode++;
            state->wobbleAmp = D_800A330C;
        }
        obj->scaleY = obj->scaleZ;
        obj->scaleX = obj->scaleZ;
    } else if (state->mode == 1) {
        state->wobbleAmp -= D_800A3310 * state->baseScale;
        if (state->wobbleAmp <= 0.0f) {
            state->mode++;
            state->wobbleAmp = 0.0f;
        }
        obj->scaleZ = func_15047C00(state->wobblePhase * D_800A3314) * state->wobbleAmp + state->baseScale;
        obj->scaleX = obj->scaleY = obj->scaleZ;
        state->wobblePhase += frameTicks * 0x1613;
    } else if (state->mode == 2) {
    } else if (state->mode == 3) {
        obj->scaleZ -= D_800A3318 * state->baseScale;
        if (obj->scaleZ <= 0.0f) {
            state->mode = 0;
            obj->unk6E = 1;
            obj->scaleZ = 0.0f;
        }
        obj->scaleY = obj->scaleZ;
        obj->scaleX = obj->scaleZ;
    }
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_175250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parametric_elements.md
 */

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct Game175250PrimaryPacket {
    f32 x;
    f32 y;
    f32 z;
    s16 life;
    s16 flags;
    s32 active;
    u8 pad14;
    s8 capacity;
    u8 pad16[2];
} Game175250PrimaryPacket;

typedef struct {
    s32 otherMode;
    s32 geometrySet;
    s32 geometryClear;
    s32 preset;
    s32 combine;
    s32 otherMode14;
    s32 otherMode18;
    s8 primColorMode;
    s8 envColorMode;
    u8 pad1E[2];
} Game175250Render;

typedef struct {
    Vec3f position;
    f32 velocity;
    u16 phase;
    u8 pad12[2];
} Game175250Point;

typedef struct {
    f32 field0;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 gravity;
    u8 pad14[4];
    u8 flags;
    u8 type;
    u8 color0;
    u8 color1;
    s16 fadeLife;
    s16 fadeScale;
    u8 state;
    u8 callback21;
    u8 callback22;
    u8 callback23;
    u8 callback24;
    u8 unk25;
    u8 pad26[2];
    Game175250Render render;
} Game175250Motion;

typedef struct {
    f32 height;
    u8 data[0x19];
    u8 kind;
    u8 pad1E[2];
} Game175250Collision;

typedef struct Game175250Trail {
    u8 pad0[0x10];
    Vec3f position;
    s16 life;
    u8 pad1E[7];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 pad2F[0x25];
    Vec3f head;
    Game175250Collision collision;
    u8 pad80[4];
    void *buffers[2];
    u8 pad8C[8];
    Game175250Point *points;
    Game175250Motion *motion;
} Game175250Trail;

void *func_15147DA0(void *header, void *motionTemplate, s32 extraSize, s32 state, s32 callback21,
                    s32 callback22, s32 callback23, s32 callback24, s32 unk25, s32 parameter34,
                    s32 parameter50, void *render, s32 packet, u8 arg13, s32 row) {
    Game175250Trail *trail;
    Game175250Motion *motion;

    ((Game175250PrimaryPacket *)header)->active = 1;
    trail = func_15147A80(header, extraSize + sizeof(Game175250Motion), sizeof(Game175250Point), 1, 0, 1,
                          parameter34, parameter50, packet, arg13, row);
    if (trail == NULL) {
        return NULL;
    }
    motion = trail->motion;
    func_10022EC0(motion, motionTemplate, 0x20);
    motion->state = state;
    motion->callback21 = callback21;
    motion->callback22 = callback22;
    motion->callback23 = callback23;
    motion->callback24 = callback24;
    motion->unk25 = unk25;
    motion->render = *(Game175250Render *)render;
    return trail;
}
typedef s32 (*Game175250Callback)();

extern Game175250Callback D_8008A3E0[];
extern Game175250Callback D_8008A3F8[];
extern Game175250Callback D_8008A42C[];

s8 trailElementUpdate(Game175250Trail *trail) {
    Game175250Motion *motion;
    s8 failed;
    Game175250Point *points;

    motion = trail->motion;
    failed = FALSE;
    if (motion->state != 0) {
        if (D_8008A3E0[motion->state](trail) == 0) {
            failed = TRUE;
        }
    }
    if (motion->callback21 != 0 && !failed) {
        if (D_8008A3F8[motion->callback21](trail) == 0) {
            failed = TRUE;
        }
    }
    if ((motion->flags & 0x40) && failed == FALSE) {
        if (trail->life < motion->fadeLife) {
            s32 color;

            color = trail->life * motion->fadeScale;
            if (color < motion->color1) {
                motion->color1 = color;
            }
        }
    }
    if (failed) {
        if (motion->callback22 != 0) {
            D_8008A42C[motion->callback22](trail, !failed, failed);
        }
    }
    points = trail->points;
    if (trail->count > 0) {
        trail->head = points[trail->start].position;
    } else {
        trail->head.x = 0.0f;
        trail->head.y = 0.0f;
        trail->head.z = 0.0f;
    }
    return !failed;
}

#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
s32 cameraGetPosition(s32);
s32 effectGfxResolveTexture(s32, s32, s32, u8);
Gfx *spriteEmitTextureLoad(Gfx *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32);
void effectResolvePrimColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effectResolveEnvColor(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *effectGfxSetGeometryMode(Gfx *, s32, s32);
Gfx *effectGfxSetEnvColor(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetPrimColor(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *effectGfxSetCombine(Gfx *, u8, u8 *);
Gfx *effectGfxSetOtherMode(Gfx *, s32, s32, u8 *);
extern u8 drawBufferIndex;
extern s32 effectCachedTexture;
extern s32 D_80091564[];
extern s32 D_800915A4;
extern s32 textureLutMode;
extern s32 renderModePresets[][2];

Gfx *trailElementDraw(Game175250Trail *trail, Gfx *gfx, s16 viewIndex) {
    Game175250Motion *motion;
    Vtx *vtx;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 nextIndex;
    Vec3f *camera;
    Game175250Point *points;
    f32 toCamX;
    f32 toCamY;
    f32 toCamZ;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    f32 length;
    s16 primR;
    s16 primG;
    s16 primB;
    s16 primA;
    s16 envR;
    s16 envG;
    s16 envB;
    s16 envA;

    motion = trail->motion;
    if (trail->count >= 2) {
        doubleBufferAcquire(trail->buffers, viewIndex, (trail->capacity * 2 - 2) * sizeof(Vtx), (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gfx;
        }
        if (vtx != NULL) { // ORIG: the target tests the buffer again at 0x151480CC
            s32 texture;

            if (drawBufferIndex != 0) {
                vtx += trail->capacity * 2 - 2;
            }
            flag = 1;
            camera = (Vec3f *)cameraGetPosition(viewIndex);
            points = trail->points;
            texture = effectGfxResolveTexture(0, motion->type, 0, 2);
            if (texture != effectCachedTexture) {
                D_800915A4 = D_80091564[motion->type];
                gfx = spriteEmitTextureLoad(gfx, &D_800915A4, 0, 0, 0, 0, 2, 0x100, 0x100,
                                            (motion->flags & 0x80) ? 0x3E : 3);
                effectCachedTexture = texture;
            }
            effectResolvePrimColor(&primR, &primG, &primB, &primA, 0, 0, 0, 0, 0, 0, 0, motion->color1,
                                   motion->color0, motion->render.primColorMode);
            effectResolveEnvColor(&envR, &envG, &envB, &envA, 0, 0, 0, 0, 0, 0, 0, motion->color1,
                                  motion->color0, motion->render.envColorMode);
            gfx = effectGfxSetGeometryMode(gfx, motion->render.geometrySet, motion->render.geometryClear);
            gfx = effectGfxSetEnvColor(gfx, envR, envG, envB, envA, &flag);
            gfx = effectGfxSetPrimColor(gfx, 0, 0, primR, primG, primB, primA, &flag);
            gfx = effectGfxSetCombine(gfx, motion->render.combine, &flag);
            gfx = effectGfxSetOtherMode(gfx,
                                        motion->render.otherMode | 0x80000 | textureLutMode | 0x2000 | 0xC00 |
                                            motion->render.otherMode14 | motion->render.otherMode18,
                                        renderModePresets[motion->render.preset][0] |
                                            renderModePresets[motion->render.preset][1],
                                        &flag);
            index = trail->end - 1;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            nextIndex = index - 1;
            if (nextIndex < 0) {
                nextIndex = trail->capacity - 1;
            }
            cur = points[index].position;
            next = points[nextIndex].position;
            deltaX = cur.x - next.x;
            deltaY = cur.y - next.y;
            deltaZ = cur.z - next.z;
            toCamX = cur.x - camera->x;
            toCamY = cur.y - camera->y;
            toCamZ = cur.z - camera->z;
            normalX = deltaY * toCamZ - toCamY * deltaZ;
            normalY = deltaZ * toCamX - toCamZ * deltaX;
            normalZ = deltaX * toCamY - toCamX * deltaY;
            length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
            if (length == 0.0f) {
                normalX = 0.0f;
                normalY = 0.0f;
                normalZ = 0.0f;
            } else {
                f32 scale = motion->field0 / length;

                normalX *= scale;
                normalY *= scale;
                normalZ *= scale;
            }
            vtx->v.ob[0] = cur.x + normalX;
            vtx->v.ob[1] = cur.y + normalY;
            vtx->v.ob[2] = cur.z + normalZ;
            vtx->v.tc[1] = points[index].phase + 0x4000;
            vtx->v.tc[0] = 0x43C0;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = 0xFF;
            vtx->v.flag = 0;
            vtx++;
            vtx->v.ob[0] = cur.x - normalX;
            vtx->v.ob[1] = cur.y - normalY;
            vtx->v.ob[2] = cur.z - normalZ;
            vtx->v.tc[1] = points[index].phase + 0x4000;
            vtx->v.tc[0] = 0x4000;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = 0xFF;
            vtx->v.flag = 0;
            vtx++;
            do {
                deltaX = cur.x - next.x;
                deltaY = cur.y - next.y;
                deltaZ = cur.z - next.z;
                toCamX = next.x - camera->x;
                toCamY = next.y - camera->y;
                toCamZ = next.z - camera->z;
                normalX = deltaY * toCamZ - toCamY * deltaZ;
                normalY = deltaZ * toCamX - toCamZ * deltaX;
                normalZ = deltaX * toCamY - toCamX * deltaY;
                length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
                if (length == 0.0f) {
                    normalX = 0.0f;
                    normalY = 0.0f;
                    normalZ = 0.0f;
                } else {
                    f32 scale = motion->field0 / length;

                    normalX *= scale;
                    normalY *= scale;
                    normalZ *= scale;
                }
                vtx->v.ob[0] = next.x + normalX;
                vtx->v.ob[1] = next.y + normalY;
                vtx->v.ob[2] = next.z + normalZ;
                vtx->v.tc[1] = points[nextIndex].phase + 0x4000;
                vtx->v.tc[0] = 0x43C0;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                vtx->v.flag = 0;
                vtx++;
                vtx->v.ob[0] = next.x - normalX;
                vtx->v.ob[1] = next.y - normalY;
                vtx->v.ob[2] = next.z - normalZ;
                vtx->v.tc[1] = points[nextIndex].phase + 0x4000;
                vtx->v.tc[0] = 0x4000;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                vtx->v.flag = 0;
                vtx++;
                gSPVertex(gfx++, vtx - 4, 4, 0);
                gSP1Triangle(gfx++, 0, 1, 2, 0);
                gSP1Triangle(gfx++, 1, 3, 2, 0);
                index = nextIndex;
                nextIndex--;
                if (nextIndex < 0) {
                    nextIndex = trail->capacity - 1;
                }
                cur = points[index].position;
                next = points[nextIndex].position;
            } while (index != trail->start);
        }
    }
    return gfx;
}

extern f32 frameDelta;

s32 func_151488C4(Game175250Trail *trail) {
    Game175250Point *points;
    Game175250Motion *motion;
    s32 phase;
    struct {
        u16 step;
        u8 pad2[2];
    } interval;
    s32 index;
    s32 count;
    s32 phaseIndex;

    points = trail->points;
    motion = trail->motion;
    index = trail->start;
    if (index != trail->end) {
        do {
            points[index].velocity -= motion->gravity * frameDelta;
            points[index].position.x += motion->speedX * frameDelta;
            points[index].position.y += points[index].velocity * frameDelta;
            points[index].position.z += motion->speedZ * frameDelta;
            index++;
            if (index == trail->capacity) {
                index = 0;
            }
        } while (index != trail->end);
    }
    count = trail->count;
    if (count < trail->capacity - 1) {
        phase = (motion->flags & 0x20) ? 0x1000 : 0;
        if (count != 0) {
            interval.step = 0x1000 / count;
        }
        trail->count = count + 1;
        points[trail->end].position = trail->position;
        points[trail->end].velocity = motion->speedY;
        trail->end++;
        if (trail->end == trail->capacity) {
            trail->end = 0;
        }
        phaseIndex = trail->start;
        if (phaseIndex != trail->end) {
            do {
                points[phaseIndex].phase = phase;
                if (motion->flags & 0x20) {
                    phase -= interval.step;
                    phase &= 0xFFFF;
                } else {
                    phase += interval.step;
                    phase &= 0xFFFF;
                }
                phaseIndex++;
                if (phaseIndex == trail->capacity) {
                    phaseIndex = 0;
                }
            } while (phaseIndex != trail->end);
        }
    } else if (motion->flags & 0x17) {
        motion->state = 3;
    } else {
        motion->state = 2;
    }
    return 1;
}

s32 func_15148AF4(Game175250Trail *trail) {
    s32 index;
    Game175250Motion *motion;
    Game175250Point *points;

    points = trail->points;
    motion = trail->motion;
    index = trail->end;
    do {
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        points[index].velocity -= motion->gravity * frameDelta;
        points[index].position.x += motion->speedX * frameDelta;
        points[index].position.y += points[index].velocity * frameDelta;
        points[index].position.z += motion->speedZ * frameDelta;
    } while (index != trail->start);
    return 1;
}

typedef s32 (*Game175250HitCallback)(void *, f32, f32, f32, f32, void *);
extern Game175250HitCallback D_8008A430[];
extern Game175250HitCallback D_8008A450[];
s32 collisionFindGround(f32 *, u16, f32, void *);

s32 func_15148BA4(Game175250Trail *trail) {
    s32 index;
    Game175250Motion *motion;
    Game175250Point *points;
    Vec3f oldPosition;
    Vec3f position;
    u8 callback;

    motion = trail->motion;
    points = trail->points;
    index = trail->end;
    if (motion->flags & 7) {
        oldPosition = points[trail->start].position;
    }
    do {
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        points[index].velocity -= motion->gravity * frameDelta;
        points[index].position.x += motion->speedX * frameDelta;
        points[index].position.y += points[index].velocity * frameDelta;
        points[index].position.z += motion->speedZ * frameDelta;
    } while (index != trail->start);
    if (motion->flags & 0x17) {
        if (points[trail->start].position.y < oldPosition.y) {
            position.x = points[trail->start].position.x;
            position.y = oldPosition.y;
            position.z = points[trail->start].position.z;
            if (collisionFindGround(&position.x, 0, points[trail->start].position.y,
                                    &trail->collision) != 0) {
                if (trail->collision.kind == 3) {
                    callback = motion->callback24;
                    if (callback != 0 &&
                        D_8008A450[callback](trail, oldPosition.x, oldPosition.y,
                                             oldPosition.z, trail->collision.height,
                                             trail->collision.data) == 0) {
                        return 0;
                    }
                } else {
                    callback = motion->callback23;
                    if (callback != 0 &&
                        D_8008A430[callback](trail, oldPosition.x, oldPosition.y,
                                             oldPosition.z, trail->collision.height,
                                             trail->collision.data) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_15148DE0(Game175250Trail *trail) {
    Game175250Motion *motion;
    Game175250Point *points;
    u16 step;
    u16 value;
    s32 i;

    if (trail->count >= 3) {
        trail->count--;
        points = trail->points;
        motion = trail->motion;
        i = trail->start;
        step = 0x1000 / trail->count;
        value = (motion->flags & 0x20) ? 0x1000 : 0;
        if (--trail->end < 0) {
            trail->end = trail->capacity - 1;
        }
        while (i != trail->end) {
            points[i].phase = value;
            if (motion->flags & 0x20) {
                value -= step;
            } else {
                value += step;
            }
            if (++i == trail->capacity) {
                i = 0;
            }
        }
        return 1;
    }
    return 0;
}
s32 func_15148EF8(Game175250Trail *trail, s32 unused1, s32 unused2, s32 unused3) {
    Game175250Motion *motion;

    motion = trail->motion;
    motion->state = 4;
    return 1;
}

typedef struct Game175250SecondaryPacket {
    f32 field0;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 gravity;
    u8 pad14[4];
    u8 flags;
    u8 type;
    u8 color0;
    u8 color1;
    u8 pad1C[4];
} Game175250SecondaryPacket;

void func_15148F1C(u8 type, f32 x, f32 y, f32 z, s32 extraPoints,
                    s32 yaw, s32 pitch, f32 speed, s16 life, f32 field0,
                    f32 gravity, u8 arg11) {
    f32 amount;
    Game175250PrimaryPacket primary;
    Game175250SecondaryPacket secondary;
    f32 channel0;
    f32 channel1;
    f32 channel2;
    f32 channel3;
    Game175250Render render;

    channel0 = byteAngleSin((u8)pitch);
    channel1 = byteAngleSin((u8)(pitch - 0x40));
    channel2 = byteAngleSin((u8)yaw);
    channel3 = byteAngleSin((u8)(yaw - 0x40));

    primary.active = 1;
    primary.flags = 1;
    secondary.color0 = 0xFF;
    secondary.flags = 8;
    secondary.type = type;
    if (type == 0xA) {
        secondary.flags = 0x28;
    }

    primary.x = x;
    primary.y = y;
    primary.z = z;
    secondary.field0 = field0;
    secondary.gravity = gravity;
    amount = speed * channel0;
    secondary.speedX = amount * channel3;
    secondary.speedY = -speed * channel1;
    secondary.color1 = 0xFF;
    secondary.speedZ = amount * channel2;
    primary.capacity = extraPoints + 3;
    primary.life = life;

    render.otherMode = 0;
    render.geometrySet = 1;
    render.geometryClear = 0x160600;
    render.preset = 3;
    render.combine = 0x10;
    render.otherMode14 = 0x80;
    render.otherMode18 = 0x20;
    render.primColorMode = 0;
    render.envColorMode = 9;
    func_15147DA0(&primary, &secondary, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                  &render, 0, arg11, 1);
}
s32 func_151490C8(Game175250Trail *trail) {
    s32 color;
    Game175250Motion *motion;

    motion = trail->motion;
    color = trail->life * 8;
    if (color >= 0x100) {
        color = 0xFF;
    }
    motion->color1 = color;
    // The ROM tests the stored byte unsigned (andi 0xFF; bgez), so this branch is never taken.
    if ((color & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
void func_15149104(void *trail) {
    func_151478F4(trail);
}

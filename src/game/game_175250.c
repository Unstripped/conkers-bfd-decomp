#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_175250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parametric_elements.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15147EB8
 * - func_1514803C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
    s32 words[7];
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
    u8 pad1C[4];
    s8 state;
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
    u8 pad1E[0x16];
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
    u8 pad2F[0x31];
    Game175250Collision collision;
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

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15147EB8 CURRENT (2122) */
s8 func_15147EB8(void *arg0) {
    u8 *entry = *(u8 **)((u8 *)arg0 + 0x98);
    s8 state = 0;
    u8 index;
    s16 count;
    s32 product;
    u8 *list;
    Vec3i *position;

    index = entry[0x20];
    if (index != 0) {
        if (D_8008A3E0[index](arg0) == 0) {
            state = 1;
        }
    }
    index = entry[0x21];
    if (index != 0 && state == 0) {
        if (D_8008A3F8[index](arg0) == 0) {
            state = 1;
        }
    }
    if ((entry[0x18] & 0x40) && state == 0) {
        count = *(s16 *)((u8 *)arg0 + 0x1C);
        if (count < *(s16 *)(entry + 0x1C)) {
            product = *(s16 *)(entry + 0x1E) * count;
            if (product < entry[0x1B]) {
                entry[0x1B] = product;
            }
        }
    }
    if (state != 0) {
        index = entry[0x22];
        if (index != 0) {
            D_8008A42C[index](arg0, (s32)(state == 0), (s32)state);
        }
    }
    list = *(u8 **)((u8 *)arg0 + 0x94);
    if (*(s8 *)((u8 *)arg0 + 0x2C) > 0) {
        position = (Vec3i *)((u32)list + (u32)(s32)*(s8 *)((u8 *)arg0 + 0x2D) * 0x14U);
        *(Vec3i *)((u8 *)arg0 + 0x54) = *position;
    } else {
        *(f32 *)((u8 *)arg0 + 0x54) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x5C) = 0.0f;
    }
    return (s8)(state == 0);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15147EB8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_175250/func_15147EB8.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_175250/func_1514803C.s")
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

    render.words[0] = 0;
    render.words[1] = 1;
    render.words[2] = 0x160600;
    render.words[3] = 3;
    render.words[4] = 0x10;
    render.words[5] = 0x80;
    render.words[6] = 0x20;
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

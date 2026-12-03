#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BDC20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_lifecycle.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15190898
 * - func_15191520
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
void func_15191B8C(void *, u8);
u8 func_151D8E20(void);

void *func_15190770(void *arg0, s32 extraSize, u8 arg2, s32 arg3) {
    void *result;
    struct {
        void *field_0;
        u8 field_4;
    } data;

    data.field_0 = *(void **)arg0;
    data.field_4 = *(u8 *)((u8 *)*(void **)arg0 + 0x3B);
    func_15191B8C(&data, 0xE);
    result = func_15167A68(0x20, arg3, extraSize + 0x300, 1, arg2, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0((u8 *)result + 0x10, arg0, 0xC);
    *(void **)((u8 *)result + 0x24) = (u8 *)result + 0x30;
    *(void **)((u8 *)result + 0x28) = (u8 *)result + 0x300;
    *(s32 *)((u8 *)result + 0x20) = 0;
    *(f32 *)((u8 *)result + 0x1C) = 0.0f;
    func_100226F0((u8 *)result + 0x30, 0x2D0);
    *(u8 *)((u8 *)result + 0x2C) = func_151D8E20();
    return result;
}
void func_15191400(u8 *);
void func_15190840(void *effect) {
    func_15191400(effect);
    effectNodeDestroyDefault(effect);
}

void func_1519086C(void *effect) {
    func_15191400(effect);
    effectNodeFree(effect);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1BDC20/func_15190898.s")
/* Call context: byteAngleSin: unique active project prototype */
extern s32 frameTicks;

s32 func_15190F9C(u8 *effect) {
    u8 angle;
    f32 second;
    f32 first;
    u8 *state = effect + 0x110;

    effect[0x131] += *(s8 *)(effect + 0x133) * frameTicks;
    effect[0x132] += *(s8 *)(effect + 0x134) * frameTicks;
    angle = effect[0x131] - 0x40;
    first = byteAngleSin(angle);
    second = byteAngleSin(state[0x22] - 0x40);
    *(f32 *)(effect + 0x2C) += ((*(f32 *)(state + 0x28) + *(f32 *)(state + 0x30) * first) - *(f32 *)(effect + 0x2C)) * 0.5f;
    *(f32 *)(effect + 0x30) += ((*(f32 *)(state + 0x2C) + *(f32 *)(state + 0x34) * second) - *(f32 *)(effect + 0x30)) * 0.5f;
    return 1;
}
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A8018, frameDeltaInverse;
extern u8 cameraAngleSine[], cameraAngleCosine[];

void *func_1519108C(u8 *effect, s16 viewIndex) {
    void *vertices;
    void *base;
    f32 cosine;
    f32 sine;
    f32 widthCos;
    f32 heightCos;
    f32 heightSin;
    f32 widthSin;
    f32 neg;
    f32 x;
    f32 sign;
    f32 angle;
    u8 fresh;

    doubleBufferAcquire(effect + 0x100, viewIndex, 0x40, &vertices, &fresh);
    base = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(((void **)(effect + 0x100))[viewIndex], effect + 0xC0, 0x40U);
            func_10022EC0(((u8 **)(effect + 0x100))[viewIndex] + 0x40, effect + 0xC0, 0x40U);
        }
    } else {
        return 0;
    }
    sign = -1.0f;
    x = (*(f32 *)(cameraAngleCosine + viewIndex * 4) * (*(f32 *)(effect + 0x40) - *(f32 *)(effect + 0x34)) -
         (*(f32 *)(effect + 0x48) - *(f32 *)(effect + 0x3C)) * *(f32 *)(cameraAngleSine + viewIndex * 4)) * frameDeltaInverse;
    if (x < 0.0f) {
        sign = 1.0f;
        x = -x;
    }
    angle = *(f32 *)(effect + 0x12C) * sqrtf(x);
    if (D_800A8018 < angle) angle = D_800A8018;
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCos = *(f32 *)(effect + 0x2C) * cosine;
    widthSin = *(f32 *)(effect + 0x2C) * sine;
    heightCos = *(f32 *)(effect + 0x30) * cosine;
    heightSin = *(f32 *)(effect + 0x30) * sine;
    neg = -widthCos;
    *(s16 *)vertices = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * neg);
    *(s16 *)((u8 *)vertices + 2) = (s32)(*(f32 *)(effect + 0x38) + widthSin);
    *(s16 *)((u8 *)vertices + 4) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * neg);
    *(s16 *)((u8 *)vertices + 6) = 0;
    *(s16 *)((u8 *)vertices + 0x10) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x12) = (s32)(*(f32 *)(effect + 0x38) - widthSin);
    *(s16 *)((u8 *)vertices + 0x14) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x16) = 0;
    *(s16 *)((u8 *)vertices + 0x20) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x22) = (s32)(*(f32 *)(effect + 0x38) - widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x24) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x26) = 0;
    *(s16 *)((u8 *)vertices + 0x30) = (s32)(*(f32 *)(effect + 0x34) + *(f32 *)(cameraAngleCosine + viewIndex * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x32) = (s32)(*(f32 *)(effect + 0x38) + widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x34) = (s32)(*(f32 *)(effect + 0x3C) - *(f32 *)(cameraAngleSine + viewIndex * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x36) = 0;
    return base;
}
extern u8 D_800A9D40[];

typedef struct {
    s16 base;
    s16 range;
    u8 pad4[0x10];
} Game1BDC20Delay;
void func_15191400(u8 *effect) {
    s32 i;
    u8 **entry;
    Game1BDC20Delay *delay;
    u8 *state;

    *(f32 *)(effect + 0x1C) = 0.0f;
    *(s32 *)(effect + 0x20) = 0;
    entry = *(u8 ***)(effect + 0x24);
    for (i = 0; i < 0x3C; i++, entry += 3) {
        state = *entry + 0x110;
        if (*entry != 0) {
            *(f32 *)(state) = 0.0f;
            *(f32 *)(state + 4) = 0.0f;
            *(f32 *)(state + 8) = 0.0f;
            delay = (Game1BDC20Delay *)&D_800A9D40[state[0x20] * 0x14];
            effectGeneratedQuadSetCallbacks(*entry, 0xD, 0x12, 0, 0xD);
            *(s16 *)(*entry + 0x1C) = (randomU32() % (u32)(delay->range + 1)) + delay->base;
            *(s32 *)(*entry + 0x58) |= 1;
        }
    }
    func_100226F0(*(void **)(effect + 0x24), 0x2D0);
}
s32 func_1514672C(f32 *);
s32 collisionFindGround(f32 *, u16, f32, void *);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
extern f32 frameDelta, D_800A801C, D_800A8020;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15191520 CURRENT (5362) */
s32 func_15191520(u8 *arg0) {
    f32 dx;
    f32 dz;
    f32 dy;
    s8 alive;
    volatile f32 oldY;
    volatile f32 oldZ;
    volatile f32 oldX;
    f32 position[3];
    f32 *motion;
    f32 damping;
    volatile f32 oldVelocityY;
    volatile f32 acceleration;

    oldY = *(f32 *)(arg0 + 0x38);
    oldX = *(f32 *)(arg0 + 0x110);
    motion = (f32 *)(arg0 + 0x110);
    oldZ = *(f32 *)(arg0 + 0x118);
    alive = 1;
    damping = *(f32 *)(arg0 + 0x120);
    *(f32 *)(arg0 + 0x110) = oldX * (damping * frameDelta);
    *(f32 *)(arg0 + 0x118) = oldZ * (damping * frameDelta);
    oldVelocityY = *(f32 *)(arg0 + 0x114);
    dx = (*(f32 *)(arg0 + 0x110) + oldX) * 0.5f * frameDelta;
    acceleration = *(f32 *)(arg0 + 0x11C) * frameDelta;
    dy = oldVelocityY * frameDelta + acceleration * frameDelta * 0.5f;
    dz = (*(f32 *)(arg0 + 0x118) + oldZ) * 0.5f * frameDelta;
    *(f32 *)(arg0 + 0x114) = oldVelocityY + acceleration;
    *(f32 *)(arg0 + 0x34) += dx;
    *(f32 *)(arg0 + 0x38) = oldY + dy;
    *(f32 *)(arg0 + 0x3C) += dz;
    *(f32 *)(arg0 + 0x40) += dx;
    *(f32 *)(arg0 + 0x44) += dy;
    *(f32 *)(arg0 + 0x48) += dz;
    *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x34) + (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) * motion[6];
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x38) + (*(f32 *)(arg0 + 0x44) - *(f32 *)(arg0 + 0x38)) * motion[6];
    *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x3C) + (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * motion[6];
    position[0] = *(f32 *)(arg0 + 0x34);
    position[1] = oldY - *(f32 *)(arg0 + 0x30);
    position[2] = *(f32 *)(arg0 + 0x3C);
    if (func_1514672C(position) == 0) {
        return 0;
    }
    if (collisionFindGround(position, 0, *(f32 *)(arg0 + 0x38) - *(f32 *)(arg0 + 0x30), (u8 *)motion + 0x38) != 0) {
        position[1] = motion[14];
        if (((u8 *)motion)[0x55] == 3) {
            func_151DBCBC(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * 0.25f,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, arg0[0xC], arg0[1]);
        } else if (randomU32() & 1) {
            particleSplatSpawn(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A801C,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, randomU32() % 41U + 0x50,
                         1, 1, 0, arg0[0xC], arg0[1]);
        } else {
            func_151DAB58(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A8020,
                         arg0[0x5C], position, 1, arg0[0xC], arg0[1]);
        }
        alive = 0;
    }
    return alive;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15191520 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1BDC20/func_15191520.s")
s32 func_1519187C(void *effect) {
    s16 temp_v0;
    s32 temp_lo;

    temp_v0 = *(s16 *)((u8 *)effect + 0x1C);
    if (temp_v0 < *(s16 *)((u8 *)effect + 0x124)) {
        temp_lo = temp_v0;
        temp_lo *= *(s16 *)((u8 *)effect + 0x126);
        if (temp_lo < (s32) *(u8 *)((u8 *)effect + 0x5C)) {
            *(u8 *)((u8 *)effect + 0x5C) = (u8) temp_lo;
        }
    }
    return 1;
}

void func_151918BC(void *effect) {
    u8 *actor;
    u8 *link;
    u8 done;

    link = (u8 *)effect + 0x28;
    actor = *(u8 **)link;
    done = 0;
    if (*(s32 *)actor == 0) {
        done = 1;
    } else if (link[4] != actor[0x3B]) {
        done = 1;
    }
    if (!done && (*(s32 *)(actor + 0x1D4) != 0)) {
        if ((*(u8 *)((u8 *)effect + 0xD) & 1) != 0) {
            *(s16 *)(link + 6) = *(s16 *)((u8 *)effect + 0xE);
            link[8] |= 1;
        } else {
            *(s16 *)(link + 6) = 0x12C;
        }
        done = 1;
        func_15190770(link, 0, *(u8 *)((u8 *)effect + 0xC), *(u8 *)((u8 *)effect + 1));
    }
    if (done) {
        effectNodeDestroy(effect);
    }
}
void effectOwnerLinkMessage(void *, u8, s32 *, u8 *, void *);

void func_15191980(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0xD) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit2;
        }
        if (*((u8 *)arg0 + 0x14) != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *((u8 *)arg0 + 0x18) |= 1;
        *(s16 *)((u8 *)arg0 + 0x16) = 0x64;
    skip:;
    } else if ((arg2 == 0xC) || (arg2 == 0x50) || (arg2 == 0xE)) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit;
        }
        if (*((u8 *)arg0 + 0x14) == ((u8 *)arg1)[4]) {
        hit:
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x4E) {
        effectNodeDestroy(arg0);
    } else {
        effectOwnerLinkMessage(arg1, arg2, (s32 *)((u8 *)arg0 + 0x10), (u8 *)arg0 + 0x14, arg0);
    }
}
void func_15191A84(void *arg0, void *arg1, u8 arg2) {
    u8 *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x28;
    if ((arg2 == 0xC) || (arg2 == 0xE) || (arg2 == 0x50)) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)arg1)[4]) {
        hit:
            effectNodeDestroy(arg0);
        }
    } else if (arg2 == 0x4E) {
        effectNodeDestroy(arg0);
    } else if (arg2 == 0xD) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit2;
        }
        if (temp_a2[4] != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *(u8 *)((u8 *)arg0 + 0xD) |= 1;
        *(s16 *)((u8 *)arg0 + 0xE) = 0x64;
    skip:;
    } else {
        effectOwnerLinkMessage(arg1, arg2, (s32 *)temp_a2, temp_a2 + 4, arg0);
    }
}
void effectBroadcastMessage(s32 *, s32, void *, u8);
extern s32 D_800A8010;

void func_15191B8C(void *target, u8 message) {
    s32 sp1C;

    sp1C = D_800A8010;
    func_151494E0(target, message);
    effectBroadcastMessage(&sp1C, 1, target, message);
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_2062D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151D9014
 * - func_151D9B8C
 * - func_151DB5D0
 * - func_151DBAA8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 func_150A29C8(s32 arg0, s32 arg1);
extern s32 currentLevel;
extern u8 D_800E0A10;
typedef struct {
    u8 values[5];
} Func151D8F30Bytes;
extern Func151D8F30Bytes D_800AB344;

u8 func_151D8E20(void) {
    if ((currentLevel == 0) && (func_150A29C8(0, 0x1C) == 0)) {
        return 0xA;
    }
    return D_800E0A10;
}
typedef struct {
    u8 values[3];
} Func151D8E6CBytes;
extern Func151D8E6CBytes D_800AB340;

u8 func_151D8E6C(void) {
    Func151D8E6CBytes sp1C;

    sp1C = D_800AB340;
    return sp1C.values[func_150ADA20() % 3U];
}
s32 func_151D8EB0(void) {
    return 0x75;
}
s32 func_151D8EBC(void) {
    return 0x1D;
}

s32 func_151D8EC8(void) {
    s32 id;

    if (func_150ADA20() & 1) {
        id = 0x11;
    } else {
        id = 0x93;
    }
    return id & 0xFF;
}
s32 func_151D8EFC(void) {
    s32 id;

    if (func_150ADA20() & 1) {
        id = 0x5A;
    } else {
        id = 0x5B;
    }
    return id & 0xFF;
}
extern f32 D_800AB4B0;
extern s32  frameTicks;
u8 func_151D8F30(void) {
    Func151D8F30Bytes sp20;
    u32 index;

    sp20 = D_800AB344;
    index = func_150ADA20() % 5U;
    return sp20.values[index];
}

s32 func_151D8F7C(void) {
    s32 id;

    if (func_150ADA20() & 1) {
        id = 0x66;
    } else {
        id = 0x67;
    }
    return id & 0xFF;
}
s32 func_151D8FB0(void) {
    return 0x95;
}
s32 func_151D8FBC(void) {
    return 0x9F;
}
s32 func_151D8FC8(void) {
    return 0xB3;
}
s32 func_151D8FD4(void) {
    return 0x75;
}
typedef struct {
    u8 values[4];
} Game2062D0Bytes4;
extern Game2062D0Bytes4 D_800AB34C;
s32 func_151D8FE0(void) {
    Game2062D0Bytes4 sp1C;

    sp1C = D_800AB34C;
    return sp1C.values[func_150ADA20() & 3];
}
typedef struct {
    s32 words[3];
} Game2062D0Vector3;

typedef struct {
    s32 field00;
    s32 field04;
    s16 field08;
    s16 field0A;
    s32 field0C;
    s32 field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, scaleY, scaleX;
    Game2062D0Vector3 position;
    Game2062D0Vector3 vector3C;
    Game2062D0Vector3 vector48;
    f32 field54;
    s32 flags;
    s32 field5C;
    s8 field60, field61, field62, field63, field64, field65;
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game1DC034Packet;

typedef struct Game1D9014Motion {
    f32 size;
    u8 angleX, angleY;
    s8 stepX, stepY;
    f32 amplitudeX, amplitudeY;
    f32 scaleX, scaleY;
    u8 kind, flags;
    u8 pad1A[2];
} Game1D9014Motion;

extern s32 (*D_8008FCD0[])(void);
extern u8 D_800AB330[];
extern f32 D_800A5480;
extern f32 D_800AB43C, D_800AB440, D_800AB444, D_800AB448;
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151D9014 CURRENT (380) */
void *func_151D9014(f32 *arg0, f32 *arg1, s32 arg2, f32 arg3,
                   s32 arg4, s32 arg5, f32 arg6, s32 arg7, f32 arg8,
                   f32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13,
                   s32 arg14, s32 arg15) {
    void *result;
    Game1DC034Packet packet;
    Game1D9014Motion motion;
    s32 mode;
    s32 enabled;
    s32 random2;
    s32 random1;
    s32 mask;

    packet.field1D = D_8008FCD0[((u8 *)&arg2)[3]]();
    if (((u8 *)&arg10)[3] != 0) mode = 0x44;
    else mode = 0x22;
    packet.field08 = (mode << 8) + 3;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field14 = 0;
    packet.field15 = 0;
    packet.field16 = 0;
    packet.field17 = 0xFF;
    packet.field18 = 0;
    packet.field19 = 0;
    packet.field1A = 0;
    packet.field1B = ((u8 *)&arg5)[3];
    packet.field1C = 0xFF;
    packet.position = *(Game2062D0Vector3 *)arg0;
    packet.vector3C = *(Game2062D0Vector3 *)&D_800A5480;
    packet.vector48 = *(Game2062D0Vector3 *)arg1;
    packet.field22 = 1;
    packet.field54 = arg3;
    packet.field24 = 1.0f;
    if (((u8 *)&arg10)[3] != 0) mask = 0x10000;
    else mask = 0;
    if (func_150ADA20() & 1) random1 = 0x80;
    else random1 = 0;
    if (func_150ADA20() & 1) random2 = 0x40;
    else random2 = 0;
    if (((s16 *)&arg4)[1] == -0x63) enabled = 0;
    else enabled = 1;
    if (D_800AB330[((u8 *)&arg2)[3]] != 0) mode = 0x800000;
    else mode = 0;
    packet.flags = mode | enabled | 6 | random2 | random1 | 0xC200 | mask;
    if (((s16 *)&arg4)[1] == -0x63) {
        packet.field0A = 0x12C;
        packet.field1E = 1;
        packet.field20 = 0xFF;
    } else {
        packet.field0A = ((s16 *)&arg4)[1] + 0x12;
        packet.field1E = 0x12;
        packet.field20 = 0xE;
    }
    packet.field60 = 6;
    packet.field61 = 8;
    packet.field64 = -1;
    if (((u8 *)&arg7)[3] != 0) packet.field62 = 0x21;
    else packet.field62 = 0x22;
    packet.field63 = -1;
    packet.field65 = 0;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.field68 = 0;
    packet.field6C = D_800AB43C;
    motion.angleX = func_150ADA20();
    motion.angleY = func_150ADA20();
    if (packet.field1D == 0x40 || packet.field1D == 0x67) {
        motion.size = packet.scaleY = packet.scaleX = arg6 * D_800AB440;
    } else {
        motion.size = packet.scaleY = packet.scaleX = arg6;
    }
    motion.stepX = func_150ADA20() % 6U + 5;
    motion.stepY = func_150ADA20() % 6U + 5;
    motion.amplitudeX = (func_150ADA68() * 0.25f + D_800AB444) * motion.size;
    motion.amplitudeY = (func_150ADA68() * 0.25f + D_800AB448) * motion.size;
    motion.scaleX = arg8;
    motion.kind = ((u8 *)&arg2)[3];
    motion.scaleY = arg9;
    if (((u8 *)&arg12)[3] != 0) enabled = 0;
    else enabled = 1;
    if (((u8 *)&arg13)[3] != 0) mode = 2;
    else mode = 0;
    motion.flags = mode | enabled;
    result = func_15130280(&packet, 1, (struct Game15D730CopyBlock *)arg11,
                          0x1C, ((u8 *)&arg14)[3], arg15);
    if (result != NULL) func_10022EC0((u8 *)result + 0xA8, &motion, 0x1C);
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151D9014 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2062D0/func_151D9014.s")


s32 func_151D9534(u8 *, s32);

s32 func_151D93F4(s32 actor, s32 arg1) {
    s32 result;

    if (func_151D9450((void *)actor, (void *)arg1) != 0) {
        if (func_151D9534((u8 *)actor, arg1) != 0) {
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
s32 func_151D9450(void *actor, void *arg1) {
    typedef struct {
        u8 pad[0x38];
        f32 sizeX;
        f32 sizeY;
        u8 pad40[0x68];
        Game1D9014Motion motion;
    } Local;
    Game1D9014Motion *m;

    m = &((Local *) actor)->motion;
    if (m->flags & 1) {
        return 1;
    }
    m->angleX += m->stepX * frameTicks;
    m->angleY += m->stepY * frameTicks;
    ((Local *) actor)->sizeX = byteAngleSin((u8) (m->angleX - 0x40)) * m->amplitudeX + m->size;
    ((Local *) actor)->sizeY = byteAngleSin((u8) (m->angleY - 0x40)) * m->amplitudeY + m->size;
    return 1;
}
s32 func_1514672C(f32 *);
s32 collisionFindGround(f32 *, u16, f32, void *);
void func_151D9B8C(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
void func_151D9FC0(u8, f32, u8, s32, f32 *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800AB44C, D_800AB450, D_800AB454, D_800AB458, D_800AB45C, D_800AB460;

s32 func_151D9534(u8 *actor, s32 arg1) {
    u8 active;
    f32 point[3];
    f32 damping;
    f32 average;
    Game1D9014Motion *sub;

    active = 1;
    if (*(f32 *)(actor + 0x44) < *(f32 *)(arg1 + 4)) {
        point[0] = *(f32 *)(actor + 0x40);
        point[1] = *(f32 *)(arg1 + 4);
        point[2] = *(f32 *)(actor + 0x48);
        if (func_1514672C(point) == 0) return 0;
        if (collisionFindGround(point, 0, *(f32 *)(actor + 0x44), actor + 0x80) != 0) {
            point[1] = *(f32 *)(actor + 0x80) + 2.0f;
            if (actor[0xC1] & 2) {
                damping = D_800AB44C;
                *(f32 *)(actor + 0x44) = point[1] + *(f32 *)(actor + 0x3C) * D_800AB450;
                *(f32 *)(actor + 0x58) *= damping;
                *(f32 *)(actor + 0x5C) *= D_800AB454;
                *(f32 *)(actor + 0x60) *= damping;
                if (fabsf(*(f32 *)(actor + 0x5C)) < D_800AB458) {
                    *(f32 *)(actor + 0x58) = 0.0f;
                    *(s32 *)(actor + 0x68) &= ~6;
                    *(f32 *)(actor + 0x5C) = 0.0f;
                    *(f32 *)(actor + 0x60) = 0.0f;
                    *(f32 *)(actor + 0x64) = 0.0f;
                }
            } else {
                active = 0;
                average = (*(f32 *)(actor + 0x3C) + *(f32 *)(actor + 0x38)) * 0.5f;
                sub = (Game1D9014Motion *)(actor + 0xA8);
                if (actor[0x9D] == 3) {
                    func_151D9FC0(sub->kind, sub->scaleY * average,
                        actor[0x2B], (s32)(actor + 0x84), point, actor[0xC], actor[1]);
                } else if (func_150ADA20() & 1) {
                    func_151D9B8C(sub->kind, average * D_800AB45C * sub->scaleX,
                        actor[0x2B], (s32)(actor + 0x84), point, 0x64, 0, 1, 0, actor[0xC], actor[1]);
                } else {
                    func_151DAB58(sub->kind, average * D_800AB460 * sub->scaleX,
                        actor[0x2B], point, 1, actor[0xC], actor[1]);
                }
            }
        }
    }
    return active;
}
typedef struct {
    u32 values[7];
} Game2062D0Septuple;

extern Game2062D0Septuple D_800AB350;

u8 func_151D97A8(void) {
    Game2062D0Septuple sp1C;

    sp1C = D_800AB350;
    return sp1C.values[func_150ADA20() % 7U];
}

typedef struct {
    u32 values[3];
} Game2062D0Triple;

typedef union {
    u32 values[4];
    u64 alignment;
} Game2062D0Quad;

extern Game2062D0Triple D_800AB36C;
extern Game2062D0Triple D_800AB378;
extern Game2062D0Triple D_800AB3A8;
extern Game2062D0Triple D_800AB3BC;
extern Game2062D0Triple D_800AB3CC;
extern Game2062D0Quad D_800AB3D8;

u8 func_151D9820(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB36C;
    return sp1C.values[func_150ADA20() % 3U];
}
u8 func_151D9878(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB378;
    return sp1C.values[func_150ADA20() % 3U];
}
typedef struct Game2062D0Pair {
    s32 values[2];
} Game2062D0Pair;

extern Game2062D0Pair D_800AB384;

u8 func_151D98D0(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB384;
    index = func_150ADA20() % 2U;
    return sp20.values[index];
}
extern Game2062D0Pair D_800AB38C;

u8 func_151D9918(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB38C;
    index = func_150ADA20() % 2U;
    return sp20.values[index];
}
typedef struct Game2062D0Quint {
    u32 values[5];
} Game2062D0Quint;

extern Game2062D0Quint D_800AB394;

u8 func_151D9960(void) {
    Game2062D0Quint sp1C;

    sp1C = D_800AB394;
    return sp1C.values[func_150ADA20() % 5U];
}
u8 func_151D99C8(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3A8;
    return sp1C.values[func_150ADA20() % 3U];
}
extern Game2062D0Pair D_800AB3B4;

u8 func_151D9A20(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB3B4;
    index = func_150ADA20() % 2U;
    return sp20.values[index];
}
u8 func_151D9A68(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3BC;
    return sp1C.values[func_150ADA20() % 3U];
}
typedef union Game2062D0Word {
    s32 value;
    u8 bytes[4];
} Game2062D0Word;

extern s32 D_800AB3C8;

u8 func_151D9AC0(void) {
    Game2062D0Word word;

    word.value = D_800AB3C8;
    return word.bytes[3];
}
u8 func_151D9ADC(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3CC;
    return sp1C.values[func_150ADA20() % 3U];
}
u8 func_151D9B34(void) {
    Game2062D0Quad sp20;
    s32 pad;

    sp20 = D_800AB3D8;
    return sp20.values[func_150ADA20() & 3];
}
typedef struct {
    s32 flags;
    s16 lifetime;
    u8 kind, field7;
    s32 field8, fieldC;
    u8 color, alpha, r, g, b, field15, field16, field17;
    s32 mode, field1C;
    u8 field20, pad21;
    s16 field22, field24;
    u8 pad26[2];
} Game2062D0Particle;
typedef struct {
    s16 timer;
    u8 pad2[2];
    f32 size;
    Vec3f direction;
    u8 color, mode, kind, pad17;
} Game2062D0Secondary;
extern s32 (*D_8008FD04[])(void);
extern u8 D_800AB330[];
extern Vec3f D_800AB3E8;
void *func_10022EC0(void *, const void *, u32);
void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
f32 func_15144A74(void *, void *);
s32 func_15144E80(void *, void *, void *, void *);
s32 vec3Normalize(Vec3f *, Vec3f *, f32 *, f32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151D9B8C CURRENT (4763) */
void func_151D9B8C(u8 arg0, f32 arg1, s32 arg2, s32 arg3, f32 *arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    Game2062D0Particle particle;
    s32 timed;
    Vec3f first, second, normal, up;
    s32 mode;
    Game2062D0Secondary secondary;
    s32 random2;
    s32 random1;
    s32 random3;
    void *object;

    particle.field22 = 32;
    particle.field24 = 7;
    particle.kind = D_8008FD04[arg0]();
    timed = (s16)arg5 == -1 ? 0 : 1;
    mode = D_800AB330[arg0] != 0 ? 0x20000 : 0;
    particle.flags = mode | timed | 0xF700;
    if ((s16)arg5 == -1) particle.lifetime = 300;
    else particle.lifetime = (s16)arg5;
    particle.field8 = 0;
    particle.fieldC = 0;
    particle.alpha = 255;
    particle.b = 0;
    particle.g = 0;
    particle.r = 0;
    particle.field15 = 255;
    particle.color = (u8)arg2;
    timed = (u8)arg6 ? 2 : 3;
    mode = 0x22;
    if ((u8)arg7) mode = 0x3B;
    particle.mode = (mode << 16) + timed;
    particle.field7 = 0;
    particle.field16 = 0;
    particle.field17 = 7;
    particle.field20 = 255;
    particle.field1C = 0;
    random1 = func_150ADA20();
    random2 = func_150ADA20();
    random3 = func_150ADA20();
    timed = (u8)arg7 ? 3 : 0;
    mode = (u8)arg7 ? 255 : 0;
    if (func_1513C650((s32)&particle, 0, 0, arg3, arg4[0], arg4[1], arg4[2],
                     arg1, arg1, random1 & 255, ((random3 & 1) * 2) + (random2 & 1),
                     timed, mode, 0, (u8)arg9, arg10) != NULL && (u8)arg8 &&
        func_15144E80((void *)arg3, &first, &second, &normal) != 0) {
        up = D_800AB3E8;
        vec3Normalize(&normal, &normal, NULL, NULL);
        if (func_15144A74(&normal, &up) < -0.5f) {
            secondary.timer = 0;
            timed = (s16)arg5;
            secondary.size = arg1 * 4.5f;
            secondary.direction = *(Vec3f *)arg4;
            secondary.color = (u8)arg2;
            secondary.mode = (u8)arg7;
            secondary.kind = arg0;
            if ((s16)arg5 == -1) timed = 300;
            mode = (s16)arg5 == -1 ? 0 : 1;
            object = effectTimedCreate((s16)timed, -1, 0x4A, -1, mode, 0, 0x18, (u8)arg9, arg10);
            if (object != NULL) func_10022EC0((u8 *)object + 0x28, &secondary, 0x18);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151D9B8C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2062D0/func_151D9B8C.s")
f32 func_150ADA68(void);
void *func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32,
                   f32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A5480;
extern f32 D_800AB464;
extern f32 D_800AB468;

void func_151D9EB0(u8 *effect) {
    u8 *emitter;

    *(s16 *)(effect + 0x28) =
        (s16)(*(s16 *)(effect + 0x28) - frameTicks);
    if (*(s16 *)(effect + 0x28) < 0) {
        emitter = effect + 0x28;
        func_151D9014((f32 *)(emitter + 8), &D_800A5480,
                       (s32)emitter[0x16],
                       (func_150ADA68() * D_800AB464) + D_800AB468,
                       (func_150ADA20() % 41U) + 0x23,
                       (s32)emitter[0x14], *(f32 *)(emitter + 4), 0,
                       1.0f, 1.0f, (s32)emitter[0x15], 0, 1, 0,
                       (s32)effect[0xC], (s32)effect[1]);
        *(s16 *)emitter =
            (s16)((func_150ADA20() % 111U) + 0x1E);
    }
}
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
void *func_151DA08C(u8, f32, f32, u8, s16, s32, f32 *, s32, s32);
extern f32 D_800AB46C;

void func_151D9FC0(u8 kind, f32 size, u8 selector, s32 geometry, f32 *position,
                   u8 arg5, s32 arg6) {
    func_151DBCBC(kind, size * 0.5f, selector, geometry, position, arg5, arg6);
    if ((kind != 5) && (kind != 2)) {
        func_151DA08C(kind, size * D_800AB46C, 1.01f, selector, 0x64,
                      geometry, position, arg5, arg6);
    }
}
typedef struct Game1DBE80Packet {
    s8 type;
    s8 mode;
    s16 flags;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 scaleX;
    f32 scaleY;
    s32 position[3];
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 magnitude;
    f32 field38;
    f32 field3C;
    s32 field40;
    u8 selector;
    u8 flag45;
    u8 flag46;
    u8 flag47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} Game1DBE80Packet;

typedef struct Game1DA368Motion {
    u8 angle0, angle1;
    s8 speed0, speed1;
    f32 amplitude0, amplitude1;
    f32 phase, center, decay;
    u8 kind;
} Game1DA368Motion;

void *func_151DA08C(u8 kind, f32 size, f32 decay, u8 selector, s16 lifetime, s32 geometry, f32 *position, s32 arg7, s32 arg8) {
    void *result;
    Game1DBE80Packet packet;
    Game1DA368Motion motion;

    motion.angle0 = 0;
    motion.angle1 = 0;
    motion.center = size;
    motion.speed0 = func_150ADA20() % 5U + 2;
    motion.speed1 = func_150ADA20() % 5U + 2;
    motion.amplitude0 = (func_150ADA68() * 0.2f + 0.1f) * motion.center;
    motion.amplitude1 = (func_150ADA68() * 0.2f + 0.1f) * motion.center;
    motion.kind = kind;
    motion.phase = 0.0f;
    packet.type = D_8008FD04[kind]();
    packet.flags = 3;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.alpha = 0xFF;
    packet.scaleX = packet.scaleY = size;
    *(Game2062D0Vector3 *)packet.position = *(Game2062D0Vector3 *)position;
    packet.field40 = 0x0CDC0008;
    packet.magnitude = 1.0f;
    packet.field38 = 1.0f;
    packet.field3C = 1.0f;
    packet.field28 = 0.0f;
    packet.field2C = 0.0f;
    packet.field30 = 0.0f;
    if (lifetime == -1) {
        packet.duration = 0x12C;
        motion.decay = 1.0f;
        packet.field54 = 1;
        packet.field56 = 0xFF;
    } else {
        packet.duration = lifetime;
        packet.field40 = 0x0CDC0009;
        motion.decay = decay;
        if (lifetime >= 0x100) {
            packet.field54 = 0xFF;
        } else {
            packet.field54 = lifetime;
        }
        if (lifetime >= 0x100) {
            packet.field56 = 1;
        } else {
            packet.field56 = 0xFF / lifetime;
        }
    }
    packet.selector = selector;
    packet.flag45 = 0xFF;
    packet.mode = 0;
    packet.flag46 = 4;
    packet.flag47 = 5;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    result = func_1513D668((s32)&packet, 0, 0xE, 0x13, 0, (func_150ADA20() & 1) + (func_150ADA20() & 1),
                           func_150ADA20() & 0xFF, 500.0f, 500.0f, 0, geometry, 0, 0x1C, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x128, &motion, 0x1C);
    }
    return result;
}
void *func_151DB5D0(s32, f32 *, f32 *, f32, f32, f32, f32,
                    s32, s32, s32, s32, s32, s32, s32);
extern f32 frameDelta;


typedef struct Game1DA368Owner {
    u8 pad0, owner;
    u8 pad2[0xA];
    u8 priority;
    u8 padD[0x1F];
    f32 sizeX, sizeY;
    Vec3f position;
    u8 pad40[0xE8];
    Game1DA368Motion motion;
} Game1DA368Owner;

s32 func_151DA368(Game1DA368Owner *arg0) {
    Game1DA368Motion *motion;

    motion = &arg0->motion;
    motion->angle0 += motion->speed0 * frameTicks;
    motion->angle1 += motion->speed1 * frameTicks;
    arg0->sizeX = byteAngleSin(motion->angle0 - 0x40) * motion->amplitude0 + motion->center;
    arg0->sizeY = byteAngleSin(motion->angle1 - 0x40) * motion->amplitude1 + motion->center;
    {
        f32 average;
        Vec3f position;
        Vec3f velocity;
        s16 angle;
        s16 lifetime;
        f32 radius;
        f32 speed;

        motion->phase += (0.15f + func_150ADA68() * 0.1f) * frameDelta;
        average = (arg0->sizeX + arg0->sizeY) * 0.5f;
        if (motion->phase > 1.0f) {
            do {
                {
                    f32 cosine;
                    f32 sine;

                    angle = func_150ADA20() & 0xFF;
                    radius = func_150ADA68() * (average * 500.0f);
                    cosine = byteAngleSin(angle - 0x40);
                    sine = byteAngleSin(angle);
                    position.x = arg0->position.x + sine * radius;
                    position.y = arg0->position.y + -3.5f;
                    position.z = arg0->position.z + cosine * radius;
                }
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                lifetime = (func_150ADA20() % 51U) + 0x96;
                speed = func_150ADA68();
                func_151DB5D0(motion->kind, &position.x, &velocity.x, average * 471.0f,
                              ((speed * 154.0f) + 10106.0f) * 0.0001f,
                              1.0f, ((func_150ADA68() * 25.0f) + -50.0f) * 0.001f,
                              lifetime, 0x9B, lifetime, 0xFF / lifetime, 1, arg0->priority, arg0->owner);
                motion->phase -= 1.0f;
            } while (motion->phase > 1.0f);
        }
    }
    return 1;
}

s32 func_151DA6A8(u8 *effect) {
    s32 ticks;
    Game1DA368Motion *motion;

    if (*(s32 *)((u8 *)effect + 0x58) & 1) {
        motion = (Game1DA368Motion *)(effect + 0x128);
        ticks = frameTicks;
        while (ticks--) {
            motion->center *= motion->decay;
        }
    }
    return 1;
}


typedef struct {
    Game2062D0Vector3 position;
    s16 lifetime, kind;
    s32 enabled;
    s8 mode, variant;
    u8 pad16[2];
    s32 field18;
} Game1DA6F8Descriptor;

typedef struct {
    f32 magnitude;
    Game2062D0Vector3 vector;
    f32 scale, decay;
    u8 flags, mode, alpha, variant;
    s16 field1C, field1E;
} Game1DA6F8Config;

typedef struct {
    f32 scaleX, scaleY;
    u8 kind;
    u8 pad9[3];
} Game1DA6F8Extension;

typedef struct {
    s32 words[7];
    u8 field1C, field1D;
    u8 pad1E[2];
} Game1DA6F8Preset;

typedef struct {
    u8 pad0[0x98];
    u8 *data;
} Game1DA6F8Object;

void *func_10022EC0(void *, const void *, u32);
extern u8 D_800AB3F4[], D_800AB404[], D_800AB330[];
extern f32 D_800AB498;

void *particleSpawn(Game2062D0Vector3 *position, Game2062D0Vector3 *velocity,
                    f32 scale, s16 lifetime, u8 arg4, f32 magnitude, s32 arg6,
                    u8 arg7, f32 scaleX, f32 scaleY, u8 arg10, u8 kind,
                    s32 arg12, s16 arg13, s16 arg14, s32 arg15,
                    u8 arg16, s32 arg17) {
    Game1DA6F8Object *result;
    Game1DA6F8Descriptor descriptor;
    Game1DA6F8Config config;
    Game1DA6F8Extension extension;
    s32 mode0;
    s32 mode1;
    s32 flagA;
    s32 flagB;
    Game1DA6F8Preset preset;

    descriptor.variant = arg6;
    descriptor.position = *position;
    descriptor.lifetime = lifetime + 0x10;
    descriptor.kind = 0x35;
    descriptor.enabled = 1;
    descriptor.mode = -1;
    descriptor.field18 = arg15;
    config.magnitude = magnitude;
    config.vector = *velocity;
    config.scale = scale;
    config.decay = D_800AB498;
    flagA = D_800AB404[kind] != 0 ? 0x20 : 0;
    flagB = D_800AB330[kind] != 0 ? 0x80 : 0;
    config.flags = flagB | 8 | flagA | 0x40;
    config.mode = D_800AB3F4[kind];
    config.alpha = 0xFF;
    config.variant = arg4;
    config.field1C = arg13;
    config.field1E = arg14;
    if (arg7 != 0) {
        mode0 = 7;
        config.flags |= 3;
        mode1 = 4;
    } else {
        mode0 = 0;
        mode1 = 0;
    }
    extension.kind = kind;
    extension.scaleX = scaleX;
    extension.scaleY = scaleY;
    {
        s32 extraA;
        s32 extraB;

        preset.words[0] = 0;
        preset.words[1] = 0x220005;
        preset.words[2] = 0x50600;
        preset.words[3] = 3;
        preset.words[4] = 0x46;
        preset.words[5] = 0x80;
        preset.words[6] = 0x20;
        preset.field1C = 0;
        preset.field1D = 0xC;
        if (arg10 != 0) {
            extraB = 2;
            extraA = 0xFF;
        } else {
            extraB = 0;
            extraA = 0;
    }
    result = func_15147DA0(&descriptor, &config, 0x10, 1, 0, 0,
                           mode0, mode1, 0, extraB, extraA, &preset,
                           arg12, arg16, arg17);
    }
    if (result != NULL) {
        func_10022EC0(result->data + 0x48, &extension, 0xC);
    }
    return result;
}

void func_151D9B8C(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
typedef struct {
    f32 x;
    u8 pad4[4];
    f32 z;
    u8 padC[8];
} Game2062D0Position;

typedef struct {
    f32 magnitude;
    u8 pad4[0x17];
    u8 field1B;
    u8 pad1C[4];
    s8 field20;
    u8 pad21[0x27];
    Game1DA6F8Extension extension;
} Game1DA938Effect;
s32 func_151DA938(u8 *owner, s32 arg1, s32 arg2, s32 arg3, f32 height,
                   s32 geometry) {
    Game1DA6F8Extension *extension;
    s32 random;
    f32 position[3];
    Game2062D0Position *base;
    Game1DA938Effect *effect;

    base = *(Game2062D0Position **)(owner + 0x94);
    effect = *(Game1DA938Effect **)(owner + 0x98);
    position[0] = base[*(s8 *)(owner + 0x2D)].x;
    position[1] = height + 2.0f;
    position[2] = base[*(s8 *)(owner + 0x2D)].z;
    extension = &effect->extension;
    random = func_150ADA20();
    if (random & 1) {
        func_151D9B8C(extension->kind, effect->magnitude * 3.0f * extension->scaleX,
                       effect->field1B, geometry, position, 0x64, 0, 1, 0,
                       owner[0xC], owner[1]);
    } else {
        func_151DAB58(extension->kind, effect->magnitude * 1.1f * extension->scaleX,
                       effect->field1B, position, 1, owner[0xC], owner[1]);
    }
    effect->field20 = 4;
    return 1;
}
void func_151D9FC0(u8, f32, u8, s32, f32 *, u8, s32);

s32 func_151DAA88(void *effect, s32 arg1, s32 arg2, s32 arg3, f32 height,
                  s32 geometry) {
    typedef struct {
        f32 field_0;
        u8 pad_4[4];
        f32 field_8;
        u8 pad_C[8];
    } Entry;
    u8 *state;
    Entry *table;
    f32 position[3];

    table = *(Entry **)((u8 *)effect + 0x94);
    state = *(u8 **)((u8 *)effect + 0x98);
    position[0] = table[*(s8 *)((u8 *)effect + 0x2D)].field_0;
    position[1] = height;
    position[2] = table[*(s8 *)((u8 *)effect + 0x2D)].field_8;
    func_151D9FC0(state[0x50], *(f32 *)(state + 0x4C) *
                    (*(f32 *)state * 11.0f), state[0x1B], geometry, position,
                    *(u8 *)((u8 *)effect + 0xC), *(u8 *)((u8 *)effect + 1));
    state[0x20] = 4;
    return 1;
}
typedef struct Game1DAB58Packet {
    u8 kind, mode;
    s16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 field8, fieldC;
    u8 color[4];
    f32 scaleX, scaleY;
    Game2062D0Vector3 position;
    f32 direction[3];
    f32 scale[3];
    s32 field40;
    u8 variant, alpha, field46, field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54, field56;
} Game1DAB58Packet;

typedef struct Game1DAB58Extension {
    u8 phase;
    s8 step;
    u8 pad2[2];
    f32 scaleX, scaleY;
} Game1DAB58Extension;

extern s32 (*D_8008FCD0[])(void);
extern u8 defaultVertexColors[0x28];
extern f32 D_800AB4A0, D_800AB4A4, D_800AB4A8, D_800AB4AC;
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void func_151DAB58(u8 kind, f32 size, u8 selector, f32 *position, s32 arg4, u8 arg5, s32 arg6) {
    s32 resource;
    Game1DAB58Packet packet;
    Game1DAB58Extension extension;
    s32 mode;
    s32 flags;
    u8 *effect;

    packet.kind = D_8008FCD0[kind]();
    if (((u8 *)&arg4)[3] != 0) {
        mode = 0x3B;
    } else {
        mode = 0x22;
    }
    packet.flags = (mode << 8) + 3;
    packet.lifetime = 0x64;
    packet.color[2] = 0;
    packet.color[1] = 0;
    packet.color[0] = 0;
    packet.color[3] = 0xFF;
    packet.variant = selector;
    packet.alpha = 0xFF;
    packet.position = *(Game2062D0Vector3 *)position;
    if (D_800AB330[kind] != 0) {
        mode = 0x40000000;
    } else {
        mode = 0;
    }
    packet.field40 = mode | 0x0CDC0009;
    packet.direction[0] = 0.0f;
    packet.direction[1] = 0.0f;
    packet.direction[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.scaleY = size;
    packet.scaleX = size;
    packet.field46 = 0;
    packet.field47 = 7;
    extension.phase = 0;
    extension.step = (func_150ADA20() % 3U) + 6;
    extension.scaleX = func_150ADA68() * D_800AB4A0 + D_800AB4A4;
    extension.scaleY = func_150ADA68() * D_800AB4A8 + D_800AB4AC;
    packet.mode = 0;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    packet.field54 = 0x20;
    packet.field56 = 7;
    if (func_150ADA20() & 1) {
        flags = 1;
    } else {
        flags = 0;
    }
    mode = (u8)arg4;
    if (mode != 0) {
        resource = 3;
    } else {
        resource = 0;
    }
    if (mode != 0) {
        mode = 0xFF;
    } else {
        mode = 0;
    }
    effect = func_1513D2F0(&packet, defaultVertexColors, 0, 0x14, 0, 0xE,
                           flags | 2, resource, mode, 0xC, (u8)arg5, arg6);
    if (effect != 0) {
        func_10022EC0(effect + 0x110, &extension, 0xC);
    }
}
/* Call context: byteAngleSin: unique active project prototype */

s32 func_151DADA0(void *effect) {
    typedef struct {
        u8 pad[0x4C];
        f32 sizeX;
        f32 sizeY;
        u8 pad54[0xBC];
        Game1DAB58Extension extension;
    } Local;
    Local *a = effect;
    Game1DAB58Extension *m = &a->extension;
    f32 s;

    s = byteAngleSin((u8)((m->phase += m->step * frameTicks) - 0x40));
    a->sizeX = m->scaleX * s + 1.0f;
    a->sizeY = D_800AB4B0 - m->scaleY * s;
    return 1;
}
typedef struct Game2062D0MeshVertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game2062D0MeshVertex;

typedef struct Game2062D0QuadMesh {
    u8 pad0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 pad40[0xC];
    f32 scaleMultiplier;
    f32 heightMultiplier;
    u8 pad54[0x6C];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game2062D0QuadMesh;

void func_151D5D60(void *, s16, s32, void **, u8 *);
extern f32 cameraAngleSine[];
extern f32 cameraAngleCosine[];
void *func_151DAE28(Game2062D0QuadMesh *quad, s16 index) {
    Game2062D0MeshVertex *vertices;
    void *result;
    f32 scale;
    f32 height;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    func_151D5D60(quad->buffers, index, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(quad->buffers[index], quad->templateData, 0x40);
            func_10022EC0(quad->buffers[index] + 0x40, quad->templateData, 0x40);
        }
    } else {
        return 0;
    }
    scale = quad->scale * quad->scaleMultiplier;
    height = quad->height * quad->heightMultiplier;
    offsetZ = cameraAngleSine[index] * scale;
    offsetX = cameraAngleCosine[index] * scale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(quad->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)quad->y;
    vertices[0].z = vertices[3].z = (s32)(quad->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(quad->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(quad->y + height);
    vertices[1].z = vertices[2].z = (s32)(quad->z + offsetZ);
    return result;
}
void func_151DB004(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x15) = 0;
    *(s8 *)((u8 *)packet + 0x16) = 0;
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x19) = 0;
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB068(void *packet) {
    s8 startValue;
    s8 endValue;

    startValue = (func_150ADA20() % 56U) + 0x64;
    *(s8 *)((u8 *)packet + 0x15) = startValue;
    *(s8 *)((u8 *)packet + 0x14) = startValue;
    *(s8 *)((u8 *)packet + 0x16) = 0;
    endValue = (func_150ADA20() % 46U) + 0xB4;
    *(s8 *)((u8 *)packet + 0x19) = endValue;
    *(s8 *)((u8 *)packet + 0x18) = endValue;
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB0CC(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x16) = 0;
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB15C(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x16) = 0;
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB1EC(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x16) = 0;
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB27C(void *packet) {
    *(u8 *)((u8 *)packet + 0x14) = 0xFF;
    *(u8 *)((u8 *)packet + 0x15) = 0xFF;
    *(u8 *)((u8 *)packet + 0x16) = 0xFF;
    *(u8 *)((u8 *)packet + 0x18) = 0xB4;
    *(u8 *)((u8 *)packet + 0x19) = 0xC8;
    *(u8 *)((u8 *)packet + 0x1A) = 0xC8;
}
void func_151DB2A8(void *packet) {
    *(u8 *)((u8 *)packet + 0x14) = 0;
    *(u8 *)((u8 *)packet + 0x15) = 0xC8;
    *(u8 *)((u8 *)packet + 0x16) = 0;
    *(u8 *)((u8 *)packet + 0x18) = 0;
    *(u8 *)((u8 *)packet + 0x19) = 0xC8;
    *(u8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB2CC(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = 0;
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x16) = 0;
    *(s8 *)((u8 *)packet + 0x18) = 0;
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x1A) = 0;
}
void func_151DB330(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 21U) + 0x5F);
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 21U) + 0x5F);
    *(s8 *)((u8 *)packet + 0x16) = (s8) ((func_150ADA20() % 11U) + 0x2D);
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() & 0xF) + 0x3A);
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() & 0xF) + 0x3C);
    *(s8 *)((u8 *)packet + 0x1A) = (s8) ((func_150ADA20() % 11U) + 0x19);
}
void func_151DB3D8(void *packet) {
    s8 startValue;
    s8 endValue;

    *(s8 *)((u8 *)packet + 0x14) = 0;
    startValue = (func_150ADA20() % 56U) + 0x50;
    *(s8 *)((u8 *)packet + 0x16) = startValue;
    *(s8 *)((u8 *)packet + 0x15) = startValue;
    *(s8 *)((u8 *)packet + 0x18) = 0;
    endValue = (func_150ADA20() % 46U) + 0xB4;
    *(s8 *)((u8 *)packet + 0x1A) = endValue;
    *(s8 *)((u8 *)packet + 0x19) = endValue;
}
void func_151DB43C(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x15) = 0;
    *(s8 *)((u8 *)packet + 0x16) = (s8) ((func_150ADA20() % 56U) + 0x50);
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 46U) + 0xB4);
    *(s8 *)((u8 *)packet + 0x19) = 0;
    *(s8 *)((u8 *)packet + 0x1A) = (s8) ((func_150ADA20() % 46U) + 0xB4);
}
void func_151DB4CC(void *packet) {
    *(s8 *)((u8 *)packet + 0x14) = (s8) ((func_150ADA20() % 56U) + 0xC8);
    *(s8 *)((u8 *)packet + 0x15) = (s8) ((func_150ADA20() % 56U) + 0xC8);
    *(s8 *)((u8 *)packet + 0x16) = (s8) ((func_150ADA20() % 56U) + 0xC8);
    *(s8 *)((u8 *)packet + 0x18) = (s8) ((func_150ADA20() % 56U) + 0xC8);
    *(s8 *)((u8 *)packet + 0x19) = (s8) ((func_150ADA20() % 56U) + 0xC8);
    *(s8 *)((u8 *)packet + 0x1A) = (s8) ((func_150ADA20() % 56U) + 0xC8);
}


typedef struct Game1DB5D0Extension {
    u8 flags;
    u8 pad1[3];
    f32 scale;
    s8 angleX, angleY, angleZ;
    s8 stepX, stepY, stepZ;
    u8 padE[2];
    Vec3f amplitude;
} Game1DB5D0Extension;

extern void (*D_8008FD38[])(void *);
extern f32 D_800AB4B4, D_800AB4B8, D_800AB4BC;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151DB5D0 CURRENT (2232) */
void *func_151DB5D0(s32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4,
                    f32 arg5, f32 arg6, s32 arg7, s32 arg8, s32 arg9,
                    s32 arg10, s32 arg11, s32 arg12, s32 arg13) {
    Game1DC034Packet packet;
    void *result;
    Game1DB5D0Extension extension;
    s32 random2;
    s32 timed;
    s32 mode;
    register s32 random1;

    timed = ((u8 *)&arg11)[3] != 0 ? 1 : 0;
    mode = arg5 == 1.0f ? 0 : 2;
    extension.flags = mode | timed;
    extension.scale = arg5;
    extension.angleX = 0;
    extension.angleY = 0;
    extension.angleZ = 0;
    if (((u8 *)&arg11)[3] != 0) {
        extension.stepX = func_150ADA20() % 7U - 3;
        extension.stepY = func_150ADA20() % 7U - 3;
        extension.stepZ = func_150ADA20() % 7U - 3;
        extension.amplitude.x = (func_150ADA68() * D_800AB4B4 + D_800AB4B4) * arg3;
        extension.amplitude.y = (func_150ADA68() * D_800AB4B8 + D_800AB4B8) * arg3;
        extension.amplitude.z = (func_150ADA68() * D_800AB4BC + D_800AB4BC) * arg3;
    } else {
        extension.stepX = 0;
        extension.stepY = 0;
        extension.stepZ = 0;
        extension.amplitude = *(Vec3f *)&D_800A5480;
    }
    D_8008FD38[((u8 *)&arg0)[3]](&packet);
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0x9F0600;
    if (((s16 *)&arg7)[1] == -1) packet.field0A = 300;
    else packet.field0A = ((s16 *)&arg7)[1];
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field17 = 255;
    packet.field1C = 255;
    packet.scaleX = arg3;
    packet.scaleY = arg3;
    packet.field1B = ((u8 *)&arg8)[3];
    packet.position = *(Game2062D0Vector3 *)arg1;
    packet.vector3C = *(Game2062D0Vector3 *)&D_800A5480;
    packet.vector48 = *(Game2062D0Vector3 *)arg2;
    packet.field54 = arg6;
    packet.field1E = ((s16 *)&arg9)[1];
    packet.field20 = ((s16 *)&arg10)[1];
    if (((s16 *)&arg7)[1] == -1) packet.field22 = 1;
    else packet.field22 = ((s16 *)&arg7)[1];
    packet.field24 = arg4;
    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
    random2 = (func_150ADA20() & 1) ? 0x40 : 0;
    timed = ((s16 *)&arg7)[1] == -1 ? 0 : 1;
    mode = ((u8 *)&arg11)[3] != 0 ? 0x1000 : 0;
    packet.flags = mode | timed | 6 | random2 | random1 | 0xCE00 | 0x40000 | 0x800000;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.field62 = 5;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 0;
    packet.field5C = 0;
    packet.field66 = 255;
    packet.field68 = 1000;
    packet.field6C = 1000.0f;
    result = func_15130280(&packet, 1, NULL, 0x1C, ((u8 *)&arg12)[3], arg13);
    if (result != NULL) func_10022EC0((u8 *)result + 0xA8, &extension, 0x1C);
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151DB5D0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2062D0/func_151DB5D0.s")
/* Call context: func_15131918: unique active project prototype */
/* Call context: byteAngleSin: unique active project prototype */
void func_15131918(void *, f32);

typedef struct {
    u8 flags;
    u8 pad1[3];
    f32 unk4;
    u8 angle[3];
    u8 speed[3];
    u8 padE[2];
    f32 scale[3];
} Game2062D0Motion;

typedef struct {
    u8 pad0[0x4C];
    f32 out[3];
    u8 unk58[0x50];
    Game2062D0Motion motion;
} Game2062D0Owner;

s32 func_151DB97C(Game2062D0Owner *effect, s32 arg1) {
    Game2062D0Motion *m = &effect->motion;
    f32 sineZ;
    f32 sineY;
    f32 sineX;

    if (m->flags & 2) {
        func_15131918(effect->unk58, m->unk4);
    }
    if (m->flags & 1) {
        m->angle[0] += m->speed[0] * frameTicks;
        m->angle[1] += m->speed[1] * frameTicks;
        m->angle[2] += m->speed[2] * frameTicks;
        sineX = byteAngleSin(m->angle[0] - 0x40);
        sineY = byteAngleSin(m->angle[1] - 0x40);
        sineZ = byteAngleSin(m->angle[2] - 0x40);
        effect->out[0] = m->scale[0] * sineX;
        effect->out[1] = m->scale[1] * sineY;
        effect->out[2] = m->scale[2] * sineZ;
    }
    return 1;
}

typedef struct {
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    Game2062D0Vector3 vector;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s16 field58;
    s16 field5A;
    s16 field5C;
    s16 field5E;
    u8 field60;
    u8 pad61[3];
    f32 field64;
    s16 field68;
    s16 field6A;
    s32 field6C;
} Game2062D0Params;

void particleBurstEmit(s16 *, void *, s32, s32, s32);
extern f32 D_800AB4C0;
extern f32 D_800AB4C4;
extern f32 D_800AB4C8;
extern f32 D_800AB4CC;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151DBAA8 CURRENT (630) */
void func_151DBAA8(Game2062D0Vector3 *arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    Game2062D0Params params;

    params.vector = *arg0;
    params.field50 = (s16) arg1;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field2A = 0x2E;
    params.field38 = 5.5f;
    params.field52 = 0;
    params.field24 = 0;
    params.field54 = 3;
    params.field56 = 2;
    params.field58 = 0x1E;
    params.field5A = 0x1E;
    params.field5C = 0x9B;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = D_800AB4C0;
    params.field40 = D_800AB4C4;
    params.field44 = D_800AB4C8;
    params.field48 = 10.0f;
    params.field4C = D_800AB4CC;
    params.field64 = 0.5f;
    params.field60 = arg2;
    particleBurstEmit(&params.field24, &params.vector, 0, arg3, arg4);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151DBAA8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2062D0/func_151DBAA8.s")
f32 func_150ADA68(void);
void func_151D9B8C(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);

typedef struct {
    f32 random_f;
    s32 random_i;
    u8 pad_8[7];
    u8 type;
    f32 position[3];
} Game2062D0Spawn;

void func_151DBBD4(f32 *position, s32 arg1, u8 *arg2, u8 arg3, s32 arg4) {
    Game2062D0Spawn spawn;

    spawn.position[0] = position[0];
    spawn.position[1] = position[1] + 5.0f;
    spawn.position[2] = position[2];
    spawn.type = *arg2;
    spawn.random_f = func_150ADA68();
    spawn.random_i = func_150ADA20();
    func_151D9B8C(
        spawn.type,
        (spawn.random_f * 25.0f) + 10.0f,
        ((spawn.random_i % 56U) + 0xC8) & 0xFF,
        arg1 + 4,
        spawn.position,
        (func_150ADA20() % 151U) + 0x96,
        0,
        1,
        0,
        arg3,
        arg4);
}
typedef struct Game1DBE80Color {
    u8 r;
    u8 g;
    u8 b;
} Game1DBE80Color;
extern Game1DBE80Color D_800AB414[];

typedef struct Game1DBCBCPacket {
    s32 flags;
    s16 duration;
    u8 type, mode;
    s32 field8, fieldC;
    u8 selector, alpha, red, green, blue, flag15, flag16, flag17;
    s32 field18, field1C;
    u8 field20;
    s16 field22, field24;
} Game1DBCBCPacket;

void *func_1513C5B0(s32, s32, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

void func_151DBCBC(u8 kind, f32 size, s16 selector, s32 geometry, f32 *position, u8 arg5, s32 arg6) {
    Game1DBCBCPacket packet;

    packet.type = 0x38;
    packet.fieldC = 0x8000;
    packet.flags = 0x67B02;
    packet.duration = 0x12C;
    packet.field8 = 0;
    packet.selector = selector;
    packet.alpha = 0xFF;
    packet.red = D_800AB414[kind].r;
    packet.green = D_800AB414[kind].g;
    packet.blue = D_800AB414[kind].b;
    packet.flag15 = 0xFF;
    packet.field18 = 0x440001;
    packet.mode = 0;
    packet.flag16 = 0;
    packet.flag17 = 6;
    packet.field22 = 1;
    packet.field24 = 0xFF;
    packet.field20 = 0xFF;
    packet.field1C = 0;
    if (geometry != 0) {
        func_1513C73C((s32)&packet, 0, 0, geometry,
                       position[0], position[1], position[2], size, size,
                       func_150ADA20() & 0xFF, (func_150ADA20() & 1) + ((func_150ADA20() & 1) * 2),
                       0, arg5, arg6);
        return;
    }
    func_1513C5B0((s32)&packet, 0, 0, 0, position[0], position[1], position[2],
                   size, size, 0, 0, 0, arg5, arg6);
}



void func_151DBE80(u8 kind, f32 size, f32 magnitude, s16 duration, s32 *position,
                    s32 geometry, u8 selector, u8 arg7, u8 arg8, s32 arg9) {
    typedef struct { s32 words[3]; } Copy3;
    Game1DBE80Packet packet;

    packet.type = 0x38;
    packet.flags = (arg7 != 0 ? 2 : 1) + 0x440000;
    packet.duration = duration;
    packet.field8 = 0;
    packet.fieldC = 0x4000;
    packet.red = D_800AB414[kind].r;
    packet.green = D_800AB414[kind].g;
    packet.blue = D_800AB414[kind].b;
    packet.alpha = 0xFF;
    packet.scaleX = 1.0f;
    packet.scaleY = 1.0f;
    *(Copy3 *)packet.position = *(Copy3 *)position;
    packet.magnitude = magnitude;
    packet.field40 = 0x466C0001;
    packet.selector = selector;
    packet.flag45 = 0xFF;
    packet.mode = 0;
    packet.flag46 = 0;
    packet.flag47 = 6;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    packet.field54 = 1;
    packet.field56 = 0xFF;
    packet.field38 = 1.0f;
    packet.field3C = 1.0f;
    packet.field28 = 0.0f;
    packet.field2C = 0.0f;
    packet.field30 = 0.0f;
    func_1513D668((s32)&packet, 0, 0xB, 0x11, 0,
                   (func_150ADA20() & 1) + (func_150ADA20() & 1),
                   func_150ADA20() & 0xFF, size, size, 0, geometry,
                   0, 0, arg8, arg9);
}
extern u8 D_800AB320[];
extern u8 D_800AB330[];

void func_151DC034(Game2062D0Vector3 *position, f32 size, u8 selector,
                   s16 lifetime, u8 kind, u8 arg5, s32 arg6) {
    Game1DC034Packet packet;
    s32 random2;
    s32 flags;
    s32 random1;

    packet.field1D = D_800AB320[kind];
    packet.field08 = 0x4403;
    packet.field00 = 0x200005;
    packet.field04 = 0x9F0600;
    packet.field0A = lifetime;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field14 = 0xFF;
    packet.field15 = 0xFF;
    packet.field16 = 0xFF;
    packet.field17 = 0xFF;
    packet.field18 = 0xFF;
    packet.field19 = 0xFF;
    packet.field1A = 0xFF;
    packet.field1B = selector;
    packet.field1C = 0xFF;
    packet.scaleX = size;
    packet.scaleY = size;
    packet.position = *position;
    packet.vector3C = *(Game2062D0Vector3 *)&D_800A5480;
    packet.vector48 = *(Game2062D0Vector3 *)&D_800A5480;
    packet.field1E = 4;
    packet.field20 = 0x3F;
    packet.field22 = 1;
    packet.field54 = 0.0f;
    packet.field24 = 1.0f;
    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
    random2 = (func_150ADA20() & 1) ? 0x40 : 0;
    flags = (D_800AB330[kind] != 0) ? 0x800000 : 0;
    packet.flags = flags | 1 | random2 | random1 | 0x8000 | 0x4000 | 0x200 | 0x10000;
    packet.field60 = 6;
    packet.field61 = 8;
    packet.field62 = -1;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 0;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.field68 = 0x3E8;
    packet.field6C = 1000.0f;
    func_15130280(&packet, 1, 0, 0, arg5, arg6);
}

/* The second descriptor has the same 0x48-byte layout used by
 * GameEF410Spawn; position-relative fields are consumed by func_15150178. */
typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    Game2062D0Vector3 vector;
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    u8 field2C;
    u8 field2D;
    u8 pad2E[2];
    f32 field30;
    f32 field34;
    s8 field38;
    u8 field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} Game2062D0SecondaryParams;

void func_15150178(s16 *, f32 *, s32, u8, s32);
extern f32 D_800AB4E4;
extern f32 D_800AB4E8;
extern f32 D_800AB4EC;
extern f32 D_800AB4F0;
extern f32 D_800AB4F4;

extern f32 D_800AB4D0;
extern f32 D_800AB4D4;
extern f32 D_800AB4D8;
extern f32 D_800AB4DC;
extern f32 D_800AB4E0;

void func_151DC260(Game2062D0Vector3 *position, s32 geometry, u8 variant, u8 arg3, s32 arg4) {
    Game2062D0Params params;

    params.vector = *position;
    params.field50 = 0xA;
    params.field52 = 0xA;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field2A = 0x28;
    params.field38 = 3.0f;
    params.field24 = 0;
    params.field54 = 3;
    params.field56 = 1;
    params.field58 = 0x3C;
    params.field5A = 0x28;
    params.field5C = 0x64;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = 4.0f;
    params.field40 = D_800AB4D0;
    params.field44 = D_800AB4D4;
    params.field48 = 12.0f;
    params.field4C = 11.0f;
    params.field64 = 1.0f;
    params.field60 = variant;
    particleBurstEmit(&params.field24, &params.vector, geometry, arg3, arg4);
    {
        Game2062D0SecondaryParams secondary;

        secondary.vector = *position;
        secondary.field14 = 0xC;
        secondary.field16 = 6;
        secondary.field02 = 0xFF;
        secondary.field18 = 6.0f;
        secondary.field1C = 8.0f;
        secondary.field00 = 0;
        secondary.field04 = -0x40;
        secondary.field06 = 0x24;
        secondary.field20 = 0x23;
        secondary.field22 = 0xF;
        secondary.field2C = 0x9B;
        secondary.field2D = 0x64;
        secondary.field38 = 1;
        secondary.field39 = variant;
        secondary.field40 = 1;
        secondary.field24 = D_800AB4D8;
        secondary.field28 = D_800AB4DC;
        secondary.field30 = 123.0f;
        secondary.field34 = 134.0f;
        secondary.field3C = D_800AB4E0;
        secondary.field44 = 0.0f;
        func_15150178(&secondary.field00, (f32 *)&secondary.vector, geometry, arg3, arg4);
    }
}

void func_151DC484(Game2062D0Vector3 *position, s32 geometry, u8 variant, u8 arg3, s32 arg4) {
    Game2062D0Params params;

    params.vector = *position;
    params.field50 = 8;
    params.field52 = 6;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field38 = 3.0f;
    params.field24 = 0;
    params.field2A = 0x28;
    params.field54 = 3;
    params.field56 = 0;
    params.field58 = 0x3C;
    params.field5A = 0x28;
    params.field5C = 0x64;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = 2.0f;
    params.field40 = D_800AB4E4;
    params.field44 = D_800AB4E8;
    params.field48 = 8.0f;
    params.field4C = 5.0f;
    params.field64 = 1.0f;
    params.field60 = variant;
    particleBurstEmit(&params.field24, &params.vector, geometry, arg3, arg4);
    {
        Game2062D0SecondaryParams secondary;

        secondary.vector = *position;
        secondary.field14 = 0xC;
        secondary.field16 = 6;
        secondary.field02 = 0xFF;
        secondary.field00 = 0;
        secondary.field04 = -0x40;
        secondary.field06 = 0x1A;
        secondary.field20 = 0x23;
        secondary.field22 = 0xF;
        secondary.field2C = 0x9B;
        secondary.field2D = 0x64;
        secondary.field30 = 59.0f;
        secondary.field34 = 59.0f;
        secondary.field38 = 1;
        secondary.field18 = 7.0f;
        secondary.field1C = 3.0f;
        secondary.field24 = D_800AB4EC;
        secondary.field28 = D_800AB4F0;
        secondary.field39 = variant;
        secondary.field40 = 1;
        secondary.field3C = D_800AB4F4;
        secondary.field44 = 0.0f;
        func_15150178(&secondary.field00, (f32 *)&secondary.vector, geometry, arg3, arg4);
    }
}

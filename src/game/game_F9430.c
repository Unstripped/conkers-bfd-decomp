#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F9430.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_particle_composite.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150CBF80
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void collisionHitFromState(Game71820Hit *, void *);
void matrixTransformOffset(f32 *, f32 *, s32);
s32 collisionFindGround(f32 *, u16, f32, Game71820Hit *);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *func_1513D668(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void func_151D5404(void *, f32, f32, f32, s16, s16, s32, s32);

/* Splash type record, D_800A0640[type]. */
typedef struct D9QSplashType {
    u8 field0;       /* 0x00: packet.field0 */
    u8 joint;        /* 0x01: actor matrix index */
    u8 pad2[2];
    f32 offset[3];   /* 0x04 */
    u8 field10;      /* 0x10 */
    u8 field11;      /* 0x11 */
    s16 field12;     /* 0x12 */
    s16 field14;     /* 0x14 */
    u8 pad16[2];
    f32 size;        /* 0x18 */
    f32 sizeRange;   /* 0x1C */
    f32 scale;       /* 0x20 */
    f32 scaleRange;  /* 0x24 */
    s16 angle;       /* 0x28 */
    u8 pad2A[2];
} D9QSplashType;

typedef struct D9QSpray {
    u8 field0;
    u8 pad1;
    s16 kind;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[0x10];
} D9QSpray;

typedef struct D9QSprayTail {
    s16 duration;
    f32 scale;
} D9QSprayTail;

/* Copied into the radial effect by func_150C88D0 (0x30 bytes). */
typedef struct D9QRadialDesc {
    Vec3f position;      /* 0x00 */
    u8 flags;            /* 0x0C */
    s8 checkCallback;    /* 0x0D */
    u8 padE[2];
    f32 speed;           /* 0x10 */
    s32 count;           /* 0x14 */
    s16 remaining;       /* 0x18 */
    s16 growUntil;       /* 0x1A */
    f32 growRate;        /* 0x1C */
    s16 shrinkFrom;      /* 0x20 */
    u8 pad22[2];
    f32 shrinkRate;      /* 0x24 */
    f32 emissionRate;    /* 0x28 */
    s8 emitCallback;     /* 0x2C */
    s8 updateCallback;   /* 0x2D */
    u8 pad2E[2];
} D9QRadialDesc;

void *func_150C88D0(D9QRadialDesc *, s32, u8, s32);
extern D9QSplashType D_800A0640[];

void func_150CBF80(struct127 *actor, u8 type, s32 arg2, u8 arg3) {
    Vec3f pos;
    D9QSplashType *entry;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    Game71820Hit hit;

    if (actor == NULL || actor->matrices == NULL) {
        return;
    }
    collisionHitFromState(&hit, actor);
    entry = &D_800A0640[type];
    matrixTransformOffset(entry->offset, &pos.x, (s32)actor->matrices + (entry->joint << 6));
    {
        Vec3f probe;
        D9QSprayTail tail;
        D9QSpray packet;

        probe.x = pos.x;
        probe.y = pos.y + 200.0f;
        probe.z = pos.z;
        if (collisionFindGround(&probe.x, 0, pos.y - 2000.0f, &hit) != 0) {
            pos.y = hit.height;
        } else {
            return;
        }
        func_150CCD90(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        {
            void *result;
            s16 colors[4][5];
            s16 count;

            colors[0][0] = r;
            colors[0][1] = g;
            colors[0][2] = b;
            colors[0][3] = 0xFF;
            colors[0][4] = 0;
            colors[1][0] = r;
            colors[1][1] = g;
            colors[1][2] = b;
            colors[1][3] = 0xFF;
            colors[1][4] = 0;
            colors[2][0] = r;
            colors[2][1] = g;
            colors[2][2] = b;
            colors[2][3] = 0xFF;
            colors[2][4] = 0;
            colors[3][0] = r;
            colors[3][1] = g;
            colors[3][2] = b;
            colors[3][3] = 0xFF;
            colors[3][4] = 0;
            packet.field0 = entry->field0;
            packet.kind = 0x2601;
            packet.duration = (randomU32() % 51U) + 0x84;
            packet.field8 = 0;
            packet.fieldC = 0;
            packet.color[0] = 0xFF;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.size0 = packet.size1 = (randomUnitFloat() * entry->sizeRange) + entry->size;
            packet.scale[0] = 1.0f;
            packet.scale[1] = 1.0f;
            packet.scale[2] = 1.0f;
            packet.position[0] = pos.x;
            packet.rotation[0] = 0.0f;
            packet.rotation[1] = 0.0f;
            packet.rotation[2] = 0.0f;
            packet.position[1] = pos.y + 10.0f;
            packet.position[2] = pos.z;
            packet.flags = 0x1C0001;
            packet.field44 = (randomU32() % (entry->field11 + 1)) + entry->field10;
            packet.field45 = 0xFF;
            packet.field46 = 0;
            packet.field47 = 6;
            tail.duration = packet.duration - (randomU32() % (entry->field14 + 1)) - entry->field12;
            tail.scale = ((randomUnitFloat() * entry->scaleRange) + entry->scale) * packet.size0;
            result = func_1513D668((s32)&packet, (s32)colors, 0, 0x18, 0, 0, (actor->unk7A >> 8) + entry->angle, 500.0f,
                                   500.0f, 0, (s32)hit.points, 1, 8, arg3, arg2);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x128, &tail, 8);
            }
            count = (randomU32() % 1U) + 0x29;
            func_1514C678(pos.x, pos.y, pos.z, (randomUnitFloat() * 50.0f) + 80.0f, 0, 0xFF, count, 0x11, 0, 0.0f, 0,
                          arg3);
            {
                D9QRadialDesc desc;
                s32 pad[2];

                desc.position = pos;
                desc.flags = 1;
                desc.checkCallback = -1;
                desc.speed = 70.6f;
                desc.count = 0xC;
                desc.remaining = 0x28;
                desc.growUntil = 0x1E;
                desc.growRate = 13.900001f / (desc.remaining - desc.growUntil);
                desc.shrinkFrom = 0x19;
                desc.shrinkRate = 13.900001f / desc.shrinkFrom;
                desc.emissionRate = 0.0f;
                desc.emitCallback = -1;
                desc.updateCallback = -1;
                func_150C88D0(&desc, 0, 0xFF, 1);
            }
            {
                u8 rgb[3];

                count = (randomU32() % 14U) + 0xF;
                rgb[0] = r;
                rgb[1] = g;
                rgb[2] = b;
                func_1514C678(pos.x, pos.y, pos.z, (randomUnitFloat() * 70.0f) + 70.0f, 0, 0xFF, count, 0x12, 0, 0.0f, (s32)rgb,
                              arg3);
            }
            func_151D5404(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        }
    }
}

extern f32 frameDelta;

s32 func_150CC638(u8 *arg0) {
    f32 growth;
    u8 *subrecord;
    s32 fade;

    if (*(s32 *)(arg0 + 0x58) & 1) {
        subrecord = arg0 + 0x128;
        if (*(s16 *)(arg0 + 0x1C) < 0x20) {
            fade = *(s16 *)(arg0 + 0x1C) * 8;
            if (fade < *(u8 *)(arg0 + 0x5C)) {
                *(u8 *)(arg0 + 0x5C) = fade;
            }
        }
        if (*(s16 *)subrecord < *(s16 *)(arg0 + 0x1C)) {
            growth = *(f32 *)(subrecord + 4) * frameDelta;
            *(f32 *)(arg0 + 0x2C) += growth;
            *(f32 *)(arg0 + 0x30) += growth;
        }
    }
    return 1;
}
typedef struct GameF9430Particle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    f32 position[3];
    u8 pad3C[0xC];
    f32 direction[3];
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
    u8 pad64[0xC];
} GameF9430Particle;

void *func_15130374(void *, u8, s32, u8, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);

extern f32 D_800A06CC;
s32 func_150CC6B8(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s16 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    void *particle;
    GameF9430Particle packet;
    f32 size;
    f32 damping;
    f32 magnitude;
    u32 random;

    packet.field1D = 0x29;
    packet.kind = 0xE03;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = (randomU32() & 0xF) + 0x14;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (randomU32() % 156U) + 0x64;
    packet.field1C = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (randomUnitFloat() * D_800A06CC) + 300.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.size0 = size;
    packet.size1 = size;
    random = randomU32();
    magnitude = ((randomUnitFloat() * 200.0f) + 350.0f) * 0.1f;
    yawPitchRadiusToVector(arg8, (random % 21U) - 0x19, magnitude, &packet.direction);
    packet.flags58 = 0xE05;
    packet.field54 = 0.0f;
    if (randomU32() & 1) {
        packet.flags58 |= 0x40;
    }
    if (randomU32() & 1) {
        packet.flags58 |= 0x80;
    }
    packet.field62 = 8;
    packet.field63 = -1;
    packet.field1E = 0xA;
    packet.field20 = 0x19;
    packet.field22 = 0x1B;
    packet.field24 = 1.04f;
    damping = 0.901f;
    particle = func_15130374(&packet, 1, 4, arg14, 1);
    if (particle != NULL) {
        func_10022EC0((u8 *)particle + 0xA8, &damping, 4);
    }
    return 1;
}
extern s32 frameTicks;

s32 func_150CC8D4(void *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)((u8 *)arg0 + 0xA8);
    remaining = frameTicks;
    while (remaining != 0) {
        *(f32 *)((u8 *)arg0 + 0x58) *= *factor;
        *(f32 *)((u8 *)arg0 + 0x60) *= *factor;
        remaining--;
    }
    return 1;
}
typedef struct GameF9430TransformParticle {
    f32 field0, field4, size0, size1;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 rotationRate[3], field4C;
    s32 flags;
    s16 lifetime;
    u16 resource;
    u8 field58, pad59[3];
    s32 field5C;
    u8 alpha, update, secondary, field63, field64, field65;
    u8 cleanup, special, field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 threshold, rate;
    u8 pad76[6];
} GameF9430TransformParticle;

void *effectSpawn(void *, s32, s32, s32, u8, s32);
extern f32 D_800A06DC, D_800A06E0, D_800A06E4, D_800A06E8;
extern f32 D_800A06EC, D_800A06F0, D_800A06F4, D_800A06F8;

s32 func_150CCA7C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s16 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    f32 size;
    GameF9430TransformParticle packet;
    f32 magnitude;
    u32 random;

    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.rotationRate[1] = 0.0f;
    packet.field0 = 1.0f;
    packet.resource = 0x20;
    packet.position[2] = arg4;
    packet.field4 = D_800A06DC;
    random = randomU32();
    magnitude = randomUnitFloat();
    yawPitchRadiusToVector(arg8, (random % 44U) - 0x3F,
                 ((magnitude * 200.0f) + 300.0f) * D_800A06E0,
                 packet.velocity);
    packet.rotationRate[0] = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A06E4;
    packet.rotationRate[2] = ((randomUnitFloat() * 260.0f) + -130.0f) * D_800A06E8;
    packet.lifetime = (randomU32() % 51U) + 0x32;
    packet.field4C = ((randomUnitFloat() * D_800A06EC) + D_800A06F0) * D_800A06F4;
    size = ((randomUnitFloat() * 500.0f) + 100.0f) * D_800A06F8;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.size0 = size;
    packet.size1 = size;
    packet.alpha = (randomU32() % 101U) + 0x9B;
    packet.update = 3;
    packet.secondary = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.cleanup = 0;
    packet.special = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.threshold = 0x20;
    packet.rate = 7;
    effectSpawn(&packet, 3, 0xFF, 0, arg14, 0);
    return 1;
}

s32 func_150CCCB4(void *arg0) {
    f32 *rate = &frameDelta;

    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x44) * *rate;
    *(f32 *)((u8 *)arg0 + 0x3C) += (*(f32 *)((u8 *)arg0 + 0x48) * *rate) + (*(f32 *)((u8 *)arg0 + 0x5C) * *rate * *rate * 0.5f);
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x4C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * *rate;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * *rate;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * *rate;
    return 1;
}

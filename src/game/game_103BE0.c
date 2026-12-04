#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_103BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D6730
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game103BE0Descriptor {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 scale, size1, size2;
    Vec3f position, base, velocity;
    f32 field54;
    s32 flags, field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66, pad67[13];
} Game103BE0Descriptor;

typedef struct Game103BE0Small {
    void *object;
    u8 slot;
    f32 value;
} Game103BE0Small;

typedef struct Game103BE0Large {
    void *object;
    u8 slot;
    f32 field08, field0C, field10, field14, field18;
} Game103BE0Large;

f32 randomUnitFloat(void);
void func_150D6C98(void *, void *);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void *func_10022EC0(void *, const void *, u32);
extern Vec3f D_800A5480;
extern f32 D_800A0ACC;
extern f32 D_800A0AD0;

void func_150D6730(void *arg0, u8 arg1, s32 arg2) {
    Game103BE0Descriptor packet;
    Game103BE0Small small;
    Game103BE0Descriptor burst;
    Game103BE0Large large;
    s32 count;
    u32 random0;
    u32 random1;

    count = randomU32() % 11U + 15;
    small.object = arg0;
    small.slot = *(u8 *)((u8 *)arg0 + 0x3B);
    small.value = D_800A0ACC;
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.colors[4] = 0x14;
    packet.colors[5] = 0x14;
    packet.colors[6] = 0x14;
    packet.colors[3] = 0xFF;
    packet.colors[0] = 0x4B;
    packet.colors[1] = 0x4B;
    packet.colors[2] = 0x4B;
    packet.field1C = 0xFF;
    func_150D6C98(arg0, &packet.position);
    packet.field1E = 0xF;
    packet.field20 = 0x11;
    packet.flags = 0x84DE01;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.field62 = 0x1E;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 8;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.base.x = 0.0f;
    packet.base.y = 0.0f;
    packet.base.z = 0.0f;
    packet.scale = D_800A0AD0;
    do {
        packet.colors[7] = randomU32() % 156U + 0x64;
        packet.field0A = randomU32() % 14U + 8;
        packet.field22 = packet.field0A;
        packet.size2 = randomUnitFloat() * 207.0f + 238.0f;
        packet.size1 = packet.size2;
        random1 = randomU32();
        random0 = randomU32();
        yawPitchRadiusToVector((s16)(random1 & 0xFF), (s16)(random0 % 36U - 0x19),
                      randomUnitFloat() * 30.0f + 25.0f, &packet.velocity);
        packet.field54 = randomUnitFloat() * 0; // ORIG: the target multiplies the random value by 0.0 (mtc1 zero at 0x150D6938, mul.s at 0x150D6944, swc1 at 0x150D6954); x * 0.0f hoists the zero (Q1786)
        packet.flags &= ~0xC0;
        random1 = (randomU32() & 1) ? 0x80 : 0;
        random0 = (randomU32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        random1 = (s32)func_15130280(&packet, 1, NULL, 0xC, arg1, arg2); // FAKE: random1 reused as the spawned effect pointer (it never leaves v0): a dedicated local adds a frame word (0x158 -> 0x160)
        if (random1 != 0) {
            func_10022EC0((u8 *)random1 + 0xA8, &small, 0xC);
        }
        count--;
    } while (count > 0);
    {
        extern f32 D_800A0AD4;

        large.object = arg0;
        large.slot = *(u8 *)((u8 *)arg0 + 0x3B);
        large.field08 = 0.0f;
        large.field10 = D_800A0AD4;
        large.field0C = randomUnitFloat() * 3.0f + 9.0f;
        large.field14 = randomUnitFloat() * 80.0f + 100.0f;
        large.field18 = large.field14 / (large.field0C * large.field0C);
        burst.colors[7] = (u32)large.field14;
        burst.field1D = 0x79;
        burst.field08 = 0x4403;
        burst.field00 = 0x200005;
        burst.field04 = 0;
        burst.field0C = 0;
        burst.field10 = 0;
        burst.colors[4] = 0xFF;
        burst.colors[5] = 0xFF;
        burst.colors[6] = 0xDF;
        burst.colors[3] = 0xFF;
        burst.colors[0] = 0xFF;
        burst.colors[1] = 0xFF;
        burst.colors[2] = 0xFF;
        burst.field1C = 0xFF;
        func_150D6C98(arg0, &burst.position);
        burst.base = D_800A5480;
        burst.field1E = 1;
        burst.field20 = 0xFF;
        burst.field22 = 1;
        burst.scale = 1.0f;
        random1 = (randomU32() & 1) ? 0x40 : 0;
        random0 = (randomU32() & 1) ? 0x80 : 0;
        burst.flags = random0 | 0x4C000 | random1;
        burst.field60 = 6;
        burst.field61 = 6;
        burst.field62 = 0x1F;
        burst.field63 = -1;
        burst.field64 = -1;
        burst.field65 = 9;
        burst.field5C = 0;
        burst.field66 = 0xFF;
        burst.velocity = D_800A5480;
        burst.field0A = 0x12C;
        burst.size2 = 0.0f;
        burst.size1 = 0.0f;
        burst.field54 = 0.0f;
        random1 = (s32)func_15130280(&burst, 1, NULL, 0x1C, arg1, arg2); // FAKE: random1 reused as the spawned effect pointer (it never leaves v0): a dedicated local adds a frame word (0x158 -> 0x160)
        if (random1 != 0) {
            func_10022EC0((u8 *)random1 + 0xA8, &large, 0x1C);
        }
    }
}
void func_150D6C98(void *arg0, void *arg1) {
    ((Vec3f *)arg1)->x = *(f32 *)((u8 *)arg0 + 0x14);
    ((Vec3f *)arg1)->y = *(f32 *)((u8 *)arg0 + 0x18) + 60.0f;
    ((Vec3f *)arg1)->z = *(f32 *)((u8 *)arg0 + 0x1C);
}

void vec3ScalePerTick(void *, f32);
extern f32 frameDelta;
extern f32 frameDeltaInverse;

s32 func_150D6CC4(u8 *arg0, s32 arg1) {
    u8 *state;
    u8 *object;

    state = arg0 + 0xA8;
    object = *(u8 **)state;
    if (*(s32 *)object == 0 || state[4] != object[0x3B]) {
        return 0;
    }
    func_150D6C98(object, arg0 + 0x40);
    {
        Vec3f previous = *(Vec3f *)(arg0 + 0x58);
        f32 changeX;
        f32 changeY;
        f32 changeZ;

        *(f32 *)(arg0 + 0x5C) += *(f32 *)(arg0 + 0x64) * frameDelta;
        vec3ScalePerTick(arg0 + 0x58, *(f32 *)(state + 8));
        changeX = (*(f32 *)(arg0 + 0x58) - previous.x) * frameDeltaInverse;
        changeY = (*(f32 *)(arg0 + 0x5C) - previous.y) * frameDeltaInverse;
        changeZ = (*(f32 *)(arg0 + 0x60) - previous.z) * frameDeltaInverse;
        *(f32 *)(arg0 + 0x4C) += previous.x * frameDelta +
            changeX * frameDelta * frameDelta * 0.5f;
        *(f32 *)(arg0 + 0x50) += previous.y * frameDelta +
            changeY * frameDelta * frameDelta * 0.5f;
        *(f32 *)(arg0 + 0x54) += previous.z * frameDelta +
            changeZ * frameDelta * frameDelta * 0.5f;
    }
    return 1;
}

void func_150D6E60(void *arg0, void *arg1, u8 arg2) {
    s32 message;
    u8 *link;

    message = arg2;
    link = (u8 *)arg0 + 0xA8;
    if (message == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)link) {
            *(s32 *)link = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)(link + 4) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)link) {
            u8 *dst = link; // FAKE: block-local alias of link; its .endb keeps sb t0,4(v0) ahead of the b (lw ra in the delay slot, fdiff 3 without it)

            *(s32 *)dst = *(s32 *)arg1;
            *(u8 *)(dst + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    } else if (message == 0) {
        s32 id = *(s32 *)arg1;

        if ((id == *(s32 *)link) ||
            (link[4] == *(u8 *)((u8 *)arg1 + 4))) {
            effectNodeDestroy(arg0);
        }
    }
}
/* Call context: func_150D6C98: unique active project prototype */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_150D6F0C(u8 *arg0, s32 arg1) {
    u8 *object;
    Game103BE0Large *burst;

    object = *(u8 **)(arg0 + 0xA8);
    burst = (Game103BE0Large *)(arg0 + 0xA8);
    if (*(s32 *)object == 0 || burst->slot != object[0x3B]) {
        return 0;
    }
    func_150D6C98(object, arg0 + 0x40);
    *(f32 *)(arg0 + 0x38) = *(f32 *)(arg0 + 0x3C) = burst->field10 * sqrtf(burst->field08);
    *(s8 *)(arg0 + 0x2B) = (u32)(burst->field14 - burst->field18 * burst->field08 * burst->field08);
    burst->field08 += frameDelta;
    if (burst->field0C < burst->field08) {
        return 0;
    }
    return 1;
}
void func_150D7068(void *arg0, void *arg1, u8 arg2) {
    s32 message;
    u8 *link;

    message = arg2;
    link = (u8 *)arg0 + 0xA8;
    if (message == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)link) {
            *(s32 *)link = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)(link + 4) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)link) {
            u8 *dst = link; // FAKE: block-local alias of link; its .endb keeps sb t0,4(v0) ahead of the b (lw ra in the delay slot, fdiff 3 without it)

            *(s32 *)dst = *(s32 *)arg1;
            *(u8 *)(dst + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    } else if (message == 0) {
        s32 id = *(s32 *)arg1;

        if ((id == *(s32 *)link) ||
            (link[4] == *(u8 *)((u8 *)arg1 + 4))) {
            effectNodeDestroy(arg0);
        }
    }
}

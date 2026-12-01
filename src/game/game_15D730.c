#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15D730.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15130A9C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

enum ParticleColorMode {
    PARTICLE_COLOR_BLACK_SCALED_ALPHA = 1,
    PARTICLE_COLOR_PRIMARY_SCALED_ALPHA = 2,
    PARTICLE_COLOR_SECONDARY_SCALED_ALPHA = 3,
    PARTICLE_COLOR_BLACK_SECONDARY_ALPHA = 5,
    PARTICLE_COLOR_PRIMARY_SECONDARY_ALPHA = 7,
    PARTICLE_COLOR_PRIMARY_NO_ALPHA = 8
};

enum ParticleAlternateColorMode {
    PARTICLE_ALT_INTENSITY_NO_ALPHA = 2,
    PARTICLE_ALT_PRIMARY_NO_ALPHA = 3,
    PARTICLE_ALT_INTENSITY_SECONDARY_ALPHA = 7,
    PARTICLE_ALT_BLACK_SECONDARY_ALPHA = 8,
    PARTICLE_ALT_PRIMARY_SECONDARY_ALPHA = 9
};

typedef struct Game15D730Spawn {
    s32 flags;
    s32 resource;
    s16 renderFlags;
    s16 lifetime;
    s32 frame;
    s32 frameStep;
    u8 primaryR, primaryG, primaryB, primaryA;
    u8 secondaryR, secondaryG, secondaryB, secondaryA;
    u8 intensity;
    u8 effect;
    s16 fadeStart;
    s16 fadeRate;
    s16 resizeStart;
    f32 resizeRate;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 acceleration;
    s32 behavior;
    s32 attachment;
    u8 colorMode;
    u8 alternateColorMode;
    s8 update;
    s8 death;
    s8 render;
    u8 callback;
    u8 visibility;
    s16 minimumSize;
    s16 reserved6A;
    f32 maximumSize;
} Game15D730Spawn;

typedef struct Game15D730CopyBlock {
    Game71820Hit hit;
} Game15D730CopyBlock;

typedef struct Game15D730Particle {
    u8 pad0[0x10];
    Game15D730Spawn spawn;
    Game15D730CopyBlock block;
    u8 padA4[4];
} Game15D730Particle;

void *func_10022EC0(void *, const void *, u32);

void *func_15130280(void *spawn, u8 variant, Game15D730CopyBlock *block,
                   s32 extraSize, u8 arg4, s32 arg5) {
    Game15D730Particle *particle;
    s32 kind;

    switch (variant) {
    case 0:
        kind = 0x2B;
        break;
    case 1:
        kind = 0x52;
        break;
    case 2:
        kind = 0x47;
        break;
    default:
        kind = 0x2B;
        break;
    }
    particle = func_15167A68(kind, arg5, extraSize + 0xA8, 1, arg4, 1);
    if (particle == 0) {
        return 0;
    }
    func_10022EC0((u8 *)particle + 0x10, spawn, 0x70);
    if (block != 0) {
        particle->block = *block;
    } else {
        particle->block.hit.flags = 0;
    }
    return particle;
}

void *func_15130374(void *spawn, u8 variant, s32 extraSize, u8 arg3, s32 arg4) {
    return func_15130280(spawn, variant, 0, extraSize, arg3, arg4);
}

void *func_15130374(void *, u8, s32, u8, s32);

void *func_151303BC(void *spawn, u8 variant, s32 extraSize) {
    return func_15130374(spawn, variant, extraSize, 0xFF, 0);
}
typedef struct Game15D730AnimEntry {
    u8 frames;
    u8 pad1[0xB];
} Game15D730AnimEntry;

extern s32 frameTicks;
extern f32 frameDelta;
extern s32 (*D_80089760[])(Game15D730Particle *, Vec3f *);
extern void (*D_80089800[])(Game15D730Particle *);
extern Game15D730AnimEntry D_80090B64[];

void func_151303EC(Game15D730Particle *particle) {
    s32 pad;
    Vec3f previous;
    u8 dead;
    s32 i;
    s32 max;
    s32 rate;
    s32 frames;

    dead = 0;
    if (particle->spawn.behavior & 1) {
        particle->spawn.lifetime -= frameTicks;
        if (particle->spawn.lifetime < 0) {
            dead = 1;
        }
    }
    if (particle->spawn.behavior & 2) {
        particle->spawn.velocity.y += particle->spawn.acceleration * frameDelta;
    }
    previous = particle->spawn.position;
    if (particle->spawn.behavior & 4) {
        particle->spawn.position.x += particle->spawn.velocity.x * frameDelta;
        particle->spawn.position.y += particle->spawn.velocity.y * frameDelta;
        particle->spawn.position.z += particle->spawn.velocity.z * frameDelta;
    }
    if (particle->spawn.behavior & 0x200) {
        if (particle->spawn.lifetime < particle->spawn.fadeStart) {
            i = particle->spawn.lifetime * particle->spawn.fadeRate;
            i = (s16)i;
            if (i < particle->spawn.secondaryA) {
                particle->spawn.secondaryA = i;
            }
        }
    }
    if ((particle->spawn.behavior & 0x400) && (particle->spawn.lifetime < particle->spawn.resizeStart)) {
        if (particle->spawn.behavior & 0x800) {
            i = frameTicks;
            if (particle->spawn.behavior & 0x80000) {
                for (; i != 0; i--) {
                    particle->spawn.width *= particle->spawn.resizeRate;
                }
            } else if (particle->spawn.behavior & 0x100000) {
                for (; i != 0; i--) {
                    particle->spawn.height *= particle->spawn.resizeRate;
                }
            } else {
                for (; i != 0; i--) {
                    particle->spawn.width *= particle->spawn.resizeRate;
                    particle->spawn.height *= particle->spawn.resizeRate;
                }
            }
        } else {
            if (!(particle->spawn.behavior & 0x80000)) {
                particle->spawn.height += particle->spawn.resizeRate * frameTicks;
            }
            if (!(particle->spawn.behavior & 0x100000)) {
                particle->spawn.width += particle->spawn.resizeRate * frameTicks;
            }
        }
    }
    if (!dead) {
        rate = particle->spawn.frameStep;
        if (rate != 0) {
            frames = D_80090B64[particle->spawn.effect].frames;
            max = (frames << 16) - 1;
            particle->spawn.frame += rate * frameTicks;
            if (max < particle->spawn.frame) {
                if (particle->spawn.behavior & 0x10) {
                    dead = 1;
                } else if (particle->spawn.behavior & 8) {
                    particle->spawn.frame = max - particle->spawn.frame % max;
                    particle->spawn.frameStep = -rate;
                } else {
                    do {
                        particle->spawn.frame -= max;
                    } while (max < particle->spawn.frame);
                }
            } else if (particle->spawn.frame < 0) {
                if (particle->spawn.behavior & 0x20) {
                    dead = 1;
                } else if (particle->spawn.behavior & 8) {
                    particle->spawn.frame = -particle->spawn.frame % max;
                    particle->spawn.frameStep = -rate;
                } else {
                    do {
                        particle->spawn.frame += max;
                    } while (particle->spawn.frame < 0);
                }
            }
        }
    }
    if (particle->spawn.update != -1 && !dead) {
        if (D_80089760[particle->spawn.update](particle, &previous) == 0) {
            dead = 1;
        }
    }
    if (dead) {
        if (particle->spawn.death != -1) {
            D_80089800[particle->spawn.death](particle);
        }
        effectNodeDestroy(particle);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_15D730/func_15130A9C.s")
void func_1513137C(s16 *red, s16 *green, s16 *blue, s16 *alpha, Game15D730Particle *particle) {
    switch (particle->spawn.colorMode) {
    case PARTICLE_COLOR_BLACK_SCALED_ALPHA:
        *red = *green = *blue = 0;
        *alpha = (particle->spawn.primaryA * particle->spawn.secondaryA) >> 8;
        return;
    case PARTICLE_COLOR_PRIMARY_SCALED_ALPHA:
        *red = particle->spawn.primaryR;
        *green = particle->spawn.primaryG;
        *blue = particle->spawn.primaryB;
        *alpha = (particle->spawn.primaryA * particle->spawn.secondaryA) >> 8;
        return;
    case PARTICLE_COLOR_SECONDARY_SCALED_ALPHA:
        *red = particle->spawn.secondaryR;
        *green = particle->spawn.secondaryG;
        *blue = particle->spawn.secondaryB;
        *alpha = (particle->spawn.primaryA * particle->spawn.secondaryA) >> 8;
        return;
    case 4:
    case 6:
        *red = *green = *blue = *alpha = 0;
        return;
    case PARTICLE_COLOR_BLACK_SECONDARY_ALPHA:
        *red = *green = *blue = 0;
        *alpha = particle->spawn.secondaryA;
        return;
    case PARTICLE_COLOR_PRIMARY_SECONDARY_ALPHA:
        *red = particle->spawn.primaryR;
        *green = particle->spawn.primaryG;
        *blue = particle->spawn.primaryB;
        *alpha = particle->spawn.secondaryA;
        return;
    case PARTICLE_COLOR_PRIMARY_NO_ALPHA:
        *red = particle->spawn.primaryR;
        *green = particle->spawn.primaryG;
        *blue = particle->spawn.primaryB;
        *alpha = 0;
        return;
    default:
        *red = (particle->spawn.primaryR * particle->spawn.intensity) >> 8;
        *green = (particle->spawn.primaryG * particle->spawn.intensity) >> 8;
        *blue = (particle->spawn.primaryB * particle->spawn.intensity) >> 8;
        *alpha = 0;
        return;
    }
}
void func_15131514(s16 *red, s16 *green, s16 *blue, s16 *alpha, Game15D730Particle *particle) {
    switch (particle->spawn.alternateColorMode) {
    case 1:
    case 5:
        *red = *green = *blue = 0;
        *alpha = 0;
        return;
    case PARTICLE_ALT_INTENSITY_NO_ALPHA:
        *red = *green = *blue = particle->spawn.intensity;
        *alpha = 0;
        return;
    case PARTICLE_ALT_BLACK_SECONDARY_ALPHA:
        *red = *green = *blue = 0;
        *alpha = particle->spawn.secondaryA;
        return;
    case PARTICLE_ALT_PRIMARY_NO_ALPHA:
        *red = particle->spawn.primaryR;
        *green = particle->spawn.primaryG;
        *blue = particle->spawn.primaryB;
        *alpha = 0;
        return;
    case 4:
    case 6:
        *red = particle->spawn.secondaryR;
        *green = particle->spawn.secondaryG;
        *blue = particle->spawn.secondaryB;
        *alpha = particle->spawn.secondaryA;
        return;
    case PARTICLE_ALT_INTENSITY_SECONDARY_ALPHA:
        *red = *green = *blue = particle->spawn.intensity;
        *alpha = particle->spawn.secondaryA;
        return;
    case PARTICLE_ALT_PRIMARY_SECONDARY_ALPHA:
        *red = particle->spawn.primaryR;
        *green = particle->spawn.primaryG;
        *blue = particle->spawn.primaryB;
        *alpha = particle->spawn.secondaryA;
        return;
    default:
        *red = *green = *blue = particle->spawn.intensity;
        *alpha = (particle->spawn.primaryA * particle->spawn.secondaryA) >> 8;
        return;
    }
}
void func_1513164C(s16 *primaryRed, s16 *primaryGreen, s16 *primaryBlue, s16 *primaryAlpha,
                   s16 *alternateRed, s16 *alternateGreen, s16 *alternateBlue, s16 *alternateAlpha,
                   Game15D730Particle *particle) {
    func_15131514(alternateRed, alternateGreen, alternateBlue, alternateAlpha, particle);
    func_1513137C(primaryRed, primaryGreen, primaryBlue, primaryAlpha, particle);
}
void func_151318E8(void *, f32);

typedef struct Game15D730Fade {
    f32 elapsed;
    f32 duration;
    f32 scale;
    f32 brightness;
    f32 decay;
} Game15D730Fade;

typedef struct Game15D730Bounce {
    u8 flags;
    s8 index;
    u8 pad2[2];
    f32 restitution;
} Game15D730Bounce;

s32 func_151316AC(Game15D730Particle *particle, Vec3f *previous) {
    func_151318E8(&particle->spawn.velocity, *(f32 *)((u8 *)particle + 0xA8));
    return 1;
}
void func_15131918(void *, f32);

s32 func_151316DC(Game15D730Particle *particle, Vec3f *previous) {
    func_15131918(&particle->spawn.velocity, *(f32 *)((u8 *)particle + 0xA8));
    return 1;
}
void func_15131958(void *, f32);

s32 func_1513170C(u8 *particle, s32 unused) {
    func_15131958(particle + 0x58, *(f32 *)((u8 *)particle + 0xA8));
    return 1;
}
void func_1513173C(void *particle) {
    effectNodeDestroyDefault(particle);
}
void func_1513175C(void *particle) {
    effectNodeFree(particle);
}
extern void (*D_80089814[])(void);

void func_1513177C(Game15D730Particle *particle) {
    u8 index;

    if (particle->spawn.behavior & 0x4000) {
        index = particle->spawn.callback;
    } else {
        index = 0;
    }
    D_80089814[index]();
}
extern void (*D_80089844[])(void);

void func_151317C8(Game15D730Particle *particle) {
    u8 index;

    if (particle->spawn.behavior & 0x4000) {
        index = particle->spawn.callback;
    } else {
        index = 0;
    }
    D_80089844[index]();
}
s32 func_15131814(s32 unusedParticle, s32 unusedPrevious) {
    return 0;
}
/* Call context: byteAngleSin: unique active project prototype */

void func_15131828(void *particle, void *amplitude, void *angle, void *angleStep) {
    *(f32 *)((u8 *)particle + 0x4C) = *(f32 *)amplitude * byteAngleSin(*(u8 *)angle - 0x40);
    *(f32 *)((u8 *)particle + 0x54) = *(f32 *)((u8 *)amplitude + 4) * byteAngleSin(*(u8 *)((u8 *)angle + 1) - 0x40);
    *(u8 *)angle += *(u8 *)angleStep * frameTicks;
    *(u8 *)((u8 *)angle + 1) += *(u8 *)((u8 *)angleStep + 1) * frameTicks;
}

void func_151318E8(void *vector, f32 factor) {
    s32 ticks;

    ticks = frameTicks;
    if (ticks > 0) {
        do {
            ticks -= 1;
            *(f32 *)((u8 *)vector + 4) = (f32) (*(f32 *)((u8 *)vector + 4) * factor);
        } while (ticks > 0);
    }
}
void func_15131918(void *vector, f32 factor) {
    s32 ticks;

    ticks = frameTicks;
    if (ticks > 0) {
        do {
            ticks -= 1;
            *(f32 *)vector = (f32) (*(f32 *)vector * factor);
            *(f32 *)((u8 *)vector + 8) = (f32) (*(f32 *)((u8 *)vector + 8) * factor);
        } while (ticks > 0);
    }
}
void func_15131958(void *vector, f32 factor) {
    s32 ticks;

    ticks = frameTicks;
    if (ticks > 0) {
        do {
            ticks -= 1;
            *(f32 *)vector = (f32) (*(f32 *)vector * factor);
            *(f32 *)((u8 *)vector + 4) = (f32) (*(f32 *)((u8 *)vector + 4) * factor);
            *(f32 *)((u8 *)vector + 8) = (f32) (*(f32 *)((u8 *)vector + 8) * factor);
        } while (ticks > 0);
    }
}
s32 func_151319C4(Game15D730Particle *, Vec3f *, Game15D730Bounce *);

void func_151319A4(Game15D730Particle *particle, Vec3f *previous) {
    func_151319C4(particle, previous, (Game15D730Bounce *)((u8 *)particle + 0xA8));
}
s32 func_1514672C(f32 *);
s32 collisionFindGround(f32 *, u16, f32, void *);
extern s32 (*D_80089874[])();
extern f32 D_800A3844;

s32 func_151319C4(Game15D730Particle *particle, Vec3f *previous, Game15D730Bounce *bounce) {
    u8 result;
    s8 index;

    result = 1;
    if ((bounce->flags & 1) &&
        ((index = bounce->index) != -1) &&
        (D_80089874[index] != 0) &&
        (particle->spawn.position.y < previous->y)) {
        f32 position[3];
        position[0] = particle->spawn.position.x;
        position[1] = previous->y;
        position[2] = particle->spawn.position.z;
        if (func_1514672C(position) == 0) {
            return 0;
        }
        if (collisionFindGround(position, 0,
                          particle->spawn.position.y -
                              (particle->spawn.height * D_800A3844),
                          &particle->block.hit) != 0) {
            f32 output[3];
            output[0] = position[0];
            output[1] = particle->block.hit.height;
            output[2] = position[2];
            result = D_80089874[bounce->index](
                particle, previous, output, bounce);
        }
    }
    return result;
}
/* Call context: func_15131958: unique active project prototype */
/* Call context: func_151319C4: unique active project prototype */

void func_15131AFC(Game15D730Particle *particle, Vec3f *previous) {
    func_15131958(&particle->spawn.velocity, *(f32 *)((u8 *)particle + 0xA8));
    func_151319C4(particle, previous, (Game15D730Bounce *)((u8 *)particle + 0xB0));
}
/* Call context: func_15131918: unique active project prototype */
/* Call context: func_151319C4: unique active project prototype */

void func_15131B3C(Game15D730Particle *particle, Vec3f *previous) {
    func_15131918(&particle->spawn.velocity, *(f32 *)((u8 *)particle + 0xA8));
    func_151319C4(particle, previous, (Game15D730Bounce *)((u8 *)particle + 0xB0));
}
extern f32 D_800A3848;
extern f32 D_800A384C;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_15131B7C(Game15D730Particle *particle, Vec3f *previous, Vec3f *hitPoint, Game15D730Bounce *bounce) {
    f32 speedY;

    particle->spawn.position.y = hitPoint->y + (particle->spawn.height * D_800A3848);
    particle->spawn.velocity.x *= bounce->restitution;
    particle->spawn.velocity.y *= -bounce->restitution;
    speedY = fabsf(particle->spawn.velocity.y);
    particle->spawn.velocity.z *= bounce->restitution;
    if (speedY < D_800A384C) {
        particle->spawn.velocity.x = 0.0f;
        particle->spawn.velocity.y = 0.0f;
        particle->spawn.velocity.z = 0.0f;
        particle->spawn.acceleration = 0.0f;
        bounce->flags &= ~1;
        particle->spawn.behavior &= ~6;
    }
    return 1;
}
typedef void (*Game15D730Callback)(void *, s32, u8);

extern Game15D730Callback D_80089878[];

void func_15131C2C(Game15D730Particle *particle, s32 arg1, u8 arg2) {
    Game15D730Callback callback;

    if (particle->spawn.behavior & 0x4000) {
        callback = D_80089878[particle->spawn.callback];
        if (callback != 0) {
            callback(particle, arg1, arg2);
        }
    }
}
/* Call context: byteAngleSin: unique active project prototype */

void func_15131C84(s16 *arg0, s16 *arg1, s32 arg2, s32 *arg3, s32 *arg4, s32 *arg5) {
    ((u8 *)arg0)[0] += ((s8 *)arg1)[0] * frameTicks;
    ((u8 *)arg0)[1] += ((s8 *)arg1)[1] * frameTicks;
    *(f32 *)arg4 = *(f32 *)&arg2 + ((f32 *)arg3)[0] * byteAngleSin(((u8 *)arg0)[0] - 0x40); // FAKE: f32 base read through the s32 param slot (the caller declares it s32)
    *(f32 *)arg5 = *(f32 *)&arg2 + ((f32 *)arg3)[1] * byteAngleSin(((u8 *)arg0)[1] - 0x40); // FAKE: f32 base read through the s32 param slot (the caller declares it s32)
}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
} Game15D730Args;

extern Game15D730Args D_800A37F0;
void effectBroadcastMessage(Game15D730Args *, s32, void *, u8);

void func_15131D4C(void *arg0, u8 arg1) {
    Game15D730Args descriptor;

    descriptor = D_800A37F0;
    effectBroadcastMessage(&descriptor, 3, arg0, arg1);
}
typedef struct {
    u8 pad_0[0x38];
    s32 field_38;
    s32 field_3C;
    u8 pad_40[0x68];
    s16 field_A8;
    s16 field_AA;
    s32 field_AC;
    s32 field_B0;
} Game15D730State;

void func_15131C84(s16 *, s16 *, s32, s32 *, s32 *, s32 *);

s32 func_15131D9C(Game15D730State *particle, s32 unused) {
    func_15131C84(&particle->field_A8, &particle->field_AA, particle->field_AC, &particle->field_B0,
                  &particle->field_38, &particle->field_3C);
    return 1;
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15131DEC(Game15D730Particle *particle, Vec3f *unused) {
    Game15D730Fade *fade;
    f32 size;
    f32 age;

    fade = (Game15D730Fade *)((u8 *)particle + 0xA8);
    age = fade->elapsed;
    size = fade->scale * sqrtf(age);
    particle->spawn.height = size;
    particle->spawn.width = size;
    particle->spawn.secondaryA = (u32)(fade->brightness - (fade->decay * age * age));
    fade->elapsed = age + frameDelta;
    if (fade->duration < fade->elapsed) {
        return 0;
    }
    return 1;
}
f32 randomUnitFloat(void);
extern f32 D_800A3850;
extern Vec3f D_800A5480;

void *func_15131EE4(void *position, f32 scale, u8 arg2, s32 arg3) {
    Game15D730Spawn spawn;
    Game15D730Fade fade;
    void *result;
    s32 secondFlag;
    s32 firstFlag;

    fade.elapsed = 0.0f;
    fade.scale = D_800A3850 * scale;
    fade.duration = 2.0f * randomUnitFloat() + 5.0f;
    fade.brightness = randomUnitFloat() * 15.0f + 240.0f;
    fade.decay = fade.brightness / (fade.duration * fade.duration);
    spawn.secondaryA = (u8)(u32)fade.brightness;
    spawn.effect = 0x69;
    spawn.renderFlags = 0x4417;
    spawn.flags = 0x200004;
    spawn.resource = 1;
    spawn.frame = 0;
    spawn.frameStep = 0;
    spawn.secondaryR = 0xFF;
    spawn.secondaryG = 0xFF;
    spawn.secondaryB = 0xFF;
    spawn.primaryA = 0xFF;
    spawn.primaryR = 0xFF;
    spawn.primaryG = 0xFF;
    spawn.primaryB = 0xFF;
    spawn.intensity = 0xFF;
    spawn.position = *(Vec3f *)position;
    spawn.offset = D_800A5480;
    spawn.fadeStart = 1;
    spawn.fadeRate = 0xFF;
    spawn.resizeStart = 1;
    spawn.resizeRate = 1.0f;
    firstFlag = (randomU32() & 1) ? 0x40 : 0;
    if (randomU32() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.behavior = secondFlag | 0x4C000 | firstFlag;
    spawn.colorMode = 6;
    spawn.alternateColorMode = 6;
    spawn.update = 0x27;
    spawn.death = -1;
    spawn.render = -1;
    spawn.callback = 0;
    spawn.attachment = 0;
    spawn.visibility = 0xFF;
    spawn.velocity = D_800A5480;
    spawn.lifetime = 300;
    spawn.width = 0.0f;
    spawn.height = 0.0f;
    spawn.acceleration = 0.0f;
    result = func_15130280(&spawn, 1, 0, sizeof(fade), arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0xA8, &fade, sizeof(fade));
    }
    return result;
}

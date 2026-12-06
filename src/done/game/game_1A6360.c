#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A6360.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 */

extern u8 ambientParticleGustTimer;
extern u8 ambientParticleGustStrength;
enum AmbientParticleRequest {
    AMBIENT_REQUEST_FADE = 0,
    AMBIENT_REQUEST_CLEAR = 1,
    AMBIENT_REQUEST_DESTROY = 2,
    AMBIENT_REQUEST_TIMED = 3,
    AMBIENT_REQUEST_CONTINUOUS = 4
};

extern u8 ambientParticleRequest;
extern s16 ambientParticleCount;
extern void **ambientParticleNodes;
extern s16 D_800DD444;
enum AmbientParticleState {
    AMBIENT_PARTICLE_IDLE = 0,
    AMBIENT_PARTICLE_FILLING = 1,
    AMBIENT_PARTICLE_ACTIVE = 2,
    AMBIENT_PARTICLE_FADING = 3,
    AMBIENT_PARTICLE_CLEARING = 4
};

extern s8 ambientParticleState;

void ambientParticlesInit(void) {
    ambientParticleRequest = AMBIENT_REQUEST_FADE;
    ambientParticleState = AMBIENT_PARTICLE_IDLE;
    D_800DD444 = 0x258;
    ambientParticleGustTimer = 0xF0;
    ambientParticleGustStrength = 0x14;
    ambientParticleCount = 0;
    ambientParticleNodes = NULL;
}
void func_10004074(s32);
void func_100111C8(u16);
extern u16 ambientParticleSound;

void ambientParticlesSetRequest(s32 request) {
    s32 i;
    void *entry;

    if (request == AMBIENT_REQUEST_DESTROY) {
        ambientParticleRequest = AMBIENT_REQUEST_FADE;
        ambientParticleState = AMBIENT_PARTICLE_IDLE;
        if (ambientParticleNodes != NULL) {
            for (i = 0; i < 300; i++) {
                entry = ambientParticleNodes[i];
                if (entry != NULL) {
                    effectNodeDestroy(entry);
                    ambientParticleNodes[i] = NULL;
                }
            }
            func_10004074((s32)ambientParticleNodes);
            ambientParticleNodes = NULL;
        }
        func_100111C8(ambientParticleSound);
        D_800DD444 = 0;
        ambientParticleCount = 0;
        return;
    }
    if (request == AMBIENT_REQUEST_TIMED) {
        if (ambientParticleState == AMBIENT_PARTICLE_IDLE) {
            D_800DD444 = 0x258;
        } else if (ambientParticleState == AMBIENT_PARTICLE_FADING) {
            ambientParticleState = AMBIENT_PARTICLE_FILLING;
        }
        ambientParticleRequest = request;
        return;
    }
    ambientParticleRequest = request;
}
void *func_10003C40(s32, s32, s32, s32);
void func_1000F85C(u16, s32, s32);
s32 func_10010F30(s32, s32, s32, s32, s32);
extern u8 cutsceneState[];
extern s32 frameTicks;
void ambientParticlesUpdateCenter(void);
void ambientParticleSpawn(s32, s32);
void ambientParticleRetireNewest(void);
void ambientParticleSpawnGroundEffects(s32);

void ambientParticlesUpdate(s32 set) {
    s32 timer;
    s32 i;
    s32 count = 300;

    timer = ambientParticleGustTimer;
    timer -= frameTicks;
    if (timer <= 0) {
        if (ambientParticleGustStrength < 40) {
            timer = randomU32() % 31 + 20;
            ambientParticleGustStrength = (randomU32() & 0xF) + 170;
        } else {
            timer = randomU32() % 63 + 60;
            ambientParticleGustStrength = (randomU32() & 0xF) + 20;
        }
    }
    ambientParticleGustTimer = timer;
    switch (ambientParticleState) {
    case AMBIENT_PARTICLE_IDLE:
        if (ambientParticleRequest != AMBIENT_REQUEST_FADE) {
            if (ambientParticleRequest == AMBIENT_REQUEST_CONTINUOUS || D_800DD444 >= 600) {
                ambientParticleNodes = func_10003C40(count * 4, 1, 0, 0);
                i = 0;
                do {
                    ambientParticleNodes[i] = NULL;
                    i++;
                } while (i < count);
                if (ambientParticleNodes != NULL) {
                    ambientParticleState = AMBIENT_PARTICLE_FILLING;
                    D_800DD444 = 0;
                    ambientParticleSound = func_10010F30(0x6F, 0xC8, 0x40, 0, 0x80);
                }
            } else if (cutsceneState[set] == 0) {
                D_800DD444 += frameTicks;
            }
        }
        break;
    case AMBIENT_PARTICLE_FILLING:
        if (ambientParticleCount == count) {
            ambientParticleState = AMBIENT_PARTICLE_ACTIVE;
            D_800DD444 = 0;
        } else {
            for (i = 0; i < 4; i++) {
                if (ambientParticleCount != count) {
                    ambientParticleSpawn(1, 1);
                }
            }
            if (D_800DD444 > 10 && ambientParticleCount < count) {
                func_1000F85C(ambientParticleSound, 8, (ambientParticleCount << 14) / count);
                func_1000F85C(ambientParticleSound, 0x2000, 0);
            }
            D_800DD444 += frameTicks;
        }
        break;
    case AMBIENT_PARTICLE_ACTIVE:
        if (ambientParticleRequest == AMBIENT_REQUEST_CLEAR) {
            ambientParticleState = AMBIENT_PARTICLE_CLEARING;
            D_800DD444 = ambientParticleCount;
        } else if (ambientParticleRequest == AMBIENT_REQUEST_FADE || D_800DD444 >= 120) {
            ambientParticleState = AMBIENT_PARTICLE_FADING;
            D_800DD444 = ambientParticleCount;
        } else if (ambientParticleRequest == AMBIENT_REQUEST_TIMED && cutsceneState[set] == 0) {
            D_800DD444 += frameTicks;
        }
        break;
    case AMBIENT_PARTICLE_FADING:
        if (ambientParticleCount == 0) {
            ambientParticleState = AMBIENT_PARTICLE_IDLE;
            D_800DD444 = 0;
            func_100111C8(ambientParticleSound);
            func_10004074((s32)ambientParticleNodes);
            ambientParticleNodes = NULL;
        } else {
            for (i = 0; i < 4; i++) {
                ambientParticleRetireNewest();
            }
            if (D_800DD444 != 0) {
                func_1000F85C(ambientParticleSound, 8, (ambientParticleCount << 13) / D_800DD444);
            }
        }
        break;
    case AMBIENT_PARTICLE_CLEARING:
        for (i = 0; i < ambientParticleCount; i++) {
            ambientParticleRetireNewest();
        }
        ambientParticleState = AMBIENT_PARTICLE_FADING;
        ambientParticleRequest = AMBIENT_REQUEST_FADE;
        break;
    }
    if (ambientParticleCount != 0) {
        ambientParticlesUpdateCenter();
        ambientParticleSpawnGroundEffects(ambientParticleCount / 30);
    }
}
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern void *cameras;
extern s16 ambientParticleCenter[3];

void ambientParticlesUpdateCenter(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)*(f32 *)((u8 *)cameras + 0x2F8);
    y = (s32)*(f32 *)((u8 *)cameras + 0x2FC);
    z = (s32)*(f32 *)((u8 *)cameras + 0x300);
    angle = *(f32 *)((u8 *)cameras + 0x398);
    trig = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = *(f32 *)((u8 *)cameras + 0x3A0);
    trig = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    ambientParticleCenter[0] = x;
    ambientParticleCenter[2] = z;
    ambientParticleCenter[1] = y;
}
void func_1516865C(u8 *, u8, u8, u8, u8);

void ambientParticleSpawn(s32 scatterHeight, s32 arg1) {
    s32 x;
    s32 y;
    s32 z;
    s32 baseX;
    s32 baseY;
    s32 baseZ;
    u8 *camera;
    void *effect;
    s32 random;
    s32 pad;
    u8 packet[0xA8];

    packet[0xA0] = 0x11;
    *(s16 *)(packet + 0x8A) = 0x33;
    packet[0xA2] = 1;
    *(s16 *)(packet + 0x98) = 0;
    func_1516865C(packet, 0xFF, 0xFF, 0xFF, 0x50);
    camera = cameras;
    baseX = (s32)*(f32 *)(camera + 0x2F8);
    baseY = (s32)*(f32 *)(camera + 0x2FC);
    baseZ = (s32)*(f32 *)(camera + 0x300);
    x = ((s32)randomU32() % 500) + baseX;
    z = ((s32)randomU32() % 500) + baseZ;
    if (scatterHeight == 0) {
        y = baseY + 500;
    } else {
        y = ((s32)randomU32() % 500) + baseY;
    }
    random = (u32)randomU32() % 10U;
    *(s16 *)(packet + 0x8C) = x;
    *(s16 *)(packet + 0x90) = z;
    *(s16 *)(packet + 0x8E) = y;
    *(s16 *)(packet + 0x9C) = 0;
    *(s16 *)(packet + 0x9E) = 0;
    *(s16 *)(packet + 0x92) = 4;
    *(s16 *)(packet + 0x94) = random + 0x23;
    *(u16 *)(packet + 0x98) = 0x8C00;
    packet[0xA1] = random + 0xA;
    *(s32 *)(packet + 0x80) = arg1;
    *(s16 *)(packet + 0x84) = ambientParticleCount;
    effect = func_15168800(packet, 0xFF, 0);
    if (effect != 0) {
        *(void **)((u8 *)(s32)ambientParticleNodes + (ambientParticleCount * 4)) = effect;
        ambientParticleCount += 1;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A7204;

void ambientParticleUpdateNode(u8 *node) {
    s32 value;
    s32 centerX;
    s32 centerY;
    s32 centerZ;
    f32 step;
    s32 wrapped;
    s32 temp;
    f32 trig;

    trig = sqrtf(((f32)*(s16 *)(node + 0x9C) - *(f32 *)((u8 *)cameras + 0x2F8)) *
                     ((f32)*(s16 *)(node + 0x9C) - *(f32 *)((u8 *)cameras + 0x2F8)) +
                 ((f32)*(s16 *)(node + 0xA0) - *(f32 *)((u8 *)cameras + 0x300)) *
                     ((f32)*(s16 *)(node + 0xA0) - *(f32 *)((u8 *)cameras + 0x300)));
    value = 80.0f - (80.0f * trig) / 1000.0f;
    if (value < 0) {
        value = 0;
    }
    temp = *(u16 *)(node + 0xAE);
    node[0xB4] = value;
    temp += ((u32)(ambientParticleGustStrength * 0x10 * ((randomU32() & 0xFF) + 0x80))) >> 9;
    temp = (f32)temp * D_800A7204;
    if (temp > 0x3200) {
        temp = 0x3200;
    }
    *(u16 *)(node + 0xAE) = temp;
    step = (s32)(node[0xB1] * frameTicks);
    trig = func_15048A40(*(u16 *)(node + 0xAE) >> 8);
    *(s16 *)(node + 0x9C) = *(s16 *)(node + 0x9C) + step * trig;
    trig = func_150489B0(*(u16 *)(node + 0xAE) >> 8);
    temp = *(s16 *)(node + 0x9C);
    *(s16 *)(node + 0x9E) = *(s16 *)(node + 0x9E) - step * trig;
    centerX = ambientParticleCenter[0];
    centerY = ambientParticleCenter[1];
    centerZ = ambientParticleCenter[2];
    wrapped = 0;
    if (temp < centerX - 500) {
        *(s16 *)(node + 0x9C) = (centerX - 500) - ((centerX - 500) - temp) + 1000;
        wrapped = 1;
    } else if (centerX + 500 < temp) {
        *(s16 *)(node + 0x9C) = (centerX + 500) + (temp - (centerX + 500) - 1000);
        wrapped = 1;
    }
    {
        s32 pos;

        pos = *(s16 *)(node + 0x9E);
        if (pos < centerY - 500) {
            *(s16 *)(node + 0x9E) = (centerY - 500) - ((centerY - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerY + 500 < pos) {
            *(s16 *)(node + 0x9E) = (centerY + 500) + (pos - (centerY + 500) - 1000);
            wrapped = 1;
        }
        pos = *(s16 *)(node + 0xA0);
        if (pos < centerZ - 500) {
            *(s16 *)(node + 0xA0) = (centerZ - 500) - ((centerZ - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerZ + 500 < pos) {
            *(s16 *)(node + 0xA0) = (centerZ + 500) + (pos - (centerZ + 500) - 1000);
            wrapped = 1;
        }
    }
    if ((*(s32 *)(node + 0x90) & 2) && wrapped) {
        ambientParticleCount -= 1;
        *(s32 *)((u8 *)ambientParticleNodes + *(s16 *)(node + 0x94) * 4) = 0;
        effectNodeDestroy(node);
    } else if (*(s32 *)(node + 0x90) & 1) {
        if (wrapped) {
            *(s32 *)(node + 0x90) ^= 1;
        } else {
            node[0xB4] = 0;
        }
    }
}
void ambientParticleRetireNewest(void) {
    s32 i;
    u8 *node;

    for (i = ambientParticleCount - 1; i >= 0; i--) {
        node = ambientParticleNodes[i];
        if (node != NULL && !(*(s32 *)(node + 0x90) & 2)) {
            *(s32 *)(node + 0x90) |= 2;
            return;
        }
    }
}
s32 collisionNearestGroundBelow(s32, s32, s32, s32 *);
void func_1516865C(u8 *, u8, u8, u8, u8);
extern f32 D_800A7208;

void ambientParticleSpawnGroundEffects(s32 total) {
    s16 baseX;
    s16 baseZ;
    s32 x;
    s32 z;
    s32 value;
    s32 spawned;
    f32 sentinel;

    baseX = ambientParticleCenter[0];
    baseZ = ambientParticleCenter[2];
    spawned = 0;
    if (total > 0) {
        sentinel = D_800A7208;
        do {
            x = baseX + (s32)randomU32() % 500;
            z = baseZ + (s32)randomU32() % 500;
            value = collisionNearestGroundBelow(x, 0x2710, z, 0);
            if (sentinel != (f32)value) {
                u8 packet[0xB0];

                *(s32 *)(packet + 0x80) = 0;
                *(s16 *)(packet + 0x8A) = 0x80;
                *(s16 *)(packet + 0x8C) = x;
                *(s16 *)(packet + 0x8E) = value;
                *(s16 *)(packet + 0x90) = z;
                *(s16 *)(packet + 0x94) = 0x19;
                *(s16 *)(packet + 0x92) = 0x19;
                *(s16 *)(packet + 0x96) = 0;
                packet[0xA2] = 0xE;
                packet[0xA0] = 0x12;
                *(u16 *)(packet + 0x98) = 0x9804;
                packet[0xA1] = 0;
                func_1516865C(packet, 0xFF, 0xFF, 0xFF, 0xFF);
                func_15168800(packet, 0xFF, 0);
            }
            spawned++;
        } while (spawned != total);
    }
}

void func_15179CB0(void *node) {
    f32 dx;
    f32 dz;
    f32 scale;

    dz = (f32) *(s16 *)((u8 *)node + 0xA0) - *(f32 *)((u8 *)cameras + 0x300);
    dx = (f32) *(s16 *)((u8 *)node + 0x9C) - *(f32 *)((u8 *)cameras + 0x2F8);
    scale = 160.0f;
    scale *= sqrtf((dz * dz) + (dx * dx));
    *(s8 *)((u8 *)node + 0xB4) = (s8) (u32) (255.0f - (scale / 1000.0f));
}

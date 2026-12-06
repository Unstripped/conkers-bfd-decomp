#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_BC510.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - healthHudUpdate
 * - screenParticlesUpdate
 * - healthSlicesDraw
 * - screenParticlesDraw
 * - func_1509093C
 * - func_150911F4
 * - func_150918EC
 * - hudRadarDraw
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern u8 screenParticles[][0x10];
extern s8 D_800D246D;
extern s8 D_800D247D;
extern s32 screenParticleCooldown;

void screenParticlesReset(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        screenParticles[i][13] = 0;
    }
    screenParticleCooldown = 0;
}
void screenParticlesUpdate(void);
void healthHudUpdate(void);

void hudUpdate(void) {
    healthHudUpdate();
    screenParticlesUpdate();
    func_1509093C();
}
typedef struct GameBC510Node {
    u8 pad0[0x80];
    struct GameBC510Node *next;
    f32 position[3];
    f32 velocity[3];
    f32 rotation[3];
    f32 spin[3];
    u8 lifetime;
    u8 padB5[3];
} GameBC510Node;

void *func_10003C40(s32, s32, s32, s32);
void func_151EFEB8(void *, s32);
void decomposeMatrix(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 healthSliceCount;
extern GameBC510Node *healthDebrisNodes;
extern u8 drawBufferIndex;
extern u8 healthSliceMatrices[];
extern f32 healthHudWobbleVelocity[];

void func_100043B4(void *, s32);
void func_10010F30(s32, s32, s32, s32, s32);
void healthDebrisSpawn(void);
void healthSliceAdd(void);
extern u8 displayedHealthSlices;
extern u8 healthSliceTarget;
extern s32 healthHudTimer;
extern s16 healthHudPositions;
extern s16 D_8009DCBA;
extern f32 healthHudPosition;
extern f32 healthSliceScale[];
extern f32 healthHudWobble[];
extern s32 frameTicks;

void healthHudUpdate(void) {
    s32 i;
    s32 j;
    s32 lifetime;
    f32 speed;
    s32 count;
    GameBC510Node *node;
    GameBC510Node **link;

    link = &healthDebrisNodes;
    node = healthDebrisNodes;
    while (node != NULL) {
        node->velocity[1] -= 5.0f;
        node->position[0] += node->velocity[0];
        node->position[1] += node->velocity[1];
        node->position[2] += node->velocity[2];
        node->rotation[0] += node->spin[0];
        node->rotation[1] += node->spin[1];
        node->rotation[2] += node->spin[2];
        lifetime = node->lifetime;
        lifetime -= frameTicks;
        if (lifetime <= 0) {
            *link = node->next;
            func_100043B4(node, 3);
        } else {
            node->lifetime = lifetime;
            link = &node->next;
        }
        node = node->next;
    }
    if (healthSliceTarget < displayedHealthSlices) {
        healthHudTimer = 240;
        while (healthSliceTarget != displayedHealthSlices) {
            displayedHealthSlices--;
            if (healthHudPosition == (f32)D_8009DCBA) {
                healthDebrisSpawn();
            }
        }
        func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
    } else if (displayedHealthSlices < healthSliceTarget) {
        healthHudTimer = 240;
        while (healthSliceTarget != displayedHealthSlices) {
            displayedHealthSlices++;
            if (healthHudPosition == (f32)D_8009DCBA) {
                healthSliceAdd();
            }
        }
    }
    if (healthHudTimer != 0) {
        if (healthHudPosition == (f32)D_8009DCBA) {
            healthHudTimer -= frameTicks;
            if (healthHudTimer <= 0) {
                healthHudTimer = 0;
            }
            for (i = 0; i < 3; i += 2) {
                for (j = 0; j < frameTicks; j++) {
                    healthHudWobbleVelocity[i] += healthHudWobble[i] * -0.1f;
                    healthHudWobbleVelocity[i] *= 0.85f;
                    healthHudWobble[i] += healthHudWobbleVelocity[i] * frameTicks;
                }
            }
        } else if (displayedHealthSlices < healthSliceCount) {
            healthHudPosition += 50.0f * frameTicks;
            if ((f32)D_8009DCBA <= healthHudPosition) {
                healthHudPosition = (f32)D_8009DCBA;
                count = healthSliceCount - displayedHealthSlices;
                for (j = 0; j < count; j++) {
                    healthDebrisSpawn();
                }
                func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
            }
        } else {
            healthHudPosition += 50.0f * frameTicks;
            if ((f32)D_8009DCBA <= healthHudPosition) {
                healthHudPosition = (f32)D_8009DCBA;
                count = displayedHealthSlices - healthSliceCount;
                for (j = 0; j < count; j++) {
                    healthSliceAdd();
                }
            }
        }
    } else if (healthHudPosition != (f32)healthHudPositions) {
        speed = ((f32)D_8009DCBA - healthHudPosition) * 0.1f;
        if (speed < 0.01f) {
            speed = 0.01f;
        }
        healthHudPosition -= speed * frameTicks;
        if (healthHudPosition < (f32)healthHudPositions) {
            healthHudPosition = (f32)healthHudPositions;
        }
    }
    for (j = 0; j < 6; j++) {
        if (healthSliceScale[j] != 1.0f) {
            speed = frameTicks * 0.03f;
            healthSliceScale[j] += speed;
            if (healthSliceScale[j] > 1.0f) {
                healthSliceScale[j] = 1.0f;
            }
        }
    }
}

void healthDebrisSpawn(void) {
    f32 matrix[4][4];
    f32 unused;
    GameBC510Node *node;
    f32 value;

    healthSliceCount--;
    healthHudWobbleVelocity[0] = (f32)(randomU32() % 5U);
    value = healthHudWobbleVelocity[0];
    healthHudWobbleVelocity[2] = sqrtf(25.0f - value * value);
    node = func_10003C40(sizeof(*node), 1, 1, 0);
    node->next = healthDebrisNodes;
    healthDebrisNodes = node;
    func_151EFEB8(matrix, (s32)&healthSliceMatrices[(healthSliceCount << 7) +
                                          ((drawBufferIndex ^ 1) << 6)]);
    decomposeMatrix((u8 *)matrix, (s32)&node->position[0],
                  (s32)&node->position[1], (s32)&node->position[2],
                  (s32)&node->rotation[0], (s32)&node->rotation[1],
                  (s32)&node->rotation[2], (s32)&unused, (s32)&unused,
                  (s32)&unused);
    node->velocity[0] = (f32)((randomU32() & 0xFU) + 10);
    node->velocity[1] = (f32)((randomU32() & 0x1FU) + 20);
    node->velocity[2] = 0.0f;
    node->spin[0] = (f32)(randomU32() & 0xFU);
    node->spin[1] = (f32)(randomU32() & 0xFU);
    node->spin[2] = (f32)(randomU32() & 0xFU);
    node->lifetime = 0x78;
}

void healthSliceAdd(void) {
    healthSliceScale[healthSliceCount] = 0.0f;
    healthSliceCount += 1;
}
typedef struct GameBC510Entry {
    s16 x;
    s16 y;
    s16 originX;
    s16 size;
    s16 radius;
    s16 timer;
    u8 acceleration;
    u8 state;
    u8 angle;
    u8 phase;
} GameBC510Entry;

extern u8 actors[];

#define SCREEN_PARTICLE(i) (((GameBC510Entry *)screenParticles)[i])

void screenParticlesUpdate(void) {
    s32 i;
    s32 timer;
    s32 enabled;
    s32 value;
    s32 duration;

    value = screenParticleCooldown;
    if (value != 0) {
        value -= frameTicks;
        if (value < 0) value = 0;
        screenParticleCooldown = value;
    }
    if (actors[0xAD] != 0) {
        value = *(u16 *)(actors + 0xB2);
    } else {
        value = 0;
    }
    /* The original leaves enabled and duration unset on some paths. */
    if (value >= 0x5B) {
        duration = value / 240;
        if (duration >= 7) duration = 6;
        duration = 6 - duration;
        duration *= 9;
        if (duration == 0) enabled = 0;
    } else {
        enabled = 0;
    }
    for (i = 0; i < 6; i++) {
        if (SCREEN_PARTICLE(i).state == 2) {
            value = SCREEN_PARTICLE(i).timer;
            value -= frameTicks;
            if (value <= 0) {
                value = 6;
                SCREEN_PARTICLE(i).state = 3;
            }
            SCREEN_PARTICLE(i).timer = value;
        }
        switch (SCREEN_PARTICLE(i).state) {
            s32 j; // LAYOUT: a switch-body scope start is the as1 barrier after the dispatch (keeps `li at,1` in the beqz slot)

        case 0:
            if (enabled != 0 && screenParticleCooldown == 0) {
                screenParticleCooldown = 10;
                SCREEN_PARTICLE(i).state = 1;
                SCREEN_PARTICLE(i).x = 0xFC;
                SCREEN_PARTICLE(i).y = 0x60;
                SCREEN_PARTICLE(i).size = 0;
                SCREEN_PARTICLE(i).acceleration = 0;
                value = randomU32();
                SCREEN_PARTICLE(i).angle = value;
                SCREEN_PARTICLE(i).radius = 0x500;
                SCREEN_PARTICLE(i).originX = 0xFC - ((s32)((f32)SCREEN_PARTICLE(i).radius * func_15048A40(value)) >> 8);
                SCREEN_PARTICLE(i).phase = 0;
                SCREEN_PARTICLE(i).timer = duration;
            }
            break;
        case 1:
            value = SCREEN_PARTICLE(i).size;
            value += frameTicks * 200;
            if (value >= 0x666) {
                SCREEN_PARTICLE(i).state = 2;
                value = 0x666;
            }
            SCREEN_PARTICLE(i).size = value;
            break;
        case 2: {
            s32 step;

            step = frameTicks;
            timer = SCREEN_PARTICLE(i).acceleration;
            j = 0;
            if (timer < 0x20) {
                timer += step;
                if (timer >= 0x21) timer = 0x20;
                SCREEN_PARTICLE(i).acceleration = timer;
            }
            {
                s32 y;

                y = SCREEN_PARTICLE(i).y;
                y -= (step * SCREEN_PARTICLE(i).acceleration) >> 4;
                SCREEN_PARTICLE(i).y = y;
            }
            timer = SCREEN_PARTICLE(i).size;
            if (step > 0) {
                do {
                    j++;
                    timer *= 0x104;
                    timer >>= 8;
                } while (j < step);
            }
            SCREEN_PARTICLE(i).size = timer;
            SCREEN_PARTICLE(i).angle += step * 5;
            SCREEN_PARTICLE(i).radius += step * 30;
            SCREEN_PARTICLE(i).x = SCREEN_PARTICLE(i).originX + ((s32)((f32)SCREEN_PARTICLE(i).radius * func_15048A40(SCREEN_PARTICLE(i).angle)) >> 8);
            SCREEN_PARTICLE(i).phase += frameTicks * 10;
        }
            break;
        case 3:
            if (SCREEN_PARTICLE(i).timer == 0) SCREEN_PARTICLE(i).state = 0;
            break;
        }
    }
}
typedef struct GameBC510Command {
    u32 w0;
    u32 w1;
} GameBC510Command;
GameBC510Command *healthSlicesDraw(GameBC510Command *, s32);
GameBC510Command *func_150918EC(GameBC510Command *);
GameBC510Command *func_150938BC(GameBC510Command *);
GameBC510Command *hudRadarDraw(GameBC510Command *, s32, s16 *, s32, s32);
GameBC510Command *screenParticlesDraw(GameBC510Command *);
GameBC510Command *func_150911F4(GameBC510Command *);
void *spriteBeginDraw(void *);
void *func_15096934(void *);
void displayListRelease(s32);
extern u8 D_8008CD00, multiplayerActive, cutsceneState, D_800D2458;
extern f32 uiScaleX, healthHudPosition;
extern u16 hudPerspNorm;
extern s32 currentLevel, gfxListCommandLimit, healthSliceModel;
extern GameBC510Command *gfxListBuffers[];
extern u8 hudProjection[];

GameBC510Command *hudDraw(register GameBC510Command *dl) {
    GameBC510Command *original;
    s32 index;
    s32 step;
    s32 overflow;
    s16 rows[33];

    original = dl;
    if (currentLevel == 0x1D) return dl;
    { GameBC510Command *packet0 = dl++; packet0->w0 = 0xDB0E0000; packet0->w1 = hudPerspNorm; }
    { GameBC510Command *packet1 = dl++; packet1->w0 = 0xDA380007; packet1->w1 = (u32)hudProjection; }
    if (multiplayerActive != 0) {
        dl = func_150918EC(dl);
        overflow = gfxListCommandLimit < dl - *(gfxListBuffers + drawBufferIndex) ? 1 : 0;
        if (overflow != 0) return original;
        return dl;
    }
    if (D_800D2458 != 0) dl = func_150938BC(dl);
    if (cutsceneState == 1) return dl;
    if (D_8008CD00 != 0) {
        step = 0x400;
        if (uiScaleX != 1.0f) {
            step = (s32)((f32)step / uiScaleX);
            for (index = 0; index < 33; index++) *(rows + index) = (s32)((f32)index * uiScaleX);
        } else {
            for (index = 0; index < 33; index++) *(rows + index) = index;
        }
        dl = hudRadarDraw(dl, step, rows, 0x2C30, 1);
    }
    if (healthHudPosition != (f32)healthHudPositions) dl = healthSlicesDraw(dl, 0);
    else if (healthSliceModel != 0) {
        displayListRelease(0xB8);
        healthSliceModel = 0;
    }
    dl = func_150911F4(dl);
    dl = spriteBeginDraw(dl);
    dl = screenParticlesDraw(dl);
    dl = func_15096934(dl);
    overflow = gfxListCommandLimit < dl - *(gfxListBuffers + drawBufferIndex) ? 1 : 0;
    if (overflow != 0) return original;
    return dl;
}
extern s16 D_8009DC90[][3];
extern s16 D_8008FDCC;
extern s32 displayListAcquire(s32 arg0);
extern f32 D_8009DD1C;
void func_150A8050(void *, f32, f32, f32);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_150A7790(void *, s32);
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_15043E68(s32, f32, f32, f32, f32, f32, f32);

GameBC510Command *healthSlicesDraw(GameBC510Command *dl, s32 staticDisplay) {
    s32 i;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 sliceMatrix[4][4];
    f32 panelMatrix[4][4];
    GameBC510Command *cmd;
    s32 model;
    GameBC510Node *node;

    if (healthSliceModel == 0) healthSliceModel = displayListAcquire(0xB8);
    { GameBC510Command *packet0 = dl++; packet0->w0 = 0xD9F1FDFE; packet0->w1 = 0; }
    { GameBC510Command *packet1 = dl++; packet1->w0 = 0xD7000002; packet1->w1 = 0xFFFFFFFF; }
    { GameBC510Command *packet2 = dl++; packet2->w0 = 0xD9FFFFFF; packet2->w1 = 0x400; }
    { GameBC510Command *packet3 = dl++; packet3->w0 = 0xE7000000; packet3->w1 = 0; }
    { GameBC510Command *packet4 = dl++; packet4->w0 = 0xFA000000; packet4->w1 = 0xFF; }
    if (staticDisplay == 0) {
        { GameBC510Command *packet5 = dl++; packet5->w0 = 0xEF08AC0F; packet5->w1 = 0x55204C; }
        { GameBC510Command *packet6 = dl++; packet6->w0 = 0xFC127E24; packet6->w1 = 0xFFFFF9FC; }
        { GameBC510Command *packet7 = dl++; packet7->w0 = 0xFB000000; packet7->w1 = 0; }
    } else {
        { GameBC510Command *packet8 = dl++; packet8->w0 = 0xDB0E0000; packet8->w1 = hudPerspNorm; }
        { GameBC510Command *packet9 = dl++; packet9->w0 = 0xDA380007; packet9->w1 = (u32)hudProjection; }
        { GameBC510Command *packet10 = dl++; packet10->w0 = 0xEF08AC0F; packet10->w1 = 0x5041CC; }
        { GameBC510Command *packet11 = dl++; packet11->w0 = 0xFC12D225; packet11->w1 = 0xFFA7FFFF; }
        { GameBC510Command *packet12 = dl++; packet12->w0 = 0xFB000000; packet12->w1 = (D_8008FDCC & 0xFF) | ~0xFF; }
    }
    count = healthSliceCount;
    model = healthSliceModel;
    if (staticDisplay != 0) {
        x = (f32)(&healthHudPositions)[3] - 54.0f;
        y = (f32)(&healthHudPositions)[4] - 52.0f;
        z = (f32)(&healthHudPositions)[5] - D_8009DD1C;
        count = healthSliceTarget;
        func_150A8050(panelMatrix, 50.0f, -20.0f, -20.0f);
        cmd = (GameBC510Command *)model;
        scale = 1.0f;
        {
            s32 op;
            do {
                op = (cmd->w0 >> 24) & 0xFF;
                if (op != 0xEF) {
                    if (op == 0xFC) {
                        cmd->w0 = 0;
                    }
                } else {
                    cmd->w1 = 0x5041C8;
                }
                cmd++;
            } while (op != 0xDF);
        }
    } else {
        x = (&healthHudPosition)[0];
        y = (&healthHudPosition)[1];
        z = (&healthHudPosition)[2];
        func_150A8050(panelMatrix, healthHudWobble[0] + 50.0f, -20.0f, healthHudWobble[2] + -20.0f);
    }
    func_15043EC8(panelMatrix, 1.0f, 1.0f, 1.0f, x, y, z);
    for (i = 0; i < count; i++) {
        if (staticDisplay == 0) scale = healthSliceScale[i];
        func_150A7CB0(sliceMatrix, scale, scale, scale);
        sliceMatrix[3][0] = (f32)D_8009DC90[i][0];
        sliceMatrix[3][1] = (f32)D_8009DC90[i][1];
        sliceMatrix[3][2] = (f32)D_8009DC90[i][2];
        func_150A7A48(sliceMatrix, panelMatrix, sliceMatrix);
        func_150A7790(sliceMatrix, (s32)&(healthSliceMatrices + i * 128)[drawBufferIndex << 6]);
        { GameBC510Command *packet13 = dl++; packet13->w0 = 0xDA380003; packet13->w1 = (u32)&(healthSliceMatrices + i * 128)[drawBufferIndex << 6]; }
        { GameBC510Command *packet14 = dl++; packet14->w0 = 0xDE000000; packet14->w1 = model; }
    }
    if (staticDisplay == 0) {
        node = healthDebrisNodes;
        if (node != NULL) {
            do {
                func_15043E68((s32)node + (drawBufferIndex << 6), *(f32 *)&node->rotation[0], *(f32 *)&node->rotation[1], *(f32 *)&node->rotation[2], node->position[0], node->position[1], node->position[2]);
                { GameBC510Command *packet15 = dl++; packet15->w0 = 0xDA380003; packet15->w1 = (u32)node + (drawBufferIndex << 6); }
                { GameBC510Command *packet16 = dl++; packet16->w0 = 0xDE000000; packet16->w1 = model; }
                node = node->next;
            } while (node != NULL);
        }
    }
    return dl;
}

typedef struct GameBC510Sprite {
    u8 pad0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 padB[2];
    u8 flags;
    u8 padE[2];
    void *texture;
} GameBC510Sprite;

s32 spriteDrawScreen(s32, void *, f32, f32);
s32 textureResourceLoad(s32, s32 *, s32, s32);
s32 spriteLoadTexture();
extern s32 D_800903D4;
extern s32 D_80091840;

GameBC510Command *screenParticlesDraw(GameBC510Command *dl) {
    GameBC510Sprite sprite;
    s32 i;
    s32 first;
    f32 wave;
    s32 size;
    s16 x;
    s16 y;
    s32 flags;
    s32 remaining;
    s32 loaded;

    sprite.alpha = 0xFF;
    sprite.flags = 0;
    { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xFCFFB5FF; packet->w1 = 0xFFFCFE38; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xEF102C0F; packet->w1 = 0x0C184244; }
    first = 1;
    for (i = 0; i < 6; i++) {
        if (SCREEN_PARTICLE(i).state == 1 || SCREEN_PARTICLE(i).state == 2) {
            if (first != 0) {
                textureResourceLoad(D_80091840, &loaded, 3, 0);
                first = 0;
                dl = (GameBC510Command *)spriteLoadTexture((s32)dl, &D_800903D4, 0, &sprite, 0, 0, 0, 2, 3);
            }
            wave = func_15048A40(SCREEN_PARTICLE(i).phase);
            x = SCREEN_PARTICLE(i).x;
            y = SCREEN_PARTICLE(i).y;
            sprite.width = (s32)((f32)SCREEN_PARTICLE(i).size * ((0.2f * wave) + 1.0f));
            sprite.height = (s32)((f32)SCREEN_PARTICLE(i).size * ((-0.2f * wave) + 1.0f));
            dl = (GameBC510Command *)spriteDrawScreen((s32)dl, &sprite, (f32)x, (f32)y);
        }
    }
    first = 1;
    for (i = 0; i < 6; i++) {
        flags = 0;
        if (SCREEN_PARTICLE(i).state == 3) {
            x = SCREEN_PARTICLE(i).x;
            y = SCREEN_PARTICLE(i).y;
            size = SCREEN_PARTICLE(i).size;
            sprite.width = size;
            sprite.height = size;
            if ((randomU32() & 0xFFU) < 0x80U) {
                flags = 1;
            }
            if ((randomU32() & 0xFFU) < 0x80U) {
                flags |= 2;
            }
            sprite.flags = flags;
            if (first != 0) {
                first = 0;
                dl = (GameBC510Command *)spriteLoadTexture((s32)dl, &D_80091840, 0, &sprite, 0, 0, 0, 2, 3);
            }
            dl = (GameBC510Command *)spriteDrawScreen((s32)dl, &sprite, (f32)x, (f32)y);
            remaining = SCREEN_PARTICLE(i).timer;
            remaining -= frameTicks;
            if (remaining < 0) {
                remaining = 0;
            }
            SCREEN_PARTICLE(i).timer = remaining;
        }
    }
    return dl;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_1509093C.s")
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 D_80083440[], D_800835C0[], D_80084160[], D_80084190[];

typedef struct GameBC510DisplayState {
    u8 matrices[0x80];
    u32 displayList;
    u32 buffers[2];
    u8 pad8C[0x14];
    f32 x, fieldA4, y;
    u8 padAC[4];
    u16 resources[4];
    u8 padB8[2];
    u8 alpha;
} GameBC510DisplayState;
extern u8 D_800D24C8[];

#define DISPLAY_STATE ((GameBC510DisplayState *)D_800D24C8)

GameBC510Command *func_150911F4(GameBC510Command *dl) {
    u16 resource0, resource1, resource2, resource3;
    s32 address;
    f32 angleX;
    f32 angleY;
    s32 loaded;
    f32 posX;
    f32 posY;
    f32 posZ;

    if (DISPLAY_STATE->alpha == 0) {
        return dl;
    }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = (u32)D_80084160; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD9FFFFFF; packet->w1 = 0x400; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD9F1FDFE; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD9BDFFFF; packet->w1 = 0; }
    if (DISPLAY_STATE->alpha < 0xFF) {
        { GameBC510Command *packet = dl++; packet->w0 = 0xDB060020; packet->w1 = (u32)D_80083440; }
    } else {
        { GameBC510Command *packet = dl++; packet->w0 = 0xDB060020; packet->w1 = (u32)D_800835C0; }
    }
    posX = 667.0f;
    posY = 152.0f;
    posZ = -1668.0f;
    angleY = -11.0f;
    angleY += DISPLAY_STATE->y;
    angleX = -1.0f - DISPLAY_STATE->x;
    func_15043D90((s32)(DISPLAY_STATE->matrices + (drawBufferIndex << 6)), angleX, angleY, 0.0f,
                  4.05f, 4.05f, 4.05f, posX, posY, posZ);
    { GameBC510Command *packet = dl++; packet->w0 = 0xDA380003; packet->w1 = (u32)(DISPLAY_STATE->matrices + (drawBufferIndex << 6)); }
    { GameBC510Command *packet = dl++; packet->w0 = 0xF8000000; packet->w1 = 0xFF; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xFA00F200; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = DISPLAY_STATE->alpha & 0xFF; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDB06000C; packet->w1 = (u32)(DISPLAY_STATE->matrices + (drawBufferIndex << 6)); }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDB060004; packet->w1 = DISPLAY_STATE->buffers[drawBufferIndex]; }
    resource0 = DISPLAY_STATE->resources[0];
    if (resource0) {
        address = textureResourceLoad(resource0, &loaded, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xdb060018; packet->w1 = address; }
    }
    resource1 = DISPLAY_STATE->resources[1];
    if (resource1) {
        address = textureResourceLoad(resource1, &loaded, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xdb06001c; packet->w1 = address; }
    }
    resource2 = DISPLAY_STATE->resources[2];
    if (resource2) {
        address = textureResourceLoad(resource2, &loaded, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xdb060028; packet->w1 = address; }
    }
    resource3 = DISPLAY_STATE->resources[3];
    if (resource3) {
        address = textureResourceLoad(resource3, &loaded, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xdb06002c; packet->w1 = address; }
    }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = DISPLAY_STATE->displayList; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = (u32)D_80084190; }
    return dl;
}
extern u8 D_D16;

GameBC510Command *func_15091534(GameBC510Command *dl, s32 textureIndex, s8 *loadedOut) {
    s32 address;

    *loadedOut = 0;
    address = textureResourceLoad((s32)&D_D16 + textureIndex, 0, 3, 0);
    if (address != 0x80000000) {
        { GameBC510Command *command = dl++; command->w0 = 0xFD500000; command->w1 = address; }
        { GameBC510Command *command = dl++; command->w0 = 0xF5500000; command->w1 = 0x07098260; }
        { GameBC510Command *command = dl++; command->w0 = 0xE6000000; command->w1 = 0; }
        { GameBC510Command *command = dl++; command->w0 = 0xF3000000; command->w1 = 0x073FF000; }
        { GameBC510Command *command = dl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { GameBC510Command *command = dl++; command->w0 = 0xF5400800; command->w1 = 0x00098260; }
        { GameBC510Command *command = dl++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
        { GameBC510Command *command = dl++; command->w0 = 0xFD100000; command->w1 = address + 0x800; }
        { GameBC510Command *command = dl++; command->w0 = 0xE6000000; command->w1 = 0; }
        { GameBC510Command *command = dl++; command->w0 = 0xF0000000; command->w1 = 0x0603C000; }
        { GameBC510Command *command = dl++; command->w0 = 0xEF00AC3F; command->w1 = 0x00504244; }
        *loadedOut = 1;
    }
    return dl;
}
extern u8 D_8009DCC0[];
extern u8 D_8009DCC4[];
extern u8 D_8009DCCC[];
extern u8 D_8009DCD4[];
extern u8 D_8009DCD8[];
extern u8 D_8009DCE0[];

void func_150916B4(s32 x, s32 y, s32 ticks, s32 flags) {
    s32 seconds;
    s32 minutes;
    s32 shift;
    s32 hundredths;
    s32 rem;

    if (ticks >= 0x57030) {
        ticks = 0x57030;
    }
    hundredths = ((ticks % 60) * 100) / 60;
    if (hundredths >= 100) {
        hundredths = 99;
    }
    x -= 8;
    if (ticks >= 0) {
        seconds = ticks / 60;
        minutes = seconds / 60;
        if (minutes >= 10) {
            shift = 5;
        } else {
            shift = 0;
        }
        hudLayoutQueueAt(x - shift - 8, y, flags, D_8009DCC0, minutes);
        rem = seconds % 60;
        hudLayoutQueueAt(x, y, flags, D_8009DCC4, rem);
        hudLayoutQueueAt(x + 0x10, y, flags, D_8009DCCC, hundredths);
    } else {
        hudLayoutQueueAt(x - 8, y, flags, D_8009DCD4);
        hudLayoutQueueAt(x, y, flags, D_8009DCD8);
        hudLayoutQueueAt(x + 0x10, y, flags, D_8009DCE0);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_150918EC.s")
/* Call context: func_15093878: unique active project prototype */
void func_15093878(void);
extern u8 D_800D2458;

/* Descriptive role: timer_display_set_enabled.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_15093818(s32 enabled) {
    if ((enabled != 0) && (D_800D2458 == 0)) {
        D_800D2458 = 1;
        func_15093878();
        return;
    }
    if ((enabled == 0) && (D_800D2458 != 0)) {
        D_800D2458 = 0;
    }
}
extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 displayListAcquire(s32 arg0);
extern s32 D_800D2448;
extern void *D_800D244C;

/* Descriptive role: timer_display_init.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_15093878(void) {
    D_800D2448 = displayListAcquire(0xBA);
    D_800D244C = func_10003C40(0x80, 1, 1, 0);
}
void func_150A7D00(volatile s64 *, f32, f32, f32);
extern u8 D_11AD;
extern s32 D_800D2450;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
GameBC510Command *func_150938BC(GameBC510Command *dl) {
    s32 x = 0x78;
    s32 y = 0x81;
    s32 z = -0x12F;
    s32 digit;
    s32 value;
    s32 address;

    digit = 4;
    value = (D_800D2450 / 30) % 60;
    do {
        address = textureResourceLoad((s32)&D_11AD + value % 10, 0, 3, 0);
        if (address == 0x80000000) {
            return dl;
        }
        { GameBC510Command *packet = dl++; packet->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(digit * 4, 0, 16); packet->w1 = address; }
        if (digit == 3) {
            value = (D_800D2450 / 30) / 60;
        } else {
            value /= 10;
        }
        digit--;
    } while (digit != 0);
    func_150A7D00((s64 *)((drawBufferIndex << 6) + (u8 *)D_800D244C), x, y, z);
    { GameBC510Command *packet = dl++; packet->w0 = 0xDA380003; packet->w1 = (u32)((drawBufferIndex << 6) + (u8 *)D_800D244C); }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = D_800D2448; }
    return dl;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/hudRadarDraw.s")

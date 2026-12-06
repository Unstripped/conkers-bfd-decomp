#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A20A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_debris_family.md
 *
 * TODO: Implement these source-unit functions:
 * - effectWanderUpdate
 * - func_1517685C
 * - func_15176DF0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game17725CEntry {
    u8 *model;
    u8 pad[0x10];
} Game17725CEntry;
extern Game17725CEntry D_800DDE88[];
typedef struct Game174BF0Actor {
    u8 pad0[0x90];
    s8 group, phase;
    s16 flags;
    u8 *model;
    f32 x, y, z;
    s16 timer, enabled;
    f32 pitch, yaw, roll, velocity, yawStep, fieldBC, scale;
    u8 padC4[4];
    f32 baseHeight;
    u8 padCC[0x1C];
    u32 surfaceFlags;
    u8 brightness;
    s8 modelIndex;
    u16 sound;
    s8 opacity, fieldF1;
} Game174BF0Actor;
u16 func_10010E78(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 collisionNearestGroundBelow(s32, s32, s32, s32 *);
extern s32 collisionTriangles, triangleAttributes;
extern u8 *cameras;
extern u8 D_800A7170[];

void func_15174BF0(s32 count, s32 group, s32 centerX, s32 centerY, s32 centerZ, s32 cameraIndex, f32 scaleBase, f32 scaleRange, s32 options) {
    f32 height;
    s32 baseAngle;
    s32 pitch;
    s32 x, z;
    s32 angle;
    s32 modelIndex;
    s32 index;
    s32 range;
    u32 flags;
    f32 delta[3];
    Game174BF0Actor *actor;
    s32 surface;

    height = (f32)centerY;
    delta[0] = (f32)centerX - *(f32 *)(cameras + 0x2f8 + cameraIndex * 0x9A0);
    delta[1] = height - *(f32 *)(cameras + 0x2fc + cameraIndex * 0x9A0);
    delta[2] = (f32)centerZ - *(f32 *)(cameras + 0x300 + cameraIndex * 0x9A0);
    baseAngle = (s32)func_15048FC8(delta);
    index = 0;
    if (count > 0) {
        do {
            actor = func_15167A68(0xA, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            x = (s32)(randomU32() & 0x7F) + centerX - 0x3F;
            z = (s32)(randomU32() & 0x7F) + centerZ - 0x3F;
            actor->group = group;
            actor->flags = 3;
            actor->y = height;
            actor->x = (f32)x;
            actor->z = (f32)z;
            actor->timer = randomU32() % 15U + 0xA;
            actor->enabled = 1;
            angle = (s32)(randomU32() & 0x1F) + baseAngle - 0xF;
            if (angle < 0) angle += 0x168;
            else if (angle >= 0x168) angle -= 0x168;
            pitch = (s32)(randomU32() & 0x1F) - 0xF;
            actor->roll = 0.0f;
            actor->velocity = -1.0f;
            actor->pitch = (f32)pitch;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(randomU32() & 0xFF) - 0x80) * 0.01f;
            actor->fieldBC = 0.0f;
            actor->scale = (f32)(s32)(randomU32() & 0xFFFF) * 0.000030517578125f * scaleRange + scaleBase;
            modelIndex = randomU32() & 1;
            actor->model = D_800DDE88[modelIndex].model;
            actor->modelIndex = modelIndex;
            if (index == 0) actor->sound = func_10010E78(0, 0xA2, 0x7D00, 0, 0, 0, x, centerY, z, 0x3E8, 0xFA0);
            else actor->sound = 0;
            actor->surfaceFlags = 0;
            if (options & 1) {
                actor->flags |= 0x80;
                actor->baseHeight = (f32)collisionNearestGroundBelow(x, centerY, z, &surface);
                if (surface != 0) {
                    range = (surface - collisionTriangles) / 12;
                    flags = ((u32 *)triangleAttributes)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = D_800A7170[(flags >> 5) & 3];
            } else actor->brightness = 0;
            actor->opacity = 0;
            actor->fieldF1 = 0;
            index++;
        } while (index != count);
    }
}
typedef struct Game174FA4Surface {
    s32 height;
    u8 pad04[0xC];
} Game174FA4Surface;

s32 func_150A3A70(s32, s32);
void collisionSelectSet(s32);
extern Game174FA4Surface groundHits[];
extern s32 D_800DDF14;

void func_15174FA4(s32 spawnCount, s32 group, s32 centerX, s32 centerY,
                   s32 centerZ, s32 areaSize, s32 unused, s32 mode,
                   f32 scaleBase, f32 scaleRange) {
    f32 height;
    s32 initialX;
    s32 initialHeight;
    s32 x;
    s32 z;
    s32 radius;
    s32 minimum;
    s32 count;
    s32 i;
    s32 index;
    Game174BF0Actor *actor;

    initialX = centerX;
    initialHeight = centerY;
    if (mode == 0) collisionSelectSet(0);
    index = 0;
    if (spawnCount > 0) {
        do {
            actor = func_15167A68(0x13, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            radius = areaSize >> 1;
            height = (f32)initialHeight;
            x = (randomU32() % (u32)areaSize) + initialX - radius;
            z = (randomU32() % (u32)areaSize) + centerZ - radius;
            actor->group = group;
            actor->x = (f32)x;
            actor->y = height;
            actor->z = (f32)z;
            actor->timer = randomU32() % 3U + 4;
            actor->enabled = 0;
            actor->pitch = (f32)((s32)(randomU32() & 0x1F) - 0xF);
            actor->yaw = (f32)(randomU32() % 360U);
            actor->roll = (f32)((s32)(randomU32() & 0x1F) - 0xF);
            actor->velocity = 0.0f;
            actor->fieldBC = 0.0f;
            actor->yawStep = 3.0f;
            actor->scale = (f32)(s32)(randomU32() & 0xFFFF) * 0.000030517578125f * scaleRange + scaleBase;
            actor->model = (u8 *)D_800DDF14;
            actor->modelIndex = 7;
            count = func_150A3A70(x, z);
            if (count == 0) {
                effectNodeDestroyFree(actor);
            } else {
                minimum = groundHits[0].height;
                for (i = 1; i < count; i++) {
                    if (groundHits[i].height < minimum) {
                        minimum = groundHits[i].height;
                    }
                }
                minimum >>= 8;
                actor->baseHeight = (f32)minimum;
                if (mode == 0) {
                    actor->phase = 0;
                    actor->y = (f32)(minimum + 10);
                    actor->flags = 1;
                } else {
                    actor->phase = 2;
                    actor->flags = 4;
                    *(f32 *)((u8 *)actor + 0xE4) = (f32)((s32)(randomU32() & 0x7F) + minimum + 300);
                    actor->y = (f32)((s32)(randomU32() & 0x7F) + minimum + 300);
                }
                *(f32 *)((u8 *)actor + 0xCC) = 0;
                *(s16 *)((u8 *)actor + 0xD0) = initialX;
                *(s16 *)((u8 *)actor + 0xD4) = centerZ;
                *(s16 *)((u8 *)actor + 0xD6) = radius;
                *(f32 *)((u8 *)actor + 0xE0) = 0;
                *(s16 *)((u8 *)actor + 0xDC) = 0;
                actor->surfaceFlags = 0;
                actor->brightness = 0;
                actor->opacity = 0;
                actor->fieldF1 = 0;
            }
            index++;
        } while (index != spawnCount);
    }
}
extern f32 D_800A7178;
void func_15175390(s32 count, s32 group, s32 centerX, s32 centerY, s32 centerZ, s32 outerRadius, s32 cameraIndex, s32 heightRange,
                   s32 innerRadius, s32 spawnFlags, s32 kindBase, u32 kindCount, s32 modelBase, s32 modelMask, s32 phase,
                   f32 scaleBase, f32 scaleRange, s32 options) {
    s32 x;
    s32 y;
    s32 z;
    s32 index;
    Game174BF0Actor *actor;
    s32 angle;
    s32 baseAngle;
    s32 range;
    u32 flags;
    f32 delta[3];
    u32 slot;
    s32 surface;

    if (!(spawnFlags & 0x40) || heightRange > 0) {
        if (spawnFlags & 0x10000) {
            delta[0] = (f32)centerX - *(f32 *)((u8 *)cameras + cameraIndex * 0x9A0 + 0x2F8);
            delta[1] = (f32)centerY - *(f32 *)((u8 *)cameras + cameraIndex * 0x9A0 + 0x2FC);
            delta[2] = (f32)centerZ - *(f32 *)((u8 *)cameras + cameraIndex * 0x9A0 + 0x300);
            baseAngle = (s32)func_15048FC8(delta);
        }
        for (index = 0; index < count; index++) {
            if (kindCount != 0) {
                slot = randomU32() % kindCount;
            } else {
                slot = 0;
            }
            actor = func_15167A68(kindBase + slot, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            range = outerRadius - innerRadius;
            x = (s32)randomU32() % range;
            y = centerY;
            x = (x < 0) ? x - innerRadius : x + innerRadius;
            x += centerX;
            z = (s32)randomU32() % range;
            z = (z < 0) ? z - innerRadius : z + innerRadius;
            z += centerZ;
            if (phase == 0 || (options & 1)) {
                actor->baseHeight = (f32)collisionNearestGroundBelow(x, centerY, z, &surface);
            }
            if (phase == 0) {
                y = (s32)actor->baseHeight;
            } else if (heightRange != 0) {
                y += randomU32() % (u32)heightRange;
            }
            actor->group = group;
            actor->flags = spawnFlags;
            actor->phase = phase;
            actor->x = (f32)x;
            actor->y = (f32)y;
            actor->z = (f32)z;
            actor->timer = randomU32() % 15U + 0xA;
            actor->enabled = 0;
            if (spawnFlags & 0x10000) {
                angle = (s32)(randomU32() & 0x1F) + baseAngle - 0xF;
                if (angle < 0) angle += 0x168;
                else if (angle >= 0x168) angle -= 0x168;
            } else {
                angle = randomU32() % 360U;
            }
            if (spawnFlags & 0x20000) {
                actor->pitch = (f32)((s32)(randomU32() & 0x1F) - 0xF);
                actor->velocity = -1.0f;
            } else {
                actor->pitch = 0.0f;
                actor->velocity = 0.0f;
            }
            actor->roll = 0.0f;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(randomU32() & 0xFF) - 0x80) * D_800A7178;
            actor->fieldBC = 0.0f;
            actor->scale = (f32)(s32)(randomU32() & 0xFFFF) * 0.000030517578125f * scaleRange + scaleBase;
            if (modelMask != -1) {
                if (modelMask != 0) slot = randomU32() & modelMask;
                else slot = 0;
            }
            slot += modelBase;
            actor->model = D_800DDE88[slot].model;
            actor->modelIndex = slot;
            *(s16 *)((u8 *)actor + 0xD0) = centerX;
            *(s16 *)((u8 *)actor + 0xD2) = centerY;
            *(s16 *)((u8 *)actor + 0xD4) = centerZ;
            *(s16 *)((u8 *)actor + 0xD6) = outerRadius;
            *(s16 *)((u8 *)actor + 0xD8) = innerRadius;
            *(s16 *)((u8 *)actor + 0xDA) = heightRange;
            *(s16 *)((u8 *)actor + 0xDC) = 0;
            *(s16 *)((u8 *)actor + 0xDE) = 0;
            actor->surfaceFlags = 0;
            *(f32 *)((u8 *)actor + 0xE0) = 0;
            if (index == 0) {
                if (kindBase == 0xA) {
                    actor->sound = func_10010E78(0, 0xA2, 0x7D00, 0, 0, 0, x, y, z, 0x3E8, 0xFA0);
                }
            } else {
                actor->sound = 0;
            }
            if (options & 1) {
                actor->flags |= 0x80;
                if (surface != 0) {
                    range = (surface - collisionTriangles) / 12;
                    flags = ((u32 *)triangleAttributes)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = D_800A7170[(flags >> 5) & 3];
            } else {
                actor->brightness = 0;
            }
            actor->opacity = 0;
            actor->fieldF1 = 0;
        }
    }
}
typedef struct Game17725CState {
    u8 maxSpeed;
    u8 minSpeed;
    u8 wanderTime;
    u8 turnTime;
    f32 maxRoll;
    f32 maxPitch;
    u8 padC[4];
    f32 maxYawStep;
    u8 pad14[4];
    f32 scale;
    f32 increment;
    f32 swapLimit;
    f32 angle;
    f32 magnitude;
    u8 pad2C[4];
    f32 firstRadius;
    f32 secondRadius;
} Game17725CState;

typedef struct D11GEffect {
    u8 kind;
    u8 pad1[0x8F];
    u8 group;
    u8 phase;
    s16 flags;
    u8 *model;
    f32 x, y, z;
    s16 speed;
    s16 accel;
    f32 pitch, yaw, roll;
    f32 velocity;    /* orbit angle while flag 0x200 is set */
    f32 yawStep;
    f32 rollStep;    /* orbit radius while flag 0x200 is set */
    u8 padC0[8];
    f32 baseHeight;
    u8 padCC[4];
    s16 centerX, baseY, centerZ;
    s16 outerRadius, innerRadius, heightRange;
    s16 turnTimer, heightTimer;
    f32 targetYaw;
    f32 targetHeight;
    u32 surfaceFlags;
    u8 padEC;
    u8 slot;
    u16 sound;
    u8 opacity;
    u8 fading;
} D11GEffect;

typedef struct D11GResourceSlot {
    s32 loaded;
    u8 *forwardModel;
    u8 *backwardModel;
    u8 pad0C[8];
} D11GResourceSlot;

f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)
f32 func_150484A0(f32, f32);
s32 func_1000F3D0(u16);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_150AD960(s32, s32, s32, s32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
s32 func_1510AEE0(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
extern Game17725CState D_8008D0B0[];
extern u8 effectResourceSlots[];
extern s32 frameTicks, effectDisplayLists[];
extern s8 resourceSlotKeepAlive[];
extern u8 effectGroupInUse[];
extern u8 D_800DDF60[];
extern u8 cutsceneState;
extern u8 cutsceneIndex;
extern s32 currentLevel;
extern s32 cutsceneTime[];
extern s32 D_800D2138;
extern u8 viewFloatMatrices[];
extern f32 viewFrustumScale, D_800D35E4;
extern f32 nearClipDistance;
extern f32 farClipDistance;

void effectWanderUpdate(void *arg) {
    D11GEffect *effect = arg;
    f32 dir[3];
    f32 rad[3];
    f32 sinPitch;
    f32 sinYaw;
    f32 cosPitch;
    f32 cosYaw;
    f32 limit;
    f32 pad1;
    s32 dist;
    s32 angle;
    s32 pad2;
    u32 flags;
    f32 delta[3];
    s32 surface;
    Game17725CState *params;
    D11GResourceSlot *slotInfo;
    s32 alpha;
    f32 dx;
    f32 dz;
    s32 pad3;
    s32 inside;

    if (((D11GResourceSlot *)effectResourceSlots + effect->slot)->loaded == 0 || effectDisplayLists[effect->slot] == 0) {
        effectNodeDestroy(effect);
        return;
    }
    alpha = effect->opacity;
    if ((effect->slot == 8 || effect->slot == 9) && currentLevel == 6 && cutsceneState != 0 && cutsceneIndex == 0xF) {
        effect->flags &= ~8;
        if (cutsceneState == 0 || cutsceneIndex != 0xF) {
            effectNodeDestroy(effect);
            return;
        }
        if (cutsceneTime[0] >= 60 && !(effect->flags & 0x200)) {
            effect->flags = (effect->flags & ~0x4C) | 0x200;
            dx = effect->x - (-3478.0f);
            dz = effect->z - 3858.0f;
            effect->velocity = 1.5707964f - func_150484A0(dx, dz);
            effect->yawStep = 0.0115f;
            effect->rollStep = sqrtf(dx * dx + dz * dz);
        }
    }
    if (effect->fading == 0) {
        if ((effect->flags & 8) && effectGroupInUse[effect->group] == 0) {
            effect->fading = 1;
        } else if (alpha != 0xFF) {
            alpha += frameTicks * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            effect->opacity = alpha;
        }
    } else {
        if (alpha == 0) {
            effectNodeDestroy(effect);
            return;
        }
        alpha -= frameTicks * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        effect->opacity = alpha;
    }
    slotInfo = (D11GResourceSlot *)effectResourceSlots + effect->slot;
    params = &D_8008D0B0[effect->slot];
    resourceSlotKeepAlive[effect->slot] = 1;
    inside = effect->sound; /* reused as the sound handle */
    if (inside != 0) {
        if (func_1000F3D0(inside) != 0) {
            func_1000F91C(effect->sound, 0x7D00, 0, 0, 0, (s32)effect->x, (s32)effect->y, (s32)effect->z, 1000, 4000);
        } else {
            effect->sound = 0;
        }
    }
    if (effect->flags & 4) {
        f32 step;

        dist = func_150AD960((s32)effect->x, (s32)effect->z, effect->centerX, effect->centerZ);
        if ((effect->flags & 0x10) && dist < effect->innerRadius) {
            inside = 1;
        } else {
            inside = 0;
        }
        if (effect->outerRadius < dist || inside != 0) {
            delta[0] = (f32)effect->centerX - effect->x;
            delta[2] = effect->z - (f32)effect->centerZ;
            angle = func_150490A8(delta);
            if (inside != 0) {
                angle += 0x80;
            }
            if (angle >= 0x100) {
                angle -= 0x100;
            }
            effect->targetYaw = angle * 1.40625f;
            effect->turnTimer = params->turnTime;
            effect->phase = 3;
        }
        if (effect->phase == 3) {
            step = frameTicks * 0.5f;
            if (effect->targetYaw < effect->yaw) {
                step = -step;
            }
            if (fabsf(effect->targetYaw - effect->yaw) >= 180.0f) {
                step = -step;
            }
            if ((step > 0.0f && effect->yawStep < 0.0f) || (step < 0.0f && effect->yawStep > 0.0f)) {
                effect->phase = 2;
            } else {
                effect->yawStep += step;
            }
        }
        if (effect->phase == 2) {
            if (effect->yawStep != 0.0f) {
                if (effect->yawStep > 0.0f) {
                    effect->yawStep -= frameTicks * 0.5f;
                    if (effect->yawStep < 0.0f) {
                        effect->yawStep = 0.0f;
                    }
                } else {
                    effect->yawStep += frameTicks * 0.5f;
                    if (effect->yawStep > 0.0f) {
                        effect->yawStep = 0.0f;
                    }
                }
            }
            effect->turnTimer -= frameTicks;
            if (effect->turnTimer <= 0) {
                effect->targetYaw = randomU32() % 360;
                effect->turnTimer = params->wanderTime;
                effect->phase = 3;
            }
        }
        if (params->maxYawStep < fabsf(effect->yawStep)) {
            effect->yawStep = (effect->yawStep > 0.0f) ? params->maxYawStep : -params->maxYawStep;
        }
    }
    if (effect->flags & 0x80) {
        effect->baseHeight = collisionNearestGroundBelow((s32)effect->x, (s32)effect->y, (s32)effect->z, &surface);
        if (surface != 0) {
            dist = (surface - collisionTriangles) / 12;
            flags = ((u32 *)triangleAttributes)[dist];
        } else {
            flags = 0;
        }
        effect->surfaceFlags = flags;
    }
    if (effect->flags & 0x40) {
        if (effect->heightTimer >= 0) {
            effect->heightTimer -= frameTicks;
            if (effect->heightTimer <= 0) {
                effect->heightTimer = -1;
                effect->targetHeight = (f32)(randomU32() % effect->heightRange) + effect->baseY;
                if (effect->y < effect->targetHeight) {
                    effect->velocity = -1.0f;
                } else {
                    effect->velocity = 1.0f;
                }
            } else if (effect->pitch > 0.0f) {
                effect->velocity = -1.0f;
            } else if (effect->pitch < 0.0f) {
                effect->velocity = 1.0f;
            }
        } else if ((effect->velocity > 0.0f && effect->y < effect->targetHeight) ||
                   (effect->velocity < 0.0f && effect->targetHeight < effect->y)) {
            effect->heightTimer = 120;
            effect->velocity = -effect->velocity;
        }
    }
    if (!(effect->flags & 0x200)) {
        effect->pitch += effect->velocity;
        effect->pitch = (effect->pitch < -params->maxPitch) ? -params->maxPitch
                      : (effect->pitch > params->maxPitch)  ? params->maxPitch
                                                            : effect->pitch;
        if (0.2f < fabsf(effect->yawStep)) {
            effect->yaw += effect->yawStep;
            if (effect->yaw < 0.0f) {
                effect->yaw += 360.0f;
            } else if (effect->yaw >= 360.0f) {
                effect->yaw -= 360.0f;
            }
            if (!(effect->flags & 0x20)) {
                effect->rollStep = -effect->yawStep;
                effect->roll += effect->rollStep;
                effect->roll = (effect->roll < -params->maxRoll) ? -params->maxRoll
                             : (effect->roll > params->maxRoll)  ? params->maxRoll
                                                                 : effect->roll;
            }
        } else {
            if (effect->roll > 0) {
                effect->rollStep = -1.0f;
            } else if (effect->roll < 0) {
                effect->rollStep = 1.0f;
            }
            effect->roll += effect->rollStep;
            if (fabsf(effect->roll) < 0.2f) {
                effect->roll = 0;
            }
        }
        effect->speed += effect->accel;
        effect->speed = (effect->speed < params->minSpeed) ? params->minSpeed
                      : (effect->speed > params->maxSpeed) ? params->maxSpeed
                                                           : effect->speed;
    }
    if (!(effect->flags & 1)) {
        if (effect->pitch >= 0) {
            limit = params->swapLimit;
            if (effect->model == slotInfo->forwardModel && params->scale < limit && -limit < params->scale) {
                effect->model = slotInfo->backwardModel;
            }
        } else {
            limit = params->swapLimit;
            if (effect->model == slotInfo->backwardModel && params->scale < limit && -limit < params->scale) {
                effect->model = slotInfo->forwardModel;
            }
        }
    } else { // FAKE: empty else keeps the then-arm's ujp block where uopt inserts the flags & 0x200 test (v1)
    }
    if (effect->flags & 0x200) {
        f32 ticks = frameTicks;

        effect->velocity += effect->yawStep * ticks;
        effect->yawStep += 0.00519f;
        if (0.14999999f < effect->yawStep) {
            effect->yawStep = 0.14999999f;
        }
        effect->rollStep -= 3.2f * ticks;
        if (effect->rollStep < 60.0f) {
            effect->rollStep = 60.0f;
        }
        sinPitch = func_150AD78C(effect->velocity);
        cosPitch = func_150AD780(effect->velocity);
        effect->x = effect->rollStep * cosPitch + (-3478.0f);
        effect->z = effect->rollStep * sinPitch + 3858.0f;
        effect->y -= 100.0f / ((effect->rollStep - 60.0f) + 4.0f);
        if (effect->y < -3100.0f || cutsceneState == 0 || cutsceneIndex != 0xF) {
            effectNodeDestroy(effect);
            return;
        }
    } else {
        rad[0] = effect->pitch * 0.017453292f;
        rad[1] = effect->yaw * 0.017453292f;
        rad[2] = effect->roll * 0.017453292f;
        sinPitch = func_150AD78C(rad[0]);
        sinYaw = func_150AD78C(rad[1]);
        cosPitch = func_150AD780(rad[0]);
        cosYaw = func_150AD780(rad[1]);
        dir[0] = cosPitch * sinYaw;
        dir[1] = -sinPitch;
        dir[2] = cosPitch * cosYaw;
        dist = effect->speed * frameTicks;
        effect->x += dir[0] * dist;
        effect->y += dir[1] * dist;
        effect->z += dir[2] * dist;
    }
    if (effect->kind == 0x13 && D_800DDF60[effect->group] == 0) {
        func_10010F88(0x10, 0x7FFF, randomU32() & 0x7F, 0, 0, (s32)effect->x, (s32)effect->y, (s32)effect->z, 500, 4000);
        D_800DDF60[effect->group] = (randomU32() & 0x3F) + 30;
    }
    if ((effect->flags & 2) &&
        func_1510AEE0((f32 *)viewFloatMatrices, effect->x, effect->y, effect->z, nearClipDistance, farClipDistance,
                      viewFrustumScale, D_800D35E4, 0, 0) != 0 &&
        (D_800D2138 != 1 ||
         func_1510AEE0((f32 *)(viewFloatMatrices + 0x40), effect->x, effect->y, effect->z, nearClipDistance,
                       farClipDistance, viewFrustumScale, D_800D35E4, 0, 0) != 0)) {
        effectNodeDestroy(effect);
    }
}
typedef struct {
    u8 pad0[0x90];
    u8 group, phase;
    s16 flags;
    u8 pad94[4];
    f32 x, y, z;
    u8 padA4[4];
    f32 angle, yaw;
    u8 padB0[4];
    f32 velocity, yawStep;
    u8 padBC[0xC];
    f32 baseHeight, angleStep;
    u8 padD0[0x14];
    f32 targetHeight;
    u8 padE8[5];
    u8 model;
} Game17685CActor;
typedef struct {
    u8 pad0[0x14];
    f32 x, y, z;
} Game17685CPosition;
extern Game17685CPosition actors;
void effectWanderUpdate(void *);

void func_1517685C(Game17685CActor *effect) {
    if (effectGroupInUse[effect->group] != 0) {
        resourceSlotKeepAlive[effect->model] = 1;
        switch (effect->phase) {
        case 0: {
            s32 dist = func_150AD960(actors.x, actors.z, effect->x, effect->z);

            if (dist < 400) {
                effect->phase = 1;
                effect->velocity = -1 - (s32)(randomU32() & 3);
                effect->angle = -8.0f;
                return;
            } else {
                s32 roll;

                if (effect->angleStep != 0.0f) {
                    effect->angle += effect->angleStep;
                    if (effect->angleStep < 0.0f) {
                        effect->yaw += effect->yawStep;
                    }
                    if (effect->angle > 45.0f) {
                        effect->angleStep = -5.0f;
                    } else if (effect->angleStep < 0 && effect->angle > 25.0f) {
                        roll = randomU32() & 0xFF;
                        if (roll < 51) {
                            effect->angleStep = 5.0f;
                        }
                    }
                    if (effect->angle <= 10.0f) {
                        effect->angleStep = 0.0f;
                        return;
                    }
                } else {
                    roll = randomU32() & 0xFF;
                    if (roll < 25) {
                        effect->angleStep = 5.0f;
                        if (roll < 13) {
                            effect->yawStep = (s32)(randomU32() % 6) - 3;
                            return;
                        }
                        effect->yawStep = 0.0f;
                    }
                }
            }
            break;
        }
        case 1:
            if (effect->y >= 300.0f + effect->baseHeight) {
                effect->phase = 2;
                effect->flags &= 0xFFFE;
                effect->flags |= 4;
                effect->targetHeight = (s32)(randomU32() & 0x7F) + (300.0f + effect->baseHeight);
            }
            effectWanderUpdate(effect);
            return;
        default:
        case 2:
        case 3:
            if (effect->y < effect->targetHeight) {
                effect->velocity = -1.5f;
            } else if (effect->angle < 0) {
                effect->velocity = 1.5f;
            }
            effectWanderUpdate(effect);
            return;
        }
    } else {
        effectNodeDestroy(effect);
    }
}
typedef struct Game176B84Actor {
    u8 pad0[0x90];
    u8 group, phase;
    u8 pad92[2];
    u8 *model;
    f32 x, y, z;
    u8 padA4[0x24];
    f32 floor;
    u8 padCC[6];
    s16 delayBase;
    u8 padD4[6];
    s16 delayRange;
    u8 padDC[8];
    f32 delay;
    u8 padE8[5];
    u8 slot;
    u8 padEE[2];
    u8 alpha;
    u8 fading;
} Game176B84Actor;

extern u8 effectResourceSlots[], D_800DDE84[];

void func_15176B84(Game176B84Actor *effect) {
    s32 alpha;

    if (*(s32 *)(effectResourceSlots + effect->slot * 0x14) == 0 || effectDisplayLists[effect->slot] == 0) {
        effectNodeDestroy(effect);
        return;
    }
    alpha = effect->alpha;
    if (effect->fading == 0) {
        if (effectGroupInUse[effect->group] == 0) {
            effect->fading = 1;
        } else if (alpha != 0xFF) {
            alpha += frameTicks * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            effect->alpha = alpha;
        }
    } else {
        if (alpha == 0) {
            effectNodeDestroy(effect);
            return;
        }
        alpha -= frameTicks * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        effect->alpha = alpha;
    }
    resourceSlotKeepAlive[effect->slot] = 1;
    switch (effect->phase) {
    case 0:
        if (func_150AD960(actors.x, actors.z, effect->x, effect->z) < 0xC8) {
            effect->phase = 2;
            effect->delay = (f32)(randomU32() % effect->delayRange) + effect->delayBase;
            effect->model = D_800DDE88[effect->slot].model;
        } else {
            effect->model = *(u8 **)(D_800DDE84 + effect->slot * 0x14);
        }
        break;
    case 4:
        if (effect->y < effect->floor) {
            effectNodeDestroy(effect);
            return;
        }
    default:
    case 2:
    case 3:
        effectWanderUpdate(effect);
        break;
    }
}
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void *effectGfxSetOtherMode(void *, s32, s32, u8 *);
extern u8 drawBufferIndex, effectResourceSlots[], D_800A7170[];
extern u32 D_800DDE8C[];

#pragma GLOBAL_ASM("asm/nonmatchings/game_1A20A0/func_15176DF0.s")
typedef struct Game1770C8Packet {
    f32 m[4][4];
} Game1770C8Packet;

void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
void *func_15176DF0(u32 *, u8 *, s16);
extern u8 drawBufferIndex;

void *func_151770C8(u32 *gdl, u8 *effect, s16 viewIndex) {
    Game1770C8Packet packet;
    s32 culled;

    culled = func_1510AEE0((f32 *)(viewFloatMatrices + (viewIndex << 6)),
                      *(f32 *)(effect + 0x98), *(f32 *)(effect + 0x9C), *(f32 *)(effect + 0xA0),
                      nearClipDistance, 4000.0f, viewFrustumScale, D_800D35E4, 0, 0);
    if (culled == 0) {
        switch (effect[0x91]) {
        case 0:
            func_150A8050(&packet, *(f32 *)(effect + 0xA8), *(f32 *)(effect + 0xAC), *(f32 *)(effect + 0xB0));
            packet.m[3][0] = *(f32 *)(effect + 0x98);
            packet.m[3][1] = *(f32 *)(effect + 0x9C);
            packet.m[3][2] = *(f32 *)(effect + 0xA0);
            func_150A7790(&packet, (s32)((effect + 0x10) + (drawBufferIndex << 6)));
            { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)((effect + 0x10) + (drawBufferIndex << 6)); }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = *(u32 *)(effectResourceSlots + 0xCC); }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = *(u32 *)(effectResourceSlots + 0xD4); }
            break;
        case 1:
        case 2:
        case 3:
        default:
            gdl = func_15176DF0(gdl, effect, viewIndex);
            break;
        }
    }
    return gdl;
}



void func_1517725C(u8 modelIndex) {
    s16 x;
    s16 y;
    f32 trig;
    Game17725CState *state;
    f32 radians;
    u8 *model;
    f32 cs;

    state = &D_8008D0B0[modelIndex];
    model = D_800DDE88[modelIndex].model;
    radians = state->angle * 0.017453292f;
    state->scale = func_150AD78C(radians) * state->magnitude;
    radians = state->scale * 0.017453292f;
    trig = func_150AD78C(radians);
    cs = func_150AD780(radians);
    x = state->firstRadius * cs;
    y = state->firstRadius * trig;
    *(s16 *)(model + 0xA0) = -x;
    *(s16 *)(model + 0xB0) = -x;
    *(s16 *)(model + 0x110) = x;
    *(s16 *)(model + 0x120) = x;
    *(s16 *)(model + 0x112) = y;
    *(s16 *)(model + 0x122) = y;
    *(s16 *)(model + 0xA2) = y;
    *(s16 *)(model + 0xB2) = y;
    radians = (state->angle - 30.0f) * 0.017453292f;
    state->scale = func_150AD78C(radians) * state->magnitude;
    radians = state->scale * 0.017453292f;
    trig = func_150AD78C(radians);
    cs = func_150AD780(radians);
    x = state->secondRadius * cs;
    y = state->secondRadius * trig;
    *(s16 *)(model + 0xE0) = -x;
    *(s16 *)(model + 0x130) = x;
    *(s16 *)(model + 0xE2) = y;
    *(s16 *)(model + 0x132) = y;
    state->angle += state->increment;
    if (state->angle >= 360.0f) {
        state->angle -= 360.0f;
    }
}

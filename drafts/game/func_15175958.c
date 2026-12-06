// func_15175958 (src/game/game_1A20A0.c): stage 3 (WIP D11G): full=231 text=221 reloc=10 shape=71; frame 0xC0 vs 0xC8, text 961 insns equal; fixed: nested ternary clamps (pitch/roll/speed), if/else hoisted-zero for inside and surface flags, turnTimer before phase, 0.2f and 0.14999999f literals, int-zero class (roll decay arm + pitch>=0) = target's f14 zero piece, rad[3] array keeps the dead roll store, empty else on !(flags&1) gives the v1 flags&0x200 join + redundant b, block-scoped f32 ticks in orbit arm (scope barrier keeps 0.15 li.s first), pointer-sum slot address ((T*)effectResourceSlots + effect->slot) removes the slot widening move, s32 sound local gives the andi; remaining: flags&4 test load not v0, sound in v1 not a1, model-swap swapLimit load order, frame -8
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

typedef struct D11AEffect {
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
} D11AEffect;

typedef struct D11AResourceSlot {
    s32 loaded;
    u8 *forwardModel;
    u8 *backwardModel;
    u8 pad0C[8];
} D11AResourceSlot;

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
extern u8 D_800DDF5C[];
extern u8 D_800DDF60[];
extern u8 D_800C35EA;
extern u8 D_800C35E8;
extern s32 currentLevel;
extern s32 cutsceneTime[];
extern s32 D_800D2138;
extern u8 viewFloatMatrices[];
extern f32 viewFrustumScale, D_800D35E4;
extern f32 nearClipDistance;
extern f32 farClipDistance;
extern f32 D_800A717C;
extern f32 D_800A7180;
extern f32 D_800A7184;
extern f32 D_800A7188;
extern f32 D_800A7194;
extern f32 D_800A7198;
extern f32 D_800A719C;
extern f32 D_800A71A0;
extern f32 D_800A71A4;
extern f32 D_800A71A8;

void func_15175958(void *arg) {
    D11AEffect *effect = arg;
    f32 dir[3];
    f32 rad[3];
    f32 sinPitch;
    f32 sinYaw;
    f32 cosPitch;
    f32 cosYaw;
    f32 distance;
    f32 step;
    s32 dist;
    s32 angle;
    s32 slot;
    u32 flags;
    f32 delta[3];
    s32 surface;
    Game17725CState *params;
    D11AResourceSlot *slotInfo;
    s32 alpha;
    f32 dx;
    f32 dz;
    s32 sound;
    s32 inside;

    if (((D11AResourceSlot *)effectResourceSlots + effect->slot)->loaded == 0 || effectDisplayLists[effect->slot] == 0) {
        effectNodeDestroy(effect);
        return;
    }
    alpha = effect->opacity;
    if ((effect->slot == 8 || effect->slot == 9) && currentLevel == 6 && D_800C35EA != 0 && D_800C35E8 == 0xF) {
        effect->flags &= ~8;
        if (D_800C35EA == 0 || D_800C35E8 != 0xF) {
            effectNodeDestroy(effect);
            return;
        }
        if (cutsceneTime[0] >= 60 && !(effect->flags & 0x200)) {
            effect->flags = (effect->flags & ~0x4C) | 0x200;
            dx = effect->x - D_800A717C;
            dz = effect->z - D_800A7180;
            effect->velocity = D_800A7184 - func_150484A0(dx, dz);
            effect->yawStep = D_800A7188;
            effect->rollStep = sqrtf(dx * dx + dz * dz);
        }
    }
    if (effect->fading == 0) {
        if ((effect->flags & 8) && D_800DDF5C[effect->group] == 0) {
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
    slotInfo = (D11AResourceSlot *)effectResourceSlots + effect->slot;
    params = &D_8008D0B0[effect->slot];
    resourceSlotKeepAlive[effect->slot] = 1;
    sound = effect->sound;
    if (sound != 0) {
        if (func_1000F3D0(sound) != 0) {
            func_1000F91C(effect->sound, 0x7D00, 0, 0, 0, (s32)effect->x, (s32)effect->y, (s32)effect->z, 1000, 4000);
        } else {
            effect->sound = 0;
        }
    }
    if (effect->flags & 4) {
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
            if (effect->yawStep > 0.0f) {
                effect->yawStep = params->maxYawStep;
            } else {
                effect->yawStep = -params->maxYawStep;
            }
        }
    }
    if (effect->flags & 0x80) {
        effect->baseHeight = collisionNearestGroundBelow((s32)effect->x, (s32)effect->y, (s32)effect->z, &surface);
        if (surface != 0) {
            flags = ((u32 *)triangleAttributes)[(surface - collisionTriangles) / 12];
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
            if (effect->model == slotInfo->forwardModel && params->swapLimit > params->scale &&
                -params->swapLimit < params->scale) {
                effect->model = slotInfo->backwardModel;
            }
        } else if (effect->model == slotInfo->backwardModel && params->swapLimit > params->scale &&
                   -params->swapLimit < params->scale) {
            effect->model = slotInfo->forwardModel;
        }
    } else {
    }
    if (effect->flags & 0x200) {
        f32 ticks = frameTicks;

        effect->velocity += effect->yawStep * ticks;
        effect->yawStep += D_800A7194;
        if (0.14999999f < effect->yawStep) {
            effect->yawStep = 0.14999999f;
        }
        effect->rollStep -= D_800A7198 * ticks;
        if (effect->rollStep < 60.0f) {
            effect->rollStep = 60.0f;
        }
        sinPitch = func_150AD78C(effect->velocity);
        effect->x = effect->rollStep * func_150AD780(effect->velocity) + D_800A719C;
        effect->z = effect->rollStep * sinPitch + D_800A71A0;
        effect->y -= 100.0f / ((effect->rollStep - 60.0f) + 4.0f);
        if (effect->y < D_800A71A4 || D_800C35EA == 0 || D_800C35E8 != 0xF) {
            effectNodeDestroy(effect);
            return;
        }
    } else {
        rad[0] = effect->pitch * D_800A71A8;
        rad[1] = effect->yaw * D_800A71A8;
        rad[2] = effect->roll * D_800A71A8;
        sinPitch = func_150AD78C(rad[0]);
        sinYaw = func_150AD78C(rad[1]);
        cosPitch = func_150AD780(rad[0]);
        cosYaw = func_150AD780(rad[1]);
        dir[0] = cosPitch * sinYaw;
        dir[1] = -sinPitch;
        dir[2] = cosPitch * cosYaw;
        distance = effect->speed * frameTicks;
        effect->x += dir[0] * distance;
        effect->y += dir[1] * distance;
        effect->z += dir[2] * distance;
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

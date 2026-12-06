// func_15175958 (src/game/game_1A20A0.c): stage 6: full=11 text=1 reloc=10 shape=11; D11G: TEXT-identical in whole-file copy .scratch/D11G/game_1A20A0.c (961 insns, frame 0xC8); text=1 is addiu a0,a0,64 (viewFloatMatrices+0x40 = D_800D9C50) and the other diffs are relocs: C literals 0.2f (D_800A718C, 0x3E4CCCCD) and 0.14999999f (D_800A7190, 0x3E199999) need rodata lever LAYOUTS game_1A20A0 = (0x20, [(0,4),(4,8),(0xC,0x10)]) with .game_rodata_1a20a0_4 at 0x800A718C (8 bytes) and the radian range renamed _c at 0x800A71AC; viewFrustumScale+4 = D_800D35E4 name-only. 1 FAKE (empty else on !(flags & 1)). Rules: block-scoped locals (f32 step in flags&4 arm, f32 ticks in orbit arm) give the separate then-end block PRE needs (+2 frame words); pointer-sum (T *)effectResourceSlots + effect->slot drops the u8 widening candidate; per-arm limit = params->swapLimit puts the limit load before the model bne; reused int locals (dist for surface range and trig distance, inside for the sound handle) give v0/a1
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
        effect->yawStep += D_800A7194;
        if (0.14999999f < effect->yawStep) {
            effect->yawStep = 0.14999999f;
        }
        effect->rollStep -= D_800A7198 * ticks;
        if (effect->rollStep < 60.0f) {
            effect->rollStep = 60.0f;
        }
        sinPitch = func_150AD78C(effect->velocity);
        cosPitch = func_150AD780(effect->velocity);
        effect->x = effect->rollStep * cosPitch + D_800A719C;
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

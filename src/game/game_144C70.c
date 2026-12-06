#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_144C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151177C0
 * - func_15117F3C
 * - func_151193F4
 * - func_151196D4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_15104A80(void *);
extern s32 currentLevel;

void func_151177C0(void *object) {
    void (*callback)(void *);
    s32 target;
    s32 offset;
    s32 locked;
    s32 mode;
    s32 step;
    s32 held;
    s16 pos;

    offset = 0x28;
    step = 3;
    locked = 0;
    callback = NULL;
    mode = *(u8 *)((u8 *)object + 0x73) & 3;
    held = *(u8 *)((u8 *)object + 0x73) & 4;
    if (*(u16 *)((u8 *)object + 0x54) == 0x800B && currentLevel == 0xC) {
        offset = 0x22;
    } else if (currentLevel == 0x31) {
        offset = 0x14;
        locked = 1;
    } else if (currentLevel == 0xA) {
        offset = 0x14;
        locked = 1;
    } else if (currentLevel == 0x34) {
        offset = 0xA;
        locked = 1;
        step = 6;
        callback = func_15104A80;
    } else if (*(u16 *)((u8 *)object + 0x54) == 4) {
        offset = 0xF;
    }
    if (*(s32 *)((u8 *)object + 0x7C) == 0) {
        *(s32 *)((u8 *)object + 0x7C) = *(s16 *)((u8 *)object + 0x12) | 0x80000000;
    }
    target = (s16)(*(s32 *)((u8 *)object + 0x7C) & 0xFFFF);
    if (mode == 3) {
        pos = target - offset;
        if (pos != *(s16 *)((u8 *)object + 0x12)) {
            *(s16 *)((u8 *)object + 0x12) = pos;
        }
        if (locked && !(*(u8 *)((u8 *)object + 0x4F) & 4) && !held) {
            mode = 1;
        }
    } else if (mode == 0) {
        if ((s16)(target - offset) != *(s16 *)((u8 *)object + 0x12)) {
            *(s16 *)((u8 *)object + 0x12) = target;
        }
    } else if (mode == 2) {
        pos = target - offset;
        *(s16 *)((u8 *)object + 0x12) -= step;
        if (pos >= *(s16 *)((u8 *)object + 0x12)) {
            *(s16 *)((u8 *)object + 0x12) = pos;
            mode = 3;
            if (callback != NULL) {
                callback(object);
            }
        }
    } else if (mode == 1) {
        *(s16 *)((u8 *)object + 0x12) += 3;
        if (*(s16 *)((u8 *)object + 0x12) >= target) {
            *(s16 *)((u8 *)object + 0x12) = target;
            mode = 0;
        }
    }
    *(u8 *)((u8 *)object + 0x73) &= ~3;
    *(u8 *)((u8 *)object + 0x73) |= mode;
}
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */
s32 func_150AD9A0(s32, s32, s32);              /* extern */
extern f32 D_800A2FDC;
extern f32 D_800A2FE0;
extern f32 D_800A2FE4;
extern f32 D_800A2FE8;
extern f32 D_800A2FEC;
extern f32 D_800A2FF0;
extern s32 frameTicks;

void func_151179BC(void *object) {
    s16 x;
    s16 y;
    s16 z;
    s16 speed;
    s32 cur;
    s32 dist;
    f32 fdist;
    f32 mx;
    s32 state;
    s32 delay;
    f32 cx;
    f32 sx;
    f32 cy;
    f32 sy;
    f32 cz;
    f32 sz;

    state = *(u8 *)((u8 *)object + 0x73) & 3;
    speed = (*(s32 *)((u8 *)object + 0x3C) >> 16) & 0xFFFF;
    delay = *(s32 *)((u8 *)object + 0x3C) & 0xFFFF;
    if (*(s32 *)((u8 *)object + 0x80) == 0) {
        *(s32 *)((u8 *)object + 0x7C) = (*(s16 *)((u8 *)object + 0x12) << 16) | (*(s16 *)((u8 *)object + 0x10) & 0xFFFF);
        *(s32 *)((u8 *)object + 0x80) = *(s16 *)((u8 *)object + 0x14) | 0x80000000;
    }
    x = *(s32 *)((u8 *)object + 0x7C) & 0xFFFF;
    y = *(s32 *)((u8 *)object + 0x7C) >> 16;
    z = *(s32 *)((u8 *)object + 0x80) & 0xFFFF;
    if (state == 0) {
        *(s16 *)((u8 *)object + 0x10) = x;
        *(s16 *)((u8 *)object + 0x12) = y;
        *(s16 *)((u8 *)object + 0x14) = z;
        return;
    }
    cur = func_150AD9A0(x - *(s16 *)((u8 *)object + 0x10), y - *(s16 *)((u8 *)object + 0x12), z - *(s16 *)((u8 *)object + 0x14));
    if (state == 3) {
        if (speed < 0) {
            dist = -speed;
        } else {
            dist = speed;
        }
        if ((delay != 0) && !(*(u8 *)((u8 *)object + 0x4F) & 4) && !(*(u8 *)((u8 *)object + 0x73) & 4)) {
            if (frameTicks < *(s32 *)((u8 *)object + 0x84)) {
                *(s32 *)((u8 *)object + 0x84) -= frameTicks;
            } else {
                state = 1;
            }
        } else {
            *(s32 *)((u8 *)object + 0x84) = delay;
        }
    } else if (state == 2) {
        dist = cur + 6;
        if (dist >= ((speed < 0) ? -speed : speed)) {
            state = 3;
            if (speed < 0) {
                dist = -speed;
            } else {
                dist = speed;
            }
            *(s32 *)((u8 *)object + 0x84) = delay;
        }
    } else if (state == 1) {
        if (cur < 3) {
            dist = 0;
            state = 0;
        } else {
            dist = cur - 3;
        }
    }
    if (cur != dist) {
        cx = func_15047C00(*(f32 *)object * D_800A2FDC);
        sx = func_15047D60(*(f32 *)object * D_800A2FE0);
        cy = func_15047C00(*(f32 *)((u8 *)object + 4) * D_800A2FE4);
        sy = func_15047D60(*(f32 *)((u8 *)object + 4) * D_800A2FE8);
        cz = func_15047C00(*(f32 *)((u8 *)object + 8) * D_800A2FEC);
        sz = func_15047D60(*(f32 *)((u8 *)object + 8) * D_800A2FF0);
        if (speed < 0) {
            dist = -dist;
        }
        fdist = dist;
        mx = cx * sy;
        *(s16 *)((u8 *)object + 0x10) = x + fdist * ((mx * cz) + (sx * sz));
        *(s16 *)((u8 *)object + 0x12) = y + fdist * ((mx * sz) - (sx * cz));
        *(s16 *)((u8 *)object + 0x14) = z + fdist * cx * cy;
    }
    *(u8 *)((u8 *)object + 0x73) &= ~3;
    *(u8 *)((u8 *)object + 0x73) |= state;
}
typedef struct Game144C70NestedState {
    u8 pad0[0x57];
    u8 enabled;
} Game144C70NestedState;

typedef struct Game144C70EventState {
    s32 kind;
    u8 pad4[0x318];
    Game144C70NestedState *nested;
} Game144C70EventState;

typedef struct Game144C70MotionState {
    u8 pad0[0x3C];
    s32 packed;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x23];
    u8 motion;
} Game144C70MotionState;

void func_15117D3C(Game144C70MotionState *mover, Game144C70EventState *trigger) {
    s32 delay;
    s32 motion;

    delay = mover->packed & 0xFFFF;
    if ((trigger->kind == 1) && (mover->flags & 4)) {
        motion = mover->motion;
        if (!(motion & 3) && !(motion & 4) && (delay == 0 || trigger->nested->enabled == 1)) {
            mover->motion = motion & 0xFFFC;
            mover->motion |= 2;
        }
    }
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern f32 D_800A2FF4;
extern f32 D_800A2FF8;
extern f32 D_800A2FFC;

void func_15117DA4(u8 *object, f32 offsetX, f32 offsetY, f32 offsetZ,
                   f32 *output) {
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 x;

    if (*(u16 *)(object + 0x54) == 0x8006 && currentLevel == 0x35) {
        object = placedObjectFindById(0xFD);
        func_1511F31C(object);
        offsetY = D_800A2FF4;
        offsetX = 0.0f;
        offsetZ = 0.0f;
    }
    angle = *(f32 *)object * D_800A2FF8;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    output[0] = offsetX;
    output[1] = (offsetY * cosine) - (offsetZ * sine);
    output[2] = (offsetY * sine) + (offsetZ * cosine);
    angle = *(f32 *)(object + 4) * D_800A2FFC;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    x = output[0];
    output[0] = (output[2] * sine) + (x * cosine);
    output[2] = (output[2] * cosine) + (-x * sine);
    output[0] += (f32)*(s16 *)(object + 0x10);
    output[1] += (f32)*(s16 *)(object + 0x12);
    output[2] += (f32)*(s16 *)(object + 0x14);
}
typedef struct D10OActorState {
    u8 pad0[0x17];
    u8 unk17;
    u8 pad18[0xF];
    u8 unk27;
    u8 pad28[0x43];
    u8 unk6B;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
} D10OActorState;

typedef struct D10OActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x45];
    u8 unk65;
    u8 pad66[0x80];
    s16 height;
    u8 padE8[0x1C];
    u8 unk104;
    u8 pad105[0x217];
    D10OActorState *state;
    u8 pad320[0xC];
} D10OActor;

typedef struct D10OLift {
    f32 height;
    u8 pad4[0x28];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 pad38[0x17];
    u8 flags;
    u8 pad50[0x23];
    u8 mode;
    u16 sound;
    u8 pad76[6];
    s32 packed;
    f32 accel;
    f32 speed;
} D10OLift;

void actorPlaySound(s32, void *);
void func_15114D24(void *, s32, s32, s16, s32, s32);
extern s8 playerActorCount;
extern u8 actors[];
#define D10OActors (*(D10OActor (*)[])actors)
extern f32 D_800A3000;
extern f32 D_800A3108;
extern f32 D_800A310C;
extern f32 D_800A3110;
extern f32 D_800A3114;
extern f32 D_800A3118;
extern f32 D_800A311C;
extern f32 D_800A3120;
extern f32 D_800A3124;
extern f32 D_800A3128;
extern f32 D_800A312C;
extern f32 D_800A3130;
extern f32 D_800A3134;

void func_15117F3C(D10OLift *lift) {
    f32 top;
    s32 i;
    f32 speed;
    f32 accel;
    s32 pad2;
    f32 dy;
    f32 dz;
    D10OActorState *state;
    s32 pad1;
    s32 stayUp;
    s32 raiseSound;
    f32 range;
    f32 dist;
    D10OActor *rider;
    s32 pad3;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 pos[3];
    s32 pad4;
    s32 mode;
    s32 started;
    s32 held;
    s32 timer;
    D10OActor *actor;
    s32 pad5;

    top = 40.0f;
    range = D_800A3000;
    raiseSound = 0x4B8;
    mode = lift->mode & 3;
    held = lift->mode & 4;
    stayUp = lift->mode & 8;
    switch (currentLevel) {
    case 1:
    case 0x29:
        offsetX = -13.0f;
        offsetY = 76.0f;
        offsetZ = 354.0f;
        range = D_800A3108;
        break;
    case 0xB:
        offsetX = 70.0f;
        offsetY = 120.0f;
        offsetZ = D_800A310C;
        raiseSound = 0x4BA;
        stayUp = 8;
        break;
    case 0x17:
        offsetY = 125.0f;
        offsetX = 0.0f;
        offsetZ = 322.0f;
        break;
    case 0x28:
        top = 55.0f;
        offsetY = 99.0f;
        offsetX = 0.0f;
        offsetZ = 168.0f;
        stayUp = 8;
        break;
    case 0x35:
        top = 20.0f;
        offsetY = -328.0f;
        offsetX = 0.0f;
        offsetZ = D_800A3110;
        break;
    case 0x2F:
        top = 90.0f;
        range = D_800A3114;
        offsetY = 61.0f;
        offsetX = 0.0f;
        offsetZ = 104.0f;
        stayUp = 8;
        break;
    case 0x3C:
        top = 30;
        range = D_800A3118;
        offsetX = 22.0f;
        offsetY = 13.0f;
        offsetZ = D_800A311C;
        stayUp = 8;
        break;
    case 0x41:
        top = 45.0f;
        if (held == 4) {
            range = -1.0f;
        }
        offsetY = 25.0f;
        offsetX = 0.0f;
        offsetZ = 336.0f;
        stayUp = 8;
        break;
    case 0x40:
        top = 45.0f;
        offsetX = 0.0f;
        offsetY = 47.0f;
        offsetZ = 72.0f;
        stayUp = 8;
        range = D_800A3120;
        break;
    default:
        return;
    }
    offsetX *= lift->scaleX;
    offsetY *= lift->scaleY;
    offsetZ *= lift->scaleZ;
    range *= lift->scaleZ * lift->scaleZ;
    if (lift->packed == 0) {
        lift->packed = 2;
        if (mode == 3) {
            lift->height = top;
        }
    }
    started = lift->packed & 1;
    timer = (lift->packed >> 8) & 0xFF;
    accel = lift->accel;
    speed = lift->speed;
    func_15117DA4((u8 *)lift, offsetX, offsetY, offsetZ, pos);
    rider = NULL;
    if (mode != 3 && mode != 1) {
        for (i = 0; i < playerActorCount; i++) {
            actor = &D10OActors[i];
            if (actor->unk65 != 0) {
                continue;
            }
            if (actor->unk104 != 0) {
                continue;
            }
            if (actor->state->unk17 != 0) {
                continue;
            }
            if (actor->state->unk27 != 0) {
                continue;
            }
            if (actor->state->unk6B >= 4) {
                continue;
            }
            if (actor->y + 40 < pos[1]) {
                dy = (actor->y + actor->height) - pos[1];
                dz = actor->z - pos[2];
                dist = dz * dz;
                dist += (actor->x - pos[0]) * (actor->x - pos[0]) + dy * dy;
                if (dist < range) {
                    rider = actor;
                    break;
                }
            }
        }
    }
    if (rider == NULL && mode == 2) {
        for (i = 0; i < playerActorCount; i++) {
            if (D10OActors[i].state->unk6B != 0) {
                rider = &D10OActors[i];
                break;
            }
        }
    }
    if (rider != NULL || mode == 2) {
        if (rider != NULL && started == 0) {
            actorPlaySound(0x16B, rider);
        }
        if (!held) {
            mode = 2;
            if (started == 0) {
                timer = 50;
                started++;
                accel = 0.0f;
            }
            if (rider != NULL) {
                if (timer != 0) {
                    rider->state->unk6B = 1;
                } else {
                    rider->state->unk6B = 2;
                }
            }
            if (timer != 0) {
                if (frameTicks < timer) {
                    timer -= frameTicks;
                } else {
                    timer = 0;
                }
            } else {
                speed += accel;
                if (speed > 30.0f) {
                    speed = 30.0f;
                }
                accel += D_800A3124;
                if (accel > D_800A3128 && lift->sound == 0) {
                    func_15114D24(lift, raiseSound, 0x7D00, 0x5DC, 0xDAC, 0);
                }
                lift->height += speed;
                if (lift->height >= top) {
                    lift->height = top;
                    mode = 3;
                    started = 0;
                    speed = 0.0f;
                    accel = 0.0f;
                    func_15114D24(lift, 0x14, 0x7D00, 0x5DC, 0xDAC, 4);
                    if (rider != NULL) {
                        rider->state->unk6B = 0;
                    }
                }
            }
            if (rider != NULL) {
                func_15117DA4((u8 *)lift, offsetX, offsetY, offsetZ, pos);
                rider->state->unk6C = pos[0];
                rider->state->unk6E = pos[1];
                rider->state->unk70 = pos[2];
            }
        } else if (rider != NULL && (state = rider->state) != NULL) {
            if (started == 0 && state->unk6B == 0) {
                timer = 50;
                started++;
            }
            if (timer != 0) {
                state->unk6B = 3;
            } else if (state->unk6B == 3) {
                state->unk6B = 4;
                started = 0;
            }
            if (timer != 0) {
                if (frameTicks < timer) {
                    timer -= frameTicks;
                } else {
                    timer = 0;
                }
            }
        }
        if (rider != NULL && rider->state != NULL) {
            func_15117DA4((u8 *)lift, offsetX, offsetY, offsetZ, pos);
            rider->state->unk6C = pos[0];
            rider->state->unk6E = pos[1];
            rider->state->unk70 = pos[2];
        }
    } else if (stayUp == 0 || mode == 1) {
        if (lift->height > 0.0f) {
            if (started == 0) {
                started++;
                accel = D_800A312C;
            }
            mode = 1;
            speed += D_800A3130;
            if (speed > 30.0f) {
                speed = 30.0f;
            }
            accel += D_800A3134;
            lift->height -= speed;
            if (lift->height <= 0.0f) {
                lift->height = 0.0f;
                started = 0;
                mode = 0;
                accel = 0.0f;
                speed = 0.0f;
            }
        }
        if (rider != NULL) {
            rider->state->unk6B = 0;
        }
    }
    lift->mode &= ~3;
    lift->mode |= mode;
    lift->packed &= 0xFE;
    lift->packed |= timer << 8;
    lift->packed |= started;
    lift->accel = accel;
    lift->speed = speed;
    lift->flags &= ~0x60;
    if (mode == 2 || (mode == 0 && timer != 0)) {
        lift->flags |= 0x20;
    } else {
        lift->flags |= 0; // ORIG: re-stores flags 0x4F unchanged (lbu/sb at 0x15118950)
    }
}
void func_151189AC(void *arg0, s32 arg1);

void func_1511896C(void *object) {
    func_151189AC(object, 0);
}
void func_1511898C(void *object) {
    func_151189AC(object, 3);
}
typedef struct Game189ACSoundRow {
    s16 open;
    s16 close;
    s16 opened;
    s16 closed;
    u8 pad8[4];
} Game189ACSoundRow;
f32 angleDeltaDegrees(f32, f32);
void func_15173C60(s32, s32);
void func_15173C90(s32, s32, s32);
void lightWaveSetBlend(s32, f32);
void func_1511F990(void *, s32);
s32 cutsceneObjectHasTrack(s32, s32);
void func_1000E75C(s32);
extern Game189ACSoundRow moverSounds[];
extern Game189ACSoundRow D_80089262[];
extern f32 D_800A3138;
extern f32 D_800A313C;
extern f32 D_800A3140;
extern f32 D_800A3144;
extern u8 levelJustLoaded;
extern u8 cutsceneState;
extern s32 placedObjects;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151189AC(void *object, s32 requestedMode) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    s32 row;
    s32 sound;
    s32 slow;
    f32 scale;

    sound = 0;
    slow = 0;
    func_1511F990(object, requestedMode);
    row = (*(s32 *)(((u8 *)object) + 0x3C) & 0xFC00) >> 10;
    openAngle = (*(s32 *)(((u8 *)object) + 0x3C) << 22) >> 22;
    mode = ((u8 *)object)[0x73] & 3;
    target = openAngle;
    angle = *(f32 *)(((u8 *)object) + 4);
    speed = *(f32 *)(((u8 *)object) + 0x84);
    if (mode == 0 || mode == 1) {
        target = 0.0f;
        if (mode == 1 && (((u8 *)object)[0x73] & 4)) {
            slow = 1;
        }
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (*(f32 *)(((u8 *)object) + 0x7C) == 0.0f) {
            if (slow) {
                *(f32 *)(((u8 *)object) + 0x7C) = D_800A3138;
            } else {
                *(f32 *)(((u8 *)object) + 0x7C) = D_800A313C;
            }
        }
        damping = *(f32 *)(((u8 *)object) + 0x7C);
        if (*(f32 *)(((u8 *)object) + 0x80) == 0.0f) {
            if (slow) {
                *(f32 *)(((u8 *)object) + 0x80) = D_800A3140;
            } else {
                *(f32 *)(((u8 *)object) + 0x80) = D_800A3144;
            }
        }
        accel = *(f32 *)(((u8 *)object) + 0x80);
        if (speed == 0.0f) {
            if (target == 0.0f) {
                sound = D_80089262[row].open;
            } else {
                sound = moverSounds[row].open;
            }
        }
        angle += speed;
        remaining = angleDeltaDegrees(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < 1.0f) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                    sound = moverSounds[row].closed;
                } else {
                    mode = 3;
                    sound = moverSounds[row].opened;
                }
            } else {
                accel *= 0.5f;
                *(f32 *)(((u8 *)object) + 0x80) = accel;
            }
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 5.0f) {
                speed = 5.0f;
            }
        } else {
            speed -= accel;
            if (speed < -5.0f) {
                speed = -5.0f;
            }
        }
        if ((remaining < 0 ? -remaining : remaining) > 30.0f && remaining * speed < 0.0f) {
            speed = 0.0f;
        }
        if (angle < -180.0f) {
            angle += 360.0f;
        } else if (angle >= 180.0f) {
            angle -= 360.0f;
        }
        ((u8 *)object)[0x73] &= ~3;
        ((u8 *)object)[0x73] |= mode;
        if (sound != 0) {
            func_15114D24(object, sound, 0x5DC0, 0x9C4, 0x1194, 0);
        }
    }
    *(f32 *)(((u8 *)object) + 0x84) = speed;
    if (levelJustLoaded != 0 || angle != *(f32 *)(((u8 *)object) + 4)) {
        if (cutsceneState == 1 && cutsceneObjectHasTrack(((s32)object - placedObjects) / 160, 0) != 0) {
            angle = *(f32 *)(((u8 *)object) + 4);
        } else {
            *(f32 *)(((u8 *)object) + 4) = angle;
        }
        index = (*(s32 *)(((u8 *)object) + 0x3C) >> 24) & 0xFF;
        if (currentLevel == 2) {
            func_1000E75C(255.0f - fabsf(((angle - (f32)openAngle) * 255.0f) / (f32)openAngle));
            return;
        }
        if (index != 0) {
            scale = 1.0f - fabsf((fabsf(angle) - (openAngle < 0 ? -openAngle : openAngle)) / (f32)openAngle);
            lightWaveSetBlend(index - 1, scale);
            func_15173C60(scale * 255.0f, index - 1);
            if (currentLevel == 1 && index - 1 == 0) {
                func_15173C90(scale * 255.0f, 0, 0xF8);
            }
        }
    }
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15173C60(s32, s32);
void func_1511F990(void *, s32);
extern f32 D_800A3148;
extern f32 D_800A314C;
extern f32 D_800A3150;
extern f32 D_800A3154;
extern f32 D_800A3158;

void func_15118F24(u8 *object) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    f32 scale;

    func_1511F990(object, 1);
    mode = object[0x73] & 3;
    openAngle = *(s16 *)(object + 0x3E);
    target = openAngle;
    angle = *(f32 *)(object + 8);
    speed = *(f32 *)(object + 0x84);
    if (mode == 0 || mode == 1) {
        target = 0.0f;
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (*(f32 *)(object + 0x7C) == 0.0f) {
            *(f32 *)(object + 0x7C) = D_800A3148;
        }
        damping = *(f32 *)(object + 0x7C);
        if (*(f32 *)(object + 0x80) == 0.0f) {
            *(f32 *)(object + 0x80) = D_800A314C;
        }
        if (angle > 90.0f) {
            accel = *(f32 *)(object + 0x80) * (180.0f - angle);
        } else {
            accel = *(f32 *)(object + 0x80) * angle;
        }
        if (speed == 0.0f) {
            if (target == 0.0f) {
                accel += D_800A3150;
            } else {
                func_10010F88(0x4BA, 0x5DC0, 0, 0, 0, *(s16 *)(object + 0x10), *(s16 *)(object + 0x12),
                              *(s16 *)(object + 0x14), 0xC8, 0x9C4);
                accel += D_800A3154;
            }
        }
        angle += speed;
        remaining = angleDeltaDegrees(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < *(f32 *)(object + 0x80) * D_800A3158) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                    func_10010F88(0x4BB, 0x5DC0, 0, 0, 0, *(s16 *)(object + 0x10),
                                  *(s16 *)(object + 0x12), *(s16 *)(object + 0x14), 0xC8, 0x9C4);
                }
            } else {
                *(f32 *)(object + 0x80) *= 0.5f;
            }
            func_151669A0(*(s16 *)(object + 0x10), *(s16 *)(object + 0x12), *(s16 *)(object + 0x14), 0.15f,
                          0xFF, 0);
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 10.0f) {
                speed = 10.0f;
            }
        } else {
            speed -= accel;
            if (speed < -10.0f) {
                speed = -10.0f;
            }
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        object[0x73] &= ~3;
        object[0x73] |= mode;
    }
    *(f32 *)(object + 0x84) = speed;
    if (levelJustLoaded != 0 || angle != *(f32 *)(object + 8)) {
        *(f32 *)(object + 8) = angle;
        index = (*(s32 *)(object + 0x3C) >> 24) & 0xFF;
        if (index != 0 && openAngle != 0) {
            scale = 1.0f - fabsf((angle - (f32)openAngle) / (f32)openAngle);
            lightWaveSetBlend(index - 1, scale);
            func_15173C60(scale * 255.0f, index - 1);
        }
    }
}
void func_151193AC(void *object, void *trigger) {
    s32 state;

    if ((*(s32 *)trigger == 1) && (*(u8 *)((u8 *)trigger + 0x65) == 0)) {
        state = *(u8 *)((u8 *)object + 0x73);
        if (!(state & 3)) {
            if (!(state & 4)) {
                *(u8 *)((u8 *)object + 0x73) = state & 0xFFFC;
                *(u8 *)((u8 *)object + 0x73) |= 2;
            }
        }
    }
}
void func_151193F4(void *object) {
    s32 range;
    s32 speed;
    s32 scale;
    s32 offset;
    s32 target;
    s32 diff;

    if (*(s32 *)((u8 *)object + 0x84) == 0) {
        *(s32 *)((u8 *)object + 0x84) = *(s16 *)((u8 *)object + 0x12) | 0x80000000;
    }
    range = *(s32 *)((u8 *)object + 0x7C);
    if (range != 0) {
        scale = *(s32 *)((u8 *)object + 0x80);
        offset = (s16)(*(s32 *)((u8 *)object + 0x84) & 0xFFFF);
        speed = (*(s32 *)((u8 *)object + 0x3C) >> 16) & 0xFFFF;
        *(u8 *)((u8 *)object + 0x73) &= ~3;
        target = speed * scale / 256 + offset;
        if (*(s16 *)((u8 *)object + 0x12) != target) {
            diff = *(s16 *)((u8 *)object + 0x12) - target;
            if (diff < 0) {
                if (-diff < range) {
                    *(s16 *)((u8 *)object + 0x12) = target;
                } else {
                    *(s16 *)((u8 *)object + 0x12) = *(s16 *)((u8 *)object + 0x12) + range;
                }
            } else if (diff < range) {
                *(s16 *)((u8 *)object + 0x12) = target;
            } else {
                *(s16 *)((u8 *)object + 0x12) = *(s16 *)((u8 *)object + 0x12) - range;
            }
            *(u8 *)((u8 *)object + 0x73) |= 0; // ORIG: re-stores flags 0x73 unchanged (lbu/sb at 0x151194B4)
            return;
        }
        *(u8 *)((u8 *)object + 0x73) |= 3;
    }
}
void func_151194D4(void *object, void *seed, s32 threshold, s32 group) {
    s8 *command;
    u32 word;
    u32 base;
    s32 found;
    u32 i;
    u32 bits;
    s16 *v;
    s32 z, x;

    command = *(s8 **)((u8 *)object + 0x1C);
    while (command[0] != -0x21) {
        switch (command[0]) {
        case 1:
            base = (*(u32 *)(command + 4) & 0xFFFFFF) >> 4;
            break;
        case 5:
            word = *(u32 *)(command + 4);
            found = 0;
            for (bits = word, i = 0; i < 3; i++) {
                v = (s16 *)(*(u8 **)((u8 *)object + 0x28) + ((bits & 0xFF) / 10 + base) * 0x10);
                if (v[0] == ((s16 *)seed)[0] && v[1] == ((s16 *)seed)[1] && v[2] == ((s16 *)seed)[2]) {
                    found = 1;
                    ((u16 *)v)[3] = group;
                } else {
                    bits >>= 8;
                }
            }
            if (found) {
                for (bits = word, i = 0; i != 3; i++) {
                    v = (s16 *)(*(u8 **)((u8 *)object + 0x28) + ((bits & 0xFF) / 10 + base) * 0x10);
                    if (((u16 *)v)[3] == 0) {
                        x = v[0];
                        z = v[2];
                        if (threshold < z * z + x * x) {
                            ((u16 *)v)[3] = group;
                            func_151194D4(object, v, threshold, group);
                        }
                    }
                    bits >>= 8;
                }
            }
            break;
        }
        command += 8;
    }
}
typedef struct {
    s16 x, y, z;
    u16 group;
    u8 pad8[8];
} Game144C70Vertex;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game144C70Vertex *outputs[2];
    Game144C70Vertex *vertices;
    f32 scaleX, scaleY, scaleZ;
    u8 pad38[0x1C];
    u16 kind;
    u8 pad56[0x26];
    s32 timer;
    f32 phase;
    s32 active;
} Game144C70VertexState;

void func_151194D4(void *, void *, s32, s32);
f32 func_150484A0(f32, f32);

void func_151196D4(Game144C70VertexState *state) {
    Game144C70Vertex *vertex;
    Game144C70Vertex *base;
    s32 threshold;
    s32 group;
    s32 i;
    s32 sumX;
    s32 sumZ;
    s32 angle;
    u8 inverse;
    f32 cosine;
    f32 sine;
    f32 x;
    f32 z;

    vertex = state->vertices;
    threshold = 100;
    if (state->kind == 0x21 || state->kind == 0x22) {
        threshold = 400;
    }
    state->active = 1;
    group = 0;
    for (i = 0; i < state->count; i++, vertex++) {
        if (vertex->group == 0) {
            sumZ = vertex->z;
            sumX = vertex->x;
            sumX = sumZ * sumZ + sumX * sumX;
            if (threshold < sumX) {
                group++;
                vertex->group = group;
                func_151194D4(state, vertex, threshold, group);
            }
        }
    }
    if (group != 0) {
        do {
            base = state->vertices;
            sumX = 0;
            sumZ = 0;
            vertex = base;
            for (i = 0; i < state->count; i++, vertex++) {
                if (group == vertex->group) {
                    sumX += vertex->x;
                    sumZ += vertex->z;
                }
            }
            if (sumX != 0 || sumZ != 0) {
                vertex = base;
                z = sumZ;
                x = sumX;
                angle = (s32)(func_150484A0(x, z) * 40.743664f) & 0xFF;
                if (group < angle) {
                    inverse = -angle;
                    cosine = func_15048A40(inverse);
                    sine = func_150489B0(inverse);
                    for (i = 0; i < state->count; i++, vertex++) {
                        if (group == vertex->group) {
                            vertex->group = (((group - 1) & 3) << 8) | angle;
                            z = vertex->z;
                            sumX = vertex->x;
                            vertex->x = z * cosine + sumX * sine;
                            vertex->z = z * sine - sumX * cosine;
                        }
                    }
                }
            }
        } while (--group != 0);
    }
}
s32 func_151EF610(void);
struct127 *findActorByPlayerIndex(s32);
extern f32 D_800A3160;
extern f32 D_800A3164;
extern f32 D_800A3168;
extern f32 D_800A316C;
extern f32 frameDelta;
extern u8 drawBufferIndex;

void func_15119938(Game144C70VertexState *state) {
    f32 dist;
    Game144C70Vertex *vertex;
    Game144C70Vertex *out;
    s32 offset;
    s32 i;
    f32 *pair;
    struct127 *player;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 x;
    f32 y;
    f32 z;
    f32 sine;
    f32 rot[4][2];
    f32 rotCos;
    f32 rotSin;
    f32 cosine;
    f32 angle;

    vertex = state->vertices;
    out = state->outputs[drawBufferIndex];
    posX = state->x;
    posY = state->y;
    posZ = state->z;
    scaleX = state->scaleX;
    scaleY = state->scaleY;
    scaleZ = state->scaleZ;
    offset = state->unk4 * D_800A3160;
    if (state->active == 0) {
        func_151196D4(state);
    }
    if (state->timer >= 0x400) {
        state->phase += ((f32)(state->timer - 0x400) - state->phase) * D_800A3164 * frameDelta;
        if (state->timer != 0x420) {
            state->timer--;
            if (state->timer == 0x400) {
                state->timer = 0;
                state->phase = 0.0f;
            }
        }
    } else {
        state->phase += (0.01953125f + 0.00390625f * (func_151EF610() % 6)) * frameDelta;
        state->timer -= func_151EF610() % 3;
        if (state->timer < 0x14) {
            state->timer = 0xEC;
        }
    }
    for (i = 0; i < 4; i++) {
        if (state->timer >= 0x400) {
            rot[i][0] = func_15048A40(state->phase);
            rot[i][1] = func_150489B0(state->phase);
        } else {
            angle = state->phase * D_800A3168 - D_800A316C * i;
            if (angle <= 0.0f) {
                angle = 5.0f;
            } else {
                sine = func_15048A40(state->timer >> 1);
                angle = func_15047D60(angle) * (2.0f * sine) + 5.0f;
            }
            rot[i][0] = func_15048A40(angle);
            rot[i][1] = func_150489B0(angle);
        }
    }
    if (state->timer != 0x420) {
        player = findActorByPlayerIndex(0);
        if (player != NULL) {
            x = player->x_position - state->x;
            y = player->y_position - state->y;
            z = player->z_position - state->z;
            dist = x * x + y * y + z * z;
            if (dist < 3072.0f) {
                if (player->playerData->unk57 == 1) {
                    state->timer = 0x420;
                } else {
                    state->timer = 0x41F;
                }
            }
        }
    }
    for (i = 0; i < state->count; i++) {
        if (vertex->group != 0) {
            sine = func_15048A40(vertex->group + offset);
            cosine = func_150489B0(vertex->group + offset);
            pair = rot[vertex->group >> 8];
            rotCos = pair[0];
            rotSin = pair[1];
            z = vertex->y * rotCos + vertex->z * rotSin;
            y = vertex->y * rotSin - vertex->z * rotCos;
            if (y < 1.0f) {
                z -= y;
                y = 1.0f;
            }
            x = vertex->x * cosine + z * sine;
            z = z * cosine - vertex->x * sine;
        } else {
            x = vertex->x;
            y = vertex->y;
            z = vertex->z;
        }
        out->x = x * scaleX + posX;
        out->y = y * scaleY + posY;
        out->z = z * scaleZ + posZ;
        out++;
        vertex++;
    }
}

// func_15117F3C (src/game/game_144C70.c): stage 6: full=2 text=0 reloc=2 shape=2; TEXT MATCH, no FAKE (D10O): owns jtbl_800A3004_game (65 words, switch currentLevel) - reloc/rodata only; fixes over D10L park: started/timer before accel (as1 XBB lifts all four func_15117DA4 arg setups only when lw packet precedes the accel lwc1/swc1 in the src block), dist = dz*dz; dist += (x-pos0)^2 + dy*dy (inline loads keep dist a uopt variable, replaces dead dx=0 FAKE; dx slot kept as pad2), extern u8 actors[] via (*(D10OActor (*)[])actors) (pointer-to-array keeps ixa; plain (T *) cast = +123)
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

// func_1511BEBC (src/game/game_1483E0.c): stage 2: full=158 text=157 reloc=0 shape=57 (stored D4B draft was 235/shape 45; D8BN, base badb181a). Change: camera loop accesses rider through the pointer form ((T *)cameras + i)->rider and target through the index form ((T *)cameras)[i].target. Derived rule (uopt IV/LFTR): the target's camera loop keeps a PURE offset IV a0 += 0x9A0 used only by the LFTR'd test (count*0x9A0 recomputed in each latch path) plus a pointer IV a1 (cameras + i*0x9A0) and a copy v1 = a1 for the target access; one address form in both accesses (index form, pointer form, (u8 *)cameras + i*0x9A0, byte-offset IV loop, function- or block-scoped cam local: B1-B14 in .scratch/D8BN/vbebc) gives a single pointer IV and keeps i (a0 += 1); mixing the forms creates the offset IV (index form) and the pointer IV (pointer form) but i survives because the index-form access reads cameras + a0 (addu) instead of the pointer IV copy. Still open (unchanged from D4B): LFTR (i eliminated), radiusSq memory-resident/40.0f in f18, dist sum order dz*dz + (dx*dx+dy*dy) into f14, (s16) heights sll/sra in the init branch, flag4 t4 / flag8 t3 / base a3 colouring. Notes: .scratch/d8/D8BN_notes.md
typedef struct D8BNLiftRider {
    u8 pad00[0x6B];
    u8 state;
    s16 x, y, z;
} D8BNLiftRider;

typedef struct D8BNLiftActor {
    u8 pad000[0x14];
    f32 x, y, z;
    u8 pad020[0xC6];
    s16 height;
    u8 pad0E8[0x234];
    D8BNLiftRider *rider;
    u8 pad320[0xC];
} D8BNLiftActor;

typedef struct D8BNLiftCamera {
    u8 pad000[0x3D0];
    D8BNLiftActor *target;
    D8BNLiftRider *rider;
    u8 pad3D8[0x5C8];
} D8BNLiftCamera;

typedef struct D8BNLift {
    u8 pad00[0x10];
    s16 x, y, z;
    u8 pad16[0x1E];
    f32 radius;
    u8 pad38[0x3B];
    u8 mode;
    u8 pad74[8];
    s32 heights;
    s32 count;
    f32 speed;
} D8BNLift;

extern s8 playerActorCount;
extern s32 frameTicks;
extern s32 currentLevel;
extern D8BNLiftActor actors[];
extern f32 D_800A31E4;
extern f32 D_800A31E8;
void actorPlaySound(s32, void *);
void func_150DDED0(void *);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void func_1511BEBC(D8BNLift *arg0) {
    f32 pos[3];
    s16 base;
    D8BNLiftActor *actor;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 state;
    s32 i;
    s32 flag8;
    D8BNLiftActor *found;
    void (*callback)(void *);
    s32 timer;
    f32 radiusSq;
    s32 flag4;
    s32 count;
    f32 speed;

    func_1511BE5C(arg0);
    state = arg0->mode & 3;
    flag4 = arg0->mode & 4;
    flag8 = arg0->mode & 8;
    speed = arg0->speed;
    count = arg0->count;
    if (currentLevel != 10) {
        return;
    }
    radiusSq = arg0->radius * 100.0f;
    radiusSq = radiusSq * radiusSq;
    if (arg0->heights == 0) {
        if (arg0->y == 0) {
            arg0->y = 1;
        }
        arg0->heights = (u16)arg0->y;
        if (state == 3) {
            arg0->y = (s16)arg0->heights;
        }
    }
    base = arg0->heights;
    timer = arg0->heights >> 16;
    found = NULL;
    pos[0] = arg0->x;
    pos[1] = arg0->y + D_800A31E4;
    pos[2] = arg0->z;
    if (state != 3 && state != 1) {
        for (i = 0; i < playerActorCount; i++) {
            if (((D8BNLiftCamera *)cameras + i)->rider->state < 4) {
                actor = ((D8BNLiftCamera *)cameras)[i].target;
                if (actor->y + 40.0f < pos[1]) {
                    dy = actor->y + actor->height - pos[1];
                    dz = actor->z - pos[2];
                    dx = actor->x - pos[0];
                    if (dx * dx + dy * dy + dz * dz < radiusSq) {
                        found = actor;
                        break;
                    }
                }
            }
        }
    }
    if (found == NULL && (state == 2 || state == 1)) {
        for (i = 0; i < playerActorCount; i++) {
            if (actors[i].rider->state != 0) {
                found = &actors[i];
                break;
            }
        }
    }
    if (found != NULL || state == 2) {
        if (found != NULL && count == 0) {
            actorPlaySound(0x16B, found);
        }
        if (flag4 == 0) {
            state = 2;
            if (count == 0) {
                timer = 50;
                count++;
                callback = func_150DDED0;
                if (callback != NULL) {
                    callback(arg0);
                }
            }
            if (found != NULL) {
                if (timer != 0) {
                    found->rider->state = 1;
                } else {
                    found->rider->state = 2;
                }
            }
            if (timer != 0) {
                if (frameTicks < timer) {
                    timer -= frameTicks;
                } else {
                    timer = 0;
                    func_10010F88(0x1A4, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 1500, 3500);
                }
            } else {
                speed += 1.0f;
                arg0->y -= speed;
                if (arg0->y <= base - 300.0f) {
                    arg0->y = base - 300.0f;
                    speed = 0.0f;
                    state = 3;
                    count = 0;
                    if (found != NULL) {
                        found->rider->state = 0;
                    }
                    func_10010F88(0x1A5, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 1500, 3500);
                }
            }
            if (found != NULL) {
                found->rider->x = pos[0];
                found->rider->y = pos[1];
                found->rider->z = pos[2];
            }
        } else if (found != NULL) {
            if (count == 0 && found->rider->state == 0) {
                timer = 50;
                count++;
            }
            if (timer != 0) {
                found->rider->state = 3;
            } else if (found->rider->state == 3) {
                found->rider->state = 4;
                count = 0;
            }
            if (timer != 0) {
                if (frameTicks < timer) {
                    timer -= frameTicks;
                } else {
                    timer = 0;
                }
            }
        }
        if (found != NULL) {
            found->rider->x = pos[0];
            found->rider->y = pos[1];
            found->rider->z = pos[2];
        }
    } else if (flag8 == 0 || state == 1) {
        if (arg0->y < base) {
            if (count == 0) {
                count++;
            }
            speed += D_800A31E8;
            state = 1;
            arg0->y += speed;
            if (arg0->y >= base) {
                arg0->y = base;
                count = 0;
                state = 0;
                speed = 0.0f;
            }
        }
        if (found != NULL) {
            found->rider->state = 0;
        }
    }
    arg0->count = count;
    arg0->mode &= 0xFFFC;
    arg0->mode |= state;
    arg0->heights &= 0xFFFF;
    arg0->heights |= timer << 16;
    arg0->speed = speed;
}

// func_150E3738 (src/game/game_1104D0.c): stage 3: full=246 text=255 reloc=4 shape=120 (D9AP first pass 2026-12-04, base 6b591951). Same size (4080 bytes) and callee-saved set (s0-s8, fs0-fs3) as the target; frame 0x1D0 vs 0x1D8 (target slots: one scalar above prev @0x1D4, four between step and probe, one between ground and origin, one between length and offsetZ, two between unused and spawn @0xE0, six words below spawn, uopt spills of object+0x58/+0x54 at 0xC4/0xC0). Naming the three spawn-call randoms (size/spread/life) or a kind local reproduces the 0x1D8 frame but drops 4 insns (156 no longer coloured in s3: li at,0x9c, no break 7) or loses s0; pads/pos-pointer locals overshoot to 0x1E0 at 3 words. Literals: 1093.0f/1548.0f hoisted into fs1/fs0 (C literals, ROM 0x800A1048/0x800A104C); D_800A1034..D_800A1044 externs. Remaining: frame layout, step/next store order (as1), probe/collision arg scheduling, vec3Normalize arg scheduling, regs (object in s2 vs s1).
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 randomUnitFloat(void);
s32 collisionFindGround(void *, u16, f32, void *);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void func_15103254(s16, u8, f32, Vec3f *, u8, u8, s32);
s32 func_151C229C(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8,
                  u8, s8, s32, f32, u8, s8, s32, u8, s32);
extern s32 frameTicks;
extern f32 frameDelta;
extern f32 D_800A1034;
extern f32 D_800A1038;
extern f32 D_800A103C;
extern f32 D_800A1040;
extern f32 D_800A1044;

typedef struct D9APTrail {
    s16 data[9];
} D9APTrail;

typedef struct D9APHoming {
    s32 active;
    u8 pad4[0x10];
    Vec3f position;
} D9APHoming;

typedef struct D9APSpawn {
    s32 zero;
    f32 length;
    Vec3f start;
    Vec3f end;
    Vec3f ground;
    Vec3f origin;
    Vec3f direction;
    D9APTrail trail;
    s16 field56;
    u8 field58;
    u8 field59;
    u8 field5A;
    s32 field5C;
    s32 field60;
} D9APSpawn;

void func_150E3738(Game1104D0Slot *object) {
    Vec3f prev;
    Vec3f next;
    Vec3f delta;
    Vec3f step;
    Vec3f probe;
    Vec3f ground;
    Vec3f origin;
    Vec3f dir;
    f32 length;
    f32 offsetZ;
    f32 offsetX;
    f32 unused;
    D9APSpawn spawn;
    f32 dist;
    f32 speed;
    f32 scale;
    f32 r;
    f32 boost;
    s32 spawned;
    D9APHoming *homing;

    spawned = 0;
    if (object->kind != -99) {
        object->kind -= frameTicks;
        if (object->kind < 0) {
            func_150E3514(object);
        }
    }
    prev = *(Vec3f *)&object->x;
    homing = (D9APHoming *)object->flags;
    if (homing != NULL) {
        if (homing->active == 0) {
            func_150E3514(object);
            return;
        }
        object->target[0] = homing->position.x;
        object->target[1] = homing->position.y;
        object->target[2] = homing->position.z;
    } else if (object->reference != 0) {
        object->target[0] = ((f32 *)object->reference)[0];
        object->target[1] = ((f32 *)object->reference)[1];
        object->target[2] = ((f32 *)object->reference)[2];
    }
    delta.x = object->target[0] - object->x;
    delta.y = object->target[1] - object->y;
    delta.z = object->target[2] - object->z;
    dist = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    speed = object->speed * frameTicks;
    if (object->reference == 0) {
        if (object->zero44 == 0) {
            if (dist <= speed) {
                if (object->flags != 0) {
                    object->zero44 = 30;
                    object->flags = 0;
                    object->target[0] += delta.x * 500.0f;
                    object->target[1] += delta.y * 500.0f;
                    object->target[2] += delta.z * 500.0f;
                } else {
                    func_150E3514(object);
                    return;
                }
            }
        } else {
            object->zero44 -= frameTicks;
            if (object->zero44 <= 0) {
                func_150E3514(object);
                return;
            }
        }
    }
    if (dist != 0.0f) {
        scale = speed / dist;
        step.x = scale * delta.x;
        step.y = scale * delta.y;
        step.z = scale * delta.z;
        next.x = prev.x + step.x;
        next.y = prev.y + step.y;
        next.z = prev.z + step.z;
    } else {
        next = *(Vec3f *)object->target;
        step = delta;
    }
    *(Vec3f *)&object->x = next;
    object->motion[0] += (D_800A1034 + randomUnitFloat() * D_800A1038) * D_800A103C * frameDelta;
    if (object->motion[0] > 1.0f) {
        do {
            origin = *(Vec3f *)object->direction;
            r = randomUnitFloat();
            yawRadiusToXZOffset(randomU32() & 0xFF, randomUnitFloat() * 129.0f, &offsetX, &offsetZ);
            probe.x = r * step.x + prev.x + offsetX;
            probe.y = r * step.y + prev.y + 200.0f;
            probe.z = r * step.z + prev.z + offsetZ;
            ground = probe;
            if (collisionFindGround(&probe, 0, probe.y - 1000.0f, &object->motion[2]) != 0) {
                ground.y = object->motion[2];
            }
            dir.x = ground.x - origin.x;
            dir.y = ground.y - origin.y;
            dir.z = ground.z - origin.z;
            if (vec3Normalize(&dir.x, &dir.x, &length, &unused) != 0) {
                boost = 190.0f * (randomUnitFloat() * frameDelta);
                origin.x += dir.x * boost;
                origin.y += dir.y * boost;
                origin.z += dir.z * boost;
                length -= boost;
            }
            spawn.zero = 0;
            spawn.length = length;
            spawn.start = ground;
            spawn.end = ground;
            spawn.ground = ground;
            spawn.origin = origin;
            spawn.direction = dir;
            spawn.trail = *(D9APTrail *)object->pad58;
            spawn.field56 = 0;
            spawn.field58 = 0;
            spawn.field59 = 1;
            spawn.field5A = 0;
            if (object->zero71 == 2 || object->zero71 == 3) {
                spawn.field5C = object->zero74;
            } else {
                spawn.field5C = 0;
            }
            spawn.field60 = object->zero6C;
            if (func_151C229C(&origin, 0, 0, 0, 0, &spawn, 190.0f, D_800A1040, randomUnitFloat() * 50.0f + 10.0f,
                              randomUnitFloat() * 191.0f + 160.0f, 80.0f, (randomU32() % 176) + 80, 0, 0, 0, 0, 0,
                              0, 1, (spawned != 0 || object->reference != 0) ? 2 : 1, object->owner, 0.0f, 0xFF,
                              -1, 0, object->padC[0], object->pad1[0]) != 0) {
                spawned = 1;
            }
            object->motion[0] -= 1.0f;
        } while (object->motion[0] > 1.0f);
    }
    if (object->reference == 0) {
        object->motion[1] += (56.0f + randomUnitFloat() * 235.0f) * D_800A1044 * frameDelta;
        if (object->motion[1] > 1.0f) {
            do {
                func_15103254((randomU32() & 3) + 6, (randomU32() % 156) + 100, randomUnitFloat() * 1548.0f + 1093.0f,
                              (Vec3f *)object->direction, 0xFF, object->padC[0], object->pad1[0]);
                object->motion[1] -= 1.0f;
            } while (object->motion[1] > 1.0f);
        }
    }
}

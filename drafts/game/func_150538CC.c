// func_150538CC (src/game/game_80B80.c): stage 3: full=21 text=1 reloc=20 shape=21; D11M. reloc = own literal-pool .rodata relocs vs D_ names (expected). Text identical except ONE missing instruction: target has a dead 'move a0,v0' in the 0x282 timer block (after lw frameTicks, before slt; 1027 vs 1028). Levers applied: (1) literal pool as C literals 0.2f/1e6f/0.18f/0.18f/57.29578f/1e-4f/0.3f/0.4f (pool + jtbls in ROM order D_80099368..D_80099404); (2) unk124 early/late split: Q1417 bucket(n): one cvt candidate over 4 blocks = 6/2 = 3.0 > target var 2.333 (wrong v1/a0); typed index in ONE region ((struct127 *)&actors + obj->unk124 - 1) makes two candidates of 3/2 = 1.5, target then takes v1 and as1 hoists &pathProgressEntries (a0) to the join; (3) late test via actor[0x124] (early candidate number beats victim->0x31C load at tied 1.5); (4) (u8 *)pathProgressEntries + entry*0x84 for base-first addu; (5) u16 yaw local (one ring alloc); (6) pitch operands (s16 cvt + other->y) (Q0562 swap); (7) len = sum; len = sqrtf(len) (Q2323); (8) FAKE *(s32 *)&contactSlotMask for ugen left-first evaluation (Q0356). Dead move: X must be a uopt-coloured copy of the 0x282 CSE coloured after frameTicks (v1); s32 timer locals become code-free phantoms (take v1, frameTicks -> a0), u16 locals emit andi, assignment-in-condition forms put the copy in bb3 or read it; entry reused as timer is propagated away; dead if(timer){} uses go to memory or vanish; volatile reloads show as1 does not forward load->load; matched corpus has no dead-copy example; permuter 600s: no gain (base 100).
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 findProgressEntry(s32);
void func_15087350(s32, s32, f32);
void *func_150883B0(s32, s32, f32 *, s32 *);
s32 yawFromXZDelta(f32, f32, s32);
s32 func_15104634(f32, f32, f32, f32 *);
s32 actorTurnMovingAngle(void *, u16);
void func_15059C84(void *);
s32 func_100107F8(u8 *);
s32 func_151EF610(void);
void func_10010154(s32, void *, s32, s32, s32);
f32 func_150484A0(f32, f32);
s8 findPlayerInFrontArc(void *, s32, u16, f32);
void func_1505A770(void *);
void func_15058898(u8 *, s32);
void actorResolveGroundContact(u8 *, f32);
void func_15081690(struct127 *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 func_15081E78(struct127 *, void *, u32);
s32 func_10010894(void *);
void actorPlaySound(s32, void *);
void actorPlayTrackedSound(s32, void *, u16, s32, s32, s32, s32);
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1505C7D8(u8 *, s32);
struct127 *findActorByUniqueId(u8);
void actorApproachXZVelocity(f32, void *, f32, f32, u8);
void actorCollideWithActors(u8 *, s32);
void func_1506E6FC(void);
void func_150D7120(Vec3f *, u8, s32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
void func_150D728C(void *, void *, void *, u8, s32);
void pathProgressFreeExtra(s32);
extern u8 actors;
extern s32 frameTicks;
extern s32 contactSlotMask;
extern s32 commandArg;
extern u8 multiplayerActive, currentActorIndex;
extern s8 matchOver;
extern u8 menuState;
extern u16 D_8008FDBC;
extern s32 pathProgressEntries;
extern f32 currentActorX;
extern f32 currentActorY;
extern f32 currentActorZ;
extern s32 D_800CC260;
extern f32 D_800D239C;
extern f32 D_800D23A0;
extern f32 D_800D23A4;

void func_150538CC(u8 *actor) {
    s8 done;
    struct127 *obj;
    f32 prevY;
    s32 state;
    s32 flags;
    s32 hasHit;

    obj = (struct127 *)actor;
    done = 0;
    state = *(u16 *)(actor + 0x278);
    hasHit = *(s8 *)(actor + 0x284);
    flags = 0;
    if (state == 2 || state == 0x12) {
        if (*(u16 *)(actor + 0x282) != 0) {
            if (frameTicks < *(u16 *)(actor + 0x282)) {
                *(u16 *)(actor + 0x282) -= frameTicks;
            } else {
                *(u16 *)(actor + 0x282) = 0;
                obj->gravity = 1.0f;
            }
        }
    }
    if (state == 0xD || state == 0xE) {
        s32 entry;

        entry = findProgressEntry((s32)actor);
        if (entry != -1) {
            f32 dx;
            f32 dy;
            f32 dz;
            f32 progress;
            f32 maxStep;
            f32 speed;
            s32 sign;
            s32 group;
            u8 *target;

            if (state == 0xD) {
                progress = 0.2f;
                sign = 1;
                maxStep = 200.0f;
            } else {
                progress = 0.0f;
                sign = -1;
                maxStep = 30.0f;
            }
            func_15087350(entry, 0, progress);
            actor[0x328] = 1;
            if (obj->unk221 == -1) {
                target = func_150883B0(entry, sign, &speed, &group);
                if (obj->unk124 != 0 && target == (u8 *)((struct127 *)&actors + obj->unk124 - 1)) {
                    target = NULL;
                }
            } else {
                target = &actors + obj->unk221 * 0x32C;
            }
            if (target != NULL && ((*(u8 **)(target + 0x31C))[0x120] != 0 || target[0x125] > 0)) {
                target = NULL;
                obj->unk221 = -1;
            }
            if (target != NULL) {
                dx = *(f32 *)(target + 0x14) - obj->x_position;
                dy = *(f32 *)(target + 0x18) - obj->y_position;
                dz = *(f32 *)(target + 0x1C) - obj->z_position;
                progress = dx * dx + dz * dz;
            } else {
                group = (D_8008FDBC & 0x40) != 0;
                speed = 0.5f;
            }
            if (obj->unk81 < 10) {
                target = NULL;
            }
            if (target == NULL || progress > 1000000.0f || state == 0xE) {
                dx = D_800D239C - obj->x_position;
                dy = (D_800D23A0 + 100.0f) - obj->y_position;
                dz = D_800D23A4 - obj->z_position;
                *(f32 *)((u8 *)pathProgressEntries + entry * 0x84) += (speed - *(f32 *)((u8 *)pathProgressEntries + entry * 0x84)) * 0.125f;
                *(s8 *)((u8 *)pathProgressEntries + entry * 0x84 + 0x2F) = group;
            } else {
                obj->unk221 = (target - &actors) / 0x32C;
            }
            progress = sqrtf(dx * dx + dy * dy + dz * dz);
            if (progress > 1.0f) {
                if (progress < maxStep) {
                    maxStep = progress;
                }
                progress = maxStep / progress;
                dx *= progress;
                dy *= progress;
                dz *= progress;
                obj->movingAngle = yawFromXZDelta(-dx, dz, 0);
            }
            obj->x_position += dx;
            obj->y_position += dy;
            obj->z_position += dz;
            {
                f32 groundY;

                if (func_15104634(obj->x_position, obj->z_position, obj->y_position + 50.0f, &groundY) > 0) {
                    if (obj->y_position < groundY + 50.0f) {
                        obj->y_position = groundY + 50.0f;
                    }
                }
            }
            obj->disable_run = 1;
            obj->unk103 = 1;
            obj->xz_velocity = 0.0f;
        }
        obj->unkB2++;
        obj->unkB2 &= 1;
        if (obj->unkB2) {
            obj->unk83++;
        }
        if (matchOver != 0 || menuState != 0) {
            obj->unk83 = 1;
            done = 1;
        }
        if (obj->unk81 < 10) {
            obj->unk81++;
        }
    }
    if (obj->unk80 < 100) {
        u8 *other;
        u16 yaw;

        if (obj->unk102 != 0) {
            obj->unk82 = 40;
        }
        other = &actors + actor[0x126] * 0x32C;
        yaw = yawFromXZDelta(*(f32 *)(other + 0x14) - obj->x_position, obj->z_position - *(f32 *)(other + 0x1C), 0);
        obj->unk78 = yaw;
        if ((u8)(((yaw - obj->movingAngle) >> 8) + obj->unk82) < obj->unk82 * 2) {
            f32 dist;
            f32 pitch;

            other = &actors + actor[0x126] * 0x32C;
            pitch = ((*(s16 *)(actor + 0x224) + *(f32 *)(other + 0x18)) - obj->y_position) * 0.18f;
            dist = actorDistance3D(other, actor);
            actorTurnMovingAngle(actor, 0x300);
            if (obj->unk102 != 0 && dist < obj->xz_velocity * 16.0f) {
                if (pitch > 90.0f) {
                    pitch = 90.0f;
                } else if (pitch < -90.0f) {
                    pitch = -90.0f;
                }
                obj->y_velocity += (pitch - obj->y_velocity) * 0.18f;
            }
        }
    }
    if (obj->unk82 >= 9) {
        obj->unk82--;
    }
    if (obj->unk103 != 0) {
        func_15059C84(actor);
    }
    switch (state) {
        case 2:
        case 12:
        case 18:
            if (obj->xz_velocity != 0.0f) {
                obj->pitchDegrees += 15.0f * frameTicks;
                if (func_100107F8(actor) == 0) {
                    func_10010154((func_151EF610() % 2 + 0x22F) & 0xFFFF, actor, 0x7530, 0x1F4, 0x3E8);
                }
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
        case 13:
        case 15:
        case 17:
            obj->pitchDegrees = -func_150484A0(obj->y_velocity, obj->xz_velocity) * 57.29578f;
            switch (state) {
                case 4:
                case 5:
                case 9:
                case 10:
                case 13:
                    if (obj->unkA8 < 30) {
                        obj->unkA8 += frameTicks;
                    } else if (func_100107F8(actor) == 0) {
                        func_10010154((randomU32() % 3 + 0x2EE) & 0xFFFF, actor, 0x7530, 0x1F4, 0x3E8);
                    }
                    break;
                case 3:
                case 6:
                case 11:
                case 17:
                    if (findPlayerInFrontArc(actor, obj->unk124, 0x200, 15.0f) != -1 && obj->unkA9 == 0) {
                        func_10010154(((randomU32() & 3) + 0x43E) & 0xFFFF, actor, 0x7530, 0x7D0, 0x834);
                        obj->unkA9 = 1;
                    }
                    break;
            }
            break;
    }
    obj->stunned = 1;
    if (obj->unk103 != 0) {
        func_1505A770(actor);
    }
    currentActorX = obj->x_position;
    currentActorY = obj->y_position;
    currentActorZ = obj->z_position;
    prevY = obj->y_position;
    func_15058898(actor, *(s32 *)(actor + 0x30));
    actorResolveGroundContact(actor, obj->unk180);
    if (hasHit != 0) {
        f32 dir[3];
        f32 len;
        f32 inv;
        s32 result;
        u8 *victim;

        dir[0] = obj->x_position - obj->old_x_position;
        dir[1] = obj->y_position - obj->old_y_position;
        dir[2] = obj->z_position - obj->old_z_position;
        len = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
        len = sqrtf(len);
        if (len != 0.0f) {
            inv = 1.0f / len;
        } else {
            inv = 0.0001f;
        }
        dir[0] *= inv;
        dir[1] *= inv;
        dir[2] *= inv;
        func_15081690(obj, obj->old_x_position, obj->old_y_position, obj->old_z_position, dir[0], dir[1], dir[2],
                      *(u8 **)(actor + 0x31C) + 0xB0, len, 0, 0, 0, -1, 0, 0);
        result = func_15081E78(obj, *(u8 **)(actor + 0x31C) + 0xB0, state);
        if (result != 0) {
            done = 1;
            if (result == 1 && actor[0x124] > 0) {
                victim = &actors + (obj->unk124 - 1) * 0x32C;
                if (*(u8 **)(victim + 0x31C) != NULL && (*(u8 **)(victim + 0x31C))[0xAF] != 0) {
                    if (func_10010894(victim) == 0) {
                        actorPlaySound(randomU32() % 3 + 0x53B, victim);
                    }
                }
            }
        }
    } else {
        if (obj->unk103 != 0 && ((obj->moveFlags & 0x18000) || prevY != obj->y_position)) {
            if (obj->xz_velocity > 0.0f) {
                flags = 1;
                obj->xz_velocity *= 0.5f;
                if (state == 0 && obj->xz_velocity > 20.0f && (obj->moveFlags & 0x10000)) {
                    s32 sound;

                    sound = randomU32() % 9;
                    if (sound < 2) {
                        sound += 0x18;
                    } else {
                        sound += 0x29;
                    }
                    actorPlayTrackedSound(sound, actor, 0x7530, 0, 0x1F4, 0x5DC, 5);
                    func_15174690(currentActorIndex, 0, 0x14, 0, 0x199, 4, 0xAA, 0xFF, 0);
                }
            }
        }
        if (obj->unkD0 != 0) {
            s32 contact;

            contact = func_1505C7D8(actor, currentActorIndex);
            if (contact != 0) {
                D_800CC260 = contact;
                obj->disable_run = 1;
                flags |= 8;
                obj->xz_velocity *= 0.3f;
                if (state == 0xF) {
                    struct127 *found;

                    found = findActorByUniqueId(6);
                    if (found != NULL) {
                        if (found->stunned != 0) {
                            obj->unkF8 |= 0x01000000;
                            obj->unk83 = 6;
                        }
                        obj->movingAngle = yawFromXZDelta(found->x_position - obj->x_position, obj->z_position - found->z_position, 0);
                        obj->y_velocity *= 0.4f;
                    }
                } else {
                    s32 slot;

                    slot = actor[0x108] & 0x7F;
                    if (slot < 25) {
                        obj->movingAngle = yawFromXZDelta(obj->old_x_position - *(f32 *)(&actors + slot * 0x32C + 0x14), *(f32 *)(&actors + slot * 0x32C + 0x1C) - obj->old_z_position, 0);
                    }
                    obj->y_velocity = 35.0f;
                    obj->gravity = 6.0f;
                }
            }
        }
        if (state == 0xF) {
            struct127 *found;

            actorApproachXZVelocity(0.0f, actor, 1.0f, 1.0f, 0);
            actorCollideWithActors(actor, currentActorIndex);
            if ((contactSlotMask >> 1) != 0) {
                found = findActorByUniqueId(6);
                if (*(s32 *)&contactSlotMask & (1 << (((u8 *)found - &actors) / 0x32C))) { // FAKE: indirect read makes ugen load the mask before the shift (Q0356 left-first)
                    commandArg = 0xFF0100A7;
                    func_1506E6FC();
                    if (found != NULL) {
                        obj->movingAngle = yawFromXZDelta(obj->x_position - found->x_position, found->z_position - obj->z_position, 0);
                    }
                    obj->y_velocity = 38.0f;
                    obj->gravity = 5.0f;
                    obj->xz_velocity = 40.0f;
                }
            }
        }
        if (obj->unk103 != 0 && obj->heightAboveGround == 0.0f) {
            flags |= 2;
        }
        if (flags != 0) {
            if (state == 0x11) {
                obj->health = 0;
            }
            if (multiplayerActive != 0) {
                obj->health = 0;
            }
        }
        obj->yawDegrees = (f32) (obj->movingAngle + 0x4000) * 0.005493164f;
        if (obj->heightAboveGround == 0.0f) {
            obj->unk7F++;
            if (obj->unk232 != 0) {
                obj->y_position = obj->old_y_position;
                done = 1;
            }
        }
    }
    if (obj->unk7F >= 31) {
        done = 1;
    }
    if (--obj->unk83 == 0) {
        done = 1;
    }
    if (obj->health == 0) {
        done = 1;
    }
    if (done != 0) {
        switch (state) {
            case 13:
                if (flags & 8) {
                    func_150D7120((Vec3f *)(actor + 0x14), 0xFF, 1);
                } else {
                    f32 vec[3];

                    vec[0] = currentActorX - obj->old_x_position;
                    vec[1] = currentActorY - obj->old_y_position;
                    vec[2] = currentActorZ - obj->old_z_position;
                    if (vec3Normalize(vec, vec, NULL, NULL) != 0) {
                        func_150D728C(NULL, actor + 0x14, vec, 0xFF, 1);
                    }
                }
                pathProgressFreeExtra((s32)actor);
                break;
            case 14:
                pathProgressFreeExtra((s32)actor);
                break;
        }
        actorDestroy(actor, 1);
        return;
    }
    obj->unk103 = 1;
}

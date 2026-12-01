#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AEB40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15081E78
 * - func_150825C0
 * - actorSpawnFromDescriptor
 * - func_15083AC8
 * - func_15084044
 * - func_15084558
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameAEB40NestedState {
    u8 pad0[0x56];
    u8 field_56;
} GameAEB40NestedState;

typedef struct GameAEB40State {
    s32 interaction_state;
    u8 id;
    u8 unk5;
    u8 pad6[0xE];
    f32 x, y, z;
    u8 pad20[0x45];
    u8 linkedActorSlot;
    u8 pad66[0x6C];
    s16 radius;
    u8 padD4[2];
    s16 height;
    u8 padD8[4];
    f32 scale, inverse;
    u8 padE4[0x14];
    u32 flags_F8;
    u8 padFC[0x28];
    u8 unk124;
    u8 pad125[0xA4];
    u8 field_1C9;
    u8 field_1CA;
    u8 pad1CB[0xC1];
    void *buffers[7][2];
    u8 *field_2C4;
    u8 field_2C8;
    u8 field_2C9;
    u8 pad2CA[0x52];
    GameAEB40NestedState *nested_31C;
    u8 pad320[0xC];
} GameAEB40State;

void func_100226F0(void *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_1508114C(GameAEB40State *, void *, void *, void *, void *, void *, f32 *, s32 *, s32 *, s32 *, void *);
s32 func_15081C20(void *arg0, void *arg1, GameAEB40State *arg2, s32 arg3, s32 arg4, f32 *arg5, f32 *arg6);
extern s32 (*D_80086C90[])(GameAEB40State *, void *, s32);
extern f32 D_8009CBE0;
extern u8 *placedObjects;
extern u8 actors[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3fAEB40;

typedef struct {
    GameAEB40State *actor;
    f32 dist;
    Vec3fAEB40 hit;
    Vec3fAEB40 normal;
    Vec3fAEB40 point;
    Vec3fAEB40 start;
    Vec3fAEB40 end;
    s16 surface[9];
    u16 field_56;
    u8 field_58;
    u8 type;
    u8 field_5A;
    u8 pad5B;
    u8 *field_5C;
    s32 field_60;
} HitAEB40;

void func_15081690(GameAEB40State *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, HitAEB40 *arg7, f32 arg8, s32 arg9, s32 arg10, s32 arg11, s8 arg12, s32 arg13, s32 arg14) {
    f32 sp124;
    f32 sp120;
    f32 sp11C;
    f32 sp118;
    f32 dist;
    f32 sp110;
    s32 sp10C;
    s32 sp108;
    s32 pad;
    s32 sp100;
    GameAEB40State *actor;
    s32 i;
    s32 best;
    s32 self;
    s32 r;
    u8 map[0x19];
    Vec3fAEB40 hit;
    Vec3fAEB40 point;
    Vec3fAEB40 normal;
    Vec3fAEB40 start;
    Vec3fAEB40 end;
    s32 sp90;
    s32 sp8C;

    start.x = arg1;
    start.y = arg2;
    start.z = arg3;
    end.x = arg4;
    end.y = arg5;
    end.z = arg6;
    arg7->dist = -1.0f;
    arg7->actor = NULL;
    arg7->type = 0;
    arg7->start = start;
    best = -1;
    arg7->end = end;
    arg7->field_5C = NULL;
    arg7->field_60 = 0;
    if (arg8 == 0.0f) {
        arg8 = D_8009CBE0;
    }
    if (arg0 != NULL) {
        self = arg0->unk124 - 1;
    } else {
        self = -1;
    }
    func_100226F0(map, 0x19);
    for (i = 0; i < 0x19; i++) {
        actor = &((GameAEB40State *)actors)[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->linkedActorSlot != 0) {
            map[actor->linkedActorSlot - 1] = i + 1;
        }
    }
    if (arg9 == 0 && func_150AC9C0(arg1, arg2, arg3, arg4, arg5, arg6, &sp124, arg7->surface, &sp120, &sp11C, &sp118, &dist, &sp8C, &arg7->field_60, 0.0f) != 0 && dist < arg8) {
        arg7->dist = dist;
        arg7->type = 1;
        arg7->hit.x = sp120;
        arg7->hit.y = sp11C;
        arg7->hit.z = sp118;
        arg7->point = arg7->hit;
        if (sp8C != -1) {
            arg7->field_5C = sp8C * 0xA0 + placedObjects;
        } else {
            arg7->field_5C = NULL;
        }
    }
    if (arg10 != 0) {
        return;
    }
    for (i = 0; i != 0x19; i++) {
        if ((1 << i) & arg14) {
            continue;
        }
        if (self == i) {
            continue;
        }
        actor = &((GameAEB40State *)actors)[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->unk5 == 3) {
            continue;
        }
        if (actor == arg0) {
            continue;
        }
        if (!(actor->flags_F8 & 0x40)) {
            continue;
        }
        if (arg12 != -1 && D_80086C90[arg12](actor, arg0, arg13) == 0) {
            continue;
        }
        if (arg11 == 0) {
            r = func_1508114C(actor, &start, &end, &hit, &point, &normal, &dist, &sp90, &sp108, &sp10C, &sp100);
            if (r > 0 && dist < arg8 && (arg7->dist == -1.0f || dist < arg7->dist) && best != map[i]) {
                arg7->dist = dist;
                arg7->actor = actor;
                best = i + 1;
                arg7->field_58 = sp10C;
                arg7->field_56 = sp108;
                arg7->hit = hit;
                arg7->normal = normal;
                arg7->field_5A = sp90;
                arg7->point = point;
                arg7->type = 3;
            }
            if (r != -1) {
                continue;
            }
        }
        if (func_15081C20(&start, &end, actor, (s32)&hit, (s32)&point, &dist, &sp110) != 0 && dist < arg8 && (arg7->dist == -1.0f || dist < arg7->dist) && best != map[i]) {
            arg7->dist = dist;
            arg7->actor = actor;
            best = i + 1;
            arg7->hit = hit;
            arg7->point = point;
            arg7->type = 2;
        }
    }
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
s32 vec3Normalize(void *, void *, f32 *, f32 *);

s32 func_15081C20(void *arg0, void *arg1, GameAEB40State *arg2,
                   s32 arg3, s32 arg4, f32 *arg5, f32 *arg6) {
    f32 world[3];

    world[0] = arg2->x;
    world[1] = arg2->y + (f32)arg2->height;
    world[2] = arg2->z;
    {
        f32 origin[3];
        f32 direction[3];
        f32 center[3];
        f32 scale = arg2->scale;
        f32 inverse = arg2->inverse;

        origin[0] = ((f32 *)arg0)[0];
        origin[1] = ((f32 *)arg0)[1] * scale;
        origin[2] = ((f32 *)arg0)[2];
        direction[0] = ((f32 *)arg1)[0];
        direction[1] = ((f32 *)arg1)[1] * scale;
        direction[2] = ((f32 *)arg1)[2];
        if (vec3Normalize(direction, direction, NULL, NULL) == 0) {
            return 0;
        }
        center[0] = world[0];
        center[1] = world[1] * scale;
        center[2] = world[2];
        if (func_151452C4(origin, direction, (Vec3f *)center, (f32)arg2->radius,
                           (Vec3f *)arg3, (Vec3f *)arg4, arg5, arg6) == 0) {
            return 0;
        }
        ((f32 *)arg3)[1] *= inverse;
        ((f32 *)arg4)[1] *= inverse;
        {
            f32 delta[3];

            delta[0] = ((f32 *)arg3)[0] - ((f32 *)arg0)[0];
            delta[1] = ((f32 *)arg3)[1] - ((f32 *)arg0)[1];
            delta[2] = ((f32 *)arg3)[2] - ((f32 *)arg0)[2];
            *arg5 = func_15143E64(delta);
            delta[0] = ((f32 *)arg4)[0] - ((f32 *)arg0)[0];
            delta[1] = ((f32 *)arg4)[1] - ((f32 *)arg0)[1];
            delta[2] = ((f32 *)arg4)[2] - ((f32 *)arg0)[2];
            *arg6 = func_15143E64(delta);
        }
    }
    return 1;
}
void func_1507DF10(void *, s32);
extern u8 multiplayerActive;

void func_15081E0C(GameAEB40State *arg0, u16 arg1, u8 arg2) {
    if (multiplayerActive == 0) {
        if (arg0->field_1CA != 0) {
            arg0->field_1CA = 7;
        }
        if ((arg2 == 0) || (arg1 != 0xA)) {
            func_1507DF10(arg0, arg1);
        }
    }
}
extern s32 currentLevel;

typedef struct D5A3Nested {
    u8 pad0[0x1AA];
    s16 hits;
    u8 pad1AC;
    u8 alerted;
} D5A3Nested;

typedef struct D5A3Actor {
    u8 pad0[4];
    u8 model;
    u8 pad5[0xFF];
    u8 field_104;
    u8 pad105[0x1F];
    u8 field_124;
    u8 field_125;
    u8 pad126[0x26];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x76];
    u8 field_1CA;
    u8 pad1CB[0x121];
    s32 field_2EC;
    u8 pad2F0[0x2C];
    D5A3Nested *nested;
} D5A3Actor;

typedef struct D5A3Spawn {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x20];
    f32 yaw;
    u8 pad44[0x74];
    f32 pitch;
    u8 padBC[8];
    f32 roll;
    u8 padC8[0x84];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x1D8];
} D5A3Spawn;

void func_150D728C(void *, void *, void *, u8, s32);
s32 func_150EB484(void *, void *, void *);
void func_15104608(f32, f32, f32, s32);
void func_1506AC8C(void *, s32, s32);
void func_151D3480(void *, void *, void *, u8, u8, s32);
void func_15145974(void *, f32 *, f32 *);
void func_150B5C38(void *, s32, s32);
void func_150B6754(u8, s32);
void func_1507DE4C(void *);
void func_15060A9C(s32, void *);
void func_15138C80(void *, u8, s32);
void actorPlaySound(s32, void *);
void func_15137610(void *, void *, void *, void *, u8, s32);
void func_150D7120(void *, u8, s32);
s32 func_1505D024(void *, s32, u16, s32);
extern u8 D_80099AC4[];
extern f32 D_8009CC28;

s32 func_15081E78(D5A3Actor *arg0, HitAEB40 *arg1, u32 arg2) {
    s32 sound;
    f32 yaw;
    f32 pitch;
    u8 doEffect;
    D5A3Actor *other;
    s32 effect;
    s32 noFlinch;
    s32 far;

    doEffect = 1;
    if (arg0->nested != NULL) {
        arg0->nested->hits++;
    }
    if (arg1->type == 0) {
        return 0;
    }
    if (arg1->type == 1) {
        s32 sfx;

        switch (arg2) {
            case 18:
                sfx = 4;
                break;
            case 6:
                sfx = 0;
                break;
            case 2:
                sfx = 1;
                break;
            case 7:
                sfx = 5;
                break;
            case 11:
                sfx = 3;
                break;
            case 12:
                sfx = 2;
                break;
            case 13:
                sfx = -1;
                func_150D728C(arg1->surface, &arg1->hit, &arg1->end, 0xFF, 1);
                break;
            case 5:
                if (currentLevel == 14) {
                    f32 out[3];
                    f32 front[3];
                    f32 back[3];

                    front[0] = arg1->hit.x + arg1->end.x * 5.0f;
                    front[1] = arg1->hit.y + arg1->end.y * 5.0f;
                    front[2] = arg1->hit.z + arg1->end.z * 5.0f;
                    back[0] = arg1->hit.x - arg1->end.x * 5.0f;
                    back[1] = arg1->hit.y - arg1->end.y * 5.0f;
                    back[2] = arg1->hit.z - arg1->end.z * 5.0f;
                    func_150EB484(front, back, out);
                }
                /* fallthrough */
            case 9:
            case 10:
                sfx = -1;
                func_15104608(arg1->hit.x, arg1->hit.y, arg1->hit.z, arg0->field_124);
                func_1506AC8C(arg0, 2, 0);
                break;
            default:
                sfx = 5;
                break;
        }
        if (sfx != -1) {
            func_151D3480(&arg1->hit, &arg1->end, arg1->surface, sfx, 0xFF, 1);
        }
        return 1;
    }
    other = (D5A3Actor *)arg1->actor;
    if (arg2 == 5 || arg2 == 9 || arg2 == 10) {
        func_1506AC8C(arg0, 3, 0);
    }
    if (other->field_1CA == 0) {
        noFlinch = 1;
    } else {
        noFlinch = 0;
    }
    if ((other->field_125 != 0 || other->field_104 != 0) && noFlinch == 0) {
        return 2;
    }
    far = 0;
    sound = D_80099AC4[arg2];
    if (arg2 == 7 && currentLevel == 0x2B) {
        sound = 0x27;
    }
    func_15145974(&arg1->end, &yaw, &pitch);
    if (arg1->type == 2) {
        if (other->model == 0x94) {
            doEffect = 0;
            func_150B5C38(&arg1->hit, 0xFF, 1);
            func_150B6754(0xFF, 1);
        }
    } else if (arg1->type == 3) {
        if (multiplayerActive == 0 && (other->model == 0x9F || other->model == 0xA0) && 1000.0f < arg1->dist) {
            far = 1;
        }
        if (arg1->field_58 == 10 && (other->nested == NULL || other->nested->alerted == 0) && far == 0) {
            if (arg2 != 2 && arg2 != 18 && arg2 != 11 && arg2 != 12) {
                func_1507DE4C(other);
                if (other->nested != NULL) {
                    other->nested->alerted = 1;
                }
                if (other->model == 0x80 && arg1->field_5A == 0 && arg1->normal.y < arg1->hit.y - 5.5f) {
                    func_15060A9C((randomU32() & 7) + 0x2E3, other);
                }
                func_15138C80(other, 0xFF, 1);
                sound = 0x20;
                if ((other->model == 0x9F || other->model == 0xA0) && other->field_2EC != 0) {
                    sound = 0x3D;
                }
                actorPlaySound(0xAA, other);
            } else {
                actorPlaySound(0x107, other);
            }
            if (arg2 != 11 && arg2 != 12 && other->field_1CA != 0) {
                other->field_1CA = 1;
            }
        } else if (other->model == 0x9F || other->model == 0xA0) {
            func_15081E0C((GameAEB40State *)other, arg1->field_58, far);
        }
        switch (arg2) {
            case 2:
                effect = 0x2A;
                break;
            case 18:
                effect = 0x22;
                break;
            case 12:
                effect = 0x6B;
                break;
            case 11:
                effect = 0x6D;
                break;
            default:
                effect = 0;
                break;
        }
        if (effect != 0 && other->field_1CA < 2) {
            D5A3Spawn spawn;

            spawn.x = arg1->hit.x;
            spawn.y = arg1->hit.y;
            spawn.z = arg1->hit.z;
            spawn.pitch = pitch;
            spawn.yaw = yaw + 180.0f;
            spawn.roll = 0.0f;
            spawn.field_14C = other->field_14C;
            spawn.field_150 = other->field_150;
            func_150335C8(&spawn, other, effect, arg1->field_56, 1, 0);
            if (arg1->field_58 == 10) {
                sound = 0x20;
            }
        }
    }
    if (doEffect) {
        func_15137610(arg1->actor, &arg1->hit, &arg1->point, &arg1->end, 0xFF, 1);
    }
    if (arg2 == 13) {
        func_150D7120(&arg1->hit, 0xFF, 1);
    }
    if (noFlinch == 0) {
        func_1505D024(other, sound | 0x80000, (yaw - 90.0f) * D_8009CC28, ((u8 *)arg0 - actors) / 0x32C);
    }
    return 2;
}
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 actorSpawnFromDescriptor(void *, s32, s32, s32, s32);
extern s8 playerActorCount;
extern f32 D_8009CC30, D_8009CC34, D_8009CC38, D_8009CC3C;
extern s32 renderViews;
extern u8 frameSteps;
extern u8 *D_800D210C;
extern s16 *D_800D2110;
extern u8 D_800D2138[];
extern u8 viewFloatMatrices[];
extern u8 *actorDescriptors;
extern s32 maxPlayerIndex;


typedef struct D5AScanActor {
    s32 active;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x107];
    u8 id;
    u8 pad128[0x204];
} D5AScanActor;

typedef struct D5AMaskView {
    u8 pad0[0x208];
    u16 mask;
} D5AMaskView;

#define D5AActors ((D5AScanActor *)&actors)

s32 func_150825C0(s32 arg0, s32 arg1) {
    s32 objectOffset;
    s32 index;
    u8 flags;
    u8 mode;
    u8 allowed;
    u8 *matrix;
    f32 dx, dz, radius;
    s32 x, offset;
    s32 rejected;
    u16 *timer;
    s32 remaining;
    s32 decrement;
    s32 i;
    u8 *record;

    if (D_800D210C[arg0] != 0) {
        return 0;
    }
    offset = arg0 * 0x30;
    record = actorDescriptors + offset;
    if (record[2] == 1) {
        return 0;
    }
    x = *(s16 *)(record + 6);
    if (x == 0x7FFF) {
        return 0;
    }
    timer = (u16 *)D_800D2110 + arg0;
    if (*timer != 0) {
        decrement = frameSteps;
        remaining = *timer;
        if (decrement >= remaining) {
            *timer = 0;
        } else {
            *timer = remaining - decrement;
        }
        return 0;
    }
    flags = record[1];
    if (arg0 >= 5) {
        mode = flags & 6;
        if (mode != 0) {
            if (mode == 2) {
                radius = D_8009CC30;
            } else if (mode == 4) {
                radius = D_8009CC34;
            } else {
                radius = D_8009CC38;
            }
            rejected = 1;
            for (i = 0; i < playerActorCount; i++) {
                if (D5AActors[i].active == 0) {
                    continue;
                }
                if (D5AActors[i].id == 0xFF) {
                    continue;
                }
                if ((1 << D5AActors[i].id) & ((D5AMaskView *)D_800D2138)->mask) {
                    dx = D5AActors[i].x - (f32)x;
                    dz = D5AActors[i].z - (f32)*(s16 *)(record + 0xA);
                    dx *= dx;
                    dz *= dz;
                    if (dx + dz <= radius) {
                        rejected = 0;
                        break;
                    }
                }
            }
            if (rejected) {
                return 0;
            }
        }
    }
    if (flags & 8) {
        allowed = 1;
        index = 0;
        if (maxPlayerIndex >= 0) {
            objectOffset = 0;
            matrix = viewFloatMatrices;
            do {
                if (func_150A6360((void *)(objectOffset + renderViews), matrix,
                        (f32)*(s16 *)((record = actorDescriptors + offset) + 6),
                        (f32)(*(s16 *)(record + 8) + 150),
                        (f32)*(s16 *)(record + 0xA), 150.0f, 150.0f, D_8009CC3C) != 0) {
                    allowed = 0;
                }
                index++;
                objectOffset += 0x180;
                matrix += 0x40;
            } while (maxPlayerIndex >= index);
        }
        if (allowed == 0) {
            return 0;
        }
    }
    return actorSpawnFromDescriptor(offset + actorDescriptors, arg0, 0, 0, 0);
}
s32 func_150825C0(s32, s32);

extern u8 D_800D2100;
extern u8 D_800D2101;

void func_1508295C(s32 arg0, s32 arg1, s32 arg2) {
    s32 current;
    s32 end;
    s32 start;

    if (arg2 != 0) {
        start = 0;
        end = D_800D2101;
    } else {
        start = D_800D2101;
        end = D_800D2100;
    }
    current = start;
    if (start < end) {
        do {
            func_150825C0(current, arg1);
            current++;
        } while (current != end);
    }
}

void func_150829D8(GameAEB40State *arg0) {
    arg0->flags_F8 &= 0xF7FFFFFD;
    arg0->flags_F8 |= 4;
    if ((arg0->nested_31C != 0) && (arg0->nested_31C->field_56 == 0)) {
        switch (currentLevel) {
            case 0:
            case 10:
            case 14:
            case 18:
            case 19:
            case 25:
            case 27:
            case 44:
            case 60:
            case 61:
            case 66:
            case 67:
            case 68:
                break;
            default:
                arg0->flags_F8 |= 2;
                break;
        }
    }
}
typedef struct D5A3Descriptor {
    u16 flags;
    u8 pad2;
    u8 state;
    u8 model;
    u8 pad5;
    s16 x;
    s16 y;
    s16 z;
    u8 angle;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u8 field_10;
    u8 field_11;
    u8 pad12;
    u8 field_13;
    s16 field_14;
    u8 pad16[2];
    u32 flags_18;
    u8 field_1C;
    u8 field_1D;
    u8 pad1E[2];
    f32 field_20;
    f32 field_24;
    u8 field_28;
    u8 actionList;
    u8 pad2A[4];
    u8 field_2E;
    u8 pad2F;
} D5A3Descriptor;

typedef struct D5A3SpawnNested {
    u8 pad0[0x84];
    u8 field_84;
    u8 pad85[0x115];
    s8 field_19A;
    u8 pad19B[0x14];
    u8 field_1AF;
    s8 field_1B0;
    u8 pad1B1[7];
    f32 field_1B8;
} D5A3SpawnNested;

typedef struct D5A3Extra {
    f32 field_0;
    f32 field_4;
    u8 field_8;
    u8 field_9;
} D5A3Extra;

typedef struct D5A3SpawnActor {
    s32 state;
    u8 model;
    u8 field_5;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[4];
    f32 field_24;
    u8 pad28[4];
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    s16 field_38;
    u8 pad3A;
    u8 field_3B;
    u8 pad3C[4];
    f32 yaw;
    u8 pad44[0x22];
    u8 field_66;
    u8 pad67;
    u8 field_68;
    u8 pad69[0xD];
    u16 field_76;
    u16 field_78;
    u16 field_7A;
    u8 pad7C[0x14];
    s16 field_90;
    s16 field_92;
    u8 pad94[0x1E];
    s16 field_B2;
    u8 padB4[0x44];
    u32 flags;
    u8 padFC[0x2B];
    u8 field_127;
    u8 field_128;
    u8 pad129[0x16];
    u8 field_13F;
    u8 field_140;
    u8 pad141[3];
    void *descriptor;
    u8 pad148[4];
    f32 field_14C;
    f32 field_150;
    f32 field_154;
    f32 field_158;
    u8 pad15C[0x6E];
    u8 field_1CA;
    u8 pad1CB;
    f32 field_1CC;
    u8 field_1D0;
    u8 pad1D1[0xC];
    u8 field_1DD;
    u8 field_1DE;
    u8 field_1DF;
    u8 field_1E0;
    u8 field_1E1;
    u8 field_1E2;
    u8 pad1E3;
    u8 field_1E4;
    u8 field_1E5;
    u8 field_1E6;
    u8 pad1E7[0x15];
    u8 field_1FC;
    u8 pad1FD[0x12];
    u8 field_20F;
    u8 field_210;
    u8 field_211;
    u8 field_212;
    u8 pad213[0xE];
    s8 field_221;
    u8 pad222[2];
    s16 field_224;
    u8 pad226[0xC];
    u8 field_232;
    u8 pad233[9];
    u8 field_23C;
    u8 field_23D;
    u8 field_23E;
    u8 pad23F[7];
    u8 field_246;
    u8 field_247;
    u8 field_248;
    u8 pad249[0x17];
    D5A3Extra *field_260;
    u8 pad264[0x24];
    u8 field_288;
    u8 pad289[0x3B];
    u8 *field_2C4;
    u8 pad2C8;
    u8 field_2C9;
    u8 pad2CA[0x4A];
    s32 field_314;
    u8 pad318[4];
    D5A3SpawnNested *nested;
    u8 pad320[0xC];
} D5A3SpawnActor;

void actorResetSlot(void *);
u8 *actorAllocateSlot(void);
void func_15084488(u8 *spawnRecord, s32 arg1, s32 arg2);
void *func_10003C40(s32, s32, s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_151E5F64(s32);
void func_150839B8(void *actor, s32 modelIndex, void *spawnRecord);
void func_150837D4(s32 arg0, s32 arg1, s32 arg2);
s32 func_150838EC(u8 *arg0, s32 arg1, s32 arg2, f32 arg3);
s32 func_1503DA9C(u8 *, s32, s32, s32);
s32 actorStartActionList(s32, s32, f32, s32);
s32 func_150859AC(s16, s16);
struct GameAEB40CommandState;
void func_15083384(struct GameAEB40CommandState *arg0, s32 arg1);
void func_150832AC(u8 *arg0);
s32 func_15084CB0(s32 arg0);
s32 func_1514D15C(struct127 *);
s32 func_150849A0(void *actor);
void func_15084C30(void *arg0);
extern s8 D_8008FE44[];
extern s8 D_800D2130;
extern s16 D_800D2132;
extern u8 D_800C67F0;
extern u8 D_80038080;
extern u8 D_800A7230[];
extern u8 D_800D2040[];

s32 actorSpawnFromDescriptor(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 model;
    D5A3SpawnActor *actor;
    s32 index;

    if (D_800D210C[arg1] & ~0x80) {
        return 0;
    }
    model = ((D5A3Descriptor *)arg0)->model;
    if (arg4 != 0) {
        actor = &((D5A3SpawnActor *)actors)[arg4 - 1];
        actorResetSlot(actor);
    } else if (arg1 != -1 && arg1 < playerActorCount) {
        actor = &((D5A3SpawnActor *)actors)[arg1];
        actorResetSlot(actor);
    } else {
        actor = (D5A3SpawnActor *)actorAllocateSlot();
    }
    index = actor - (D5A3SpawnActor *)actors;
    if (index == 25) {
        return 0;
    }
    if (arg1 != -1) {
        if (((D5A3Descriptor *)arg0)->flags & 0x21) {
            D_800D210C[arg1] = index + 1;
        } else {
            D_800D210C[arg1] = index + 0x81;
        }
        actor->field_13F = arg1;
        if (arg1 < playerActorCount) {
            actor->field_127 = arg1;
        } else {
            actor->field_127 = 0xFF;
        }
    }
    actor->descriptor = arg0;
    func_15084488(arg0, actor->field_13F, arg3);
    if (index < playerActorCount || model == 0x98 || model == 0x28) {
        actor->nested = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->nested, 0x1C0);
        actor->nested->field_1B8 = 5.0f;
    }
    actor->field_3B = ((D5A3Descriptor *)arg0)->field_28;
    actor->field_1D0 = 2;
    actor->field_14C = ((D5A3Descriptor *)arg0)->field_20;
    actor->field_150 = ((D5A3Descriptor *)arg0)->field_24;
    actor->field_154 = ((D5A3Descriptor *)arg0)->field_20;
    actor->field_158 = ((D5A3Descriptor *)arg0)->field_24;
    actor->state = ((D5A3Descriptor *)arg0)->state;
    actor->x = ((D5A3Descriptor *)arg0)->x;
    actor->y = ((D5A3Descriptor *)arg0)->y;
    actor->z = ((D5A3Descriptor *)arg0)->z;
    actor->field_212 = 0xFF;
    actor->field_20F = 0xFF;
    actor->field_210 = 0xFF;
    actor->field_211 = 0xFF;
    actor->field_128 = 0xFF;
    actor->oldX = actor->x;
    actor->oldY = actor->y;
    actor->field_1CC = actor->y;
    actor->oldZ = actor->z;
    if ((((D5A3Descriptor *)arg0)->flags & 6) || (((D5A3Descriptor *)arg0)->flags & 4) || (((D5A3Descriptor *)arg0)->flags & 2)) {
        func_1506160C((u8 *)actor, 4, 0, 0, 0);
    }
    actor->field_232 = ((D5A3Descriptor *)arg0)->field_D;
    if (arg1 < playerActorCount && D_8008FE44[arg1] == -2) {
        actor->nested->field_84 = 1;
        actor->field_232 = 1;
    }
    {
        s32 count;
        s32 i;
        s32 found;
        s32 kind;
        D5A3Extra *extra;
        s32 n;
        s32 mode;

        if (actor->field_127 != 0xFF) {
            actor->field_128 = func_151E5F64(actor->field_127);
            actor->nested->field_19A = D_800D2130;
            actor->nested->field_1AF = 0x40;
            actor->nested->field_1B0 = -1;
        }
        actor->field_1CA = ((D5A3Descriptor *)arg0)->field_E & 0xF;
        actor->field_1E5 = ((D5A3Descriptor *)arg0)->field_F;
        actor->field_1E6 = actor->field_1E5;
        actor->field_221 = 1;
        actor->field_23C = ((D5A3Descriptor *)arg0)->field_1C;
        actor->field_23D = ((D5A3Descriptor *)arg0)->field_1D;
        actor->field_76 = ((D5A3Descriptor *)arg0)->angle << 8;
        actor->field_7A = actor->field_76;
        actor->field_78 = actor->field_76;
        actor->yaw = (actor->field_76 + 0x4000) * 0.0054931640625f;
        actor->field_140 = arg2;
        actor->field_24 = 6.0f;
        actor->flags = ((D5A3Descriptor *)arg0)->flags_18;
        if (actor->flags & 0x200000) {
            actor->field_224 = actor->y;
        }
        if (actor->flags & 0x10000000) {
            actor->field_38 = actor->y - 500.0f;
        }
        if (actor->flags & 0x800000) {
            D_800C67F0 = 1;
        }
        actor->field_1E4 = ((D5A3Descriptor *)arg0)->field_11;
        actor->field_66 = ((D5A3Descriptor *)arg0)->field_10;
        actor->field_1DD = 0x78;
        actor->field_1DE = 0x78;
        actor->field_1DF = 0x78;
        actor->field_1E0 = 0xFF;
        actor->field_1E1 = 0xFF;
        actor->field_1E2 = 0xFF;
        actor->field_23E = 4;
        actor->field_246 = 1;
        actor->field_247 = 0x64;
        actor->field_248 = 0x64;
        actor->field_1FC |= 2;
        func_150839B8(actor, model, arg0);
        kind = ((D5A3Descriptor *)arg0)->field_13;
        n = kind & 0x7F;
        kind &= 0x80;
        actor->field_92 = (kind << 8) | n;
        actor->field_90 = ((D5A3Descriptor *)arg0)->field_14;
        func_150837D4(index, model, 1);
        if (model != 0xFF) {
            func_150838EC((u8 *)actor, 0, 0, 1.0f);
        } else {
            actor->field_5 = 3;
        }
        if (actor->flags & 0x4000) {
            func_1503DA9C((u8 *)actor, actor->model, 0, 0);
        }
        if (((D5A3Descriptor *)arg0)->actionList) {
            actorStartActionList((s32)actor, ((D5A3Descriptor *)arg0)->actionList, 1.0f, 0);
        }
        if (actor->field_127 != 0xFF) {
            actor->field_1CA = func_150859AC(actor->field_127, 4);
            actor->field_B2 = D_800D2132;
            func_150829D8((GameAEB40State *)actor);
            func_15083384((struct GameAEB40CommandState *)actor, func_150859AC(index, 1));
        }
        mode = actor->field_66 & 0xC;
        if (mode == 8 || mode == 0xC) {
            func_150832AC((u8 *)actor);
        } else {
            actor->field_314 = 0;
        }
        actor->field_288 = func_15084CB0(model);
        if (multiplayerActive != 0) {
            n = func_151E5F64(actor->field_127);
            if (n >= 4) {
                n = 3;
            }
            if (model == 0x3B) {
                actor->field_68 = n + 1;
            } else if (model == 0x77) {
                actor->field_68 = n + 0x10;
            }
        }
        if (D_80038080 == 0 && currentLevel != 0x1D && ((D5A3Descriptor *)arg0)->field_2E == 0xFF) {
            count = actor->field_2C9;
            if (count == 0) {
                count = 1;
            }
            for (i = 0; i < count; i++) {
                D_800D2040[actor->field_2C4[i]] = 0xFF;
            }
        }
        if (currentLevel == 0x1D) {
            actor->field_66 &= ~0x20;
        }
        func_1514D15C((struct127 *)actor);
        kind = func_150849A0(actor);
        found = 0;
        for (i = 0; i < 2; i++) {
            if (kind == D_800A7230[i * 8]) {
                found = 1;
                break;
            }
        }
        if (found) {
            extra = func_10003C40(0xC, 1, 0, 2);
            actor->field_260 = extra;
            if (extra != NULL) {
                extra->field_8 = 0;
                extra->field_9 = 0xFF;
                extra->field_0 = 0.0f;
                extra->field_4 = 1.0f;
            }
        }
        func_15084C30(actor);
    }
    return index + 1;
}
void *func_1515D480(s32);                              /* extern */

void func_150832AC(u8 *arg0) {
    void *obj;
    s32 i;
    u8 temp;
    s32 mode;

    obj = *(void **)(arg0 + 0x144);
    if (obj != NULL) {
        temp = *(u8 *)((u8 *)obj + 0x2F);
        if (temp == 0) {
            mode = (*(u8 *)(arg0 + 0x127) == 0) ? 5 : 3;
        } else {
            mode = temp;
        }
        for (i = 0; i <= maxPlayerIndex; i++) {
            ((void **)(arg0 + 0x304))[i] = func_1515D480(mode);
        }
        if (((s32 *)(arg0 + 0x300))[i] != 0) {
            *(u8 *)(arg0 + 0x301) = mode;
        }
        *(void **)(arg0 + 0x314) = func_1515D440();
    }
}
typedef struct GameAEB40CommandState {
    u8 pad00[0x94];
    u32 flags;
    u8 pad98[0x284];
    u8 *nested;
} GameAEB40CommandState;

void func_15083384(GameAEB40CommandState *arg0, s32 arg1) {
    s32 command = -1;

    switch (arg1) {
    case 37:
    case 38:
        if (arg0->nested != 0) {
            arg0->nested[0x1B2] = 1;
        }
        break;
    case 9:
        arg0->flags |= 2;
        break;
    case 13:
        command = 0x76;
        break;
    case 14:
        command = 0x78;
        break;
    case 15:
        command = 0x77;
        arg0->flags |= 2;
        break;
    case 29:
    case 30:
    case 31:
    case 32: {
        s32 group = arg1 - 29;

        arg0->flags = 0x1E;
        if (group < 2) {
            arg0->flags &= ~0x14;
        } else {
            arg0->flags &= ~8;
        }
        if (group >> 1) {
            arg0->flags &= ~2;
        }
    }
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28: {
        s32 group = (arg1 - 17) >> 2;

        arg0->flags = 0x3E;
        switch (group) {
        case 0: arg0->flags &= ~4; break;
        case 1: arg0->flags &= ~8; break;
        case 2: arg0->flags &= ~0x10; break;
        }
        switch (arg1 - (group << 2) - 17) {
        case 1: arg0->flags &= ~2; break;
        case 2: arg0->flags &= ~0x20; break;
        case 3: arg0->flags &= ~0x22; break;
        }
    }
        break;
    }
    if (command != -1) {
        actorStartActionList((s32)arg0, command, 0.0f, 0);
    }
}
typedef struct {
    u8 *entries;
    u8 count;
    u8 pad5[3];
} GameAEB40EntryList;

extern GameAEB40EntryList actionLists[];
s32 func_15083AC8(s32, s32, s32, s32, s32, s32, s32, s32, f32);
s32 func_15030AF4(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);

s32 actorStartActionList(s32 arg0, s32 arg1, f32 arg2, s32 arg3) {
    u8 *entry;
    s32 index;
    s32 result;
    u8 *entries;

    arg1 -= 1;
    result = 0;
    entries = actionLists[arg1].entries;
    for (index = 0; index < actionLists[arg1].count; index++) {
        entry = entries + index * 0x10;
        if (entry[3] == 0) {
            result = func_15083AC8(arg0, entry[1], entry[0], 0,
                                    entry[2], entry[4], entry[5], entry[6], arg2);
        } else {
            s32 special;

            if (entry[3] == 2) {
                special = entry[6];
            } else {
                special = -1;
            }
            result = func_15030AF4(arg0, entry[0], entry[1], entry[7],
                                   entry[4], entry[5], arg3, arg1 + 1,
                                   entry[2], entry + 8, special,
                                   entry[0xE], entry[0xF]);
        }
    }
    return result;
}

void func_150302F0(void *, s32);
struct127 *findActorById(s32);
void actorDestroy(u8 *, s32);

void actorStopActionList(void *arg0, s32 arg1) {
    s32 i;
    u8 *entry;
    u8 *entries;
    GameAEB40EntryList *list;
    struct127 *actor;

    func_150302F0(arg0, arg1);
    arg1 -= 1;
    list = &actionLists[arg1];
    entries = list->entries;
    for (i = 0; i < list->count; i++) {
        entry = entries + i * 0x10;
        if (entry[3] == 0) {
            actor = findActorById(entry[0]);
            if (actor != NULL && actor->linkedActorSlot == ((struct127 *)arg0 - (struct127 *)actors) + 1) {
                actorDestroy((u8 *)actor, 0);
            }
        }
    }
}
extern u8 *modelInfoTable[];
extern u16 D_800C5A90[];
s32 func_1502B020(s32, s32, s32, s32);
s32 func_15084D00(void *);

/* Semantic role: actor_assign_model.
 * Writes the mutable model byte at +4, handles model 0xFF, applies related
 * defaults, and updates the animation-model byte. A nonzero bank-0F route count
 * gates caching the resolved bank-02 ROM/archive address at +0x58; zero leaves
 * that cache unchanged.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_150837D4(s32 arg0, s32 arg1, s32 arg2) {
    u8 *state;

    state = (u8 *)&actors + (arg0 * 0x32C);
    state[4] = arg1;
    if (arg1 == 0xFF) {
        *(s16 *)(state + 0xE4) = 0;
        *(s16 *)(state + 0xE6) = 0;
        *(s16 *)(state + 0xE8) = 0;
        *(s16 *)(state + 0xD2) = 0x46;
        *(s16 *)(state + 0xD4) = 0x46;
        *(s16 *)(state + 0xD6) = 0;
        *(s16 *)(state + 0x160) = 0;
        *(f32 *)(state + 0xC8) = 0.0f;
    } else {
        u8 *p;

        *(f32 *)(state + 0xC8) = (f32)*(s16 *)(modelInfoTable[arg1] + 6);
        actorSetScale(state, *(f32 *)(state + 0x14C), *(f32 *)(state + 0x150));
        p = modelInfoTable[arg1];
        state[5] = p[0x12];
    }
    state[6] = func_15084D00(state);
    if (D_800C5A90[state[6]] != 0) {
        *(s32 *)(state + 0x58) = func_1502B020(0, 2, 2, state[6]);
    }
}
void func_100226F0(void *, s32);
void actorStartAnimation(u8 *, u16, f32, f32, f32, f32, s32);
extern u16 D_800C5A90[];
extern void *modelDataTable[];

s32 func_150838EC(u8 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u8 index;

    index = arg0[4];
    if (modelDataTable[index] == 0) {
        return 0;
    }
    if (D_800C5A90[index] == 0) {
        return 0;
    }
    *(void **)(arg0 + 0x2D0) = func_10003C40(0x3E0, 1, 2, 0);
    if (*(void **)(arg0 + 0x2D0) == 0) {
        return 1;
    }
    func_100226F0(*(void **)(arg0 + 0x2D0), 0x40);
    actorStartAnimation(arg0, arg1, arg3, 0.0f, 0.0f, 0.0f, arg2);
    return 0;
}
extern u8 *D_80086CAC[];

/* Semantic role: actor_apply_character_defaults (shared, not character-specific).
 * See docs/evidence/assets/naming/character_semantic_naming.md; keep the linked symbol stable.
 */
void func_150839B8(void *actor, s32 modelIndex, void *spawnRecord) {
    u16 spawnOverride;
    s32 value;
    u8 *defaults;

    value = modelIndex;
    if (value != 0xFF) {
        defaults = modelInfoTable[value];
        if (spawnRecord != 0) {
            spawnOverride = *(u16 *)((u8 *)spawnRecord + 0x2C);
            value = spawnOverride;
            if (spawnOverride == 0) {
                *(u16 *)((u8 *)actor + 0x10) = *(u16 *)(defaults + 0x2A);
            } else if (value == 1) {
                *(u16 *)((u8 *)actor + 0x10) = 0;
            } else {
                *(u16 *)((u8 *)actor + 0x10) = spawnOverride;
            }
            if (currentLevel == 0x1D) {
                *(u16 *)((u8 *)actor + 0x10) = 0x3E8;
            }
        } else {
            *(u16 *)((u8 *)actor + 0x10) = 0;
        }
        *(u8 *)((u8 *)actor + 0x13B) = defaults[0x39];
        *(s8 *)((u8 *)actor + 0x2CB) = *(s8 *)(defaults + 0x33);
        *(s32 *)((u8 *)actor + 0x2CC) = *(s32 *)(defaults + 0x34);
        *(u8 *)((u8 *)actor + 5) = defaults[0x12];
        *(u8 *)((u8 *)actor + 0x68) = defaults[0x3B];
        *(u8 *)((u8 *)actor + 0x69) = defaults[0x3C];
        *(s16 *)((u8 *)actor + 0x160) = *(s16 *)(defaults + 2);
        if (defaults[4] != 0) {
            *(u8 **)((u8 *)actor + 0x2C4) = D_80086CAC[defaults[5]];
            *(u8 *)((u8 *)actor + 0x2C8) = defaults[4];
        }
        *(u8 *)((u8 *)actor + 0x2C9) =
            defaults[0x38] + *(u8 *)((u8 *)actor + 0x2C8);
        if (defaults[0x29] != 0) {
            func_15036C70(actor);
        }
    }
}
s32 func_1503D660(s32, s32);
s32 func_1503D774(s32, s32);
void func_150615DC(void *);
void func_150837D4(s32, s32, s32);
extern u8 D_800C35EA;
extern u8 D_800C3638;

s32 func_15083AC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
    s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8) {
    u8 *parent;
    u8 *actor;
    s32 mode;
    s32 i;
    s32 restore;

    parent = (u8 *)arg0;
    func_1503D774(arg2, 0);
    func_1503D660(arg2, 0);
    actor = actorAllocateSlot();
    actor[0x3B] = 0xFF - (actor - (u8 *)&actors) / 0x32C;
    actor[0xAB] = arg3;
    *(s32 *)actor = arg4;
    func_150615DC(actor);
    actor[0x232] = 1;
    actor[0x1CA] = 1;
    actor[0x125] = 0xFF;
    actor[0x65] = (parent - (u8 *)&actors) / 0x32C + 1;
    *(s32 *)(actor + 0x5C) = arg1;
    actor[0x123] = 1;
    actor[4] = arg2;
    actor[0x66] = parent[0x66];
    actor[0x66] &= ~0x10;
    actor[0x66] = actor[0x66]; // ORIG: target stores the cleared flag byte to +0x66 a second time (sb t0,0x66(s2) at 0x15083BA4 after the one at 0x15083BA0)
    actor[0x1DD] = parent[0x1DD];
    actor[0x1DE] = parent[0x1DE];
    actor[0x1DF] = parent[0x1DE];
    actor[0x1E0] = parent[0x1E0];
    actor[0x1E1] = parent[0x1E1];
    actor[0x1E2] = parent[0x1E2];
    if (arg6 == 0) {
        *(f32 *)(actor + 0x14C) = 1.0f;
        *(f32 *)(actor + 0x150) = 1.0f;
        *(f32 *)(actor + 0x154) = 1.0f;
        *(f32 *)(actor + 0x158) = 1.0f;
    } else {
        *(f32 *)(actor + 0x14C) = *(f32 *)(parent + 0x14C);
        *(f32 *)(actor + 0x150) = *(f32 *)(parent + 0x150);
        *(f32 *)(actor + 0x154) = *(f32 *)(parent + 0x154);
        *(f32 *)(actor + 0x158) = *(f32 *)(parent + 0x158);
    }
    actor[0x101] = arg6;
    actor[0xAC] = arg5;
    func_1503D774(arg2, 0);
    if (arg5 & 1) {
        *(u32 *)(actor + 0xF8) |= 0x4000;
        *(f32 *)(actor + 0x270) = *(f32 *)(actor + 0x14C) * (f32)(u32)*(u16 *)(modelInfoTable[arg2] + 0xE);
    }
    mode = 0;
    if (arg5 & 2) {
        mode = 1;
    }
    for (i = 0; i <= maxPlayerIndex; i++) {
        ((void **)(actor + 0x304))[i] = func_1515D480(1);
    }
    if (((void **)(actor + 0x304))[i - 1] != NULL) {
        actor[0x301] = 1;
    }
    *(void **)(actor + 0x314) = func_1515D440();
    if (D_800C35EA == 1) {
        restore = 1;
    } else {
        restore = 0;
    }
    if (restore) {
        D_800C3638 = 0;
    }
    func_150839B8(actor, arg2, 0);
    func_150837D4((actor - (u8 *)&actors) / 0x32C, arg2, 1);
    func_150838EC(actor, arg7, mode, arg8);
    if (restore) {
        D_800C3638 = 1;
    }
    return (s32)actor;
}
extern u8 D_800D2100;

s32 func_15083DA0(void) {
    s32 var_v0;
    s32 var_v1;
    s32 temp_v1;

    var_v1 = 1;
    var_v0 = 0;
    if ((s32) D_800D2100 > 0) {
        do {
            if (var_v1 == *(u8 *)((s32)actorDescriptors + (var_v0 * 0x30) + 0x28)) {
                var_v1 += 1;
                var_v0 = 0;
            }
            var_v0 += 1;
        } while (var_v0 < (s32) D_800D2100);
    }
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    return var_v1;
}
typedef struct GameAEB40Slot {
    u8 pad0[0x28];
    u8 id;
    u8 pad29[7];
} GameAEB40Slot;

s32 findDescriptorIndexById(u8 arg0) {
    s32 i;

    if (arg0 == 0) {
        return -1;
    }
    for (i = 0; i < D_800D2100; i++) {
        if (((GameAEB40Slot *)actorDescriptors)[i].id == arg0) {
            return (i + (GameAEB40Slot *)actorDescriptors) - (GameAEB40Slot *)actorDescriptors;
        }
    }
    return -1;
}
extern u8 D_800CC30B;
extern s32 D_800CC5FC;

void *findActorByUniqueId(u8 arg0) {
    struct127 *actor;
    s32 i;

    if (arg0 == 0) {
        return NULL;
    }
    actor = (struct127 *)actors;
    for (i = 0; i < 0x1A; i++, actor++) {
        if (actor->interaction_state != 0 && actor->unique_id == arg0) {
            return actor;
        }
    }
    return NULL;
}
/* Call context: findActorByUniqueId: unique active project prototype */
void *findActorByUniqueId(u8 arg0);

s32 findActorIndexByUniqueId(u8 arg0) {
    struct127 *actor;

    actor = findActorByUniqueId(arg0);
    if (actor != NULL) {
        return actor - (struct127 *)actors;
    }
    return -1;
}
struct127 *findActorBySpawnIndex(s32);

s32 func_15084000(s32 arg0) {
    struct127 *actor;

    actor = findActorBySpawnIndex(arg0);
    if (actor != NULL) {
        return actor - (struct127 *)actors;
    }
    return -1;
}
void func_10004074(s32);
void func_10023A10(void *, void *, s32);
extern u16 D_800C57A0[];
extern void *modelStreamBase[];
extern u8 D_800D1F80[];

typedef struct D5AModelActor {
    u8 pad0[0x65];
    u8 parent;
    u8 pad66[0xDE];
    u8 *config;
    u8 pad148[0x144];
    s32 buffers[7][2];
    u8 *models;
    u8 pad2C8[0x64];
} D5AModelActor;

s32 func_15084044(D5AModelActor *actor, s32 arg1) {
    u8 *config;
    s32 mode;
    s32 model;
    void **shared;
    s32 i;
    s32 failed;
    s32 size;

    if (actor->parent != 0) {
        config = ((D5AModelActor *)&actors)[actor->parent - 1].config;
    } else {
        config = actor->config;
    }
    model = actor->models[arg1];
    if (config != NULL) {
        mode = config[0x10] & 3;
    } else {
        mode = 0;
    }
    if (model == 0) {
        mode = 2;
    }
    shared = &modelStreamBase[model];
    if (actor->buffers[arg1][0] != 0 && actor->buffers[arg1][1] != 0) {
        return 0;
    }
    if (*shared == NULL) {
        return 0;
    }
    failed = 0;
    if (mode == 0) {
        actor->buffers[arg1][0] = actor->buffers[arg1][1] = (s32)*shared;
        D_800D1F80[model] += 2;
    } else if (mode == 1) {
        if (actor->buffers[arg1][0] == 0 || actor->buffers[arg1][0] == (s32)*shared) {
            if (D_800D1F80[model] != 0) {
                size = D_800C57A0[model] << 4;
                actor->buffers[arg1][0] = (s32)func_10003C40(size, 1, 2, 2);
                if (actor->buffers[arg1][0] == 0) {
                    failed = 1;
                } else if (actor->buffers[arg1][0] != 0) {
                    func_10023A10(*shared, (void *)actor->buffers[arg1][0], size);
                } else {
                    actor->buffers[arg1][0] = (s32)*shared;
                }
            } else {
                actor->buffers[arg1][0] = actor->buffers[arg1][1] = (s32)*shared;
                D_800D1F80[model] += 2;
            }
        }
        actor->buffers[arg1][1] = actor->buffers[arg1][0];
    } else if (mode == 2) {
        for (i = 0; i < 2; i++) {
            if (actor->buffers[arg1][i] == 0 || actor->buffers[arg1][i] == (s32)*shared ||
                (i == 1 && actor->buffers[arg1][0] == actor->buffers[arg1][1])) {
                if (D_800D1F80[model] != 0) {
                    size = D_800C57A0[model] << 4;
                    actor->buffers[arg1][i] = (s32)func_10003C40(size, 1, 2, 2);
                    if (actor->buffers[arg1][i] == 0) {
                        failed = 1;
                        if (i == 1) {
                            if (actor->buffers[arg1][0] != (s32)*shared) {
                                func_10004074(actor->buffers[arg1][0]);
                            } else {
                                D_800D1F80[model] -= 1;
                            }
                            actor->buffers[arg1][0] = 0;
                        }
                        break;
                    }
                    if (actor->buffers[arg1][i] != 0) {
                        func_10023A10(*shared, (void *)actor->buffers[arg1][i], size);
                    } else {
                        actor->buffers[arg1][i] = (s32)*shared;
                    }
                } else {
                    actor->buffers[arg1][i] = (s32)*shared;
                    D_800D1F80[model] += 1;
                }
            }
        }
    }
    return failed;
}
void func_150843AC(GameAEB40State *, s32);

void func_1508434C(GameAEB40State *arg0) {
    s32 index;
    s32 count;

    count = arg0->field_2C9;
    if (count == 0) {
        count = 1;
    }
    index = 0;
    if (count > 0) {
        do {
            func_150843AC(arg0, index);
            index += 1;
        } while (index != count);
    }
}
void func_100043B4(s32, s32);
extern u8 D_800D1F80[];

void func_150843AC(GameAEB40State *arg0, s32 arg1) {
    s32 i;
    s32 resource;
    u8 resource_index;

    if ((((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][0] != 0) ||
        (((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][1] != 0)) {
        resource_index = arg0->field_2C4[arg1];
        for (i = 0; i < 2; i++) {
            resource = ((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][i];
            if (resource == 0) {
                continue;
            }
            if (resource != (s32)modelStreamBase[resource_index]) {
                func_100043B4(resource, 3);
            } else {
                D_800D1F80[resource_index] -= 1;
            }
            ((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][i] = 0;
        }
    }
}
s32 func_1503D660(s32, s32);
s32 func_1503D774(s32, s32);
extern u8 *D_80086CAC[];

/* Semantic role: actor_load_representation_resources.
 * Load bank-11 defaults and bank-0F routes for the spawn model's representation
 * list. arg1 is unused here; arg2 is forwarded without assigning it a role.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void func_15084488(u8 *spawnRecord, s32 arg1, s32 arg2) {
    s32 modelCount;
    s32 modelOffset;
    u8 *defaults;
    u8 *modelEntry;
    u8 *modelIndices;
    u8 modelIndex;

    modelIndex = spawnRecord[4];
    if (modelIndex != 0xFF) {
        func_1503D774(modelIndex, arg2);
        defaults = modelInfoTable[modelIndex];
        modelIndices = spawnRecord + 4;
        modelCount = defaults[4];
        if (modelCount == 0) {
            modelCount = 1;
        } else {
            modelIndices = D_80086CAC[defaults[5]];
        }
        modelOffset = 0;
        modelEntry = modelIndices;
        modelCount += defaults[0x38];
        if (modelCount > 0) {
            do {
                func_1503D774(*modelEntry, arg2);
                func_1503D660(*modelEntry, arg2);
                modelOffset++;
                modelEntry++;
            } while (modelOffset != modelCount);
        }
    }
}
extern u32 D_800C5C08[];
extern s32 D_800C6070[];
extern s32 D_800C6360[];

void func_15084558(GameAEB40State *arg0) {
    void *route;
    u8 *resource;
    s32 self;
    u8 *list;
    s32 count;
    s32 model;
    s32 i;
    s32 j;
    s32 k;
    u8 n;
    s32 freeShared;
    s32 freeRoute;
    s32 freeDefaults;
    GameAEB40State *other;
    u8 *entries;
    u32 *slot;

    model = arg0->id;
    if (model != 0xFF && modelStreamBase[model] != NULL) {
        count = arg0->field_2C9;
        list = arg0->field_2C4;
        func_1508434C(arg0);
        for (i = 0; i < count; i++) {
            self = arg0 - (GameAEB40State *)actors;
            freeShared = 1;
            freeRoute = 1;
            freeDefaults = 1;
            for (j = 0; j < i; j++) { // ORIG: body-less j < i scan the target keeps as an empty unrolled IV loop (0x84610-0x84648)
                if (list[j] == list[i]) {} // FAKE: dead compare keeps the list+j pointer IV (v0) and list+i address (s0) of the empty scan alive
            }
            for (j = 0; j < 25; j++) {
                if (j != self) {
                    other = &((GameAEB40State *)actors)[j];
                    if (other->interaction_state != 0 && other->id != 0xFF && other->unk5 != 2) {
                        n = other->field_2C9;
                        entries = other->field_2C4;
                        for (k = 0; k < n; k++) {
                            if (entries[k] == list[i]) {
                                freeShared = 0;
                            }
                            if (modelDataTable[entries[k]] == modelDataTable[list[i]] && modelDataTable[entries[k]] != NULL) {
                                freeRoute = 0;
                            }
                            if (modelInfoTable[entries[k]] == modelInfoTable[list[i]] && modelInfoTable[entries[k]] != NULL) {
                                freeDefaults = 0;
                            }
                        }
                    }
                }
            }
            if (freeRoute) {
                if (modelDataTable[list[i]] != NULL) {
                    route = modelDataTable[list[i]];
                    func_100043B4((s32)((u8 *)route - 0x10), 3);
                    for (k = 0; k < 187; k++) {
                        if (route == modelDataTable[k]) {
                            modelDataTable[k] = NULL;
                        }
                    }
                }
            }
            if (freeDefaults) {
                resource = modelInfoTable[list[i]];
                if (resource != NULL) {
                    resource -= 0x10;
                    func_100043B4((s32)resource, 3);
                    modelInfoTable[list[i]] = NULL;
                }
            }
            if (freeShared) {
                if (modelStreamBase[list[i]] != NULL) {
                    slot = &D_800C5C08[model];
                    if (*slot != 0) {
                        func_10004074(*slot);
                        *slot = 0;
                        func_10004074(D_800C6070[model]);
                        D_800C6070[model] = 0;
                    }
                    if (D_800C6360[model] != 0) {
                        func_10004074(D_800C6360[model]);
                        D_800C6360[model] = 0;
                    }
                }
            }
        }
    }
}
/* Semantic role: actor_get_override_or_base_representation_model.
 * Override selector zero uses the first model, not the applied ordinal at +1C8.
 * Nonzero selectors are one-based; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
s32 func_150849A0(void *actor) {
    u8 representationOverrideSelector;

    representationOverrideSelector = *(u8 *)((u8 *)actor + 0x1C9);
    if (representationOverrideSelector != 0) {
        return *(*(u8 **)((u8 *)actor + 0x2C4) + representationOverrideSelector - 1);
    }
    return **(u8 **)((u8 *)actor + 0x2C4);
}
/* Semantic role: actor_get_override_or_last_automatic_model.
 * A nonzero override selects its one-based entry; otherwise use the last
 * automatic entry, or entry zero when the automatic count is zero.
 * Optionally output that ordinal; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
u8 func_150849CC(u8 *arg0, s32 *arg1) {
    s32 index;

    if (arg0[0x1C9]) {
        index = arg0[0x1C9] - 1;
    } else if (arg0[0x2C8]) {
        index = arg0[0x2C8] - 1;
    } else {
        index = 0;
    }
    if (arg1) {
        *arg1 = index;
    }
    return *(*(u8 **)(arg0 + 0x2C4) + index);
}
void func_10004074(s32);
void func_1510D720(s32);
extern u8 *D_800C5338[];
extern u16 D_800C5628[];

void func_15084A18(void) {
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    u8 *entry;
    GameAEB40State *actor;

    for (i = 0; i < 0xBB; i++) {
        if (D_800D2040[i] == 0xFF || D_800D2040[i] == 0) {
            continue;
        }
        if (D_800D2040[i] == 1 && modelStreamBase[i] != NULL && D_800C5C08[i] == 0) {
            for (n = 0; n < 0x19; n++) {
                actor = &((GameAEB40State *)actors)[n];
                if (actor->interaction_state != 0) {
                    for (j = 0; j < actor->field_2C9; j++) {
                        for (k = 0; k < 2; k++) {
                            if (actor->buffers[j][k] == modelStreamBase[i]) {
                                actor->buffers[j][k] = NULL;
                            }
                        }
                        if (i == actor->field_2C4[j]) {
                            func_150843AC(actor, j);
                        }
                    }
                }
            }
            entry = D_800C5338[i];
            for (k = 0; k < D_800C5628[i]; k++) {
                if (*(u32 *)(entry + k * 0xC) >= 0x10000000U) {
                    func_1510D720(*(s32 *)(entry + k * 0xC + 4));
                }
            }
            func_10004074((s32)((u8 *)modelStreamBase[i] - 0x38));
            D_800D1F80[i] = 0;
            modelStreamBase[i] = NULL;
        }
        D_800D2040[i]--;
    }
}

void func_15084C30(void *arg0) {
    struct {
        u32 pad;
        void *ptr;
    } local;
    f32 value;

    if (*(u8 *)((u8 *)arg0 + 4) == 0x94) {
        local.ptr = *(void **)((u8 *)arg0 + 0x2D0);
        value = (f32)(randomU32() % (u32)(s32)*(f32 *)((u8 *)local.ptr + 0x18));
        *(f32 *)((u8 *)local.ptr + 8) = value;
    }
}
extern u8 D_800BE590;
extern u16 D_800BE598;

s32 func_15084CB0(s32 arg0) {
    s32 i;
    s32 result;

    result = 0;
    for (i = 0; i < D_800BE590; i++) {
        if (arg0 == (&D_800BE598)[i]) {
            result = i;
            break;
        }
    }
    return result;
}

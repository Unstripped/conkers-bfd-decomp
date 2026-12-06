#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CDE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - scenePointsUpdate
 * - scenePointActorUpdate
 * - func_150A1DA0
 * - func_150A24C0
 * - scenePointApplyMode
 * - scenePointIsBehindPlane
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s32 active;
    u8 model;
    u8 kind;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field2C;
    f32 field30;
    f32 field34;
    u8 pad38[0x148];
    f32 field180;
    u8 pad184[0x1A8];
} GameCDE80Actor;

s32 func_150A1DA0(GameCDE80Actor *, s32, s32);
/* Type-specific parameter words (flags >> 2 selects the type): most types
 * read them whole; effect zones (func_150A24C0) read their big-endian parts. */
typedef union GameCDE80ZoneValue {
    s32 word;
    struct {
        s16 param0;
        u8 param1;
        u8 id;
    } effect;
} GameCDE80ZoneValue;

typedef union GameCDE80ZonePacked {
    u32 word;
    struct {
        u8 param2;
        u8 lift;
        u8 slot;
        u8 timer;
    } effect;
} GameCDE80ZonePacked;

typedef struct {
    s16 x, y, z, radius;
    s16 field8;
    u8 padA[2];
    f32 field0C;
    f32 strength;
    u8 disabled, flags, pad16, mode;
    GameCDE80ZoneValue value;
    GameCDE80ZonePacked packed;
    u32 state;
    f32 field24, field28, field2C, field30;
} GameCDE80Zone;
extern u32 scenePointCount;
extern s32 scenePointTable;
extern s32 cameras;
extern s32 maxPlayerIndex;
extern GameCDE80Actor actors[];
extern u8 cutsceneState;
extern u8 effectGroupInUse[];
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000FC18(s32, s16, s16, s16, s32);
void func_150A23E4(void *);

void scenePointsUpdate(s32 unused) {
    u32 index;
    GameCDE80Zone *zone;
    u32 remaining;
    s32 player;
    s32 cameraOffset;

    for (index = 0; index < scenePointCount; index++) {
        zone = &((GameCDE80Zone *)scenePointTable)[index];
        switch (zone->flags >> 2) {
        case 2:
            if (zone->state == 1) {
                zone->state ^= 3;
            } else if (zone->state == 2) {
                func_1000FC18((zone->packed.word >> 16) & 0xFFFF, zone->x, zone->y, zone->z, zone->value.word);
                ((GameCDE80Zone *)scenePointTable)[index].state = 0;
            }
            if (cutsceneState == 1 && func_150A1DA0(actors, index * 0x34 + scenePointTable, 0) == 0) {
                func_150A23E4((void *)(index * 0x34 + scenePointTable));
            }
            break;
        case 7:
            if ((zone->flags & 3) == 3) {
                zone->state = 0;
            } else {
                if (zone->state == 1) {
                    zone->state = 2;
                } else if (zone->state == 2 && func_1000E46C(zone->mode, 0, zone->value.word, 0) != 0) {
                    zone = &((GameCDE80Zone *)scenePointTable)[index];
                    if (func_1000E46C(zone->mode, 100, zone->packed.word, 0) != 0) {
                        ((GameCDE80Zone *)scenePointTable)[index].state = 0;
                    }
                }
            }
            break;
        case 4:
            if (zone->mode != 9) {
                remaining = zone->packed.word & 0xFF;
                if (remaining != 0) {
                    if (zone->disabled == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    zone->packed.word = (zone->packed.word & ~0xFF) | remaining;
                    if (remaining == 0) {
                        zone = &((GameCDE80Zone *)scenePointTable)[index];
                        remaining = zone->packed.word;
                        effectGroupInUse[(remaining >> 8) & 0xFF] = 0;
                        zone->packed.word &= 0xFFFF0000;
                    }
                }
            }
            zone = &((GameCDE80Zone *)scenePointTable)[index];
            /* fallthrough */
        case 0:
            if (zone->mode == 12 && zone->disabled == 0) {
                for (player = 0, cameraOffset = 0; player <= maxPlayerIndex; player++, cameraOffset += 0x9A0) {
                    u8 *camera = (u8 *)(cameraOffset + cameras);

                    *(f32 *)(camera + 0x93C) = ((GameCDE80Zone *)scenePointTable)[index].x;
                    *(f32 *)(camera + 0x940) = ((GameCDE80Zone *)scenePointTable)[index].y;
                    *(f32 *)(camera + 0x944) = ((GameCDE80Zone *)scenePointTable)[index].z;
                    *(f32 *)(camera + 0x938) = ((GameCDE80Zone *)scenePointTable)[index].radius;
                    *(s8 *)(camera + 0x949) = ((GameCDE80Zone *)scenePointTable)[index].value.word;
                    *(u8 *)(camera + 0x948) = 1;
                }
            }
            break;
        default:
            continue;
        }
    }
}

f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_8009F5A0;
extern f32 D_8009F5A4;

void func_150A0D14(void *arg0) {
    GameCDE80Zone *zone = arg0;
    f32 angle;

    angle = zone->field0C * D_8009F5A0;
    zone->field24 = func_150AD78C(angle);
    zone->field28 = func_150AD780(angle);
    angle = zone->strength * D_8009F5A4;
    zone->field2C = func_150AD78C(angle);
    zone->field30 = func_150AD780(angle);
}
typedef struct { s32 active; u8 model, kind; } GameCDE80ActorHeader;
s32 func_150AD9A0(s32, s32, s32);
void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

void func_150A0D8C(void) {
    u32 zoneIndex;
    s32 offset;
    s32 actorIndex;
    GameCDE80Actor *actor;
    GameCDE80Zone *zone;
    s16 vertical;
    s32 distance;
    f32 edge;

    for (zoneIndex = 0, offset = 0; zoneIndex < scenePointCount; zoneIndex++, offset += 0x34) {
        zone = (GameCDE80Zone *)(scenePointTable + offset);
        if (zone->disabled == 0 && (zone->flags >> 2) == 6) {
            for (actorIndex = 0; actorIndex != 25; actorIndex++) {
                actor = &actors[actorIndex];
                if (actor->active == 0) {
                    continue;
                }
                if ((actor->kind == 0 || actor->kind == 1) && func_150A1DA0(actor, offset + scenePointTable, 1) == 0) {
                    zone = (GameCDE80Zone *)(scenePointTable + offset);
                    vertical = actor->y - zone->y;
                    if (zone->mode == 0) {
                        distance = func_150AD9A0((s16)(actor->x - zone->x), vertical, (s16)(actor->z - zone->z));
                        zone = (GameCDE80Zone *)(scenePointTable + offset);
                        if (distance < zone->radius) {
                            edge = zone->radius * 0.2f;
                            if (edge > 100.0f) {
                                edge = 100.0f;
                            }
                            func_15035808(2, actorIndex, zone->x, zone->y, zone->z, 0.0f, zone->strength, zone->radius - edge, zone->radius, 255.0f);
                        }
                    } else {
                        func_15035808(1, actorIndex, actor->x, actor->field180, actor->z, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                    }
                }
            }
        }
    }
}
s32 func_150A1040(s32 arg0) {
    return arg0 + 0x400;
}
extern f32 D_8009F5AC;

void func_150A104C(u8 *camera, u8 **zones, s32 count) {
    GameCDE80Actor actor;
    GameCDE80Zone *entry;

    actor.x = *(f32 *)(camera + 0x2F8);
    actor.y = *(f32 *)(camera + 0x2FC);
    actor.z = *(f32 *)(camera + 0x300);
    actor.field180 = actor.y;
    actor.field2C = *(f32 *)(camera + 0x304);
    actor.field30 = *(f32 *)(camera + 0x308);
    actor.field34 = *(f32 *)(camera + 0x30C);
    *(f32 *)(camera + 0x364) = D_8009F5AC;
    *(s32 *)(camera + 0x84) &= ~0x40000;
    for (; count != 0; count--, zones++) {
        entry = (GameCDE80Zone *)*zones;
        if (entry != 0 && func_150A1DA0(&actor, (s32)entry, 0) == 0) {
            entry = (GameCDE80Zone *)*zones;
            if ((entry->flags >> 2) != 1) {
                continue;
            }
            switch (entry->mode) {
            case 2:
                *(f32 *)(camera + 0x364) = (f32)(entry->field8 + entry->y);
                break;
            case 0:
                *(s32 *)(camera + 0x84) |= 0x40000;
                break;
            case 6:
                *(s32 *)(camera + 0x84) &= ~0x40000;
                break;
            }
        }
    }
}

typedef struct D11LBounds {
    u64 mask[3];
    u8 priority;
    u8 pad19;
    s16 minX;
    s16 maxX;
    s16 minY;
    s16 maxY;
    s16 minZ;
    s16 maxZ;
    u8 pad26[2];
} D11LBounds;

typedef struct D11LRider {
    u8 pad0[0x4C];
    u16 field_4C;
    u8 pad4E[0x47];
    u8 field_95;
    u8 field_96;
    u8 field_97;
    u8 pad98[0x82];
    u8 field_11A;
} D11LRider;

typedef struct D11LActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x8];
    f32 field_28;
    u8 pad2C[0x18];
    f32 field_44;
    u8 pad48[0x41];
    u8 field_89;
    u8 field_8A;
    u8 pad8B[0x69];
    s32 field_F4;
    s32 field_F8;
    u8 padFC[0x8];
    u8 field_104;
    u8 pad105[0x1B];
    s16 field_120;
    u8 pad122[0x3];
    u8 field_125;
    u8 pad126[0x1];
    u8 field_127;
    u8 pad128[0xA2];
    u8 field_1CA;
    u8 pad1CB[0x1];
    f32 field_1CC;
    u8 pad1D0[0x148];
    u8 *camera;
    D11LRider *rider;
    u8 pad320[0xC];
} D11LActor;

extern D11LBounds *scenePointBounds;
extern u16 D_800D30D0[];
extern u64 D_800D30B8[];
extern u64 D_800D30A0[];
extern s32 D_800D3274;
extern u8 D_800D3270[];
extern s32 D_800D3278;
extern u64 scenePointActorInsideMasks[16][3];
extern u8 D_800DF0E0;
extern u8 D_800DF0E1;
extern s8 D_80041FD8;
extern s32 currentLevel;
extern u8 menuState;
u64 func_100268A4(u64, u64);
u64 func_10026800(u64, u64);
void dialogueClearRequests(s32);
void func_150829D8(void *);
void cameraQueueCommand(void *, s32, s32);
void func_15055C88(void *);
void func_150A24C0(GameCDE80Zone *zone, s32 cameraIndex);
void scenePointApplyMode(GameCDE80Zone *zone, void *actor, s32 cameraIndex, u64 previous);
void func_1000D96C(s32, s32, s32);
void func_10023720(void);
void func_10023764(void);
void func_100267A0(s32, u32 *);
void dialogueRequest(void *, void *, s32, s32, s32);
void func_151AE06C(void *, void *);
void func_1501D348(s32, s32, s32, s32, s32);

void scenePointActorUpdate(D11LActor *actor) {
    u32 i;
    u32 base;
    u64 *wordp;
    u64 *prevp;
    u32 minPriority;
    s32 cameraIndex;
    s16 x;
    s16 y;
    s32 actorIndex;
    s16 z;
    u8 *camera;
    s32 found;
    u16 *cache;
    u64 mask[3];
    s32 k;
    D11LBounds *bound;
    u64 bits;
    u64 prev;

    minPriority = 1000;
    cameraIndex = actor->field_127;
    camera = actor->camera;
    if (camera == NULL) {
        cameraIndex = 0xFF;
    } else if (D_800D3274 != 0) {
        func_150A104C(camera, *(u8 ***)D_800D3270, D_800D3274);
    }
    x = actor->x;
    y = actor->y;
    z = actor->z;
    if (actor->field_127 != 0xFF) {
        dialogueClearRequests(actor->field_127);
    }
    func_150829D8(actor);
    actor->field_120 = -10000;
    D_800D3278 = 0;
    actorIndex = (GameCDE80Actor *)actor - actors;
    found = 0;
    if (actorIndex < 16) {
        cache = &D_800D30D0[actorIndex];
        if (*cache > 0) {
            bound = &scenePointBounds[*cache - 1];
            if (bound->minX < x && x < bound->maxX && bound->minY < y && y < bound->maxY &&
                bound->minZ < z && z < bound->maxZ) {
                for (i = 0; i < 3; i++) {
                    mask[i] = bound->mask[i];
                }
                found = 1;
            }
        }
        *cache = 0;
    }
    if (!found) {
        for (i = 0; i < 3; i++) {
            mask[i] = D_800D30B8[i];
        }
    }
    wordp = mask;
    bits = mask[0];
    for (i = 0, base = 0; i < scenePointCount; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            wordp++;
            bits = *wordp;
            if (base >= scenePointCount) {
                continue;
            }
        }
        if (bits & 1) {
            bound = &scenePointBounds[i];
            if (bound->minX < x && x < bound->maxX && bound->minY < y && y < bound->maxY &&
                bound->minZ < z && z < bound->maxZ) {
                for (k = 0; k < 3; k++) {
                    mask[k] &= bound->mask[k];
                }
                if (actorIndex < 16 && bound->priority < minPriority) {
                    D_800D30D0[actorIndex] = i + 1;
                    minPriority = bound->priority;
                }
            } else {
                *wordp ^= func_100268A4(1, i - base);
            }
        }
        bits = func_10026800(bits, 1);
    }
    wordp = mask;
    base = 0;
    for (i = 0; i < 3; i++) {
        mask[i] |= D_800D30A0[i];
    }
    if (actorIndex < 16) {
        prevp = scenePointActorInsideMasks[actorIndex];
        prev = *prevp;
        *prevp = 0;
    } else {
        prevp = NULL;
    }
    bits = mask[0];
    for (i = 0; i < scenePointCount; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            if (base >= scenePointCount) {
                continue;
            }
            wordp++;
            bits = *wordp;
            if (prevp != NULL) {
                prevp++;
                prev = *prevp;
                *prevp = 0;
            }
        }
        if (bits & 1) {
            if (func_150A1DA0((GameCDE80Actor *)actor, i * 0x34 + scenePointTable, 0) == 0) {
                GameCDE80Zone *zone = &((GameCDE80Zone *)scenePointTable)[i];

                switch (zone->flags >> 2) {
                case 0:
                    if (camera != NULL && zone->mode != 12) {
                        cameraQueueCommand(camera, 1, i * 0x34 + scenePointTable);
                        *(s16 *)(camera + 0x700) = i;
                    }
                    break;
                case 1:
                    switch (zone->mode) {
                    case 0:
                        actor->field_F8 &= ~4;
                        break;
                    case 1:
                        actor->field_F8 &= ~2;
                        break;
                    case 2:
                        actor->field_120 = zone->field8 + zone->y;
                        break;
                    case 3:
                        actor->field_F8 |= 2;
                        break;
                    case 4:
                        func_15055C88(actor);
                        break;
                    case 5: {
                        D11LRider *rider;
                        u16 angle;
                        s32 flip;
                        f32 height;

                        rider = actor->rider;
                        if (rider->field_95 == 0 && actor->field_104 == 0 && actor->field_1CA != 0 &&
                            actor->field_89 == 0 && (rider->field_11A == 0 || currentLevel == 6) &&
                            actor->field_44 > 8.0f) {
                            flip = 0;
                            height = zone->field8 + zone->y;
                            angle = (u32)(zone->strength * 182.04445f);
                            angle -= rider->field_4C;
                            if (height < actor->y + 250.0f && actor->field_28 == 0.0f) {
                                angle -= 0x8000;
                                flip = 1;
                            }
                            if (angle > 0x2000 && angle < 0x6000) {
                                rider->field_97 = flip;
                                actor->rider->field_96 = 0;
                                actor->field_8A = 0x12;
                                actor->rider->field_95 = i + 1;
                                if ((&((GameCDE80Zone *)scenePointTable)[i])->value.word != 0) {
                                    rider = actor->rider;
                                    rider->field_95 |= 0x80;
                                }
                            }
                        }
                    } break;
                    case 6:
                        actor->field_F8 |= 4;
                        break;
                    case 7:
                        actor->field_F4 |= 0x100000;
                        break;
                    case 8:
                        if (zone->value.word != 0) {
                            D_800DF0E1 |= 1 << actorIndex;
                        } else {
                            D_800DF0E0 |= 1 << actorIndex;
                        }
                        break;
                    case 9:
                        actor->field_F8 |= 0x08000000;
                        break;
                    }
                    break;
                case 2:
                    func_150A23E4((void *)(i * 0x34 + scenePointTable));
                    break;
                case 7:
                    if (zone->state == 0) {
                        if (func_1000E46C(zone->mode, 100, zone->value.word, 0) != 0) {
                            zone = &((GameCDE80Zone *)scenePointTable)[i];
                            if (func_1000E46C(zone->mode, 0, zone->packed.word, 0) != 0) {
                                (&((GameCDE80Zone *)scenePointTable)[i])->state = 1;
                            }
                        }
                    } else {
                        zone->state = 1;
                    }
                    break;
                case 14:
                    if (cameraIndex != 0xFF && !(prev & 1)) {
                        func_1000D96C(zone->mode, zone->value.word, zone->packed.word & 0xFF);
                        zone = &((GameCDE80Zone *)scenePointTable)[i];
                        if (zone->mode) {
                            func_1000E46C(zone->mode, 0, zone->state & 0xFFFF, 0);
                        }
                    }
                    break;
                case 25:
                    if (zone->mode == 0) {
                        D_80041FD8 = zone->value.word;
                    }
                    break;
                case 4:
                    func_150A24C0((GameCDE80Zone *)(i * 0x34 + scenePointTable), cameraIndex);
                    break;
                case 8: {
                    u32 piValue;
                    s32 id;

                    func_10023720();
                    func_100267A0(func_150A1040(0xB0000054), &piValue);
                    func_10023764();
                    id = func_150A1040(piValue);
                    if (id == 0x01090C2B && cutsceneState == 0 && actor->field_1CA != 0) {
                        zone = &((GameCDE80Zone *)scenePointTable)[i];
                        warpStart((struct Game1A0100Actor *)actor, zone->mode, zone->value.word);
                        if (currentLevel != (&((GameCDE80Zone *)scenePointTable)[i])->mode) {
                            actor->field_125 = 0xFF;
                            actor->field_1CC = actor->y;
                        }
                    }
                } break;
                case 11:
                    dialogueRequest(actor, (void *)(i * 0x34 + scenePointTable), 1, zone->mode, zone->value.word);
                    break;
                case 12:
                    scenePointApplyMode((GameCDE80Zone *)(i * 0x34 + scenePointTable), actor, cameraIndex, prev);
                    break;
                case 3:
                    if (zone->mode == 5) {
                        func_151AE06C(actor, (void *)(i * 0x34 + scenePointTable));
                    }
                    break;
                case 13:
                    if (cameraIndex != 0xFF && !(prev & 1) && menuState == 0 && actor->field_1CA != 0 &&
                        cutsceneState == 0) {
                        if (zone->mode == 0) {
                            zone->disabled = 1;
                            zone = &((GameCDE80Zone *)scenePointTable)[i];
                        }
                        func_1501D348(currentLevel, zone->value.word, 0, 0, 0);
                        (&((GameCDE80Zone *)scenePointTable)[i])->packed.word++;
                    }
                    break;
                }
                if (prevp != NULL) {
                    *prevp |= func_100268A4(1, i - base);
                }
            }
        }
        bits = func_10026800(bits, 1);
        prev = func_10026800(prev, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_CDE80/func_150A1DA0.s")

void func_150A23E4(void *arg0) {
    GameCDE80Zone *zone = arg0;

    if (zone->state == 0) {
        s32 flags;
        s32 farFlags;
        u32 packed;
        u8 mode;

        farFlags = 0;
        flags = 8;
        if (!(zone->flags & 3)) {
            farFlags = 0x8000;
        }
        mode = zone->mode;
        if ((mode >> 7) != 0) {
            flags = 0x108;
        }
        packed = zone->packed.word;
        func_1000FA64(packed >> 16, zone->x, zone->y, zone->z, (mode & 0x7F) * 0x147,
                      zone->value.word | farFlags, (u16)packed, 0, 0, 0, flags, 0);
        zone->state = 1;
    } else {
        zone->state = 1;
    }
}
s32 func_15183290(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_150A24C0(GameCDE80Zone *zone, s32 cameraIndex) {
    s32 slot;
    s32 id;
    s32 mode;
    s32 param0;
    s32 param1;
    s32 param2;
    s32 lift;
    s32 state;
    s32 timer;

    if (cameraIndex != 0xFF) {
        if ((zone->packed.word & 0xFF) == 0 || zone->mode == 9) {
            id = zone->value.word & 0xFF;
            mode = zone->mode;
            param0 = zone->value.effect.param0;
            param1 = zone->value.effect.param1;
            param2 = zone->packed.effect.param2;
            lift = zone->packed.effect.lift;
            state = zone->state;
            slot = func_15183290(zone->x, zone->y + (lift << 4), zone->z, id,
                                 mode, zone->radius, cameraIndex, param0, param1, param2, state);
            if (slot != -1 && zone->mode != 9) {
                zone->packed.word = (slot << 8) | 0xF0 | (zone->packed.word & 0xFFFF0000);
            }
        } else {
            timer = zone->packed.word & 0xFF;
            if (timer < 2) {
                timer = 2;
            }
            zone->packed.word = (zone->packed.word & ~0xFF) | timer;
        }
    }
}
typedef struct GameA25D4Color {
    u8 r;
    u8 g;
    u8 b;
} GameA25D4Color;

void func_150E7290();
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void sightBeamNotifyActor(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);
extern GameA25D4Color viewColorOverrideTarget[];
extern s32 frameTicks;

void scenePointApplyMode(GameCDE80Zone *zone, void *actor, s32 cameraIndex, u64 previous) {
    GameA25D4Color *color;

    switch (zone->mode) {
    case 0:
        break;
    case 1:
        if (cameraIndex != 0xFF) {
            func_150E7290(cameraIndex, 0xFF, 0);
        }
        break;
    case 2:
        if (cameraIndex != 0xFF) {
            color = &viewColorOverrideTarget[cameraIndex];
            color->r = zone->value.word;
            color->g = zone->packed.word;
            color->b = zone->state;
        }
        break;
    case 3:
        if (cameraIndex != 0xFF) {
            func_150E68B0(actor, cameraIndex, zone, zone->value.effect.id);
        }
        break;
    case 6: {
        static u8 D_800D3090;

        if (!(previous & 1)) {
            D_800D3090 = 0x1E;
            func_10010344(0x66F, actor, 0x5DC0, 0x190, 0x1F4);
        }
        D_800D3090 += frameTicks;
        if (D_800D3090 >= 0x1F) {
            if (*(u16 *)((u8 *)actor + 0xB2) >= 0x5A1) {
                *(u16 *)((u8 *)actor + 0xB2) = 0x4B0;
            } else if (*(u16 *)((u8 *)actor + 0xB2) < 0xF1) {
                *(u16 *)((u8 *)actor + 0xB2) = 0x5A;
            } else {
                *(u16 *)((u8 *)actor + 0xB2) = *(u16 *)((u8 *)actor + 0xB2) - 0xF0;
            }
            D_800D3090 = 0;
        }
    }
        break;
    case 8:
        sightBeamNotifyActor(actor, (s32)zone);
        break;
    case 9:
        func_1515F270(actor, zone);
        break;
    case 10:
        func_151CE51C(actor, zone);
        break;
    }
}
s32 func_150A1DA0();

void func_150A278C(void *arg0) {
    s32 offset;
    u32 index;
    GameCDE80Zone *zone;

    if (*(u8 *)((u8 *)arg0 + 0x65) == 0) {
        index = 0;
        offset = 0;
        if (scenePointCount != 0) {
            do {
                if (((((GameCDE80Zone *)((u8 *)scenePointTable + offset))->flags >> 2) == 8) &&
                    (func_150A1DA0(arg0, offset + scenePointTable, 0) == 0)) {
                    zone = (GameCDE80Zone *)((u8 *)scenePointTable + offset);
                    warpStart(arg0, zone->mode, zone->value.word);
                }
                index++;
                offset += 0x34;
            } while (index < scenePointCount);
        }
    }
}

void scenePointSetDisabled(u32 zone, s32 disabled) {
    s32 i;

    zone &= 0xFFF;
    if (zone < scenePointCount) {
        ((GameCDE80Zone *)scenePointTable)[zone].disabled = disabled;
    }
    if (disabled == 1) {
        for (i = 0; i < 16; i++) {
            scenePointActorInsideMasks[i][zone >> 6] &= ~func_100268A4(1, zone & 0x3F);
        }
    }
}

void scenePointSetValueAndMode(s32 zone, s32 value, s32 mode) {
    s32 offset;
    u32 index;

    zone &= 0xFFF;
    index = zone;
    if (index < (u32) scenePointCount) {
        if (value != -1) {
            ((GameCDE80Zone *)(scenePointTable + (index * 0x34)))->value.word = value;
        }
        offset = index * 0x34;
        if (mode != -1) {
            ((GameCDE80Zone *)(scenePointTable + offset))->mode = mode;
        }
        ((GameCDE80Zone *)(scenePointTable + offset))->packed.word = 0;
    }
}
u64 func_10026800(u64, u64);
extern u16 activePlayerMask;
extern u8 D_800D30F4[];

s32 scenePointActorOutside(u32 actorIndex, u32 zone) {
    zone &= 0xFFF;
    if (scenePointCount < zone) {
        return 1;
    }
    if (actorIndex < 0x10U && (activePlayerMask & (1 << actorIndex))) {
        if (func_10026800(scenePointActorInsideMasks[actorIndex][zone >> 6], zone & 0x3F) & 1) {
            return 0;
        }
        return 1;
    }
    return func_150A1DA0(&actors[actorIndex], zone * 0x34 + scenePointTable, 1);
}
u64 func_10026800(u64, u64);

typedef struct GameA2AECRow {
    s32 words[6];
} GameA2AECRow;

u32 scenePointFindActorInside(u32 actorIndex, s32 count, s32 *zones) {
    u32 index;
    s32 i;

    if (actorIndex < 0x10U && (activePlayerMask & (1 << actorIndex))) {
        for (i = 0; i < count; i++) {
            index = zones[i] & 0xFFF;
            if (index < scenePointCount) {
                if (func_10026800(scenePointActorInsideMasks[actorIndex][index >> 6], index & 0x3F) & 1) {
                    return index;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            index = zones[i] & 0xFFF;
            if (index < scenePointCount &&
                func_150A1DA0(&actors[actorIndex],
                               index * 0x34 + scenePointTable, 1) == 0) {
                return index;
            }
        }
    }
    return -1U;
}

extern u8 D_800D2138[];

s32 scenePointFindPlayerInside(u32 zone) {
    s32 i;

    zone &= 0xFFF;
    if (scenePointCount < zone) {
        return -1;
    }
    for (i = 0; i != 16; i++) {
        if (*(u16 *)(D_800D2138 + 0x208) & (1 << i)) {
            if (func_10026800(scenePointActorInsideMasks[i][zone >> 6], zone & 0x3F) & 1) {
                return i;
            }
        }
    }
    return -1;
}
typedef struct GameCDE80ActorSnapshot {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    u8 pad38[0x148];
    f32 field_180;
    u8 pad184[0x1AC];
} GameCDE80ActorSnapshot;


s32 scenePointCameraOutside(s32 cameraIndex, s32 zone) {
    u8 *source;
    GameCDE80Actor actor;

    source = (u8 *) (cameras + (cameraIndex * 0x9A0));
    zone &= 0xFFF;
    if ((u32) scenePointCount < (u32)zone) {
        return 1;
    }
    actor.x = *(f32 *) (source + 0x2F8);
    actor.y = *(f32 *) (source + 0x2FC);
    actor.z = *(f32 *) (source + 0x300);
    actor.field180 = actor.y;
    actor.field2C = *(f32 *) (source + 0x304);
    actor.field30 = *(f32 *) (source + 0x308);
    actor.field34 = *(f32 *) (source + 0x30C);
    return func_150A1DA0(&actor, ((u32)zone * 0x34) + scenePointTable, 0);
}

s32 scenePointIsBehindPlane(s32 arg0, f32 x, f32 y, f32 z) {
    GameCDE80Zone *zone = (GameCDE80Zone *)arg0;
    f32 sn, cs;
    f32 nx, nz, ny, nz2;
    f32 tz;

    x -= zone->x;
    y -= zone->y;
    z = y - zone->z;
    sn = zone->field2C;
    cs = zone->field30;
    nx = x * cs - z * sn;
    nz = z * cs + x * sn;
    tz = nz; // FAKE: dead copy (only the dead ny reads it) makes nz a code-free f16 phantom so the sum is coloured f18
    sn = zone->field24;
    cs = zone->field28;
    nz2 = nz * cs - y * sn;
    ny = y * cs + tz * sn;
    if (nz2 <= 0.0f) {
        return 1;
    }
    return 0;
}
s32 scenePointIsBehindPlane(s32, f32, f32, f32);

s32 func_150A2EE4(s32 actorIndex, s32 zone) {
    GameCDE80Actor *actor;

    zone &= 0xFFF;
    if (scenePointCount < (u32)zone) {
        return 1;
    }
    if ((((GameCDE80Zone *)scenePointTable)[zone].flags & 3) == 3) {
        actor = &actors[actorIndex];
        return scenePointIsBehindPlane(zone * 0x34 + scenePointTable, actor->x, actor->y, actor->z);
    }
    return 0;
}

s32 func_150A2FA4(s32 cameraIndex, s32 zone) {
    u8 *camera;

    camera = (u8 *)((cameraIndex * 0x9A0) + cameras);
    zone &= 0xFFF;
    if (scenePointCount < zone) {
        return 1;
    }
    if ((((GameCDE80Zone *)scenePointTable)[zone].flags & 3) == 3) {
        return scenePointIsBehindPlane(zone * 0x34 + scenePointTable, *(f32 *)(camera + 0x2F8), *(f32 *)(camera + 0x2FC), *(f32 *)(camera + 0x300));
    }
    return 0;
}
typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field2C;
    f32 field30;
    f32 field34;
    u8 pad38[0x148];
    f32 field180;
    u8 pad184[0x1A8];
} GameCDE80Actor3058;

s32 scenePointModeContainsPoint(s32 mode, s16 x, s16 y, s16 z) {
    u32 i;
    GameCDE80Actor actor;
    GameCDE80Zone *entry;

    actor.x = (f32)x;
    actor.field2C = (f32)x;
    actor.y = (f32)y;
    actor.field180 = (f32)y;
    actor.field30 = (f32)y;
    actor.z = (f32)z;
    actor.field34 = (f32)z;
    for (i = 0; i < scenePointCount; i++) {
        entry = (GameCDE80Zone *)((u8 *)scenePointTable + i * 0x34);
        if ((entry->disabled == 0) &&
            ((entry->flags >> 2) == 3) &&
            (mode == entry->mode) &&
            (func_150A1DA0(&actor, i * 0x34 + scenePointTable, 0) == 0)) {
            return 1;
        }
    }
    return 0;
}
s32 scenePointFindAtPoint(s32 type, s32 mode, s32 x, s32 y, s32 z) {
    u32 i;
    GameCDE80Actor actor;
    GameCDE80Zone *entry;

    actor.x = (f32)x;
    actor.field2C = (f32)x;
    actor.y = (f32)y;
    actor.field180 = (f32)y;
    actor.field30 = (f32)y;
    actor.z = (f32)z;
    actor.field34 = (f32)z;
    for (i = 0; i < scenePointCount; i++) {
        entry = (GameCDE80Zone *)((u8 *)scenePointTable + i * 0x34);
        if ((entry->disabled == 0) &&
            (type == (entry->flags >> 2)) &&
            (mode == entry->mode) &&
            (func_150A1DA0(&actor, i * 0x34 + scenePointTable, 0) == 0)) {
            return i * 0x34 + scenePointTable;
        }
    }
    return 0;
}

s32 func_150A1DA0(GameCDE80Actor *, s32, s32); /* extern */

s32 scenePointContainsPoint(s32 zone, s32 x, s32 y, s32 z) {
    GameCDE80Actor actor;

    actor.x = (f32)x;
    actor.y = (f32)y;
    actor.z = (f32)z;
    actor.field34 = (f32)z;
    actor.field180 = (f32)y;
    actor.field30 = (f32)y;
    actor.field2C = (f32)x;
    if (func_150A1DA0(&actor, zone, 0) == 0) {
        return 1;
    }
    return 0;
}

void scenePointGetState(s32 zone, s32 *mode, s32 *value, s32 *packed, s32 *state) {
    s32 offset;

    offset = zone * 0x34;
    *mode = (s32) ((GameCDE80Zone *)(scenePointTable + offset))->mode;
    *value = ((GameCDE80Zone *)(scenePointTable + offset))->value.word;
    *packed = ((GameCDE80Zone *)(scenePointTable + offset))->packed.word;
    *state = ((GameCDE80Zone *)(scenePointTable + offset))->state;
}
void func_150A3398(s32 zone, u16 mask, s32 mode, s32 value, s32 packed, s32 state) {
    if (mask & 1) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->mode = mode;
    }
    if (mask & 2) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->value.word = value;
    }
    if (mask & 4) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->packed.word = packed;
    }
    if (mask & 8) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->state = state;
    }
}
void scenePointSetPosition(s32 zone, s16 x, s16 y, s16 z) {
    s32 offset;

    offset = zone * 0x34;
    ((GameCDE80Zone *)(scenePointTable + offset))->x = x;
    ((GameCDE80Zone *)(scenePointTable + offset))->y = y;
    ((GameCDE80Zone *)(scenePointTable + offset))->z = z;
}

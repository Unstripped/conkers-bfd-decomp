#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CDE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150A09D0
 * - func_150A11C4
 * - func_150A1DA0
 * - func_150A24C0
 * - func_150A25D4
 * - func_150A2E4C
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
typedef struct {
    s16 x, y, z, radius;
    s16 field8;
    u8 padA[2];
    f32 field0C;
    f32 strength;
    u8 disabled, flags, pad16, mode;
    s32 value;
    u32 packed;
    u32 state;
    f32 field24, field28, field2C, field30;
} GameCDE80Zone;
extern u32 scenePointCount;
extern s32 scenePointTable;
extern s32 cameras;
extern s32 maxPlayerIndex;
extern u8 actors;
extern u8 D_800C35EA;
extern u8 D_800DDF5C[];
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000FC18(s32, s16, s16, s16, s32);
void func_150A23E4(void *);

void func_150A09D0(s32 arg0) {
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
                func_1000FC18((zone->packed >> 16) & 0xFFFF, zone->x, zone->y, zone->z, zone->value);
                ((GameCDE80Zone *)scenePointTable)[index].state = 0;
            }
            if (D_800C35EA == 1 && func_150A1DA0((GameCDE80Actor *)&actors, index * 0x34 + scenePointTable, 0) == 0) {
                func_150A23E4((void *)(index * 0x34 + scenePointTable));
            }
            break;
        case 7:
            if ((zone->flags & 3) == 3) {
                zone->state = 0;
            } else {
                if (zone->state == 1) {
                    zone->state = 2;
                } else if (zone->state == 2 && func_1000E46C(zone->mode, 0, zone->value, 0) != 0) {
                    zone = &((GameCDE80Zone *)scenePointTable)[index];
                    if (func_1000E46C(zone->mode, 100, zone->packed, 0) != 0) {
                        ((GameCDE80Zone *)scenePointTable)[index].state = 0;
                    }
                }
            }
            break;
        case 4:
            if (zone->mode != 9) {
                remaining = zone->packed & 0xFF;
                if (remaining != 0) {
                    if (zone->disabled == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    zone->packed = (zone->packed & ~0xFF) | remaining;
                    if (remaining == 0) {
                        zone = &((GameCDE80Zone *)scenePointTable)[index];
                        remaining = zone->packed;
                        D_800DDF5C[(remaining >> 8) & 0xFF] = 0;
                        zone->packed &= 0xFFFF0000;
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
                    *(s8 *)(camera + 0x949) = ((GameCDE80Zone *)scenePointTable)[index].value;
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
                actor = (GameCDE80Actor *)&actors + actorIndex;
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
#pragma GLOBAL_ASM("asm/nonmatchings/game_CDE80/func_150A11C4.s")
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
        packed = zone->packed;
        func_1000FA64(packed >> 16, zone->x, zone->y, zone->z, (mode & 0x7F) * 0x147,
                      zone->value | farFlags, (u16)packed, 0, 0, 0, flags, 0);
        zone->state = 1;
    } else {
        zone->state = 1;
    }
}
s32 func_15183290(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_150A24C0(GameCDE80Zone *zone, s32 arg1) {
    s32 count;
    s32 value;
    s32 mode;
    s32 sound;
    s32 volume;
    s32 low;
    s32 high;
    s32 state;

    if (arg1 != 0xFF) {
        if ((zone->packed & 0xFF) == 0 || zone->mode == 9) {
            value = zone->value & 0xFF;
            mode = zone->mode;
            sound = *(s16 *)&zone->value;
            volume = ((u8 *)&zone->value)[2];
            low = ((u8 *)&zone->packed)[0];
            high = ((u8 *)&zone->packed)[1];
            state = zone->state;
            count = func_15183290(zone->x, zone->y + (high << 4), zone->z, value,
                                  mode, zone->radius, arg1, sound, volume, low, state);
            if (count != -1 && zone->mode != 9) {
                zone->packed = (count << 8) | 0xF0 | (zone->packed & 0xFFFF0000);
            }
        } else {
            count = zone->packed & 0xFF;
            if (count < 2) {
                count = 2;
            }
            zone->packed = (zone->packed & ~0xFF) | count;
        }
    }
}
typedef struct GameA25D4Event {
    u8 pad0[0x17];
    u8 type;
    s32 value18;
    s32 value1C;
    s32 value20;
} GameA25D4Event;

typedef struct GameA25D4Color {
    u8 r;
    u8 g;
    u8 b;
} GameA25D4Color;

void func_150E7290(u8, u8, s32);
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void func_151C8674(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);
extern GameA25D4Color D_800D9EB8[];
extern u8 D_800D3090;
extern s32 frameTicks;

#pragma GLOBAL_ASM("asm/nonmatchings/game_CDE80/func_150A25D4.s")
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
                    func_15172E7C(arg0, zone->mode, zone->value);
                }
                index++;
                offset += 0x34;
            } while (index < scenePointCount);
        }
    }
}
u64 func_100268A4(u64, u64);
extern u8 D_800D30F0[];
extern u8 D_800D3270[];

void func_150A2864(u32 zone, s32 disabled) {
    s32 i;

    zone &= 0xFFF;
    if (zone < scenePointCount) {
        ((GameCDE80Zone *)scenePointTable)[zone].disabled = disabled;
    }
    if (disabled == 1) {
        for (i = 0; i < 16; i++) {
            ((u64 (*)[3])D_800D30F0)[i][zone >> 6] &= ~func_100268A4(1, zone & 0x3F);
        }
    }
}

void func_150A2940(s32 zone, s32 value, s32 mode) {
    s32 offset;
    u32 index;

    zone &= 0xFFF;
    index = zone;
    if (index < (u32) scenePointCount) {
        if (value != -1) {
            ((GameCDE80Zone *)(scenePointTable + (index * 0x34)))->value = value;
        }
        offset = index * 0x34;
        if (mode != -1) {
            ((GameCDE80Zone *)(scenePointTable + offset))->mode = mode;
        }
        ((GameCDE80Zone *)(scenePointTable + offset))->packed = 0;
    }
}
u64 func_10026800(u64, u64);
extern u16 D_800D2340;
extern u8 D_800D30F4[];

s32 func_150A29C8(u32 actorIndex, s32 zone) {
    u32 index;

    zone &= 0xFFF;
    index = zone; // FAKE: second local for the masked zone (the natural u32-parameter form scores 10)
    if (scenePointCount < index) {
        return 1;
    }
    if (actorIndex < 0x10U && (D_800D2340 & (1 << actorIndex))) {
        if (func_10026800(((u64 (*)[3])D_800D30F0)[actorIndex][index >> 6], index & 0x3F) & 1) {
            return 0;
        }
        return 1;
    }
    return func_150A1DA0((GameCDE80Actor *)((u8 *)&actors + actorIndex * 0x32C), index * 0x34 + scenePointTable, 1);
}
u64 func_10026800(u64, u64);

typedef struct GameA2AECRow {
    s32 words[6];
} GameA2AECRow;

u32 func_150A2AEC(u32 actorIndex, s32 count, s32 *zones) {
    u32 index;
    s32 i;

    if (actorIndex < 0x10U && (D_800D2340 & (1 << actorIndex))) {
        for (i = 0; i < count; i++) {
            index = zones[i] & 0xFFF;
            if (index < scenePointCount) {
                if (func_10026800(((u64 (*)[3])D_800D30F0)[actorIndex][index >> 6], index & 0x3F) & 1) {
                    return index;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            index = zones[i] & 0xFFF;
            if (index < scenePointCount &&
                func_150A1DA0((GameCDE80Actor *)((u8 *)&actors + actorIndex * 0x32C),
                               index * 0x34 + scenePointTable, 1) == 0) {
                return index;
            }
        }
    }
    return -1U;
}

u64 func_10026800(u64, u64);
extern u8 D_800D2138[];

s32 func_150A2CA4(s32 zone) {
    s32 i;
    u32 index;

    zone &= 0xFFF;
    index = zone;

    if (scenePointCount < index) {
        return -1;
    }
    for (i = 0; i != 16; i++) {
        if (*(u16 *)(D_800D2138 + 0x208) & (1 << i)) {
            if (func_10026800(((u64 (*)[3])D_800D30F0)[i][index >> 6], index & 0x3F) & 1) {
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


s32 func_150A2D84(s32 cameraIndex, s32 zone) {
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

#pragma GLOBAL_ASM("asm/nonmatchings/game_CDE80/func_150A2E4C.s")
s32 func_150A2E4C(s32, f32, f32, f32);

s32 func_150A2EE4(s32 actorIndex, s32 zone) {
    GameCDE80Actor *actor;

    zone &= 0xFFF;
    if (scenePointCount < (u32)zone) {
        return 1;
    }
    if ((((GameCDE80Zone *)scenePointTable)[zone].flags & 3) == 3) {
        actor = (GameCDE80Actor *)&actors + actorIndex;
        return func_150A2E4C(zone * 0x34 + scenePointTable, actor->x, actor->y, actor->z);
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
        return func_150A2E4C(zone * 0x34 + scenePointTable, *(f32 *)(camera + 0x2F8), *(f32 *)(camera + 0x2FC), *(f32 *)(camera + 0x300));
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

s32 func_150A3058(s32 mode, s16 x, s16 y, s16 z) {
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
s32 func_150A3194(s32 type, s32 mode, s32 x, s32 y, s32 z) {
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

s32 func_150A32B4(s32 zone, s32 x, s32 y, s32 z) {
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

void func_150A3330(s32 zone, s32 *mode, s32 *value, s32 *packed, s32 *state) {
    s32 offset;

    offset = zone * 0x34;
    *mode = (s32) ((GameCDE80Zone *)(scenePointTable + offset))->mode;
    *value = ((GameCDE80Zone *)(scenePointTable + offset))->value;
    *packed = ((GameCDE80Zone *)(scenePointTable + offset))->packed;
    *state = ((GameCDE80Zone *)(scenePointTable + offset))->state;
}
void func_150A3398(s32 zone, u16 mask, s32 mode, s32 value, s32 packed, s32 state) {
    if (mask & 1) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->mode = mode;
    }
    if (mask & 2) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->value = value;
    }
    if (mask & 4) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->packed = packed;
    }
    if (mask & 8) {
        ((GameCDE80Zone *)(scenePointTable + (zone * 0x34)))->state = state;
    }
}
void func_150A3444(s32 zone, s16 x, s16 y, s16 z) {
    s32 offset;

    offset = zone * 0x34;
    ((GameCDE80Zone *)(scenePointTable + offset))->x = x;
    ((GameCDE80Zone *)(scenePointTable + offset))->y = y;
    ((GameCDE80Zone *)(scenePointTable + offset))->z = z;
}

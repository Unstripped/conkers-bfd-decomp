#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1C1150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - actorSpawnHitEffect
 * - func_151951E0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;
extern u32 D_80043B40[];
void scenePointActorUpdate(void *);
s32 func_150A1DA0();
u32 func_10024770(void);
void collisionHitFromState(void *, void *);
void func_151C329C(Vec3f *, u8, s32);
void func_151DC260(Vec3f *, s32, u8, u8, s32);
void func_151DC484(Vec3f *, s32, u8, u8, s32);

void actorSpawnHitEffect(struct127 *actor, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f position;
    u8 scratch[0x24];
    u8 variant;

    collisionHitFromState(scratch, actor);
    position.x = D_800CC2C0;
    position.y = D_800CC2C4;
    position.z = D_800CC2C8;
    {
        u32 *cursor;
        u32 *end;
        u32 checksum;

        cursor = (u32 *)scenePointActorUpdate;
        end = (u32 *)func_150A1DA0;
        checksum = 0;
        for (; cursor < end; cursor++) {
            checksum ^= *cursor;
        }
        if (checksum != 0xA3C35D52) {
            cursor = &D_80043B40[(func_10024770() & 0xFF) * 8];
            *cursor = func_10024770() & 0x3FFFF7;
        }
    }
    if (actor->id == 6 || actor->id == 6 || actor->id == 9 || actor->id == 0xC ||
        actor->id == 0xF || actor->id == 0x10 || actor->id == 0x12 || actor->id == 0x17 ||
        actor->id == 0x1B || actor->id == 0x1E || actor->id == 0x28 || actor->id == 0x29 ||
        actor->id == 0x2A || actor->id == 0x2B || actor->id == 0x2C || actor->id == 0x2D ||
        actor->id == 0x2E || actor->id == 0x30 || actor->id == 0x34 || actor->id == 0x38 ||
        actor->id == 0x3A || actor->id == 0x41 || actor->id == 0x42 || actor->id == 0x4B ||
        actor->id == 0x46 || actor->id == 0x47 || actor->id == 0x49 || actor->id == 0x4A ||
        actor->id == 0x4C || actor->id == 0x4D || actor->id == 0x4E || actor->id == 0x4F ||
        actor->id == 0x51 || actor->id == 0x52 || actor->id == 0x55 || actor->id == 0x56 ||
        actor->id == 0x5D || actor->id == 0x60 || actor->id == 0x61 || actor->id == 0x62 ||
        actor->id == 0x63 || actor->id == 0x66 || actor->id == 0x67 || actor->id == 0x6F ||
        actor->id == 0x70 || actor->id == 0x73 || actor->id == 0x77 || actor->id == 0x7B ||
        actor->id == 0x7D || actor->id == 0x7E || actor->id == 0x7F || actor->id == 0x82 ||
        actor->id == 0x83 || actor->id == 0x84 || actor->id == 0x89 || actor->id == 0x8C ||
        actor->id == 0x8E || actor->id == 0x8F || actor->id == 0x91 || actor->id == 0x94 ||
        actor->id == 0x9E || actor->id == 0xA1 || actor->id == 0xA6 || actor->id == 0xAB ||
        actor->id == 0xAC || actor->id == 0xB2 || actor->id == 0xB4 || actor->id == 0xB7 ||
        actor->id == 0xB8 || actor->id == 0xB9) {
        func_151C329C(&position, arg2, arg3);
        return;
    }
    if (actor->id == 5 || actor->id == 5 || actor->id == 7 || actor->id == 0x13 ||
        actor->id == 0x20 || actor->id == 0x23 || actor->id == 0x44 || actor->id == 0x5A ||
        actor->id == 0x5C || actor->id == 0x5E || actor->id == 0x5F || actor->id == 0x6D ||
        actor->id == 0x74 || actor->id == 0x75 || actor->id == 0x78 || actor->id == 0x7A ||
        actor->id == 0x8A || actor->id == 0x8D || actor->id == 0xAD || actor->id == 0xAE ||
        actor->id == 0xAF || actor->id == 0xB1) {
        variant = 1;
    } else if (actor->id == 0 || actor->id == 1 || actor->id == 2 || actor->id == 3 ||
               actor->id == 4 || actor->id == 0x96 || actor->id == 8 || actor->id == 0xA ||
               actor->id == 0x11 || actor->id == 0x14 || actor->id == 0x16 || actor->id == 0x1A ||
               actor->id == 0x21 || actor->id == 0x22 || actor->id == 0x26 || actor->id == 0x27 ||
               actor->id == 0x31 || actor->id == 0x36 || actor->id == 0x3B || actor->id == 0x3E ||
               actor->id == 0x50 || actor->id == 0x53 || actor->id == 0x54 || actor->id == 0x58 ||
               actor->id == 0x5B || actor->id == 0x64 || actor->id == 0x69 || actor->id == 0x71 ||
               actor->id == 0x6B || actor->id == 0x72 || actor->id == 0x76 || actor->id == 0x79 ||
               actor->id == 0x80 || actor->id == 0x86 || actor->id == 0x87 || actor->id == 0x88 ||
               actor->id == 0x90 || actor->id == 0x97 || actor->id == 0x98 || actor->id == 0x9A ||
               actor->id == 0x9B || actor->id == 0x9C || actor->id == 0x9D || actor->id == 0x9F ||
               actor->id == 0xA0 || actor->id == 0xA2 || actor->id == 0xA4 || actor->id == 0xA5 ||
               actor->id == 0xA7 || actor->id == 0xB0 || actor->id == 0xB3 || actor->id == 0xB5 ||
               actor->id == 0xB6) {
        variant = 0;
    } else if (actor->id == 0x25 || actor->id == 0x25 || actor->id == 0x92 || actor->id == 0x95) {
        variant = 2;
    } else if (actor->id == 0x3F) {
        variant = 6;
    } else if (actor->id == 0x93) {
        variant = 5;
    } else {
        return;
    }
    if (arg1) {
        func_151DC484(&position, (s32)scratch, variant, arg2, arg3);
    } else {
        func_151DC260(&position, (s32)scratch, variant, arg2, arg3);
    }
}

void func_151942B0(s32 arg0, s32 arg1, s32 arg2) {
    actorSpawnHitEffect((struct127 *)arg1, 0, 0xFF, 1);
}
void func_151942E8(s32 arg0, s32 arg1, s32 arg2) {
    actorSpawnHitEffect((struct127 *)arg1, 1, 0xFF, 1);
}
typedef struct Game1C1150Event {
    u8 pad0[4];
    u8 type;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
} Game1C1150Event;

extern u8 D_800A8210;
void *func_1518D1C0(Game1C1150Event *, s16, s16, u8, u8, s32, void *);

void func_15194320(void *arg0, Game1C1150Event *arg1, s32 arg2) {
    switch (arg1->type) {
        case MODEL_CONKER:
        case MODEL_CONKER_VARIANT_1:
        case MODEL_CONKER_VARIANT_2:
        case MODEL_CONKER_VARIANT_3:
        case MODEL_CONKER_VARIANT_4:
            func_1518D1C0(arg1, 0xA, 0, 1, 0xFF, 1, &D_800A8210);
            break;
    }
}
extern u8 D_800A822C;

void func_15194394(void *arg0, Game1C1150Event *arg1, s32 arg2) {
    switch (arg1->type) {
        case MODEL_CONKER:
        case MODEL_CONKER_VARIANT_1:
        case MODEL_CONKER_VARIANT_2:
        case MODEL_CONKER_VARIANT_3:
        case MODEL_CONKER_VARIANT_4:
            func_1518D1C0(arg1, 0xC, 0, 1, 0xFF, 1, &D_800A822C);
            break;
    }
}
typedef struct Game194408Packet {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    Vec3f position;
    f32 magnitudeBase;
    f32 magnitudeRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 directionBase;
    f32 directionRange;
    s16 countBase;
    s16 countRange;
    s16 variantBase;
    s16 variantRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 modeBase;
    s16 modeRange;
    u8 kind;
    u8 pad3D[3];
    f32 chance;
    s16 field44;
    s16 field46;
    s32 field48;
} Game194408Packet;

void particleBurstEmit(s16 *, void *, s32, s32, s32);
void *func_151AE7B0(void *, f32, s16, u8, s32);

void func_15194408(s32 unused, Game1C1150Event *arg1) {
    struct {
        u8 scratch[0x24];
        Game194408Packet packet;
    } locals;

    switch (arg1->type) {
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        func_151AE7B0(arg1, 0.6f, 0x5A, 0xFF, 1);
        collisionHitFromState(locals.scratch, arg1);
        locals.packet.position.x = arg1->x;
        locals.packet.position.y = arg1->y + 50.0f;
        locals.packet.position.z = arg1->z;
        locals.packet.magnitudeBase = 6.0f;
        locals.packet.countBase = 0xC;
        locals.packet.countRange = 5;
        locals.packet.yawRange = 0xFF;
        locals.packet.pitchBase = -0x3F;
        locals.packet.yawBase = 0;
        locals.packet.pitchRange = 0x23;
        locals.packet.variantBase = 3;
        locals.packet.variantRange = 2;
        locals.packet.lifeBase = 0x1E;
        locals.packet.lifeRange = 0x1E;
        locals.packet.modeBase = 0x64;
        locals.packet.modeRange = 0x64;
        locals.packet.field44 = 0x10;
        locals.packet.field46 = 0xF;
        locals.packet.field48 = 0;
        locals.packet.kind = 0;
        locals.packet.magnitudeRange = 3.0f;
        locals.packet.scaleBase = 0.21f;
        locals.packet.scaleRange = 0.406f;
        locals.packet.directionBase = 13.0f;
        locals.packet.directionRange = 8.0f;
        locals.packet.chance = 0.3f;
        particleBurstEmit(&locals.packet.yawBase, &locals.packet.position,
                       (s32)locals.scratch, 0xFF, 1);
        break;
    }
}
extern void func_150C7020(s32 arg0, s16 arg1, s32 arg2, s32 arg3);

void func_15194588(s32 arg0, s32 arg1, s32 unused) {
    func_150C7020(arg0, 0x1F4, 0xFF, 1);
    func_15194408(arg0, (Game1C1150Event *)arg1);
}

extern u8 D_800A3FE6[];
s32 func_15134070(void *);

void func_151945CC(void *arg0, Game1E2180Actor *arg1, s32 unused) {
    Vec3f position;
    s16 angle;
    Game194408Packet packet;

    angle = (*(u16 *)((u8 *)arg0 + 0x7A) >> 8) - 0x40;
    position.x = arg1->x;
    position.y = arg1->y + 270.0;
    position.z = arg1->z;
    {
        u8 scratch[0x24];
        s32 slot;
        s32 kind;

        collisionHitFromState(scratch, arg1);
        slot = func_15134070(arg1);
        if (slot != 0x63) {
            kind = D_800A3FE6[slot * 0x10];
            if (kind != 2) {
                packet.position = position;
                packet.magnitudeBase = 6.7f;
                packet.countBase = 0xF;
                packet.countRange = 0xC;
                packet.magnitudeRange = 2.33f;
                packet.scaleBase = 0.68f;
                packet.scaleRange = 0.0f;
                packet.directionBase = 4.4f;
                packet.yawBase = angle - 0x40;
                packet.yawRange = 0x80;
                packet.pitchBase = -0xA0;
                packet.pitchRange = 0x20;
                packet.variantBase = 3;
                packet.variantRange = 1;
                packet.lifeBase = 0x1F;
                packet.lifeRange = 0x13;
                packet.modeBase = 0x9B;
                packet.modeRange = 0x64;
                packet.field44 = 0x10;
                packet.field46 = 0xF;
                packet.field48 = 0;
                packet.directionRange = 5.3f;
                packet.chance = 0.5f;
                if (kind == 1) {
                    packet.kind = 1;
                } else {
                    packet.kind = 0;
                }
                particleBurstEmit(&packet.yawBase, &packet.position, (s32)scratch, 0xFF, 1);
                func_151B4CD0(arg1, 0xFF, 1);
            }
        }
    }
}
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32); /* extern */
void *func_151AF270();

void func_15194794(u8 *arg0, Game1C1150Event *arg1, s8 *unused) {
    func_151B01B8(arg0, arg1);
    func_151B09BC(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
    switch (arg1->type) {
        case MODEL_CONKER:
        case MODEL_CONKER_VARIANT_1:
        case MODEL_CONKER_VARIANT_2:
        case MODEL_CONKER_VARIANT_3:
        case MODEL_CONKER_VARIANT_4:
            func_151AF270(arg1, 0xFF, 1);
            break;
    }
}
typedef struct {
    u8 field_0;
    u8 pad1;
    s16 value;
    u8 field_4;
    u8 field_5;
    s8 field_6;
    u8 pad7;
} Game1C1150EventPacket;

extern f32 D_800A82E4;
extern f32 D_800A82E8;
extern f32 D_800A82EC;
void *func_151D8868(Game1C1150EventPacket *, s32, u8, s32);

void func_15194810(s32 arg0, Game1C1150Event *arg1, s32 arg2) {
    Vec3f position;

    switch (arg1->type) {
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_FANGY:
        break;
    default:
        return;
    }
    position.x = arg1->x;
    position.y = arg1->y + 95.0f;
    position.z = arg1->z;
    {
        Game194408Packet packet;
        u8 scratch[0x24];
        Game1C1150EventPacket event;

        collisionHitFromState(scratch, arg1);
        packet.position = position;
        packet.countBase = 0xF;
        packet.countRange = 0xA;
        packet.yawRange = 0xFF;
        packet.pitchBase = -0x3F;
        packet.yawBase = 0;
        packet.pitchRange = 0x39;
        packet.variantBase = 3;
        packet.variantRange = 2;
        packet.lifeBase = 0x46;
        packet.lifeRange = 0x16;
        packet.modeBase = 0x9B;
        packet.modeRange = 0x64;
        packet.field44 = 0x10;
        packet.field46 = 0xF;
        packet.field48 = 0;
        packet.kind = 0;
        packet.magnitudeRange = 5.0f;
        packet.directionBase = 5.0f;
        packet.magnitudeBase = 10.0f;
        packet.scaleBase = D_800A82E4;
        packet.scaleRange = D_800A82E8;
        packet.directionRange = D_800A82EC;
        packet.chance = 0.5f;
        particleBurstEmit(&packet.yawBase, &packet.position, (s32)scratch, 0xFF, 1);
        event.field_0 = 1;
        event.value = randomU32() % 11U + 0x14;
        event.field_4 = 8;
        event.field_6 = -1;
        event.field_5 = 1;
        func_151D8868(&event, 0, 0xFF, 0);
    }
}
void func_151949E0(s32 arg0, s32 arg1, s32 arg2) {
}
typedef struct Game1C1150TimerState {
    u8 pad0[0x1A0];
    u16 timer;
} Game1C1150TimerState;

typedef struct Game1C1150ActorState {
    u8 pad0[0x127];
    u8 field_127;
    u8 pad128[0x1F4];
    Game1C1150TimerState *timer_state;
} Game1C1150ActorState;

void func_15104170(s32, s32, s32);
extern s8 humanPlayerCount;
extern s32 unlockFlags;

void func_151949F4(s32 arg0, Game1C1150ActorState *arg1, s32 arg2) {
    if ((humanPlayerCount == 1) && (arg1->field_127 == 0) &&
        (unlockFlags & 8) && (arg1->timer_state->timer == 0)) {
        func_15104170(arg0, (s32)arg1, arg2);
        arg1->timer_state->timer = 0x4B0;
    }
}
void func_1507DE4C(void *);
void func_151949F4(s32 arg0, Game1C1150ActorState *arg1, s32 arg2);

void func_15194A68(s32 arg0, s32 arg1, s32 unused) {
    func_1507DE4C((void *) arg1);
    func_15138BC0(arg1, 0xFF, 1);
    func_151949F4(0, (Game1C1150ActorState *)arg0, arg1);
}
s32 actorStartActionList(s32, s32, f32, s32);

void func_15194AB4(void *arg0) {
    s32 actionSelector;
    u8 kind;

    kind = *(u8 *)((u8 *)arg0 + 4);
    *(s32 *)((u8 *)arg0 + 0x9C) |= 0xFFFE;
    actionSelector = -1;
    switch (kind) {
    case 0x75:
        actionSelector = 0x73;
        break;
    case 0x80:
        actionSelector = 0x72;
        break;
    }
    if (actionSelector != -1) {
        actorStartActionList((s32)arg0, actionSelector, 1.0f, 0);
    }
}
void func_15138120(void *, s32, u8);
void actorSpawnHitFragments();

/*
 * The shared effect-profile index is used by the guarded func_15138120 call.
 * The following calls also run when the selector returns unsupported (99).
 */
void func_15194B1C(void *arg0) {
    s32 effectProfileIndex;

    effectProfileIndex = func_15134070(arg0);
    if (effectProfileIndex != 0x63) {
        func_15138120(arg0, effectProfileIndex, 0);
    }
    actorSpawnHitFragments(arg0, 1, 1, 1, 1, 1, 0xFF, 1);
    func_15194AB4(arg0);
}
void func_15194B1C(void *);

void func_15194B94(s32 arg0, void *arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg1 + 4) == 0x53) {
        func_151942B0(arg0, (s32)arg1, arg2);
        return;
    }
    func_15194B1C(arg1);
    func_151949F4(1, (Game1C1150ActorState *)arg0, (s32)arg1);
}
void func_15145A50(u8 *);
void func_1507CD64(void *, s32);
void func_15063B64(void *);
extern u8 actors[];

void func_15194BF0(s32 arg0, void *arg1, s8 *arg2) {
    switch (*((u8 *)arg1 + 4)) {
    case 0x16:
        actorSpawnHitFragments(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        /* fallthrough */
    case 0x7C:
        if (*((u8 *)arg1 + 0x65) != 0) {
            s32 index = *((u8 *)arg1 + 0x65) - 1;
            u8 *actor = actors + index * 0x32C;
            actor[0x232] = 0xA;
            *(s32 *)(actor + 0x218) = 0;
            *((u8 *)arg1 + 0x65) = 0;
        }
        return;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x3B:
    case 0x58:
    case 0x5A:
    case 0x5B:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
    case 0x80:
    case 0x87:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        actorSpawnHitFragments(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        func_1507CD64(arg1, 6);
        if (*(void **)((u8 *)arg1 + 0x31C) != NULL && *((u8 *)*(void **)((u8 *)arg1 + 0x31C) + 0x19B) != 0) {
            func_15063B64(arg1);
        }
        break;
    }
}
/* Call context: func_15194FF4: raw o32 argument homes in asm/nonmatchings/game_1C1150/func_15194FF4.s; pointer uses in entry block; caller discards result */
void func_15194FF4(s32, s32, u8); /* CONKER_ABI_DISCARDED_RETURN */

void func_15194D80(s32 arg0, s32 arg1, s32 unused) {
    func_15194FF4(arg0, arg1, 0);
}
/* Call context: func_15194FF4: raw o32 argument homes in asm/nonmatchings/game_1C1150/func_15194FF4.s; pointer uses in entry block; caller discards result */

void func_15194DA4(s32 arg0, s32 arg1, s32 unused) {
    func_15194FF4(arg0, arg1, 1);
}
extern u8 D_800A8244;
extern u8 multiplayerActive;
void func_1514B364(f32 *, void *, u8, s32);

void func_15194DC8(s32 arg0, s32 arg1, s32 arg2) {
    u8 scratch[0x24];

    if (multiplayerActive != 0) {
        func_15194DA4(arg0, arg1, arg2);
    } else {
        func_1518D1C0((Game1C1150Event *)arg1, 0xB, 0, 1, 0xFF, 1, &D_800A8244);
    }
    collisionHitFromState(scratch, (void *)arg1);
    func_1514B364((f32 *)((u8 *)arg1 + 0x14), scratch, 0xFF, 1);
}
typedef struct {
    u8 pad_0[4];
    u8 field_4;
} Game1C1150Data;

void func_150B06B0(void *, s32, s32, s32);

void func_15194E54(s32 arg0, Game1C1150Data *arg1, s32 unused) {
    u8 kind;

    kind = arg1->field_4;
    if ((kind == 0x3E) || (kind == 0xA6)) {
        func_150B06B0(arg1, arg0, 0xFF, 1);
    }
}
void screenFlashSpawn(u8, u8, u8, u8, s16, u8, u8, s32);
void func_15194BF0(s32, void *, s8 *);

void func_15194EA8(s32 arg0, void *arg1, s32 unused) {
    struct {
        u32 random;
        u8 pad30[7];
        s8 result;
    } locals;

    locals.result = 0;
    if (*(void **)((u8 *)arg1 + 0x318) != 0) {
        locals.random = randomU32();
        screenFlashSpawn(0xFF, 0xFF, 0xFF, 0xFF,
                      (randomU32() % 11U) + 0x23,
                      *(u8 *)((u8 *)*(void **)((u8 *)arg1 + 0x318) + 0x23D),
                      0xFF, 1);
    }
    func_15194BF0(arg0, arg1, &locals.result);
}
typedef struct Game1C1150Position {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Game1C1150Position;

void func_151C0098();

void func_15194F48(s32 arg0, Game1C1150Position *arg1, s32 arg2) {
    f32 position[3];

    position[0] = arg1->x;
    position[1] = arg1->y + 50.0f;
    position[2] = arg1->z;
    func_151C0098(&position[0], arg1, 1, 0xFF, 1);
    actorSpawnHitFragments(arg1, 0, 0, 1, 0, 0, 0xFF, 1);
    func_15145A50((u8 *)arg1);
    func_1507CD64((u8 *)arg1, 6);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
void func_15190518(void *);

typedef struct Game1C1150SpawnInfo {
    s32 duration;
    s32 mode;
    void *owner;
} Game1C1150SpawnInfo;

void func_15194FF4(s32 arg0, s32 arg1, u8 arg2) {
    s32 result;
    Game1C1150SpawnInfo info;

    func_15190518((void *)arg1);
    switch (((Game1C1150Event *)arg1)->type) {
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
    case MODEL_WISE_GUY:
    case 0x50:
    case MODEL_FANGY:
    case MODEL_SHC_SOLDIER:
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
    case MODEL_SHC_SOLDIER_VARIANT:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
    case MODEL_CONKER_BLACK_OUTFIT:
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
    case 0x99:
    case MODEL_VILLAGER_BROWN_HAT:
    case MODEL_VILLAGER_STRIPED_BONNET:
    case MODEL_ZOMBIE_DARK_SUIT:
    case MODEL_ZOMBIE_PURPLE_DRESS:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        if (multiplayerActive != 0) {
            info.duration = 125;
            info.mode = 5;
            if (((Game1C1150Event *)arg0)->type == 0xFF &&
                *(u8 *)(arg0 + 0x124) != 0) {
                info.owner = actors + *(u8 *)(arg0 + 0x124) * 0x32C - 0x32C;
            } else {
                info.owner = (void *)arg0;
            }
            result = func_1518F51C((void *)arg1, 0, 250, arg2 ? 0 : -1, arg2 ? 0 : -1,
                                  8, arg2 ? 1 : 0, arg2 ? 12 : 0, 255, 1);
            if (result != 0 && arg2) {
                u8 *state;

                func_10022EC0((void *)(result + 0x90), &info, sizeof(info));
                state = *(u8 **)(arg1 + 0x31C);
                if (state != 0) {
                    state[0x1AC] = 1;
                }
            }
        } else {
            func_1518F51C((void *)arg1, 0, 300, -1, -1, 8, 0, 0, 255, 1);
        }
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_1C1150/func_151951E0.s")
void func_15137610(void *, void *, void *, s32, u8, s32);
void sinCosScaled(f32, f32, f32 *, f32 *);
f32 randomUnitFloat(void);
extern f32 D_800A8708;

typedef struct Game1C1150BoundsLocals {
    Vec3f direction;
    Vec3f minimum;
    Vec3f maximum;
} Game1C1150BoundsLocals;

void func_15195528(void *arg0, Game1C1150Position *arg1, s32 unused) {
    f32 angle;
    Game1C1150BoundsLocals locals;

    if (arg0 != 0) {
        angle = *(f32 *)((u8 *)arg0 + 0x40) - 90.0f;
    } else if (arg1 != 0) {
        angle = *(f32 *)((u8 *)arg1 + 0x40) - 90.0f;
    } else {
        angle = randomUnitFloat() * 360.0f;
    }
    sinCosScaled(angle * D_800A8708, 1.0f, &locals.direction.x, &locals.direction.z);
    locals.direction.y = 0.0f;
    locals.maximum.x = arg1->x + (locals.direction.x * 20.0f);
    locals.maximum.y = arg1->y + 50.0f;
    locals.maximum.z = arg1->z + (locals.direction.z * 20.0f);
    locals.minimum.x = arg1->x - (locals.direction.x * 20.0f);
    locals.minimum.y = arg1->y + 50.0f;
    locals.minimum.z = arg1->z - (locals.direction.z * 20.0f);
    func_15137610(arg1, &locals.maximum, &locals.minimum, (s32)&locals.direction, 0xFF, 1);
}
/* Call context: func_151B01B8: unique active project prototype */
/* Call context: func_151B09BC: unique active project prototype */
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32);

void func_15195650(u8 *arg0, s32 arg1, s32 unused) {
    func_151B01B8(arg0, (void *) arg1);
    func_151B09BC(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
}
void func_15195698(void *arg0, u8 *arg1, s32 unused) {
    if ((*(u8 *)(arg1 + 0x1CA) == 0) && (*(u8 *)(arg1 + 0x127) != 0xFF)) {
        actorSpawnHitFragments(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        func_1507CD64(arg1, 6);
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0x47) {
        *(s8 *)((u8 *)arg0 + 0x1CA) = 0;
    }
}


void *func_151D8868(Game1C1150EventPacket *, s32, u8, s32);

void func_15195738(s32 arg0, s32 arg1, s32 arg2) {
    Game1C1150EventPacket packet;

    packet.field_0 = 1;
    packet.value = (randomU32() % 11U) + 0x14;
    packet.field_4 = 8;
    packet.field_6 = -1;
    packet.field_5 = 1;
    func_151D8868(&packet, 0, 0xFF, 0);
}

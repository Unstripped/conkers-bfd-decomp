#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_179F30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Reviewed attachment action selectors, distinct from bank-09 model IDs.
 * See docs/evidence/assets/naming/model_resource_role_names.md.
 */
enum {
    ACTION_SELECTOR_35 = 35,
    ACTION_SELECTOR_68 = 68
};

extern s32 currentLevel;

s32 actorEffectsSetupLookup(struct127 *actor, s32 *outColumnIndex, s32 *outRowIndex, s32 *outIdIndex) {
    u8 flags = 0;

    switch (actor->id) {
        case 94:
            *outIdIndex = 0x19;
            flags |= 4;
            break;
        case 154:
            *outIdIndex = 0x18;
            flags |= 4;
            break;
        case MODEL_ROCKMAN:
        case 46:
            *outIdIndex = 0x17;
            flags |= 4;
            break;
        case 127:
            *outIdIndex = 0x16;
            flags |= 4;
            break;
        case 153:
            *outIdIndex = 0x15;
            flags |= 4;
            break;
        case 137:
        case 186:
            *outIdIndex = 0x14;
            flags |= 4;
            break;
        case 173:
            *outIdIndex = 0x11;
            flags |= 4;
            break;
        case 134:
            *outIdIndex = 0x12;
            flags |= 4;
            break;
        case 82:
            *outIdIndex = 0x13;
            flags |= 4;
            break;
        case MODEL_TEDIZ_AMMUNITION_BELT:
            *outIdIndex = 0x1B;
            flags |= 4;
            break;
        case 107:
            *outIdIndex = 0x10;
            flags |= 4;
            break;
        case 148:
            *outIdIndex = 0xE;
            flags |= 4;
            break;
        case 37:
            *outIdIndex = 0x1A;
            flags |= 4;
            break;
        case 146:
            *outIdIndex = 0xF;
            flags |= 4;
            break;
        case MODEL_ZOMBIE_DARK_SUIT:
        case MODEL_ZOMBIE_PURPLE_DRESS:
            *outIdIndex = 0xD;
            flags |= 4;
            break;
        case 147:
            *outIdIndex = 0xC;
            flags |= 4;
            break;
        case 141:
            *outIdIndex = 0xB;
            flags |= 4;
            break;
        case MODEL_CONKER:
        case MODEL_CONKER_VARIANT_1:
        case MODEL_CONKER_VARIANT_2:
        case MODEL_CONKER_VARIANT_3:
        case MODEL_CONKER_VARIANT_4:
        case MODEL_CONKER_BLACK_OUTFIT:
            *outIdIndex = 0;
            flags |= 4;
            break;
        case 8:
            *outIdIndex = 2;
            flags |= 4;
            break;
        case 10:
            *outIdIndex = 3;
            flags |= 4;
            break;
        case 41:
        case 42:
            *outIdIndex = 4;
            flags |= 4;
            break;
        case MODEL_FANGY:
            *outIdIndex = 5;
            flags |= 4;
            break;
        case 119:
            *outIdIndex = 6;
            flags |= 4;
            break;
        case MODEL_ROBO_SPIDER:
            *outIdIndex = 7;
            flags |= 4;
            break;
        case 40:
            *outIdIndex = 8;
            flags |= 4;
            break;
        case MODEL_THE_EXPERIMENT:
            *outIdIndex = 9;
            flags |= 4;
            break;
        case 18:
            *outIdIndex = 0xA;
            flags |= 4;
            break;
    }
    switch (currentLevel) {
        case 43:
            *outRowIndex = 0x15;
            flags |= 2;
            if (actor->id == MODEL_VILLAGER_BROWN_HAT || actor->id == MODEL_VILLAGER_STRIPED_BONNET) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 29:
            *outRowIndex = 0x14;
            flags |= 2;
            if (actor->unique_id == 9) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 0:
            *outRowIndex = 0x10;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 44:
            *outRowIndex = 0x11;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 35:
            *outRowIndex = 0xF;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 47:
            *outRowIndex = 0x12;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 53:
            *outRowIndex = 0x13;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 40:
            *outRowIndex = 0xE;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 27:
            *outRowIndex = 0xA;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 30:
            *outRowIndex = 0xB;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 38:
            *outRowIndex = 0xC;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 28:
            *outRowIndex = 0xD;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 14:
            *outRowIndex = 7;
            flags |= 2;
            switch (actor->unique_id) {
                case 8:
                    *outColumnIndex = 0;
                    flags |= 1;
                    break;
                case 1:
                    *outColumnIndex = 1;
                    flags |= 1;
                    break;
            }
            break;
        case 4:
            *outRowIndex = 6;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 7:
            *outRowIndex = 5;
            flags |= 2;
            if (actor->unique_id == 0x10) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 12:
            *outRowIndex = 3;
            flags |= 2;
            break;
        case 2:
            *outRowIndex = 0;
            flags |= 2;
            switch (actor->unique_id) {
                case 9:
                    *outColumnIndex = 0;
                    flags |= 1;
                    break;
                case 7:
                    *outColumnIndex = 1;
                    flags |= 1;
                    break;
                case 14:
                case 15:
                case 23:
                case 25:
                    *outColumnIndex = 2;
                    flags |= 1;
                    break;
                case 13:
                    *outColumnIndex = 3;
                    flags |= 1;
                    break;
            }
            break;
        case 10:
            *outRowIndex = 1;
            flags |= 2;
            switch (actor->unique_id) {
                case 6:
                    *outColumnIndex = 0;
                    flags |= 1;
                    break;
                case 7:
                    *outColumnIndex = 1;
                    flags |= 1;
                    break;
                case 8:
                    *outColumnIndex = 2;
                    flags |= 1;
                    break;
                case 9:
                    *outColumnIndex = 3;
                    flags |= 1;
                    break;
                case 10:
                    *outColumnIndex = 4;
                    flags |= 1;
                    break;
                case 11:
                    *outColumnIndex = 5;
                    flags |= 1;
                    break;
                case 12:
                    *outColumnIndex = 6;
                    flags |= 1;
                    break;
                case 13:
                    *outColumnIndex = 7;
                    flags |= 1;
                    break;
                case 15:
                    *outColumnIndex = 8;
                    flags |= 1;
                    break;
            }
            break;
        case 6:
            *outRowIndex = 2;
            flags |= 2;
            break;
        case 16:
            *outRowIndex = 4;
            flags |= 2;
            if (actor->unique_id == 6) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 20:
            *outRowIndex = 8;
            flags |= 2;
            if (actor->unique_id == 0x10) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
        case 23:
            *outRowIndex = 9;
            flags |= 2;
            if (actor->unique_id == 1) {
                *outColumnIndex = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}
void *func_15155FD4(s32);
extern void (*D_8008AACC)(void *);
extern void (*D_8008AA70[])(void *);
extern u8 *D_8008AB90[];
extern u8 D_800A5EC0[];
extern u8 D_800A5ED8[];
extern u8 actors[];
extern u8 multiplayerActive;

s32 actorEffectsSetup(struct127 *actor) {
    s32 column;
    s32 row;
    s32 idIndex;
    u8 mask;
    void *node;
    s32 result;
    s32 actorIndex;

    column = -1;
    row = -1;
    idIndex = -1;
    if (*(s32 *)((u8 *)actor + 0x2F4) != 0) {
        return 0;
    }
    actorIndex = ((s32)actor - (s32)actors) / 0x32C;
    do {
        node = func_15155FD4(actorIndex);
        if (node != 0) {
            effectNodeDestroy(node);
        }
    } while (node != 0);
    if (actorIndex == 0 && multiplayerActive == 0) {
        func_15155780(actorIndex, 0xFF);
    }
    D_8008AACC(actor);
    result = actorEffectsSetupLookup(actor, &column, &row, &idIndex);
    mask = result;
    if (result == 0) {
        return 0;
    }
    if (mask & 4) {
        if (D_800A5ED8[idIndex] != 0) {
            D_8008AA70[D_800A5ED8[idIndex]](actor);
        }
    }
    if (mask & 2) {
        if (D_800A5EC0[row] != 0) {
            D_8008AA70[D_800A5EC0[row]](actor);
        }
    }
    if ((mask & 2) && (mask & 1)) {
        if (D_8008AA70[D_8008AB90[row][column]] != 0) {
            D_8008AA70[D_8008AB90[row][column]](actor);
        }
    }
    return 1;
}
typedef struct Game179F30Effect {
    u8 pad0[0x10];
    void *object;
    struct Game179F30Effect *next;
    struct Game179F30Effect *prev;
    s16 kind;
    u8 pad1E[2];
} Game179F30Effect;

typedef struct {
    s16 commandHandler;
    s16 releaseHandler;
    s16 firstChild;
    s16 nextSibling;
} Game179F30EffectKind;

extern void (*D_8008AB58[])(void *);
extern Game179F30EffectKind *D_8008ABE8[];

s32 actorReleaseEffects(void *actor) {
    Game179F30Effect *node;
    Game179F30Effect *next;
    Game179F30EffectKind **entries;

    node = *(Game179F30Effect **)((u8 *)actor + 0x2F4);
    if (node != 0) {
        entries = D_8008ABE8;
        do {
            next = node->next;
            if (entries[node->kind]->releaseHandler != -1) {
                D_8008AB58[entries[node->kind]->releaseHandler](node->object);
            }
            effectNodeDestroy(node);
            node = next;
        } while (node != 0);
    }
    return 1;
}
s32 effectKindContains(s16, s16);
extern s32 (*D_8008AB64[])(void *, s32, s32);

s32 actorEffectsCommand(void *actor, s16 kind, s32 command, s32 commandArg) {
    s32 result;
    Game179F30Effect *node;

    result = 0;
    node = *(Game179F30Effect **)((u8 *)actor + 0x2F4);
    while (node != 0) {
        if (kind == node->kind ||
            effectKindContains(D_8008ABE8[kind]->firstChild, node->kind) != 0) {
            if (D_8008ABE8[node->kind]->commandHandler != -1) {
                result = D_8008AB64[D_8008ABE8[node->kind]->commandHandler](node->object, command, commandArg) != 0 ? 1 : 0;
            }
        }
        node = node->next;
    }
    return result;
}
s32 effectKindContains(s16 rootKind, s16 kind) {
    if (rootKind == -1) {
        return 0;
    }
    if (rootKind == kind) {
        return 1;
    }
    if (effectKindContains(D_8008ABE8[rootKind]->nextSibling, kind) != 0) {
        return 1;
    }
    if (effectKindContains(D_8008ABE8[rootKind]->firstChild, kind) != 0) {
        return 1;
    }
    return 0;
}
void *func_10022EC0(void *, const void *, u32);
s32 func_150C5370(f32 *, s32);
extern f32 D_800A5DE4;
extern f32 D_800A5DE8;
extern f32 D_800A5DEC;
extern f32 D_800A5DF0;

typedef struct {
    void *owner;
    u8 ownerId;
    s8 sp21;
    u8 pad22[2];
    f32 sp24;
    f32 sp28;
    f32 sp2C;
} Game179F30SetupHead;

typedef struct {
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    s8 sp4C;
    u8 pad4D[3];
    f32 sp50;
    s8 sp54;
    u8 pad55[3];
} Game179F30SetupTail;

void func_1514D564(struct127 *actor) {
    Game179F30SetupTail tail;
    s32 object;
    Game179F30SetupHead head;

    head.owner = actor;
    head.ownerId = actor->unique_id;
    head.sp21 = 6;
    tail.sp4C = 1;
    head.sp24 = 0.0f;
    head.sp28 = -180.0f;
    head.sp2C = 77.0f;
    tail.sp34 = D_800A5DE4;
    tail.sp38 = D_800A5DE8;
    tail.sp3C = D_800A5DEC;
    tail.sp40 = actor->x_position;
    tail.sp44 = actor->y_position;
    tail.sp48 = actor->z_position;
    tail.sp54 = 1;
    tail.sp50 = D_800A5DF0;
    object = func_150C5370(&tail.sp34, 0x14);
    if (object != 0) {
        func_10022EC0((void *)(object + 0xC8), (void *)&head.owner, 0x14);
        actorAddEffect(object, (s32)actor, 0x15);
    }
}
/* Raw US callees establish pointer arguments and the stack byte parameters. */
s32 func_15189FF0(void *, void *, void *, u8, u8, u8, u8);
void *lightCreate(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
extern u8 D_800A58D0[];
extern u8 D_800A58E4[];
extern u8 D_800A58F8[];
extern u8 D_800A590C[];

struct225 *lightEffectCreateFollowActorJoint();

typedef struct {
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        f32 sp64;
        f32 sp68;
        void * owner;
        s8 mode;
        u8 ownerId;
        s8 kind;
        u8 pad_73[0x1];
        s8 sp74;
        u8 pad_75[0x1];
        s16 sp76;
        s16 sp78;
        u8 pad_7A[0x2];
        s32 sp7C;
        s32 sp80;
        u8 sp84;
        s8 sp85;
        s8 sp86;
        u8 sp87;
        u8 pad_88[0x8];
        f32 sp90;
        f32 sp94;
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        u8 pad_A8[0xC];
        s32 spB4;
        u8 pad_B8[0x1];
        u8 spB9;
        u8 pad_BA[0x12];
        f32 spCC;
        f32 spD0;
        f32 spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        f32 spE4;
        f32 spE8;
        f32 spEC;
        u8 pad_F0[0x24];
        f32 sp114;
        u8 pad_118[0x8];
        s8 sp120;
        s8 sp121;
        s8 sp122;
        s8 sp123;
} Game179F30D64CSetup;

void func_1514D64C(struct127 *actor) {
    s32 allocated;
    Game179F30D64CSetup setup;

    setup.sp74 = 3;
    setup.sp7C = 0;
    setup.sp80 = 0;
    setup.spB4 = 0x12012;
    setup.sp78 = 0;
    setup.spB9 = 0xFF;
    setup.sp84 = 0xFF;
    setup.sp85 = 0;
    setup.sp86 = 0;
    setup.sp87 = 0xFF;
    setup.sp76 = 0x401;
    setup.sp90 = 0.0f;
    setup.sp94 = 0.0f;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spCC = 28.0f;
    setup.spD0 = 28.0f;
    setup.spDC = 0.5f;
    setup.spE0 = 0.5f;
    setup.spD4 = 4.0f;
    setup.spD8 = 17.0f;
    setup.spE4 = 0.75f;
    setup.spE8 = 0.25f;
    setup.spEC = 0.000001f;
    setup.ownerId = actor->unique_id;
    setup.owner = actor;
    setup.sp54 = 0.0f;
    setup.sp58 = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp64 = 0.0f;
    setup.mode = 0x2B;
    setup.sp120 = 0;
    setup.sp121 = 0;
    setup.sp122 = 0;
    setup.sp123 = 0;
    setup.kind = 1;
    setup.sp5C = 25.0f;
    setup.sp68 = 75.0f;
    setup.sp114 = 1.0f;
    allocated = func_15189FF0(&setup.sp74, &setup.spCC, &setup.sp54, 2, 0U, 0U, 0U);
    actorAddEffect(allocated, (s32)actor, 9);
    setup.sp74 = 3;
    setup.sp7C = 0;
    setup.sp80 = 0;
    setup.spB4 = 0x12012;
    setup.sp78 = 0;
    setup.spB9 = 0xFF;
    setup.sp84 = 0xFF;
    setup.sp85 = 0;
    setup.sp86 = 0;
    setup.sp87 = 0xFF;
    setup.sp76 = 0x401;
    setup.spCC = 30.0f;
    setup.spD0 = 30.0f;
    setup.spD4 = 10.0f;
    setup.spDC = 0.8f;
    setup.spE0 = 0.8f;
    setup.sp90 = 0.0f;
    setup.sp94 = 0.0f;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spE4 = 0.6f;
    setup.spE8 = 0.6f;
    setup.spD8 = 16.0f;
    setup.spEC = 0.000001f;
    setup.ownerId = actor->unique_id;
    setup.owner = actor;
    setup.mode = 5;
    setup.sp120 = 0;
    setup.sp121 = 0;
    setup.sp122 = 0;
    setup.sp123 = 0;
    setup.kind = 0;
    setup.sp58 = 10.0f;
    setup.sp54 = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp5C = -70.0f;
    setup.sp64 = 20.0f;
    setup.sp68 = -140.0f;
    setup.sp114 = 1.0f;
    allocated = func_15189FF0(&setup.sp74, &setup.spCC, &setup.sp54, 2, 0U, 0U, 0U);
    actorAddEffect(allocated, (s32)actor, 0xA);
    lightEffectCreateFollowActorJoint(actor, 5, &setup.sp54, 2, 0x12C, 0x28, 0xFF, 0, 0, 0xFF, 0, 1, 0, 0, 0xFF, 1);
}

void func_1514D96C(s32 unused) {

}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
} Game179F30LargePacket;

u8 *func_15158BD0();

void func_1514D978(s32 actor) {
    Game179F30LargePacket packet;
    s32 object;

    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    packet.field_10 = 12.0f;
    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_1C = 0;
    object = (s32) func_15158BD0(actor, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        actorAddEffect(object, actor, 0x13);
    }
}

void func_1514D9F4(s32 actor) {
    func_1514D978(actor);
    actorAddEffect((s32) actorCurveFollowCreate((void *) actor, 20.0f, 0), actor, 0x14);
}

typedef struct Game179F30Packet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 pad10[4];
    s32 field_14;
    s32 field_18;
} Game179F30Packet;

void func_1514DA38(s32 actor) {
    s32 object;
    Game179F30Packet packet;

    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    object = (s32) func_15158BD0(actor, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        actorAddEffect(object, actor, 0x13);
    }
}

typedef struct Game179F30SmallPacket {
    s32 field_0;
    s32 field_4;
} Game179F30SmallPacket;

void func_1514DAA4(s32 actor) {
    s32 object;

    ((struct127 *)actor)->hiddenPartMask |= 2;
    {
        Game179F30SmallPacket packet;
        packet.field_0 = 0;
        packet.field_4 = 0;
        object = (s32) func_15158BD0(actor, 1, sizeof(packet));
        if (object != 0) {
            func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
            actorAddEffect(object, actor, 0x13);
        }
    }
}

void func_1514DB18(s32 actor) {
    s32 object;

    object = (s32) func_15158BD0(actor, 1, 0);
    if (object != 0) {
        actorAddEffect(object, actor, 0x13);
    }
}
void func_1514DB58(s32 unused) {

}
void func_1514F194(void *);

void func_1514DB64(void *actor) {
    if (currentLevel == 0x14) {
        func_151B2060(actor);
    }
}
void func_1514DB98(void *actor) {
    func_1514F194(actor);
}
extern u8 D_800A58A0[];

void func_1514DBB8(void *actor) {
    lightEffectCreateFollowActorJoint(actor, 2, D_800A58A0, 2, 0x12C, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

void func_1514DC38(void *actor) {
    func_1500EE18(actor, 0xFF, 1);
}

void func_1514DC5C(void *actor) {
    func_151D0F60(actor, 0, 0xFF, 1);
}
void func_1514DC84(struct127 *actor) {
    actor->hiddenPartMask |= 2;
}
void func_1514DC98(struct127 *actor) {
    actor->hiddenPartMask |= 0x710;
}

s32 actorStartActionList(s32, s32, f32, s32);

/* Descriptive role: actor_request_attachment_actions_35_and_68.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void actorRequestAttachmentActions(struct127 *parentActor) {
    parentActor->unk9C = 0x6000;
    actorStartActionList((s32)parentActor, ACTION_SELECTOR_35, 1.0f, 0);
    actorStartActionList((s32)parentActor, ACTION_SELECTOR_68, 1.0f, 0);
}
void func_1514DCF4(struct127 *actor) {
    struct126 *playerData;

    playerData = actor->playerData;
    if (playerData != 0) {
        playerData->unk94 = 1;
    }
    actorStartActionList((s32)actor, 0x17, 1.0f, 0);
}
void func_1514DD2C(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DD4C(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DD6C(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DD8C(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DDAC(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DDCC(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DDEC(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DE0C(void *actor) {
    actorRequestAttachmentActions(actor);
}
void func_1514DE2C(s32 unused) {

}
void func_1514DE38(s32 unused) {

}
void func_1514DE44(s32 unused) {

}
extern void *gameFlags;

void func_1514DE50(void *actor) {
    if (*(u8 *)((u8 *)gameFlags + 0x11) & 8) {
        actorRequestAttachmentActions(actor);
    }
}
void func_1514DE88(s32 unused) {

}
s32 lightEffectCreateActorRay(s32, u8, void *, void *, f32, u8, s16, s32, s32, s32, s32, u8, u8, u8, u8, s32);
extern u8 D_800A58AC[];
extern u8 D_800A58B8[];
extern u8 D_800A58C4[];
extern f32 D_800A5E04;
extern u8 levelJustLoaded;

void func_1514DE94(s32 actor) {
    void *effect;

    lightEffectCreateActorRay(actor, 0xC, D_800A58AC, D_800A58B8, D_800A5E04,
                  2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 0, 1, 1, 0xFF, 1);
    effect = (void *)actorStartActionList(actor, 0x3C, 1.0f, 0);
    if (levelJustLoaded == 0) {
        *(s32 *)((u8 *)effect + 0x38) = 0x960;
    }
    effect = lightEffectCreateFollowActorJoint((void *)actor, 0, D_800A58C4, 2, 0x12C,
                           0xB, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0,
                           0xFF, 1);
    actorAddEffect((s32)effect, actor, 0x19);
}
/* Call context: findActorIndexByUniqueId: unique active project prototype */

void func_1514DFD0(struct127 *actor) {
    actor->linkedActorSlot = findActorIndexByUniqueId(9U) + 1;
    actor->unk101 |= 0x34;
}
extern f32 D_800A5E08;
extern f32 D_800A5E0C;

typedef struct {
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    void *owner;
    s8 mode;
    u8 ownerId;
    s8 kind;
    u8 pad_4B[0x1];
    s8 sp4C;
    u8 pad_4D[0x1];
    s16 sp4E;
    s16 sp50;
    u8 pad_52[0x2];
    s32 sp54;
    s32 sp58;
    u8 sp5C;
    u8 sp5D;
    s8 sp5E;
    u8 sp5F;
    u8 pad_60[0x8];
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    f32 sp7C;
    u8 pad_80[0xC];
    s32 sp8C;
    u8 pad_90[0x1];
    u8 sp91;
    u8 pad_92[0x12];
    f32 spA4;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC4;
    u8 pad_C8[0x24];
    f32 spEC;
    u8 pad_F0[0x8];
    s8 spF8;
    s8 spF9;
    s8 spFA;
    s8 spFB;
    u8 pad_FC[4];
} Game179F30EffectSetup;

void func_1514E00C(struct127 *actor) {
    Game179F30EffectSetup setup;

    setup.sp4C = 3;
    setup.sp54 = 0;
    setup.sp58 = 0;
    setup.sp8C = 0x12002;
    setup.sp50 = 0;
    setup.sp91 = 0xFF;
    setup.sp5C = 0xFF;
    setup.sp5D = 0x8E;
    setup.sp5E = 0x19;
    setup.sp5F = 0xFF;
    setup.sp4E = 0x401;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp70 = 0.0f;
    setup.sp74 = 0.0f;
    setup.sp78 = 0.0f;
    setup.sp7C = 0.0f;
    setup.spA4 = 20.0f;
    setup.spA8 = 20.0f;
    setup.spAC = 20.0f;
    setup.spB0 = 20.0f;
    setup.spB4 = 0.0f;
    setup.spB8 = 0.0f;
    setup.spBC = 0.5f;
    setup.spC0 = 0.5f;
    setup.spC4 = D_800A5E08;
    setup.ownerId = actor->unique_id;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.owner = actor;
    setup.mode = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.kind = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = D_800A5E0C;
    setup.spEC = 1.0f;
    actorAddEffect(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32) actor, 6);
    func_151D74B0(actor, 5, -1, 0xFF, 1);
}

extern f32 D_800A5E10;
extern f32 D_800A5E14;

void func_1514E194(struct127 *actor) {
    Game179F30EffectSetup setup;

    setup.sp4C = 3;
    setup.sp54 = 0;
    setup.sp58 = 0;
    setup.sp8C = 0x12002;
    setup.sp50 = 0;
    setup.sp91 = 0xFF;
    setup.sp5C = 0xFF;
    setup.sp5D = 0x8E;
    setup.sp5E = 0x19;
    setup.sp5F = 0xFF;
    setup.sp4E = 0x401;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp70 = 0.0f;
    setup.sp74 = 0.0f;
    setup.sp78 = 0.0f;
    setup.sp7C = 0.0f;
    setup.spA4 = 16.0f;
    setup.spA8 = 16.0f;
    setup.spAC = 16.0f;
    setup.spB0 = 16.0f;
    setup.spB4 = 0.0f;
    setup.spB8 = 0.0f;
    setup.spBC = 0.5f;
    setup.spC0 = 0.5f;
    setup.spC4 = D_800A5E10;
    setup.ownerId = actor->unique_id;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.owner = actor;
    setup.mode = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.kind = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = D_800A5E14;
    setup.spEC = 1.0f;
    actorAddEffect(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32) actor, 6);
    func_151D74B0(actor, 5, -1, 0xFF, 1);
}

extern f32 D_800A5E18;
extern f32 D_800A5E1C;

void func_1514E31C(struct127 *actor) {
    struct {
        f32 sp5C;
        f32 sp60;
        f32 sp64;
        f32 sp68;
        f32 sp6C;
        f32 sp70;
        void *owner;
        s8 mode;
        u8 ownerId;
        s8 kind;
        u8 pad_7B[0x1];
        s8 sp7C;
        u8 pad_7D[0x1];
        s16 sp7E;
        s16 sp80;
        u8 pad_82[0x2];
        s32 sp84;
        s32 sp88;
        u8 sp8C;
        u8 sp8D;
        s8 sp8E;
        u8 sp8F;
        u8 pad_90[0x8];
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        f32 spA8;
        f32 spAC;
        u8 pad_B0[0xC];
        s32 spBC;
        u8 pad_C0[0x1];
        u8 spC1;
        u8 pad_C2[0x12];
        f32 spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        f32 spE4;
        f32 spE8;
        f32 spEC;
        f32 spF0;
        f32 spF4;
        u8 pad_F8[0x24];
        f32 sp11C;
        u8 pad_120[0x8];
        s8 sp128;
        s8 sp129;
        s8 sp12A;
        s8 sp12B;
        u8 pad_12C[4];
    } setup;

    setup.sp7C = 3;
    setup.sp84 = 0;
    setup.sp88 = 0;
    setup.spBC = 0x2012;
    setup.sp80 = 0;
    setup.spC1 = 0xFF;
    setup.sp8C = 0xFF;
    setup.sp8D = 0xE6;
    setup.sp8E = 0;
    setup.sp8F = 0xFF;
    setup.sp7E = 0x401;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spA8 = 0.0f;
    setup.spAC = 0.0f;
    setup.spD4 = 45.0f;
    setup.spE0 = 45.0f;
    setup.spE4 = 0.5f;
    setup.spE8 = 0.5f;
    setup.spF0 = 0.0f;
    setup.spD8 = 55.0f;
    setup.spDC = 25.0f;
    setup.spEC = D_800A5E18;
    setup.spF4 = D_800A5E1C;
    setup.ownerId = actor->unique_id;
    setup.sp5C = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.owner = actor;
    setup.mode = 0xC;
    setup.sp128 = 0;
    setup.sp129 = 0;
    setup.sp12A = 0;
    setup.sp12B = 0;
    setup.kind = 2;
    setup.sp64 = 100.0f;
    setup.sp70 = 600.0f;
    setup.sp11C = 1.0f;
    actorAddEffect(func_15189FF0(&setup.sp7C, &setup.spD4, &setup.sp5C, 2, 3U, 0U, 0U), (s32) actor, 7);
    {
        f32 effect_position[3];

        effect_position[0] = 0.0f;
        effect_position[1] = 0.0f;
        effect_position[2] = 150.0f;
        lightEffectCreateFollowActorJoint(actor, 0xC, effect_position, 2, 0x12C, 0x28, 0xFF, 0xB5, 0, 0xFF, 0, 2, 0, 0, 0xFF, 1);
    }
}

void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);

void func_1514E508(s32 actor) {
    s32 positionAddress;

    actorAddEffect((s32) func_1518D1C0(actor, 5, 0, 1, 0xFF, 1, D_800A58D0), actor, 0xD);
    positionAddress = actor + 0x14;
    actorAddEffect((s32) lightCreate(-0x8000, positionAddress >> 0x10, positionAddress & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), actor, 0x18);
}



void func_1514E5B8(s32 actor) {
    s32 positionAddress;

    actorAddEffect((s32) func_1518D1C0(actor, 5, 0, 1, 0xFF, 1, D_800A58E4), actor, 0xD);
    positionAddress = actor + 0x14;
    actorAddEffect((s32) lightCreate(-0x8000, positionAddress >> 0x10, positionAddress & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), actor, 0x18);
}



void func_1514E668(s32 actor) {
    s32 positionAddress;

    actorAddEffect((s32) func_1518D1C0(actor, 5, 0, 1, 0xFF, 1, D_800A58F8), actor, 0xD);
    positionAddress = actor + 0x14;
    actorAddEffect((s32) lightCreate(-0x8000, positionAddress >> 0x10, positionAddress & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), actor, 0x18);
}



void func_1514E718(s32 actor) {
    s32 positionAddress;

    actorAddEffect((s32) func_1518D1C0(actor, 5, 0, 1, 0xFF, 1, D_800A590C), actor, 0xE);
    positionAddress = actor + 0x14;
    actorAddEffect((s32) lightCreate(-0x8000, positionAddress >> 0x10, positionAddress & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), actor, 0x18);
}


extern u8 D_800A5920;

void func_1514E7C8(s32 actor) {
    void *object;

    object = func_1518D1C0(actor, 7, 0, 1, 0xFF, 1, &D_800A5920);
    actorAddEffect((s32)object, actor, 0xF);
}
void func_1514E824(s32 unused) {

}

void func_1514E830(void *object) {
    effectNodeDestroy(object);
}

void func_1514E850(void *object) {
    func_1518E308(object);
    effectNodeDestroy(object);
}

void func_1514E87C(void *object) {
    lightListRemove(object);
}
s32 effectCommandSetActive(void *object, s32 command, s32 commandArg) {
    s32 flags;

    switch (command) {
    case 0:
        flags = *(s32 *)((u8 *)object + 0x10);
        if (flags & 1) {
            *(s32 *)((u8 *)object + 0x10) = flags & ~1;
        } else {
            *(s32 *)((u8 *)object + 0x10) = flags | 1;
        }
        break;
    case 2:
        *(s32 *)((u8 *)object + 0x10) &= ~1;
        break;
    case 1:
        *(s32 *)((u8 *)object + 0x10) |= 1;
        break;
    default:
        return 0;
    }
    return 1;
}

s32 func_1514E920(s32 object, s32 command, s32 commandArg) {
    s32 flags;
    s32 state;
    s32 subObject;

    state = object + 0x110;
    switch (command) {
        case 0:
            flags = *(s32 *)(object + 0x10);
            if (flags & 1) {
                *(s32 *)(object + 0x10) = flags & ~1;
                subObject = *(s32 *)(state + 0x44);
                if (subObject != 0) {
                    *(s8 *)(subObject + 0x30) = 0;
                }
            } else {
                *(s32 *)(object + 0x10) = flags | 1;
            }
            break;
        case 2:
            *(s32 *)(object + 0x10) &= ~1;
            subObject = *(s32 *)(state + 0x44);
            if (subObject != 0) {
                *(s8 *)(subObject + 0x30) = 0;
            }
            break;
        case 1:
            *(s32 *)(object + 0x10) |= 1;
            break;
        default:
            return effectCommandSetActive((void *)object, command, commandArg);
    }
    return 1;
}
void func_1514E9DC(s32 object, s32 command, s32 commandArg) {
    func_1514E920(object, command, commandArg);
}
void func_1514E9FC(void *object, s32 command, s32 commandArg) {
    effectCommandSetActive(object, command, commandArg);
}
void func_1518E37C(void *, u8);

s32 func_1514EA1C(void *object, s32 command, s32 commandArg) {
    switch (command) {
        case 3:
            if (*(u8 *)((u8 *)object + 0x22) == 2) {
                func_1518E37C(object, 3);
            } else {
                func_1518E37C(object, 2);
            }
            break;
        case 4:
            func_1518E37C(object, 3);
            break;
        case 5:
            func_1518E37C(object, 2);
            break;
        case 6:
            if (*(u8 *)((u8 *)object + 0x22) == 2) {
                func_1518E37C(object, 5);
            } else {
                func_1518E37C(object, 2);
            }
            break;
        case 7:
            func_1518E37C(object, 5);
            break;
        case 8:
            func_1518E37C(object, 2);
            break;
        case 9:
            if (*(u8 *)((u8 *)object + 0x22) == 2) {
                func_1518E37C(object, 6);
            } else {
                func_1518E37C(object, 2);
            }
            break;
        case 10:
            func_1518E37C(object, 6);
            break;
        case 11:
            func_1518E37C(object, 2);
            break;
        case 12:
            func_1518E37C(object, 2);
            break;
        default:
            return effectCommandSetActive(object, command, commandArg);
    }
    return 1;
}
void func_1514EB6C(void *object, s32 command, s32 commandArg) {
    effectCommandSetActive(object, command, commandArg);
}
s32 func_1514EB8C(s32 object, s32 command, s32 commandArg) {
    return 1;
}
Game179F30Effect *effectNodeAlloc(void *object, s16 kind, s32 extraSize) {
    Game179F30Effect *effect;

    effect = func_15167A68(0x24, 1, extraSize + sizeof(Game179F30Effect), 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->object = object;
    effect->next = 0;
    effect->prev = 0;
    effect->kind = kind;
    return effect;
}
s32 actorAddEffect(s32 object, s32 actor, s16 kind) {
    Game179F30Effect *node;
    s16 releaseHandler;

    node = 0;
    if (object != 0) {
        node = effectNodeAlloc((void *)object, kind, 0);
        if (node != 0) {
            node->next = *(Game179F30Effect **)((u8 *)actor + 0x2F4);
            *(Game179F30Effect **)((u8 *)actor + 0x2F4) = node;
            node->prev = 0;
            if (node->next != 0) {
                node->next->prev = node;
            }
        } else {
            releaseHandler = D_8008ABE8[kind]->releaseHandler;
            if (releaseHandler != -1) {
                D_8008AB58[releaseHandler]((void *)object);
            } else {
                effectNodeDestroy((void *)object);
            }
        }
    }
    return (s32)node;
}
s32 effectListFindByKind(void *head, s16 kind, void **foundNode) {
    s32 found;
    Game179F30Effect *node;
    Game179F30Effect *next;

    found = 0;
    node = head;
    while ((node != 0) && (found == 0)) {
        next = node->next;
        if (kind == node->kind) {
            found = 1;
        } else {
            node = next;
        }
    }
    if (foundNode != 0) {
        *foundNode = node;
    }
    return found;
}
s32 effectListFindByObject(void *head, void *object, void **foundNode) {
    s32 found;
    Game179F30Effect *node;
    Game179F30Effect *next;

    found = 0;
    node = head;
    while ((node != 0) && (found == 0)) {
        next = node->next;
        if (object == node->object) {
            found = 1;
        } else {
            node = next;
        }
    }
    if (foundNode != 0) {
        *foundNode = node;
    }
    return found;
}
s32 actorRemoveEffectNode(Game179F30Effect *node, void *actor) {
    s32 object;
    Game179F30Effect *nextNode;
    Game179F30Effect *prevNode;

    if (node == *(Game179F30Effect **)((u8 *)actor + 0x2F4)) {
        *(Game179F30Effect **)((u8 *)actor + 0x2F4) = node->next;
    }
    nextNode = node->next;
    if (nextNode != 0) {
        nextNode->prev = node->prev;
    }
    prevNode = node->prev;
    if (prevNode != 0) {
        prevNode->next = node->next;
    }
    object = (s32)node->object;
    effectNodeDestroy(node);
    return object;
}
/* Call context: actorRemoveEffectNode: unique active project prototype */

void actorRemoveEffectsByObject(void *object, void *actor) {
    s32 matched;
    Game179F30Effect *node;

    node = *(Game179F30Effect **)((u8 *)actor + 0x2F4);
    {
        void *foundNode = 0;
        u8 loop_flag;
        do {
            matched = effectListFindByObject(node, object, &foundNode);
            loop_flag = matched; // FAKE: u8 copy of the call result steers the andi 0xFF in the branch delay slot
            if (matched != 0) {
                node = ((Game179F30Effect *)foundNode)->next;
                actorRemoveEffectNode(foundNode, actor);
            }
        } while (loop_flag != 0);
    }
}
void *effectOwnerTrackerCreate(void *, s32, u8, s32);

void func_1514EE70(struct127 *actor) {
    struct {
        void *owner;
        u8 ownerId;
        u8 field_5;
        s16 field_6;
    } packet;
    void *object;

    packet.owner = actor;
    packet.ownerId = actor->unique_id;
    packet.field_5 = 0;
    packet.field_6 = 0x12C;
    object = effectOwnerTrackerCreate(&packet, 0, 0xFF, 1);
    actorAddEffect((s32)object, (s32)actor, 0x16);
}
extern Vec3i D_800A5934, D_800A5940, D_800A594C;

typedef struct {
    u8 spC4;
    u8 spC5;
    s16 spC6;
    s16 spC8;
    u8 padCA[2];
    s32 spCC;
    s32 spD0;
    u8 spD4;
    u8 spD5;
    u8 spD6;
    u8 spD7;
    f32 spD8;
    f32 spDC;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    f32 spFC;
    f32 sp100;
    s32 sp104;
    u8 sp108;
    u8 sp109;
    u8 sp10A;
    u8 sp10B;
    s32 sp10C;
    u8 sp110;
    u8 pad111[3];
    s32 sp114;
    s16 sp118;
    s16 sp11A;
} Game179F30EECCEmitter;

typedef struct {
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    f32 sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    u8 pad8C[0x24];
    f32 spB0;
    u8 padB4[8];
    u8 spBC;
    u8 spBD;
    u8 spBE;
    u8 spBF;
    u8 kindC0;
    u8 padC1[3];
} Game179F30EECCParticle;

typedef struct {
    Vec3i first;
    Vec3i second;
    void *owner;
    u8 mode;
    u8 ownerId;
    u8 kind;
    u8 pad1F;
} Game179F30EECCAttachment;

void func_1514EECC(struct127 *actor) {
    struct225 *effect;

    effect = lightEffectCreateFollowActorJoint(actor, 1, &D_800A5934, 2, 0x12C, 2, 0xFF, 0, 0, 0xFF, 0, 3, 0, 0, 0xFF, 1);
    actorAddEffect((s32)effect, (s32)actor, 0x19);
    {
        Game179F30EECCEmitter emitter;
        Game179F30EECCParticle particle;
        Game179F30EECCAttachment attachment;

        emitter.spC4 = 0x69;
        emitter.sp104 = 0x04ED200A;
        emitter.spC8 = 0x12C;
        emitter.spCC = 0;
        emitter.spD0 = 0;
        emitter.sp109 = 0xFF;
        emitter.spD4 = 0xFF;
        emitter.spD5 = 0;
        emitter.spD6 = 0;
        emitter.spD7 = 0xFF;
        emitter.spC6 = 0x4403;
        emitter.spE0 = 0.0f;
        emitter.spE4 = 0.0f;
        emitter.spE8 = 0.0f;
        emitter.spEC = 0.0f;
        emitter.spF0 = 0.0f;
        emitter.spF4 = 0.0f;
        emitter.spC5 = 3;
        emitter.spDC = 100.0f;
        emitter.spD8 = 100.0f;
        emitter.spF8 = 1.0f;
        emitter.spFC = 1.0f;
        emitter.sp100 = 1.0f;
        emitter.sp108 = 0xFF;
        emitter.sp10A = 0;
        emitter.sp10B = 6;
        emitter.sp10C = 0;
        emitter.sp110 = 0xFF;
        emitter.sp114 = 0;
        emitter.sp118 = 1;
        emitter.sp11A = 0xFF;
        particle.sp6C = 95.0f;
        particle.sp68 = 95.0f;
        particle.sp74 = 65.0f;
        particle.sp70 = 65.0f;
        particle.sp78 = 0.15f;
        particle.sp7C = 0.15f;
        particle.sp80 = 0.7f;
        particle.sp84 = 0.4f;
        particle.sp88 = 0.000001f;
        attachment.ownerId = actor->unique_id;
        attachment.owner = actor;
        attachment.first = D_800A5940;
        attachment.second = D_800A594C;
        attachment.mode = 1;
        particle.spBC = 0;
        particle.spBD = 0;
        particle.spBE = 0;
        particle.spBF = 0;
        particle.spB0 = 1.0f;
        attachment.kind = 3;
        func_15189FF0(&emitter, &particle, &attachment, 2, 0U, 0U, 0U);
    }
}
void func_1514F110(void *actor) {
    func_1514F194(actor);
}
typedef struct {
    u8 pad_0[9];
    u8 field_9;
} Game179F30Mode;

typedef struct {
    u8 pad_0[0x14];
    Game179F30Mode *field_14;
} Game179F30ModeState;


s32 func_1514F130(Game179F30ModeState *object, s32 command, s32 commandArg) {
    switch (command) {
        case 0xD:
            object->field_14->field_9 = 0;
            break;
        case 0xE:
            object->field_14->field_9 = 1;
            break;
        default:
            return effectCommandSetActive(object, command, commandArg);
    }
    return 1;
}
void func_151BB044(void *);
void func_151BC074(s32);
void func_151BD2F8(void *, s32, s32);
void *func_151B9F00(void *, u8, s32);
extern u8 D_800A5958;
extern u8 D_800A5964;

void func_1514F194(void *actor) {
    void *effect;

    func_151D0F60(actor, 1, 0xFF, 1);
    func_151D0F60(actor, 2, 0xFF, 1);
    func_151BB044(actor);
    if (multiplayerActive == 0) {
        func_151BC074((s32)actor);
    }
    func_151BD2F8(actor, 0xFF, 1);
    func_151B9F00(actor, 0xFF, 1);
    lightEffectCreateFollowActorJoint(actor, 1, &D_800A5958, 2,
                   0x12C, 0xC, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0, 0xFF, 1);
    effect = lightEffectCreateFollowActorJoint(actor, 1, &D_800A5964, 2,
                            0x12C, 0xF, 0xFF, 0, 0, 0xFF, 1, -1, 0, 0, 0xFF, 1);
    if (effect != 0) {
        actorAddEffect((s32)effect, (s32)actor, 0x19);
    }
}
extern s32 D_800A5970[];
extern s32 D_800A597C[];
extern f32 D_800A5E58;

typedef struct {
    s32 first;
    s32 second;
    s32 third;
} Game179F30Vec3;

void func_1514F308(s32 actor) {
    Game179F30Vec3 firstPoint;
    Game179F30Vec3 secondPoint;

    firstPoint = *(Game179F30Vec3 *)D_800A5970;
    secondPoint = *(Game179F30Vec3 *)D_800A597C;
    lightEffectCreateActorRay(actor, 5, &firstPoint, &secondPoint, D_800A5E58, 2, 0x12C, 0xFF,
        0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
}
typedef struct Game179F30F3CCPacket {
    void *actor;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game179F30F3CCPacket;

void func_1514F3CC(struct127 *actor) {
    Game179F30F3CCPacket packet;
    void *object;

    packet.actor = actor;
    packet.type = actor->unique_id;
    packet.value = 0.0f;
    object = effectTimedCreate(0x12C, -1, 0x3A, -1, 0, 0x2B, 0xC, 0xFF, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0x28, &packet, 0xC);
    }
}
extern u8 D_800A5988;

void func_1514F44C(s32 actor) {
    void *object;

    object = func_1518D1C0(actor, 5, 0, 1, 0xFF, 1, &D_800A5988);
    actorAddEffect((s32)object, actor, 0xD);
}
void func_1514F4A8(void *actor) {
    func_151D74B0(actor, 1, -1, 0xFF, 1);
}
void func_1514F4D8(void *actor) {
    func_151D74B0(actor, 2, 1, 0xFF, 1);
}
void func_1514F508(void *actor) {
    func_151D74B0(actor, 3, 0, 0xFF, 1);
}
void func_1514F538(void *actor) {
    func_151D74B0(actor, 4, -1, 0xFF, 1);
}
void func_150C4120(u8 *, s16, u8, s32);

void func_1514F568(void *actor) {
    func_150C4120(actor, -1, 0xFF, 1);
}
void func_1501175C(void *, s32, s32);

void func_1514F590(void *actor) {
    func_1501175C(actor, 0xFF, 1);
    func_15011A78(actor, 0xFF, 1);
}

typedef struct Game179F30EffectPacket {
    s32 field_0;
    f32 field_4;
    struct127 *actor;
    u8 type;
    u8 padD[3];
    f32 field_10;
    s16 field_14;
    s16 field_16;
    u8 field_18;
} Game179F30EffectPacket;

extern f32 D_800A5E5C;
void *trailEmitterCreate(Game179F30EffectPacket *, u8, s32);

void func_1514F5CC(struct127 *actor) {
    Game179F30EffectPacket packet;

    packet.field_0 = 0;
    packet.actor = actor;
    packet.field_4 = 0.0f;
    packet.type = actor->unique_id;
    packet.field_10 = D_800A5E5C;
    packet.field_14 = 0x14;
    packet.field_16 = 0x12C;
    packet.field_18 = 4;
    trailEmitterCreate(&packet, 0xFF, 1);
}

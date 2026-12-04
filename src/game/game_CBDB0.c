#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CBDB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509E900
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct T1ACBDB0Args {
    s32 pad0[2];
    s32 first;
    s32 second;
    s32 third;
} T1ACBDB0Args;

typedef union GameCBDB0Value {
    s32 i;
    f32 f;
} GameCBDB0Value;

typedef struct T1ACBDB0Object {
    f32 x0;
    f32 x4;
    f32 x8;
    u8 padC[4];
    s16 field10;
    s16 field12;
    s16 field14;
    u8 pad16[0x22];
    s32 field38;
    s32 field3C;
    u8 pad40[0xF];
    u8 flags4F;
    u8 pad50[0xA];
    s16 field5A;
    s16 field5C;
    s16 field5E;
    f32 field60;
    f32 field64;
    f32 field68;
    u8 pad6C[2];
    u8 field6E;
    u8 field6F;
    u8 pad70[2];
    u8 field72;
    u8 flags73;
    u8 pad74[4];
    s32 field78;
    GameCBDB0Value values[3];
    s16 field88;
    u8 field8A;
    u8 pad8B[7];
    u8 field92;
} T1ACBDB0Object;

typedef struct T1ACBDB0Entry {
    s32 a;
    s32 b;
    s32 c;
} T1ACBDB0Entry;

extern T1ACBDB0Entry D_80088C90[];
s32 findPathNodeById(s32);
s32 getPathNodePosition(s32, f32 *, f32 *, f32 *);
void func_150E4928(T1ACBDB0Object *);
void func_15173C90(s32, s32, s32);

s32 func_1509E900(s32 arg0, s32 arg1, T1ACBDB0Args *arg2) {
    T1ACBDB0Object *object;
    f32 x;
    f32 y;
    f32 z;
    s32 pad;

    object = placedObjectFindById(arg0);
    if (object == NULL) {
        return 0;
    }
    switch (arg1) {
    case 0:
        object->field6E = 0;
        if (object->field38 != 0) {
            object->field6F |= 0xF;
        }
        return 1;
    case 1:
        object->field6E = 1;
        return 1;
    case 2:
        if (arg2->first != 0x7FFFFFFF) {
            object->field10 = arg2->first;
        }
        if (arg2->second != 0x7FFFFFFF) {
            object->field12 = arg2->second;
        }
        if (arg2->third != 0x7FFFFFFF) {
            object->field14 = arg2->third;
        }
        return 1;
    case 12: {
        s32 id;

        id = findPathNodeById(arg2->first);
        if (id != -1) {
            getPathNodePosition(id, &x, &y, &z);
            object->field10 = (s32)x;
            object->field12 = arg2->second + (s16)y;
            object->field14 = (s32)z;
        }
        return 1;
    }
    case 3:
        if (2013265920.0f != (f32)arg2->first) {
            object->values[0].f = (f32)arg2->first / 65536.0f;
        }
        if (2013265920.0f != (f32)arg2->second) {
            object->values[1].f = (f32)arg2->second / 65536.0f;
        }
        if (2013265920.0f != (f32)arg2->third) {
            object->values[2].f = (f32)arg2->third / 65536.0f;
        }
        return 1;
    case 4:
        if (arg2->first != 0x7FFFFFFF) {
            object->values[0].i = arg2->first;
        }
        if (arg2->second != 0x7FFFFFFF) {
            object->values[1].i = arg2->second;
        }
        if (arg2->third != 0x7FFFFFFF) {
            object->values[2].i = arg2->third;
        }
        return 1;
    case 5:
        object->field3C = arg2->first;
        return 1;
    case 6:
        object->flags73 &= ~3;
        object->flags73 |= arg2->first & 3;
        return 1;
    case 7:
        if (arg2->first != 0) {
            object->flags73 |= 4;
        } else {
            object->flags73 &= ~4;
        }
        return 1;
    case 8:
        object->field3C &= 0xFFFF;
        object->field3C |= arg2->first << 16;
        object->values[0].i = arg2->second;
        return 1;
    case 9:
        func_150E4928(object);
        return 0;
    case 10:
        object->field38 = D_80088C90[arg2->first].a;
        object->field78 = D_80088C90[arg2->first].b;
        object->field92 = D_80088C90[arg2->first].c;
        break;
    case 11:
        func_15173C90(arg2->first, arg2->second, object->field72);
        return 0;
    case 13:
        object->flags4F = arg2->first | (object->flags4F & ~arg2->second);
        break;
    case 14:
        if (arg2->first != 0x7FFFFFFF) {
            object->field5A = arg2->first;
        }
        if (arg2->second != 0x7FFFFFFF) {
            object->field5C = arg2->second;
        }
        if (arg2->third != 0x7FFFFFFF) {
            object->field5E = arg2->third;
        }
        break;
    case 15:
        if (arg2->first != 0x7FFFFFFF) {
            object->field60 = (f32)arg2->first;
        }
        if (arg2->second != 0x7FFFFFFF) {
            object->field64 = (f32)arg2->second;
        }
        if (arg2->third != 0x7FFFFFFF) {
            object->field68 = (f32)arg2->third;
        }
        break;
    case 16:
        if (arg2->first != 0x7FFFFFFF) {
            object->x0 = (f32)arg2->first;
        }
        if (arg2->second != 0x7FFFFFFF) {
            object->x4 = (f32)arg2->second;
        }
        if (arg2->third != 0x7FFFFFFF) {
            object->x8 = (f32)arg2->third;
        }
        break;
    case 17:
        object->field88 = arg2->first;
        break;
    case 18:
        object->field8A = arg2->first;
        break;
    }
    return 0;
}
typedef struct GameCBDB0Object {
    u8 pad0[8];
    f32 x;
    u8 padC[4];
    s16 field10, field12, field14;
    u8 pad16[0x26];
    s32 field3C;
    u8 pad40[0xF];
    u8 flags4F;
    u8 pad50[0x1E];
    u8 field6E;
    u8 pad6F[4];
    u8 flags73;
    u8 pad74[8];
    GameCBDB0Value values[3];
} GameCBDB0Object;

typedef struct GameCBDB0Actor {
    s32 id;
    u8 pad4[0x328];
} GameCBDB0Actor;

typedef struct GameCBDB0Query {
    s32 args[3];
} GameCBDB0Query;

s32 findActorIndexBySpawnIndex(s32);
s32 placedObjectFirstActorMaskIndex(GameCBDB0Object *);
s32 placedObjectTestActorMask(GameCBDB0Object *, s32);
extern GameCBDB0Actor actors[];

s32 func_1509ED74(s32 arg0, s32 arg1, GameCBDB0Query *arg2) {
    GameCBDB0Object *object;
    s32 i;
    s32 result;

    object = placedObjectFindById(arg0);
    if (object == NULL) {
        return 0;
    }
    switch (arg1) {
    case 19:
        return placedObjectTestActorMask(object, -1);
    case 20:
        return placedObjectTestActorMask(object, findActorIndexBySpawnIndex(arg2->args[2] & 0xFFFF0FFF));
    case 21:
        for (i = 0; i < 25; i++) {
            if (actors[i].id == arg2->args[2] && placedObjectTestActorMask(object, i) != 0) {
                return 1;
            }
        }
        return 0;
    case 22:
        if ((object->flags4F & 4) == 4) {
            return 1;
        }
        return 0;
    case 23:
        result = placedObjectFirstActorMaskIndex(object);
        if (result < 0) {
            return 0;
        }
        return result | 0x2000;
    case 24:
        return object->flags4F;
    case 25:
        if (object->values[2].i == object->values[0].i) {
            return 1;
        }
        return 0;
    case 26:
        return object->field3C;
    case 27:
        return object->flags73 & 3;
    case 28:
        return object->field6E == 0;
    case 29:
        return object->field10;
    case 30:
        return object->field12;
    case 31:
        return object->field14;
    case 32:
        return object->x;
    case 33:
        if (arg2->args[2] == 0) {
            return object->values[0].i;
        }
        if (arg2->args[2] == 1) {
            return object->values[1].i;
        }
        if (arg2->args[2] == 2) {
            return object->values[2].i;
        }
        break;
    case 34:
        if (arg2->args[2] == 0) {
            return object->values[0].f;
        }
        if (arg2->args[2] == 1) {
            return object->values[1].f;
        }
        if (arg2->args[2] == 2) {
            return object->values[2].f;
        }
        break;
    case 35:
        return (object->flags73 & 4) != 0;
    }
    return 0;
}

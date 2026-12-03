#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CA630.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509D180
 * - func_1509DBBC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameCA630Node {
    u8 pad0[8];
    struct GameCA630Node *next;
    u8 padC[0x3C];
    u8 kind;
} GameCA630Node;

extern s32 D_800A6060[];
extern GameCA630Node *effectListHeads[][104];
void func_150E36BC(s32, s32 *, s32 *, s32 *);

typedef struct D8APScriptCmd {
    s32 id;
    union {
        s32 w;
        s16 h[2];
        u8 b[4];
    } args[8];
} D8APScriptCmd;

struct Blood36C3CActor;
void func_150BD070(u8, s32);
void func_150FAD28(void);
void func_150FAA40(u8, s32);
void func_15108120(void *, u8, s32);
void func_150ECC00(void *, u8, s32);
void func_150FAD78(void);
void func_150FCFD4(u8 *, u8, s32);
void func_150E0300(void);
void func_151557FC(s32, s32, f32);
void *func_150F6DE4(void *);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void func_151BFE84(void *, void *, void *, s32, u8, s32);
void actorSpawnHitFragments(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
void func_151C0098(Vec3f *, void *, s32, u8, s32);
void func_150FCA30(void);
void *findActorByUniqueId(u8);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
s32 func_150E1060(u8, u8, s32);
void func_151CD35C(s32);
void func_1000E7A0(s32, s32);
void *func_150B53D0(void *, s16, u8, s32);
void func_150BEF7C(s32);
void ambientParticlesSetRequest(s32);
s32 func_150E3208(s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150E32D0(s32, s32, s32, s32, s32, f32);
s32 func_150E3414(s32, s32, s32, s32, s32, s32, s32, s32, f32);
void func_150DECC0(Vec3f *, u8, s32);
void func_150E81A8(u8, u8, s32);
void func_150E8930(void);
void func_151D26C0(s16);
s32 lightEffectCreatePlacedObjectPulse(u8, u8, s32);
void func_150D5A6C(void *, u8, s32);
void *findActorBySpawnIndex(s32);
extern u8 actors[];
extern s8 D_800D9920;
extern f32 D_8009F1A4;
extern f32 D_8009F1A8;

s32 func_1509D180(s32 arg0, D8APScriptCmd *cmd) {
    s32 result = 0;

    switch (arg0) {
    case 51:
        func_150BD070(0xFF, 1);
        break;
    case 49:
        func_150FAD28();
        break;
    case 48:
        func_150FAA40(0xFF, 1);
        break;
    case 47: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_15108120(obj, 0xFF, 1);
        }
        break;
    }
    case 46: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_150ECC00(obj, 0xFF, 1);
        }
        break;
    }
    case 44:
        func_150FAD78();
        break;
    case 42: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_150FCFD4(obj, 0xFF, 1);
        }
        break;
    }
    case 43:
        func_150E0300();
        break;
    case 37:
        func_151557FC(cmd->args[0].w & 0xFFF, 0x78, cmd->args[1].w);
        break;
    case 36: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            actorAddEffect((s32)func_150F6DE4(obj), (s32)obj, 0x1B);
        }
    }
        break;
    case 34: {
        Game71820Hit hit;

        hit.height = D_8009F1A4;
        {
            Vec3f pos;

            hit.object = 0;
            hit.flags = 0;
            hit.active = 0;
            hit.field20 = 0;
            pos.x = cmd->args[0].w;
            pos.y = D_8009F1A8;
            pos.z = cmd->args[1].w;
            if (collisionFindGround(&pos, 0, D_8009F1A4, &hit) != 0) {
                Vec3f dir;

                pos.y = hit.height;
                dir.x = 0.0f;
                dir.y = -1.0f;
                dir.z = 0.0f;
                func_151BFE84(hit.points, &pos, &dir, 1, 0xFF, 1);
            }
        }
        break;
    }
    case 35: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        actorSpawnHitFragments(obj, 1, 1, 1, 1, 0, 0xFF, 1);
        break;
    }
    case 33: {
        struct127 *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);
        Vec3f top;

        if (obj != NULL) {
            top.x = obj->x_position;
            top.y = obj->y_position + 50.0f;
            top.z = obj->z_position;
            func_151C0098(&top, obj, 1, 0xFF, 1);
        }
        break;
    }
    case 27:
        func_150FCA30();
        break;
    case 24: {
        void *obj;
        const u8 slots[] = { 0 };

        obj = findActorByUniqueId(cmd->args[0].b[3]);
        if (obj != NULL) {} // FAKE: dead test splits obj's def from its use so uopt colours obj to a0 (move a0,v0 on this line)
        func_1518F51C(obj, slots[cmd->args[1].w], cmd->args[2].h[1], -1, -1, -1, 0, 0, 0xFF, 1);
        break;
    }
    case 20:
        func_150E1060(cmd->args[0].b[3], 0xFF, 1);
        break;
    case 18:
        func_151CD35C(cmd->args[0].w);
        break;
    case 16:
        func_1000E7A0(0x10, 0);
        lightBroadcastMessage(0x16, 0x1F, 0);
        break;
    case 0: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        func_150B53D0(obj, cmd->args[1].h[1], 0xFF, 1);
        break;
    }
    case 1:
        func_150BEF7C(cmd->args[0].w);
        return 1;
    case 2:
        D_800D9920 = 1;
        break;
    case 3:
        ambientParticlesSetRequest(cmd->args[0].w);
        break;
    case 4:
        result = func_150E3208(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, cmd->args[3].w,
                               cmd->args[4].w, cmd->args[5].w, cmd->args[6].w, cmd->args[7].w);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 5: {
        void *obj = findActorBySpawnIndex(cmd->args[3].w & 0xFFF);

        if (obj != NULL) {
            result = func_150E32D0(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, (s32)obj,
                                   cmd->args[4].w, cmd->args[6].w);
            if (result != 0) {
                result = (result << 6) | 0xE000 | 4;
            }
        }
    }
        break;
    case 6:
        result = func_150E3414(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, cmd->args[3].w,
                               cmd->args[4].w, cmd->args[5].w, (s32)actors, cmd->args[6].w,
                               cmd->args[7].w);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 7: {
        s32 id = cmd->args[0].w;
        Vec3f point;

        if (id == 999) {
            point.x = cmd->args[1].w;
            point.y = cmd->args[2].w;
            point.z = cmd->args[3].w;
            func_150DECC0(&point, 0xFF, 1);
        } else {
            func_150E81A8(id, 0xFF, 1);
        }
        break;
    }
    case 15:
        func_150E8930();
        break;
    case 19:
        func_151D26C0(cmd->args[0].h[1]);
        break;
    case 22:
        lightBroadcastMessage(0x23, 0x27, 0);
        lightBroadcastMessage(0x24, 0x27, 0);
        break;
    case 23:
        lightEffectCreatePlacedObjectPulse(cmd->args[0].b[3], 0xFF, 1);
        break;
    case 32: {
        void *obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);

        func_150D5A6C(obj, 0xFF, 1);
        break;
    }
    }
    return result;
}
void func_150B3DD0(void);
void func_150C5C9C(void *);
void func_150F6DB0(void *);
void func_151CD394(s32);
void func_151D2718(s16);
void func_150C522C(void);
void func_150E35DC(s32);
void func_150EB8C4(void);
void func_150F9720(u8);

s32 func_1509D780(s32 arg0, D8APScriptCmd *cmd) {
    void *obj;

    switch (arg0) {
    case 41:
        func_150EB8C4();
        return;
    case 39:
        func_150F9720(cmd->args[0].b[3]);
        return;
    case 38:
        lightBroadcastMessage(0x29, 0x18, 0);
        return;
    case 36:
        obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);
        if (obj != NULL) {
            func_150F6DB0(obj);
        }
        return;
    case 26:
        lightBroadcastMessage(0x26, 0x18, 0);
        return;
    case 18:
        func_151CD394(cmd->args[0].w);
        return;
    case 2:
        D_800D9920 = 0;
        return;
    case 4:
    case 5:
    case 6:
        func_150E35DC(arg0 >> 6);
        return;
    case 8:
        func_150B3DD0();
        return;
    case 9:
        obj = findActorBySpawnIndex(cmd->args[0].w & 0xFFF);
        if (obj == NULL) {
            return 0;
        }
        func_150C5C9C(obj);
        return;
    case 10:
        func_150C522C();
        return;
    case 19:
        func_151D2718(cmd->args[0].h[1]);
        return;
    case 21:
        lightBroadcastMessage(0x20, 0x18, 0);
        return;
    case 22:
        lightBroadcastMessage(0x23, 0x28, 0);
        lightBroadcastMessage(0x24, 0x28, 0);
        break;
    }
}
typedef struct GameCA630Input {
    s32 command, object, value, amount, red, green, blue;
} GameCA630Input;
typedef struct GameCA630ColorRequest {
    f32 amount;
    s8 index, red, green, blue;
} GameCA630ColorRequest;

struct CharacterFlamethrowerActor;
void func_15197A7C(struct CharacterFlamethrowerActor *);
void effectBroadcastGeneratedQuadMessage(void *, u8);
void func_151645C4(u8);
void effectBroadcastColumn(s32, void *, u8);
void func_150DEC28(u8, u8); // ORIG: caller-side andi a1,t0,0xff at 0x1509DBA8 narrows the second argument (definition in game_10C090.c says s32, unused there)
extern u8 D_800A0960[][16];

s32 func_1509D8FC(s32 arg0, s32 arg1, GameCA630Input *arg2) {
    s32 index;
    s8 first[4];
    s8 second[4];
    GameCA630ColorRequest request;
    s32 kind;
    u8 selected;
    u8 action;

    switch (arg0) {
    case 0x34:
        if (arg1 == 3) {
            func_15197A7C(findActorBySpawnIndex(arg2->object & 0xFFF));
            return;
        }
    default:
        return;
    case 0x32:
        if (arg1 == 2) {
            effectBroadcastGeneratedQuadMessage(0, 0x53);
            return;
        }
        if (arg1 == 3) {
            effectBroadcastGeneratedQuadMessage(0, 0x54);
            return;
        }
        return;
    case 0x2D:
        func_151645C4(arg1 == 6);
        return;
    case 0x28:
        if (arg1 == 2) {
            lightSetDisabledById(4, 1);
            lightSetDisabledById(5, 0);
            return;
        }
        if (arg1 == 3) {
            lightSetDisabledById(4, 0);
            lightSetDisabledById(5, 1);
            return;
        }
        return;
    case 0x1F:
        if (arg1 == 5) {
            first[0] = arg2->value;
            effectBroadcastGeneratedQuadMessage(first, 0x36);
        }
        /* fallthrough */
    case 0x1E:
        if (arg1 == 2) {
            second[0] = arg2->value;
            func_151494E0(second, 0x34);
            return;
        }
        return;
    case 0x1D:
        if (arg1 == 5) {
            request.amount = (f32)arg2->amount;
            request.index = arg2->value;
            request.red = arg2->red;
            request.green = arg2->green;
            request.blue = arg2->blue;
            effectBroadcastColumn(0x35, &request, 0x33);
            return;
        }
        return;
    case 0x1C:
        if (arg1 == 5) {
            index = arg2->value;
            if (index < 0 || index >= 3) return 1;
            func_151494E0(D_800A0960[index], 0x32);
            return;
        }
        return;
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
        kind = arg0 & 0x3F;
        if (kind == 0xB) {
            selected = 1;
        } else if (kind == 0xC) {
            selected = 2;
        } else if (kind == 0xD) {
            selected = 3;
        } else if (kind == 0xE) {
            selected = 4;
        } else {
            selected = 0;
        }
        if (arg1 == 2) {
            action = 0x17;
        } else if (arg1 == 3) {
            action = 0x18;
        } else {
            action = 0x17;
        }
        lightBroadcastMessage(selected, action, 0);
        return;
    case 0x11:
        func_150DEC28(arg2->value, arg1 == 3);
        return;
    }
}

/* No return statement on the fall-through paths: the caller gets the 4 the case compares left in v0. */
s32 func_1509DBBC(s32 arg0, s32 arg1, s32 arg2) {
    s32 x = 0;
    s32 y = 0;
    s32 z = 0;
    s32 index;

    switch (arg0) {
    case 0x19:
        if (arg1 == 4) {
            u8 outer;
            s8 inner;
            GameCA630Node *node;

            for (outer = 0; outer < 2; outer++) {
                for (inner = 0; inner < 3; inner++) {
                    node = effectListHeads[outer][D_800A6060[inner]];
                    while (node != 0) {
                        GameCA630Node *next;

                        next = node->next;
                        if (node->kind == 2) {
                            return 0;
                        }
                        node = next;
                    }
                }
            }
            return 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (arg1 == 0 || arg1 == 1) {
            index = arg0 >> 6;
            if (index != 0) {
                func_150E36BC(index, &x, &y, &z);
                if (arg1 == 0) {
                    y = (x << 16) | (z & 0xFFFF);
                }
                return y;
            }
        }
        break;
    }
}

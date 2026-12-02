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
extern u8 effectListHeads[];
void func_150E36BC(s32, s32 *, s32 *, s32 *);

#pragma GLOBAL_ASM("asm/nonmatchings/game_CA630/func_1509D180.s")
void func_150B3DD0(void);
void func_150C5C9C(void *);
void func_150F6DB0(void *);
void func_151CD394(s32);
void func_151D2718(s16);
void *findActorBySpawnIndex(s32);
void func_150C522C(void);
void func_150E35DC(s32);
void func_150EB8C4(void);
void func_150F9720(u8);
extern s8 D_800D9920;

s32 func_1509D780(s32 arg0, u8 *arg1) {
    void *temp_v0;

    switch (arg0) {
    case 41:
        func_150EB8C4();
        return;
    case 39:
        func_150F9720(arg1[7]);
        return;
    case 38:
        lightBroadcastMessage(0x29, 0x18, 0);
        return;
    case 36:
        temp_v0 = findActorBySpawnIndex(*(s32 *)(arg1 + 4) & 0xFFF);
        if (temp_v0 != 0) {
            func_150F6DB0(temp_v0);
        }
        return;
    case 26:
        lightBroadcastMessage(0x26, 0x18, 0);
        return;
    case 18:
        func_151CD394(*(s32 *)(arg1 + 4));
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
        temp_v0 = findActorBySpawnIndex(*(s32 *)(arg1 + 4) & 0xFFF);
        if (temp_v0 == 0) {
            return 0;
        }
        func_150C5C9C(temp_v0);
        return;
    case 10:
        func_150C522C();
        return;
    case 19:
        func_151D2718(*(s16 *)(arg1 + 6));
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
void func_151403A8(void *, u8);
void func_151645C4(s32);
void effectBroadcastColumn(s32, s8 *, u8);
void func_150DEC28(u8, s32);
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
            func_151403A8(0, 0x53);
            return;
        }
        if (arg1 == 3) {
            func_151403A8(0, 0x54);
            return;
        }
        return;
    case 0x2D:
        func_151645C4((arg1 == 6) & 0xFF);
        return;
    case 0x28:
        if (arg1 == 2) {
            func_1515F170(4, 1);
            func_1515F170(5, 0);
            return;
        }
        if (arg1 == 3) {
            func_1515F170(4, 0);
            func_1515F170(5, 1);
            return;
        }
        return;
    case 0x1F:
        if (arg1 == 5) {
            first[0] = arg2->value;
            func_151403A8(first, 0x36);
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
            effectBroadcastColumn(0x35, (s8 *)&request, 0x33);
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
        func_150DEC28(*((u8 *)&arg2->value + 3), (arg1 == 3) & 0xFF);
        return;
    }
}

/* No return statement on the fall-through paths: the caller gets the 4 the case compares left in v0. */
s32 func_1509DBBC(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp3C = 0;
    s32 sp38 = 0;
    s32 sp34 = 0;
    s32 index;

    switch (arg0) {
    case 0x19:
        if (arg1 == 4) {
            u8 outer;
            s8 inner;
            GameCA630Node *node;

            for (outer = 0; outer < 2; outer++) {
                for (inner = 0; inner < 3; inner++) {
                    node = ((GameCA630Node *(*)[104])effectListHeads)[outer][D_800A6060[inner]];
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
                func_150E36BC(index, &sp3C, &sp38, &sp34);
                if (arg1 == 0) {
                    sp38 = (sp3C << 16) | (sp34 & 0xFFFF);
                }
                return sp38;
            }
        }
        break;
    }
}

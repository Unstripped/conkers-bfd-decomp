#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CC4A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509EFF0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameCC4A0Command {
    s32 field0;
    u32 type;
    s32 field8;
    s32 fieldC;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
} GameCC4A0Command;

extern s32 D_800D3840;
u32 func_1509F354(s32, s32, u32, u32, s32, s32, s32);
void func_1509F47C(s32, s32, s32, s32, s32, s32);
s32 func_1509F4E8(s32, s32, s32, s32, u32);
s32 func_1509F5A8(); // ORIG: called unprototyped (field10 passed as a full word, lw a2 at 0x1509F15C)
void func_1509F5F4(); // ORIG: called unprototyped (field10 passed as a full word, lw a3 at 0x1509F1A4)
s32 func_1509F6B0(s32, s32, s32, s32);
s32 func_1509F6E8(s32, s32, s32, s32, s32);

s32 func_1509EFF0(s32 arg0, GameCC4A0Command *arg1) {
    s32 result;
    s32 volume;
    s32 pan;
    s32 flag;

    if (D_800D3840 == 1) {
        result = func_1509F6B0(arg0, 0x7FFF, 0, 0x40);
    } else {
        result = arg1->type;
        switch (result) {
        case 1:
            pan = 0x40;
            if (D_800D3840 >= 4) {
                volume = arg1->fieldC;
                if (D_800D3840 == 5) {
                    pan = arg1->field10;
                }
            } else {
                volume = 0;
            }
            result = func_1509F6B0(arg0, arg1->field8, volume, pan);
            break;
        case 0:
            switch (arg1->field14 & 0xF000) {
            case 0x2000:
                return func_1509F354(arg0, arg1->field8 & 0xFFF, arg1->fieldC, arg1->field10,
                                     arg1->field14 & 0xFFF, arg1->field18, arg1->field1C);
            case 0x3000:
                func_1509F47C(arg0, arg1->field8 & 0xFFF, arg1->field10, arg1->field14 & 0xFFF,
                              arg1->field18, arg1->field1C);
                return 0;
            case 0x4000:
                return func_1509F4E8(arg0, arg1->field8 & 0xFFF, arg1->field10, arg1->field14 & 0xFFF,
                                     arg1->field18);
            default:
                result = func_1509F5A8(arg0, arg1->field8 & 0xFFF, arg1->field10);
                break;
            }
            break;
        case 2:
            flag = 0;
            if (D_800D3840 >= 7 && arg1->field18 != 0) {
                flag = 1;
            }
            func_1509F5F4(arg0 & 0xFFF, arg1->field8, arg1->fieldC & 0xFFF, arg1->field10,
                          arg1->field14, flag);
            result = 0;
            break;
        case 3:
            result = func_1509F6E8(arg0, arg1->fieldC & 0xFFF, arg1->field8, arg1->field10, arg1->field14);
            break;
        case 4:
            func_15103C14(arg0, arg1->fieldC & 0xFFF, arg1->field8, arg1->field10, arg1->field14);
            return 0x7000;
        default:
            return 0;
        }
    }
    if (result != 0) {
        result = (result << 16) | 0x7000;
    }
    return result;
}
s32 func_1509F248(s32 arg0, s32 *arg1) {
    if (arg0 != 0) {
        func_100111C8(((u32) (*arg1 & 0xFFFF0000) >> 0x10) & 0xFFFF);
    }
    return 1;
}
/* Call context: func_1509F660: unique active declaration in the allowed source */
/* Call context: func_1509F77C: unique active declaration in the allowed source */
void func_1509F660(s32, s32);
void func_1509F77C(s32, s32, s32, s32, s32);

s32 func_1509F284(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 1:
        func_1509F660(arg2[2] & 0xFFF, 0);
        return 1;
    case 0:
        func_1509F660(arg2[2] & 0xFFF, 1);
        return 1;
    case 2:
        func_1509F77C((u32)(arg2[0] & 0xFFFF0000) >> 16, arg2[2] & 0xFFF, arg2[3], arg2[4], arg2[5]);
        return 1;
    default:
        return 0;
    }
}

s32 func_1509F33C(s32 arg0, s32 arg1, s32 arg2) {
    return 0;
}
s32 func_10010344(s32, s32, u32, s16, s32);         /* extern */
s32 func_10010894(s32);                             /* extern */
s32 findActorBySpawnIndex(s32);                             /* extern */

u32 func_1509F354(s32 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 result;
    u8 count;
    u8 pick;

    result = findActorBySpawnIndex(arg4);
    if (arg3 >= 0x8000) {
        arg3 = 0x7FFF;
    }
    if (result == 0) {
        return arg2;
    }
    if (func_10010894(result) == 0) {
        if (arg2 == 0) {
            arg2 = -1U >> (32 - (u8)(arg1 - arg0 + 1));
        }
        count = arg1 - arg0 + 1;
        do {
            pick = func_150ADA20() % count;
        } while (!((1 << pick) & arg2));
        if (func_10010344((u16)(pick + arg0), result, arg3, arg5, arg6) != 0) {
            arg2 ^= 1 << pick;
        }
    }
    return arg2;
}
s32 func_1000F568(s32, s32);
void func_15114D24(void *, s32, s32, s16, s32, s32);

void func_1509F47C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *sp24;

    sp24 = func_151149AC(arg3);
    func_15114D24(sp24, func_1000F568(arg0, ((arg1 - arg0) + 1) & 0xFF),
                  arg2, arg4, arg5, 0);
}
s32 func_1000F568(s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 scenePointTable;

s32 func_1509F4E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    u8 *entry;
    s32 limit;

    entry = arg3 * 0x34 + (u8 *)scenePointTable;
    limit = *(s16 *)(entry + 6);
    if (arg4 >= (u32)limit) {
        arg4 = (u32)(limit - 1);
    }
    return func_10010F88(func_1000F568(arg0, ((arg1 - arg0) + 1) & 0xFF), arg2,
                   0, 0, 0,
                   *(s16 *)(entry + 0), *(s16 *)(entry + 2), *(s16 *)(entry + 4),
                   (s32)arg4, limit);
}
/* Call context: func_10010F30: unique active project prototype */
s32 func_10010F30(s32, s32, s32, s32, s32);

s32 func_1509F5A8(arg0, arg1, arg2) // ORIG: K&R definition: func_1509EFF0 passes field10 unconverted (lw a2 at 0x1509F15C) and this reads arg2 back as u16 from its home slot (lhu)
    s32 arg0;
    s32 arg1;
    u16 arg2;
{
    return func_10010F30(func_1000F568(arg0, ((arg1 - arg0) + 1) & 0xFF), (s32) arg2, 0x40, 0, 0);
}
void func_1509F5F4(arg0, arg1, arg2, arg3, arg4, arg5) // ORIG: K&R definition: func_1509EFF0 passes words unconverted (lw a3 at 0x1509F1A4) and this reads arg0 back as u16 from its home slot (lhu)
    u16 arg0;
    u32 arg1;
    s32 arg2;
    s16 arg3;
    s32 arg4;
    s32 arg5;
{
    s32 result;

    result = findActorBySpawnIndex(arg2);
    if (result == 0) {
        return;
    }
    if (arg5 == 0) {
        if (func_10010894(result) != 0) {
            return;
        }
    }
    func_10010344((s32) arg0, result, arg1, arg3, arg4);
}
void func_100109D0(s32);
void func_10010A3C(s32);

void func_1509F660(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = findActorBySpawnIndex(arg0);
    if (temp_v0 != 0) {
        if (arg1 != 0) {
            func_10010A3C(temp_v0);
            return;
        }
        func_100109D0(temp_v0);
    }
}
/* Call context: func_10010F30: unique active project prototype */

s32 func_1509F6B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_10010F30(arg0, (u16)arg1, (u8)arg3, (s16)arg2, 0);
}
s32 findActorBySpawnIndex(s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_1509F6E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;

    temp_v0 = findActorBySpawnIndex(arg1);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_a0 = (s32)*(f32 *)((u8 *)temp_v0 + 0x14);
    temp_a1 = (s32)*(f32 *)((u8 *)temp_v0 + 0x18);
    temp_a2 = (s32)*(f32 *)((u8 *)temp_v0 + 0x1C);
    return func_10010F88(arg0, arg2, 0, 0, 0, temp_a0, temp_a1, temp_a2, arg3, arg4);
}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void func_1509F77C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0;

    temp_v0 = findActorBySpawnIndex(arg1);
    temp_a0 = (s32)*(f32 *)((u8 *)temp_v0 + 0x14);
    temp_a1 = (s32)*(f32 *)((u8 *)temp_v0 + 0x18);
    temp_a2 = (s32)*(f32 *)((u8 *)temp_v0 + 0x1C);
    func_1000F91C(arg0, 0x7FFF, arg2, 0, 0,
                  temp_a0, temp_a1, temp_a2, arg3, arg4);
}

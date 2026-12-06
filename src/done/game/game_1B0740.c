#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B0740.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

void func_15177F90(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15174BF0(s32, s32, s32, s32, s32, s32, f32, f32, s32);
void func_15174FA4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
void func_15175390(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32, s32, f32, f32, s32);
void func_1517AA20(f32, s32, s32, s32, s32);
void func_151838B0(s32);
void effectResourceSlotLoadPair(s32);
void func_151839F0(s32, s32);
void effectResourceSlotLoad(s32);
s32 func_15184118(void *);
extern u8 effectGroupInUse[];
extern u8 D_800CC2E4[];
extern struct108 *cameras;

s32 func_15183290(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 type, s32 arg5, s32 view, s32 arg7, s32 arg8,
                  s32 arg9, s32 arg10) {
    s32 i;
    struct127 *target;

    for (i = 0; i < 4; i++) {
        if (effectGroupInUse[i] == 0) {
            break;
        }
    }
    if (i == 4) {
        return -1;
    }
    arg7 *= 16;
    arg8 *= 16;
    arg9 *= 16;
    target = cameras[view].targetActor;
    switch (type) {
    case 0:
        func_15177F90(arg3, 0, 0xFE, arg0, arg1, arg2, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 1:
        func_15177F90(arg3, (s32)D_800CC2E4, 0xFE, arg0, arg1, arg2, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 2:
        func_151838B0(0);
        func_15175390(arg3, i, arg0, arg1, arg2, 0x3F, view, 0x1E, 0, 0x30003, 0xA, 0, 0, 1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 3:
        if (func_15184118(target)) {
            func_15174BF0(arg3, i, arg0, arg1, arg2, view, 0.8f, 0.5f, arg10);
            break;
        }
        return -1;
    case 8:
        return -1;
    case 4:
        func_151839F0(7, 10);
        func_15174FA4(arg3, i, arg0, arg1, arg2, arg7 * 4, view, 0, 0.8f, 0.5f);
        break;
    case 10:
        effectResourceSlotLoad(7);
        func_15174FA4(arg3, i, arg0, arg1, arg2, arg7 * 4, view, 1, 0.8f, 0.5f);
        break;
    case 11:
        effectResourceSlotLoad(2);
        effectResourceSlotLoad(3);
        effectResourceSlotLoad(4);
        effectResourceSlotLoad(5);
        func_15175390(arg3, i, arg0, arg1, arg2, arg7, view, arg8, arg9, 0x4D, 0x15, 3, 2, -1, 0, 0.8f, 0.5f,
                      arg10);
        break;
    case 5:
        effectResourceSlotLoad(2);
        effectResourceSlotLoad(3);
        effectResourceSlotLoad(4);
        effectResourceSlotLoad(5);
        func_15175390(arg3, i, arg0, arg1, arg2, arg7, view, arg8, arg9, 0x4D, 0x15, 3, 2, -1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 6:
        effectResourceSlotLoadPair(8);
        func_15175390(arg3, i, arg0, arg1, arg2, arg7, view, arg8, arg9, 0x7D, 0x44, 2, 8, -1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 7:
        effectResourceSlotLoad(6);
        func_15175390(arg3, i, arg0, arg1, arg2, arg7, view, arg8, arg9, 0x4D, 0x14, 0, 6, 0, 2, 0.04f, 0.025f,
                      arg10);
        break;
    case 9:
        func_1517AA20(target->xz_velocity, target->x_position, target->y_position, target->z_position, arg3);
        break;
    }
    if (type != 9) {
        effectGroupInUse[i] = 1;
    }
    return i;
}
typedef struct {
    void *field0;
    u8 *field4;
    u8 *field8;
    s32 fieldC;
    void *field10;
} Game1B0740Slot;

extern Game1B0740Slot effectResourceSlots[];
void effectResourceSlotLoad(s32); /* extern */
void *func_1502B6BC(u32 *, s32, s32, s32, s32, s32);
extern u8 D_800DDF69[];

void func_151838B0(s32 slot) {
    u8 *allocated;

    if (effectResourceSlots[slot].field0 == NULL) {
        effectResourceSlotLoad(slot);
    }
    if (effectResourceSlots[slot + 1].field0 == NULL) {
        allocated = func_1502B6BC(0, 0, 0, 2, 9, slot + 0xAE);
        if (allocated != NULL) {
            effectResourceSlots[slot + 1].field0 = allocated;
            effectResourceSlots[slot + 1].field4 = *(u8 **)allocated;
            effectResourceSlots[slot + 1].field8 = *(u8 **)(allocated + 8);
            effectResourceSlots[slot + 1].field10 = NULL;
            effectResourceSlots[slot + 1].fieldC = effectResourceSlots[slot].fieldC;
            D_800DDF69[slot] = 1;
        }
    }
}

void effectResourceSlotLoadPair(s32 slot) {
    if (effectResourceSlots[slot].field0 == 0) {
        effectResourceSlotLoad(slot);
    }
    if ((&effectResourceSlots[slot])[1].field0 == 0) {
        effectResourceSlotLoad(slot + 1);
        (&effectResourceSlots[slot])[1].fieldC = effectResourceSlots[slot].fieldC;
    }
}
extern s8 resourceSlotKeepAlive[];
void func_151839F0(s32 arg0, s32 arg1) {
    Game1B0740Slot *second;

    second = &effectResourceSlots[arg0];
    if (second->field0 == 0) {
        effectResourceSlotLoad(arg0);
    }
    if (second->field0 != 0) {
        second = &effectResourceSlots[arg1];
        if (second->field0 == 0) {
            arg0 = (s32)func_1502B6BC(0, 0, 0, 2, 9, arg1 + 0xAD);
            if (arg0 != 0) {
                second->field0 = (void *)arg0;
                *(s32 *)((u8 *)second + 4) = *(s32 *)arg0;
                *(s32 *)((u8 *)second + 8) = *(s32 *)((u8 *)arg0 + 8);
                second->fieldC = *(s32 *)((u8 *)arg0 + 0x18);
                *(s32 *)((u8 *)second + 0x10) = 0;
                resourceSlotKeepAlive[arg1] = 1;
            }
        }
    }
}
void textureResourceLoadDisplayList(s32, s32, s32, s32, void *);
extern s32 effectDisplayLists[];

void effectResourceSlotLoad(s32 slot) {
    u8 *allocated;

    if (effectResourceSlots[slot].field0 == NULL) {
        allocated = func_1502B6BC(0, 0, 0, 2, 9, slot + 0xAD);
        if (allocated != NULL) {
            effectResourceSlots[slot].field0 = allocated;
            effectResourceSlots[slot].field4 = *(u8 **)allocated;
            effectResourceSlots[slot].field8 = *(u8 **)(allocated + 8);
            effectResourceSlots[slot].fieldC = *(s32 *)(allocated + 0x18);
            effectDisplayLists[slot] = *(s32 *)(allocated + 0x10);
            textureResourceLoadDisplayList(effectDisplayLists[slot], 0, 1, 0x3E, &effectResourceSlots[slot].field10);
            resourceSlotKeepAlive[slot] = 1;
        }
    }
}
extern u8 D_800A72D0[];

typedef struct Game1B0740Command {
    u32 w0;
    u32 w1;
} Game1B0740Command;

Game1B0740Command *effectDisplayListEmitById(Game1B0740Command *gdl, s32 id, s32 unusedA, s32 unusedB) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < 11; i++) {
        if (id == D_800A72D0[i]) {
            index = i;
            break;
        }
    }
    if (index != -1 && effectDisplayLists[index] != 0) {
        { Game1B0740Command *command = gdl++; command->w0 = 0xDE000000; command->w1 = effectDisplayLists[index]; }
    }
    return gdl;
}
void func_10004074(s32);
extern void *D_800DDF20;
extern s8 D_800DDF70;
extern s8 D_800DDF71;
extern s32 D_800DDF98;

void effectResourceSlotFree(s32 slot) {
    if (effectResourceSlots[slot].field10 != 0) {
        func_1510D630(effectResourceSlots[slot].field10);
        effectResourceSlots[slot].field10 = 0;
    }
    if (slot == 8) {
        if (D_800DDF71 != -2) {
            return;
        }
    } else if ((slot == 9) && (D_800DDF70 == -2)) {
        if (D_800DDF20 != 0) {
            func_10004074((s32)D_800DDF20);
            D_800DDF20 = 0;
            D_800DDF98 = 0;
        }
    }
    if (effectResourceSlots[slot].field0 != 0) {
        func_10004074((s32)effectResourceSlots[slot].field0);
        effectResourceSlots[slot].field0 = 0;
        effectDisplayLists[slot] = 0;
    }
}
typedef struct Game1B0740Wave {
    u8 pad0[0x18];
    f32 angle;
    u8 pad1C[8];
    f32 velocity;
    f32 amplitude;
    f32 frequency;
    f32 radius;
    u8 pad34[4];
} Game1B0740Wave;

void func_15165C80(f32 *, u8 *, f32, f32 *, f32, f32, u8 *, s32);
void func_1517725C(u8);
void func_15179DB0(u8);
extern Game1B0740Wave D_8008D0B0[];
extern Game1B0740Wave D_8008D318[];
extern u8 *D_8008D3C0[];
extern u8 D_800A72E8[];
extern u8 D_800DDF60[];
extern s32 frameTicks;

void effectResourceSlotsUpdate(void) {
    s32 i;
    s32 value;
    Game1B0740Wave *wave;

    for (i = 0; i < 11; i++) {
        if (resourceSlotKeepAlive[i] >= -1 && (effectResourceSlots[i].field0 == NULL || effectDisplayLists[i] == 0)) {
            resourceSlotKeepAlive[i] = -2;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_800DDF60[i] > 0) {
            value = D_800DDF60[i] - frameTicks;
            if (value < 0) {
                value = 0;
            }
            D_800DDF60[i] = value;
        }
    }
    for (i = 0; i < 7; i++) {
        if (resourceSlotKeepAlive[i] == 1) {
            wave = &D_8008D0B0[i];
            func_15165C80(&wave->angle, effectResourceSlots[i].field8, wave->radius, &wave->velocity,
                          wave->amplitude, wave->frequency, D_8008D3C0[i], D_800A72E8[i]);
        }
    }
    for (i = 2; i < 5; i++) {
        if (resourceSlotKeepAlive[i] == 1) {
            wave = &D_8008D318[i - 2];
            func_15165C80(&wave->angle, effectResourceSlots[i].field4, wave->radius, &wave->velocity,
                          wave->amplitude, wave->frequency, D_8008D3C0[i], D_800A72E8[i]);
        }
    }
    if (resourceSlotKeepAlive[7] == 1) {
        func_1517725C(7);
    }
    for (i = 0; i < 2; i++) {
        if (resourceSlotKeepAlive[i + 8] == 1) {
            func_15179DB0(i + 8);
        }
    }
    if (resourceSlotKeepAlive[7] == 1) {
        resourceSlotKeepAlive[10] = 1;
    }
    for (i = 0; i < 11; i++) {
        if (resourceSlotKeepAlive[i] == -2 && effectResourceSlots[i].field0 != NULL) {
            effectResourceSlotFree(i);
        }
    }
    for (i = 0; i < 11; i++) {
        if (resourceSlotKeepAlive[i] > 0) {
            resourceSlotKeepAlive[i] = 0;
        } else if (resourceSlotKeepAlive[i] >= -1) {
            resourceSlotKeepAlive[i]--;
        }
    }
}
s32 func_15184118(void *actor) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)actor + 0x31C);
    if ((temp_v0 != 0) && (*(u8 *)((u8 *)temp_v0 + 0x57) != 0)) {
        return 1;
    }
    return 0;
}

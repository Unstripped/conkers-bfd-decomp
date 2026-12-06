#include "types.h"

/*
 * Reviewed source unit: src/game/game_CD860.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150A04D8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void scenePointSetPosition(s32, s16, s16, s16);
void sightBeamSendCommand(s32, void *);
void scenePointSetDisabled(u32, s32);
void scenePointSetValueAndMode(s32, s32, s32);
void func_150A3398(s32, u16, s32, s32, s32, s32);
extern s32 scenePointTable;

s32 func_150A03B0(s32 arg0, u32 arg1, void *arg2) {
    s32 temp_v0;
    s32 var_a0;
    s32 var_v0;

    switch (arg1) {
    case 0:
        scenePointSetDisabled(arg0, 0);
        return 1;
    case 1:
        scenePointSetDisabled(arg0, 1);
        return 1;
    case 2:
        scenePointSetValueAndMode(arg0, *(s32 *)((u8 *)arg2 + 8), *(s32 *)((u8 *)arg2 + 0xC));
        return 1;
    case 3:
        scenePointSetPosition(arg0, *(s16 *)((u8 *)arg2 + 0xA),
                        *(s16 *)((u8 *)arg2 + 0xE),
                        *(s16 *)((u8 *)arg2 + 0x12));
        break;
    case 4:
        func_150A3398(arg0, *(u16 *)((u8 *)arg2 + 0xA),
                        *(s32 *)((u8 *)arg2 + 0xC),
                        *(s32 *)((u8 *)arg2 + 0x10),
                        *(s32 *)((u8 *)arg2 + 0x14),
                        *(s32 *)((u8 *)arg2 + 0x18));
        break;
    case 5:
        temp_v0 = *(s32 *)((u8 *)arg2 + 8);
        if (temp_v0 == 0x3E7) {
            var_a0 = 2;
        } else {
            if (temp_v0 != 0) {
                var_v0 = 0;
            } else {
                var_v0 = 1;
            }
            var_a0 = var_v0;
        }
        sightBeamSendCommand(var_a0, (void *)(scenePointTable + (arg0 * 0x34)));
        break;
    }
    return 0;
}
void *findActorBySpawnIndex(s32);
s32 scenePointActorOutside(s32, s32);
s32 scenePointCameraOutside(s32, s32);
void scenePointGetState(s32, s32 *, s32 *, s32 *, s32 *);
s32 func_150A2EE4(s32, s32);
s32 func_150A2FA4(s32, s32);
s32 scenePointFindPlayerInside(s32);
extern u8 actors[];
extern u8 cutsceneState;
extern s8 humanPlayerCount;
extern s32 commandWordCount;
extern void *D_800CC5EC;

typedef struct R4CZone {
    s16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[0xA];
    f32 f10;
    u8 f14;
    u8 pad15[2];
    u8 f17;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0x10];
} R4CZone;

typedef struct R4CActor {
    s32 f0;
    u8 pad4[0x37];
    u8 f3B;
    u8 pad3C[0x103];
    u8 f13F;
    u8 pad140[0x1EC];
} R4CActor;

s32 func_150A04D8(s32 arg0, u32 arg1, void *arg2) {
    switch (arg1) {
    case 6: {
        s32 kind;
        s32 id;
        s32 res;
        s32 idx;

        id = *(s32 *)((u8 *)arg2 + 8) & 0xFFFF0FFF;
        kind = *(s32 *)((u8 *)arg2 + 8) & 0xF000;
        switch (kind) {
        case 0x2000: {
            u8 *actor;

            actor = (u8 *)findActorBySpawnIndex(id);
            if (actor == 0) {
                return 0;
            }
            idx = (actor - actors) / 0x32C;
            res = scenePointActorOutside(idx, arg0);
        }
        break;
        case 0x9000:
            res = scenePointCameraOutside(id, arg0);
            break;
        }
        return (res == 0) ? 1 : 0;
    }
    case 8: {
        s32 a;
        s32 b;
        s32 c;
        s32 d;

        scenePointGetState(arg0, &a, &b, &c, &d);
        if (c == 0) {
            break;
        }
        if (cutsceneState != 0) {
            break;
        }
        return 1;
    }
    case 9: {
        s32 a;
        s32 b;
        s32 c;
        s32 d;

        scenePointGetState(arg0, &a, &b, &c, &d);
        if (c == 0) {
            break;
        }
        if (cutsceneState != 1) {
            break;
        }
        return 1;
    }
    case 10: {
        R4CZone *zone;
        s32 hi;
        s32 lo;

        zone = &((R4CZone *)scenePointTable)[arg0];
        hi = zone->f0;
        lo = zone->f4;
        return (hi << 16) | (lo & 0xFFFF);
    }
    case 11:
    case 12: {
        s32 i;

        for (i = 0; i != 0x19; i++) {
            if (((R4CActor *)actors)[i].f0 == *(s32 *)((u8 *)arg2 + 8)) {
                if (scenePointActorOutside(i, arg0) == 0) {
                    if (arg1 == 0xB) {
                        return ((R4CActor *)actors)[i].f13F | 0x2000;
                    }
                    return ((R4CActor *)actors)[i].f3B;
                }
            }
        }
        return 0;
    }
    case 7:
        return ((R4CZone *)scenePointTable)[arg0].f14;
    case 13: {
        s32 kind;
        s32 id;
        s32 res;
        u8 *actor;
        s32 idx;

        id = *(s32 *)((u8 *)arg2 + 8) & 0xFFFF0FFF;
        kind = *(s32 *)((u8 *)arg2 + 8) & 0xF000;
        switch (kind) {
        case 0x2000:
            actor = (u8 *)findActorBySpawnIndex(id);
            idx = (actor - actors) / 0x32C;
            res = func_150A2EE4(idx, arg0);
            break;
        case 0x9000:
            res = func_150A2FA4(id, arg0);
            break;
        }
        return res;
    }
    case 14:
        return ((R4CZone *)scenePointTable)[arg0].f2;
    case 15:
        if (scenePointFindPlayerInside(arg0) == -1) {
            return 0;
        }
        return 1;
    case 16:
        if (scenePointFindPlayerInside(arg0) == -1) {
            s32 i;

            for (i = 0; i < humanPlayerCount; i++) {
                if (scenePointCameraOutside(i, arg0) == 0) {
                    if (commandWordCount == 2) {
                        return 1;
                    }
                    if (*(s32 *)((u8 *)arg2 + 0xC) != 0) {
                        if (*(u8 *)(*(u8 **)((u8 *)&D_800CC5EC + i * 0x32C) + 0x78) != 3) {
                            if (scenePointCameraOutside(i, *(s32 *)((u8 *)arg2 + 8) & 0xFFFF0FFF) == 0) {
                                return 1;
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            }
            return 0;
        }
        return 1;
    case 17:
        if (*(s32 *)((u8 *)arg2 + 8) == 0) {
            return ((R4CZone *)scenePointTable)[arg0].f17;
        }
        if (*(s32 *)((u8 *)arg2 + 8) == 1) {
            return ((R4CZone *)scenePointTable)[arg0].f18;
        }
        if (*(s32 *)((u8 *)arg2 + 8) == 2) {
            return ((R4CZone *)scenePointTable)[arg0].f1C;
        }
        if (*(s32 *)((u8 *)arg2 + 8) == 3) {
            return ((R4CZone *)scenePointTable)[arg0].f20;
        }
        break;
    case 18:
        return (s32)((R4CZone *)scenePointTable)[arg0].f10;
    }
    return 0;
}

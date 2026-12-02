#include "types.h"

/*
 * Reviewed source unit: src/game/game_B21B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15084D70
 * - actorPlaceAtEntry
 * - func_15085710
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameB21B0Inner {
    u8 pad0[0x11B];
    u8 field_11B;
} GameB21B0Inner;

typedef struct GameB21B0Object {
    u8 pad0[4];
    u8 modelIndex;
    u8 pad5[0x317];
    GameB21B0Inner *inner;
} GameB21B0Object;

extern u8 *D_80087240[];
extern u8 D_8009D954[];

/* Semantic role: actor_get_animation_model_representative.
 * Scans seven model-sharing groups, returning the first member of the first
 * matching group or the current model byte unchanged. Model assignment stores
 * this bank-02 animation-resource model index separately at actor +6.
 * See docs/evidence/assets/naming/actor_animation_model_group_semantics.md.
 */
s32 func_15084D00(GameB21B0Object *arg0) {
    s32 i;
    s32 j;
    s32 value;

    value = arg0->modelIndex;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < D_8009D954[i]; j++) {
            if (value == D_80087240[i][j]) {
                return D_80087240[i][0];
            }
        }
    }
    return value;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B21B0/func_15084D70.s")
void func_15085410(GameB21B0Object *arg0, s32 arg1) {
    arg0->inner->field_11B = arg1;
}
u8 func_15085420(GameB21B0Object *arg0) {
    return arg0->inner->field_11B;
}
#ifdef NON_MATCHING
typedef struct GameB21B0ActorInner {
    u8 pad0[0x23];
    u8 f23;
    u8 pad24[0x78 - 0x24];
    u8 f78;
    u8 pad79[0x114 - 0x79];
    s16 f114;
    s16 f116;
    s16 f118;
    u8 pad11A[0x19B - 0x11A];
    u8 f19B;
} GameB21B0ActorInner;

typedef struct GameB21B0Actor {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[3];
    u8 f3B;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[0x76 - 0x44];
    s16 s76;
    s16 s78;
    s16 s7A;
    u8 pad7C[7];
    u8 f83;
    u8 pad84[0xB8 - 0x84];
    f32 fB8;
    u8 padBC[0x127 - 0xBC];
    u8 f127;
    u8 pad128[0x164 - 0x128];
    f32 f164;
    f32 f168;
    f32 f16C;
    f32 f170;
    u8 pad174[0x180 - 0x174];
    f32 f180;
    u8 pad184[0x1CC - 0x184];
    f32 f1CC;
    u8 pad1D0[0x22C - 0x1D0];
    u16 s22C;
    u8 pad22E[0x2F8 - 0x22E];
    u16 s2F8;
    u8 pad2FA[0x318 - 0x2FA];
    s32 f318;
    GameB21B0ActorInner *inner;
} GameB21B0Actor;

typedef struct GameB21B0Desc {
    GameB21B0Actor *actor;
    u8 byte;
} GameB21B0Desc;

void func_15084D70(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);
void actorRunEventTimeline(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void actorCollideWithActors(void *, s32);
void func_15005818(s32, void *, void *);
void effectBroadcastAll(void *, s32);
extern u8 multiplayerActive;
extern u8 currentActorIndex;
extern u8 actors[];
extern void *currentActor;
extern u8 D_800D18A8;

void actorPlaceAtEntry(GameB21B0Actor *arg0, s32 arg1, s32 arg2) {
    s16 sp78[3];
    u8 sp6C[12];
    u8 sp6B;
    u8 sp6A;
    s32 sp64;
    s32 sp60;
    void *savedActor;
    s32 savedIndex;
    GameB21B0Desc desc;
    s32 angle;

    func_15084D70(arg0->f127, arg1, D_800D18A8, sp78, sp6C, &sp6B, &sp6A, &sp60, &sp64, arg2, 0);
    savedActor = currentActor;
    savedIndex = currentActorIndex;
    currentActor = arg0;
    currentActorIndex = ((u8 *)arg0 - actors) / 0x32C;
    actorRunEventTimeline(arg0, 0x44480000, 1);
    currentActor = savedActor;
    currentActorIndex = savedIndex;
    arg0->f14 = sp78[0];
    arg0->f18 = sp78[1];
    arg0->f1C = sp78[2];
    arg0->f2C = arg0->f14;
    arg0->f30 = arg0->f18;
    arg0->f34 = arg0->f1C;
    angle = sp6A << 8;
    arg0->s7A = angle;
    arg0->s78 = angle;
    arg0->s76 = angle;
    arg0->f40 = (f32)(s16)(angle + 0x4000) * 0.0054931640625f;
    arg0->fB8 = (sp6B * 0x168) >> 8;
    while (arg0->fB8 > 180.0f) {
        arg0->fB8 -= 360.0f;
    }
    arg0->f28 = 0.0f;
    arg0->f180 = arg0->f18;
    if (arg0->inner != 0) {
        func_1507C3E0(arg0, &arg0->inner->f114, &arg0->inner->f116, &arg0->inner->f118);
    }
    arg0->f1CC = arg0->f18;
    arg0->s2F8 &= 0xFFEF;
    arg0->s22C |= 0x200;
    arg0->f164 = 0.0f;
    arg0->f168 = 0.0f;
    arg0->f16C = 0.0f;
    arg0->f170 = 0.0f;
    if (arg0->f127 != 0xFF) {
        arg0->inner->f23 = sp64;
        if (multiplayerActive != 0 && D_800D18A8 != 0) {
            actorCollideWithActors(arg0, ((u8 *)arg0 - actors) / 0x32C);
        }
        if (arg0->inner->f78 == 0) {
            if (arg0->inner->f19B != 4 && arg0->inner->f19B != 7) {
                arg0->f83 = 0;
            }
        }
    } else {
        arg0->f83 = 0;
    }
    if (arg0->f318 != 0) {
        func_15005818(arg0->f318, arg0, sp6C);
    }
    desc.actor = arg0;
    desc.byte = arg0->f3B;
    effectBroadcastAll(&desc, 4);
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_B21B0/actorPlaceAtEntry.s")
#endif
typedef struct GameB21B0Rec {
    s32 f0;
    s32 f4;
    s8 f8;
    s8 f9;
    u8 fA;
    u8 padB;
    s32 fC;
    u8 pad10[8];
} GameB21B0Rec;

typedef struct GameB21B0Entry {
    s32 head;
    GameB21B0Rec sub;
} GameB21B0Entry;

extern GameB21B0Entry D_800D2138[];
extern u16 D_8008FDBC;
extern u8 multiplayerActive;
extern s8 matchOver;

void func_15085710(s16 arg0, s16 arg1, s32 arg2) {
    GameB21B0Rec *p;

    if (arg0 >= 0xFF) {
        return;
    }
    switch (arg1) {
    case 0:
        D_800D2138[arg0].sub.f0 = arg2;
        break;
    case 1:
        D_800D2138[arg0].sub.f4 = arg2;
        break;
    case 2:
        if (D_8008FDBC & 1) {
            arg2 = 6;
        }
        D_800D2138[arg0].sub.f8 = arg2;
        break;
    case 3:
        p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
        p->f8 += arg2;
        p->f8 = (p->f8 >= 0x65) ? 0x64 : p->f8;
        break;
    case 4:
        if (!(D_8008FDBC & 1)) {
            p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
            p->f8 -= arg2;
        }
        break;
    case 5:
        D_800D2138[arg0].sub.f9 = arg2;
        break;
    case 6:
        p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
        p->f9 += arg2;
        p->f9 = (p->f9 >= 0x64) ? 0x63 : p->f9;
        break;
    case 7:
        p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
        p->f9 -= arg2;
        p->f9 = (p->f9 < 0) ? 0 : p->f9;
        break;
    case 8:
        D_800D2138[arg0].sub.fA = arg2;
        break;
    case 9:
        D_800D2138[arg0].sub.fC = arg2;
        break;
    case 10:
        if (multiplayerActive != 0 && matchOver != 0) {
            goto done10;
        }
        p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
        p->fC += arg2;
done10: // FAKE: block boundary before the return keeps its delay slot unfilled (nop)
        return;
    case 11:
        p = (GameB21B0Rec *)((s32)D_800D2138 + arg0 * 0x1C + 4);
        p->fC -= arg2;
        p->fC = (p->fC < 0) ? 0 : p->fC;
        break;
    }
}
/* Fields recovered from the shared 0x1C-byte player records. */
typedef struct GameB21B0PlayerRecord {
    s32 field_0;
    s32 field_4;
    s8 field_8;
    s8 field_9;
    u8 field_A;
    u8 padB;
    s32 field_C;
    u8 pad10[0xC];
} GameB21B0PlayerRecord;

extern GameB21B0PlayerRecord D_800D213C[];
extern u16 activePlayerMask;

s32 func_150859AC(s16 arg0, s16 arg1) {
    if (arg0 >= 0xFF) {
        return 0;
    }
    switch (arg1) {
    case 0:
        return activePlayerMask & (1 << arg0);
    case 1:
        return D_800D213C[arg0].field_0;
    case 2:
        return D_800D213C[arg0].field_4;
    case 3:
        return D_800D213C[arg0].field_8;
    case 4:
        return D_800D213C[arg0].field_9;
    case 5:
        return D_800D213C[arg0].field_A;
    case 6:
        return D_800D213C[arg0].field_C;
    }
}

extern u8 actors[];
extern u8 D_800D18A8;

void func_15085ABC(s16 arg0) {
    s32 i;

    if (D_800D18A8 != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if ((1 << i) & arg0) {
            func_15085710(i, 5, ((u8 (*)[0x32C])&actors)[i][0x1CA]);
        }
    }
}

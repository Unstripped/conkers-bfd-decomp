// func_150F2A60 (src/game/game_11FF10.c): stage 3: full=93 text=77 reloc=14 shape=40; frame 0x40 and s1-s4 loop constants match (index computed before D_800DBF94 indexing fixes s2/s3/s4 order, do-while with i++ before the test). Left (4 insns short): target reloads D_800CC5EC for ->disabled (mine CSEs it into v0), target leaves &actors uncoloured in the then-block (mine colours it into s0), actorDestroy address order ((x*812)-81200)+&actors
#include "types.h"
#include "game_functions.h"

typedef struct Game11FF10Actor {
    u8 pad0[0x120];
    u8 disabled;
    u8 pad121[0x1C3];
    s32 scroll;
    u8 pad2E8[0x44];
} Game11FF10Actor;

void func_10010630(u16, void *, s32, s16, u16);
void actorDestroy(u8 *, s32);
void func_1507CD64(void *, s32);
void *findActorByUniqueId(u8);
struct Blood36C3CActor;
void func_15136C3C(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(u8 *);
extern void **D_800BE4F0;
extern u8 actors;
extern u8 D_800CC40C;
extern s8 D_800CC49A;
extern void *D_800CC5EC;
extern s32 placedObjects;
extern s32 D_800DBF94;

void func_150F2A60(s32 arg0) {
    s32 i;
    Game11FF10Actor *actor;
    s32 index;

    if (D_800CC5EC == NULL) {
        return;
    }
    if (((Game11FF10Actor *)D_800CC5EC)->disabled == 0) {
        i = 0;
        do {
            actor = placedObjectFindById(0xFA - i);
            i++;
            index = ((s32)actor - placedObjects) / 160;
            if (((s32 *)D_800DBF94)[index] & 1) {
                if (D_800CC40C != 0) {
                    actorDestroy((u8 *)(D_800CC40C * 0x32C - 81200 + (u32)&actors), 0);
                }
                D_800CC49A = 0;
                func_15136C3C((struct Blood36C3CActor *)&actors, 0, 0, 1, 1, 0, 0xFF, 1);
                func_10010630(0x627, &actors, 0x6D60, 0x1F4, 0x3E8);
                func_15145A50(&actors);
                func_1507CD64(&actors, 6);
                break;
            }
        } while (i < 2);
        actor = findActorByUniqueId(0xE);
        if (actor != NULL) {
            i = actor->scroll;
        } else {
            i = 0;
        }
        func_15196318(D_800BE4F0[0], i, 0);
        func_15196318(D_800BE4F0[1], 0, -i);
        func_15196318(D_800BE4F0[2], i, 0);
        func_15196318(D_800BE4F0[3], -i, 0);
    }
}

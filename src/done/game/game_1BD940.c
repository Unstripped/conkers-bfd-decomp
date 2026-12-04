#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BD940.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void func_1000FD38(void *, void *, s32);
void resourceRefRelease(s32);

void func_15190490(void *arg0) {
    func_15190454(arg0);
    lightTypeDestroyFreeDefault(arg0);
}
void func_151904BC(void *arg0) {
    void *sp18 = (u8 *)arg0 + 0x30;

    if (*(s32 *)((u8 *)sp18 + 0x54) != 0) {
        effectNodeDestroy(*(void **)((u8 *)sp18 + 0x54));
    }
    func_1000FD38(&func_1518E298, arg0, *(s32 *)((u8 *)arg0 + 0x10));
    resourceRefRelease(*(s32 *)((u8 *)sp18 + 0x48));
}
/* Call context: effectBroadcastColumn: unique active project prototype */
void effectBroadcastColumn(s32, void *, u8);

void func_15190518(Game1E2180Actor *actor) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = actor;
    descriptor.kind = actor->field3B;
    effectBroadcastColumn(0x3E, &descriptor, 0x2A);
}

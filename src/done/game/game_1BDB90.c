#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BDB90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void func_151906E0(u8 *effect, u8 *message, u8 messageType) {
    s32 first;
    u8 *state;

    state = effect + 0x90;
    if (messageType == 0x2D) {
        first = *(s32 *)message;
        if (first == *(s32 *)(state + 8)) {
            *(s32 *)(state + 8) = *(s32 *)(message + 4);
            return;
        }
        if (*(s32 *)(message + 4) == *(s32 *)(state + 8)) {
            *(s32 *)(state + 8) = first;
        }
    }
}
void func_151D343C();

void func_1519072C(void *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = *(u8 *)((u8 *)arg0 + 0x3B);
    func_151D343C((s32)&descriptor, 0x2A);
    func_1518F45C((s32)&descriptor, 0x49);
}

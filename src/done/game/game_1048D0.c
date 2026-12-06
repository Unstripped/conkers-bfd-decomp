#include "types.h"

/*
 * Reviewed source unit: src/game/game_1048D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

typedef struct Game1048D0Effect {
    u8 pad0[0x28];
    u8 channels[3];
    u8 pad2B[0x2D];
    s32 flags;
} Game1048D0Effect;

void func_150D7420(void *effect, u8 *message, u8 messageType) {
    Game1048D0Effect *state = effect;
    u8 temp_v0;

    if (messageType == 0x36) {
        temp_v0 = *message;
        switch (temp_v0) {                          /* irregular */
        case 1:
            state->flags = state->flags | 2;
            state->channels[0] = 0xFF;
            state->channels[1] = 0;
            state->channels[2] = 0;
            return;
        case 2:
            state->flags = state->flags | 2;
            state->channels[0] = 0xFF;
            state->channels[1] = 0;
            state->channels[2] = 0;
            return;
        case 3:
            state->channels[0] = 0;
            state->flags = state->flags | 2;
            state->channels[1] = 0xFF;
            state->channels[2] = 0;
            return;
        default:
        case 0:
            state->flags = state->flags & ~2;
            break;
        }
    }
}
void func_150D74DC(void *effect, u8 *message, u8 messageType) {
    Game1048D0Effect *state = effect;
    u8 temp_v0;

    if (messageType == 0x36) {
        temp_v0 = *message;
        switch (temp_v0) {                          /* irregular */
        case 1:
            state->flags = state->flags & ~2;
            return;
        case 2:
            state->flags = state->flags | 2;
            state->channels[0] = 0xFF;
            state->channels[1] = 0;
            state->channels[2] = 0;
            return;
        case 3:
            state->channels[0] = 0;
            state->flags = state->flags | 2;
            state->channels[1] = 0xFF;
            state->channels[2] = 0;
            return;
        default:
        case 0:
            state->flags = state->flags & ~2;
            break;
        }
    }
}
void func_150D758C(void *effect, u8 *message, u8 messageType) {
    Game1048D0Effect *state = effect;
    u8 temp_v0;

    if (messageType == 0x36) {
        temp_v0 = *message;
        switch (temp_v0) {                          /* irregular */
        case 1:
            state->flags = state->flags & ~2;
            return;
        case 2:
            state->flags = state->flags & ~2;
            return;
        case 3:
            state->channels[0] = 0;
            state->flags = state->flags | 2;
            state->channels[1] = 0xFF;
            state->channels[2] = 0;
            return;
        default:
        case 0:
            state->flags = state->flags & ~2;
            break;
        }
    }
}

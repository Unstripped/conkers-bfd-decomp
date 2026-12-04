#include "types.h"
#include "PR/mbi.h"

/*
 * Reviewed source unit: src/game/game_10CD70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 *
 * TODO: Implement these source-unit functions:
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game10CD70Indices {
    u8 values[3];
} Game10CD70Indices;

typedef struct Game10CD70Record {
    u8 pad0[0x14];
    u8 active;
    u8 pad15[0x1F];
} Game10CD70Record;

extern Game10CD70Indices D_80088984;
extern Game10CD70Record *scenePointTable;

s32 func_150DF8C0(s32 arg0) {
    Game10CD70Indices indices = D_80088984;

    if (scenePointTable[indices.values[arg0]].active != 0) {
        return 1;
    }
    return 0;
}

typedef struct Game10CD70Actor {
    u8 pad0[0x14];
    f32 x, y, z;
} Game10CD70Actor;

void *findActorByUniqueId(u8);
void scenePointSetDisabled(u32, s32);
void scenePointSetPosition(s32, s16, s16, s16);
void levelTextureFrameAdvance(s32, s32);
extern Gfx *levelAssetCommands;
extern s32 frameTicks;
extern u8 D_800D9950[];

void func_150DF920(s32 arg0) {
    Game10CD70Actor *actor;
    s32 actorId;
    s32 slot;
    s32 oldSlot;
    s32 iteration;
    f32 x;
    f32 y;
    f32 z;
    s32 active;
    Gfx *commands;
    s32 index;
    s32 opcode;
    s32 vertical;
    u8 *scroll;

    if (arg0 == 0) {
        levelTextureFrameAdvance(5, 4);
        actorId = 6;
        slot = 3;
        for (iteration = 0; iteration < 2; iteration++) {
            actor = findActorByUniqueId(actorId);
            actorId = 7;
            if (actor != NULL) {
                scenePointSetDisabled(slot, 0);
                oldSlot = slot;
                slot = 4;
                x = actor->x;
                y = actor->y + 200.0f;
                z = actor->z;
                scenePointSetPosition(oldSlot, x, y, z);
            } else {
                oldSlot = slot;
                slot = 4;
                scenePointSetDisabled(oldSlot, 1);
            }
        }
        commands = levelAssetCommands;
        for (iteration = 0, scroll = D_800D9950; iteration != 3; iteration++, scroll++) {
            active = func_150DF8C0(iteration);
            index = -1;
            if (active != 0) {
                if (*scroll < 0x60) {
                    *scroll += frameTicks;
                    if (*scroll > 0x60) {
                        *scroll = 0x60;
                    }
                }
            } else {
                *scroll = 0;
            }
            do {
                index++;
                while (*(s8 *)&commands[index] != -3 && *(s8 *)&commands[index] != -0x21) { // FAKE: s8 view of the opcode byte (lb 0) keeps the per-pass sll/addu index addressing; the Gdma cmd bitfield or an s8 union member strength-reduce the scan to a pointer walk (score 3220), (s8)(w0 >> 24) scores 5440
                    index++;
                }
                if (*(s8 *)&commands[index] == -0x21) { // FAKE: s8 view of the opcode byte, as in the scan loop
                    index = -1;
                    break;
                }
            } while (commands[index].words.w1 != (iteration << 24) + 0x02000000);
            if (index == -1) {
                continue;
            }
            opcode = *(s8 *)&commands[index]; // FAKE: s8 view of the opcode byte, as in the scan loop
            while (opcode != -0xE) {
                index++;
                opcode = *(s8 *)&commands[index]; // FAKE: s8 view of the opcode byte, as in the scan loop
            }
            if (index != -1) { // ORIG: the target re-tests index == -1 (beq s0,s5 at 0x150DFB24) after the continue test at 0x150DFAF0
                if (active != 0) {
                    opcode = commands[index].words.w0 & 0xFFF;
                    vertical = (commands[index].words.w0 >> 12) & 0xFFF;
                    opcode += (*scroll / 16) * frameTicks;
                } else {
                    opcode = 2;
                    vertical = 2;
                }
                commands[index].words.w0 = ((vertical & 0xFFF) << 12) | 0xF2000000 | (opcode & 0xFFF);
            }
        }
    }
}

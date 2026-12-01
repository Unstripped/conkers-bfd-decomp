#include "types.h"

/*
 * Reviewed source unit: src/game/game_CD5A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 * .bss evidence: docs/evidence/data-layout/game_cd5a0_bss.md
 */

typedef struct GameCD5A0Record {
    u32 active : 1;
    u32 enabled : 1;
    u32 kind : 4;
    u32 reserved : 26;
    u32 field_4;
    u32 field_8;
} GameCD5A0Record;

GameCD5A0Record frameAnimations[10];

void frameAnimationsClear(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        frameAnimations[i].active = 0;
        frameAnimations[i].field_4 = 0;
        frameAnimations[i].field_8 = 0;
    }
}

extern u16 frameAnimationTicks[];
extern u16 frameAnimationCounts[];
extern s32 frameTicks;

void frameAnimationsUpdate(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (frameAnimations[i].active && frameAnimations[i].enabled == 1) {
            frameAnimations[i].field_8 += frameTicks;
            if (frameAnimations[i].field_8 >= frameAnimationTicks[frameAnimations[i].kind]) {
                frameAnimations[i].field_8 -= frameAnimationTicks[frameAnimations[i].kind];
                frameAnimations[i].field_4++;
                if (frameAnimationCounts[frameAnimations[i].kind] != 0) {
                    frameAnimations[i].field_4 %= frameAnimationCounts[frameAnimations[i].kind];
                }
            }
        }
    }
}

s32 frameAnimationStart(s32 arg0, s32 *arg1) {
    GameCD5A0Record *record;

    record = &frameAnimations[arg0];
    if (record->active) {
        return 0;
    }
    record->active = 1;
    record->enabled = 0;
    record->kind = arg1[1];
    record->field_4 = 0;
    return 1;
}

s32 frameAnimationCommand(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 0:
        frameAnimations[arg0].enabled = 1;
        return 1;
    case 1:
        frameAnimations[arg0].enabled = 0;
        return 1;
    case 2:
        frameAnimations[arg0].field_4 = arg2[2];
        return 1;
    default:
        return 0;
    }
}

s32 frameAnimationQuery(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 3) {
        return frameAnimations[arg0].field_4;
    }
    return 0;
}

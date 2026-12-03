#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AB760.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

extern s32 frameTicks;

/* Source-local actor view (shared layout: struct127); channel order is numeric, not left/right.
 * The expression timer retains its 0xFFFE/0xFFFF sentinel meanings.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
typedef struct GameAB760State {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u8 id;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 pad6[0x62];
    /* 0x68 */ u8 textureSelector[2];
    /* 0x6A */ u8 blinkControl[2];
    /* 0x6C */ u8 blinkCode[2];
    /* 0x6E */ u8 blinkTimer;
    /* 0x6F */ u8 expressionIndex;
    /* 0x70 */ u8 defaultExpression;
    /* 0x71 */ u8 expressionPriority;
    /* 0x72 */ u16 expressionTimer;
    /* 0x74 */ u8 pad74[0x20];
    /* 0x94 */ s32 hiddenPartMask;
    /* 0x98 */ u8 pad98[0x8F];
    /* 0x127 */ u8 playerIndex;
    /* 0x128 */ u8 pad128[0xC];
    /* 0x134 */ u8 morphShape;
    /* 0x135 */ u8 morphTimer;
    /* 0x136 */ u8 pad136[0x94];
    /* 0x1CA */ u8 health;
    /* 0x1CB */ u8 pad1CB[0x151];
    /* 0x31C */ struct126 *playerData;
} GameAB760State;

extern u8 D_800C35EA;

/* Descriptive role: actor_update_blink. A player actor whose player is dying keeps both eye
 * channels closed; otherwise the channels toggle when the blink timer runs out (closed for one
 * tick, open for 10-149 ticks) unless blinkCode[0] is 1.
 */
void func_1507E2B0(GameAB760State *actor) {
    s32 timer;
    u32 closed;
    s32 ticks;

    if ((actor->id != 0x2B) && (D_800C35EA != 1)) {
        if (actor->playerIndex != 0xFF) {
            closed = 1;
            if (actor->playerData->deathState != 0) {
                actor->blinkControl[1] = actor->blinkControl[0] = (s32)(closed | 0); // FAKE: | 0 blocks copy propagation, the (s32) cvt counts one load (Q0453/Q2057)
                return;
            }
        }
        if (actor->blinkControl[0] >= 3) {
            actor->blinkControl[0] = 0;
        }
        if (actor->blinkControl[1] >= 3) {
            actor->blinkControl[1] = 0;
            closed = 0; // FAKE: dead store stops uopt moving the next closed = 1 to the join (Q2044)
        }
        timer = actor->blinkTimer;
        ticks = frameTicks;
        closed = 1;
        if (timer >= ticks) {
            actor->blinkTimer = timer - ticks;
            return;
        }
        actor->blinkTimer = 0;
        if (actor->blinkCode[0] != 1) {
            actor->blinkControl[0] ^= 1;
            actor->blinkControl[1] ^= 1;
            if (actor->blinkControl[0] == 0) {
                actor->blinkTimer = (randomU32() % 140) + 10;
                return;
            }
            actor->blinkTimer = closed | 0; // FAKE: blocks copy propagation (Q0453)
        }
    }
}

/* Descriptive role: actor_update_lady_cog_eye_parts.
 * Models 15/70/76 select paired eye parts from actor +0x6C/+0x6D; set bits
 * in actor +0x94 hide parts. Channel order does not establish left/right.
 * Evidence: docs/evidence/assets/naming/lady_cog_eye_part_semantics.md.
 * Naming only: the excluded candidate remains unmatched.
 */
void func_1507E3C0(void *actor) {
    s32 i;
    s32 eyePartStates[2];
    u8 modelIndex;
    GameAB760State *state;

    state = actor;
    modelIndex = state->id;
    if ((modelIndex == 0xF) || (modelIndex == 0x46) || (modelIndex == 0x4C)) {
        for (i = 0; i < 2; i++) {
            eyePartStates[i] = state->blinkCode[i];
            if (eyePartStates[i] >= 0xA) {
                eyePartStates[i] -= 0xA;
                if (eyePartStates[i] == 5) {
                    eyePartStates[i] = 0;
                } else if (eyePartStates[i] == 1) {
                    eyePartStates[i] = 1;
                } else {
                    eyePartStates[i] = 2;
                }
            } else if (eyePartStates[i] < 2) {
                eyePartStates[i] += 1;
            }
        }
        state->hiddenPartMask |= 0x7E;
        if (eyePartStates[0] == 0) {
            state->hiddenPartMask &= ~8;
        } else if (eyePartStates[0] == 1) {
            state->hiddenPartMask &= ~0x10;
        } else {
            state->hiddenPartMask &= ~4;
        }
        if (eyePartStates[1] == 0) {
            state->hiddenPartMask &= ~0x20;
        } else if (eyePartStates[1] == 1) {
            state->hiddenPartMask &= ~0x40;
        } else {
            state->hiddenPartMask &= ~2;
        }
    }
}
void func_150302F0(void *, s32);
void actorApplyCurrentExpression(GameAB760State *, s32);
u8 *actorGetExpressionRecord(void *, s32);
void actorDispatchExpressionAction(void *, s32, s32);
s32 actorGetExpressionCount(void *);
u8 *actorGetExpressionActionTable(void *, s32 *);
extern void *modelInfoTable[];

/* Descriptive role: actor_set_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actorSetExpression(u8 *actor, s32 expressionIndex, s32 morphDurationOverride) {
    u8 *previousExpression;
    u8 *actionIds;
    GameAB760State *state;

    state = (GameAB760State *)actor;
    if (expressionIndex < actorGetExpressionCount(actor)) {
        previousExpression = actorGetExpressionRecord(actor, state->expressionIndex);
        if (previousExpression[4] != 0) {
            actionIds = actorGetExpressionActionTable(actor, 0);
            if (actionIds != 0) {
                func_150302F0(actor, actionIds[previousExpression[4] - 1]);
            }
        }
        state->expressionIndex = expressionIndex;
        actorApplyCurrentExpression(state, morphDurationOverride);
        if (morphDurationOverride != 0) {
            state->morphTimer = morphDurationOverride;
        } else {
            state->morphTimer = actorGetExpressionRecord(actor, expressionIndex)[3];
        }
    }
}
/* Semantic role: actor_apply_current_expression, including its action and selectors.
 * See docs/evidence/assets/naming/character_expression_semantics.md; keep the linked symbol stable.
 */
void actorApplyCurrentExpression(GameAB760State *actor, s32 morphDurationOverride) {
    u8 *expressionRecord;
    u8 selector;
    u8 morphShape;

    expressionRecord = actorGetExpressionRecord(actor, actor->expressionIndex);
    if (expressionRecord != 0) {
        actorDispatchExpressionAction(actor, expressionRecord[4], *(u16 *)(expressionRecord + 6));
        morphShape = expressionRecord[2];
        if (actor->morphShape != morphShape) {
            actor->morphShape = morphShape;
            if (morphDurationOverride == 0) {
                actor->morphTimer = expressionRecord[3];
            } else {
                actor->morphTimer = morphDurationOverride;
            }
        }
        actor->blinkCode[0] = expressionRecord[0] + 0xA;
        actor->blinkCode[1] = expressionRecord[1] + 0xA;
        selector = expressionRecord[8];
        if (selector != 0) {
            actor->textureSelector[0] = selector;
        } else {
            actor->textureSelector[0] = *((u8 *)modelInfoTable[actor->id] + 0x3B);
        }
        selector = expressionRecord[9];
        if (selector != 0) {
            actor->textureSelector[1] = selector;
        } else {
            actor->textureSelector[1] = *((u8 *)modelInfoTable[actor->id] + 0x3C);
        }
    }
}

/* Descriptive role: actor_can_update_blink.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 actorCanUpdateBlink(GameAB760State *actor) {
    s32 representationModelIndex;
    u8 expressionIndex;

    if (actor->health == 0) {
        return 0;
    }
    if (actor->expressionIndex == actor->defaultExpression) {
        return 1;
    }
    representationModelIndex = actorGetOverrideOrBaseModel(actor);
    expressionIndex = actor->expressionIndex;
    if (representationModelIndex == 0) {
        if (expressionIndex == 0x15) {
            return 1;
        }
    } else if (representationModelIndex == 0x52) {
        return 1;
    }
    return 0;
}

void func_1507E2B0(GameAB760State *);

void func_1507E73C(GameAB760State *actor) {
    s32 timer;

    if (actor->unk5 != 2) {
        if (actor->expressionTimer != 0) {
            timer = actor->expressionTimer;
            if (timer == 0xFFFE) {
                return;
            }
            if (timer != 0xFFFF) {
                if (frameTicks < timer) {
                    actor->expressionTimer = timer - frameTicks;
                } else {
                    actor->expressionTimer = 0;
                }
            }
        }
        if (actorCanUpdateBlink(actor) != 0) {
            func_1507E2B0(actor);
        }
        if ((actor->expressionTimer == 0) && (actor->expressionIndex != actor->defaultExpression)) {
            actorRestoreDefaultExpression(actor);
        }
    }
}
/* Descriptive role: actor_request_expression. A changed request applies unless the current
 * expression is a non-default one with a running timer and the request does not outrank it
 * (priority 3 always applies).
 */
void func_1507E7E4(GameAB760State *actor, u8 expressionIndex, u8 priority, u16 timer, s32 morphDurationOverride) {
    u8 *previousExpression;
    u8 *actionIds;

    if (((expressionIndex != actor->expressionIndex) || (priority != actor->expressionPriority) ||
         (timer != actor->expressionTimer)) &&
        ((priority == 3) || (actor->expressionIndex == actor->defaultExpression) ||
         (actor->expressionIndex == expressionIndex) || (actor->expressionTimer == 0) ||
         (actor->expressionPriority < priority))) {
        if (expressionIndex < actorGetExpressionCount(actor)) {
            previousExpression = actorGetExpressionRecord(actor, actor->expressionIndex);
            if (previousExpression[4] != 0) {
                actionIds = actorGetExpressionActionTable(actor, 0);
                if (actionIds != 0) {
                    func_150302F0(actor, actionIds[previousExpression[4] - 1]);
                }
            }
            actor->expressionIndex = expressionIndex;
            actor->expressionTimer = timer;
            actor->expressionPriority = priority;
            actorApplyCurrentExpression(actor, morphDurationOverride);
        }
    }
}

/* Relocated eight-byte indexed-asset descriptor; field widths are unchanged. */
typedef struct GameAB760ValueRecord {
    s32 dataAddress;
    s32 sizeBytes;
} GameAB760ValueRecord;

/* Descriptive role: actor_get_expression_record.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
u8 *actorGetExpressionRecord(void *actor, s32 expressionIndex) {
    s32 expressionAddress;
    GameAB760ValueRecord *descriptor;

    descriptor = modelInfoTable[actorGetOverrideOrBaseModel(actor)];
    if (descriptor != 0) {
        expressionAddress = (--descriptor)->dataAddress; // FAKE: pre-decrement steers the descriptor -8 adjust (descriptor[-1] fails)
        if (expressionAddress != 0) {
            return (u8 *)((expressionIndex * 0xA) + expressionAddress);
        }
    }
    return 0;
}
/* Descriptive role: actor_get_expression_count.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 actorGetExpressionCount(void *actor) {
    GameAB760ValueRecord *descriptor;
    struct127 *state;
    s32 modelIndex;
    s32 defaultsModelIndex;

    state = actor;
    modelIndex = state->id;
    if (modelIndex != 0x96) {
        defaultsModelIndex = actorGetOverrideOrBaseModel(actor);
    } else {
        defaultsModelIndex = modelIndex;
    }
    if (defaultsModelIndex == 0xFF) {
        return 0;
    }
    descriptor = modelInfoTable[defaultsModelIndex];
    if (descriptor != 0) {
        return (u32)(--descriptor)->sizeBytes / 10U; // FAKE: pre-decrement steers the descriptor -8 adjust (descriptor[-1] fails)
    }
    return 0;
}
void func_1507E9E8(s32 unused0, s32 unused1) {
}
extern u8 D_8009D910[];

/* Descriptive role: actor_get_expression_action_table.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
u8 *actorGetExpressionActionTable(void *actor, s32 *countOut) {
    if (actorGetOverrideOrBaseModel(actor) == 0) {
        if (countOut != 0) {
            *countOut = 5;
        }
        return D_8009D910;
    }
    if (countOut != 0) {
        *countOut = 0;
    }
    return 0;
}
s32 actorStartActionList(void *, s32, f32, s32);
extern f32 D_8009B8A0;

/* Descriptive role: actor_dispatch_expression_action.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actorDispatchExpressionAction(void *actor, s32 actionSelector, s32 actionParameterRaw) {
    u8 *actionIds;

    if (actionSelector != 0) {
        actionIds = actorGetExpressionActionTable(actor, 0);
        if (actionIds != 0) {
            actorStartActionList(actor, actionIds[actionSelector - 1], (f32)actionParameterRaw * D_8009B8A0, 0);
        }
    }
}

/* Descriptive role: actor_restore_default_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actorRestoreDefaultExpression(GameAB760State *actor) {
    func_1507E7E4(actor, actor->defaultExpression, 3, 0xFFFF, 0xA);
    actor->expressionPriority = 0;
    actor->expressionTimer = 0;
    if (actor->blinkCode[0] >= 0xA) {
        actor->blinkCode[0] = 0;
        actor->blinkControl[0] = 0;
    }
    if (actor->blinkCode[1] >= 0xA) {
        actor->blinkCode[1] = 0;
        actor->blinkControl[1] = 0;
    }
}
void actorSetDefaultExpression(GameAB760State *actor, s32 expressionIndex);

/* Descriptive role: actor_set_default_expression_zero.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actorSetDefaultExpressionZero(GameAB760State *actor) {
    actorSetDefaultExpression(actor, 0);
}

void actorSetDefaultExpression(GameAB760State *actor, s32 expressionIndex) {
    if (expressionIndex != actor->defaultExpression) {
        actor->defaultExpression = expressionIndex;
        actorRestoreDefaultExpression(actor);
    }
}

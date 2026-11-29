#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_A28B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15075650
 * - func_150768DC
 * - func_15077508
 * - scriptEvalActorCondition
 * - func_15079B30
 * - func_1507AA48
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameA28B0NestedState {
    u8 pad0[0x75];
    u8 field_75;
} GameA28B0NestedState;

typedef struct GameA28B0State {
    s32 field_0;
    u8 modelIndex;
    u8 field_5;
    u8 pad6[0xE];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad20[0x4F];
    u8 field_6F;
    u8 field_70;
    u8 field_71;
    u16 field_72;
    u8 pad74[2];
    u16 field_76;
    u16 field_78;
    u16 field_7A;
    u8 pad7C[0xD];
    u8 field_89;
    u8 field_8A;
    u8 pad8B[0x1D];
    u8 field_A8;
    u8 padA9[7];
    u8 field_B0;
    u8 padB1[0x5D];
    u8 field_10E;
    u8 pad10F[0xD5];
    u8 field_1E4;
    u8 pad1E5[0x39];
    u8 pathIndex;
    u8 pad21F[3];
    u8 targetSlot;
    u8 pad223[6];
    u8 field_229;
    u8 pad22A[8];
    u8 field_232;
    u8 pad233[2];
    u8 field_235;
    u8 field_236;
    u8 pad237;
    u8 field_238;
    u8 field_239;
    u8 pad23A;
    u8 field_23B;
    u8 pad23C;
    u8 field_23D;
    u8 field_23E;
    u8 pad23F[0xB];
    u8 field_24A;
    u8 pad24B[6];
    u8 field_251;
    u8 pad252[2];
    u8 field_254;
    u8 pad255[0xC7];
    GameA28B0NestedState *nested_31C;
} GameA28B0State;

extern GameA28B0State *currentActor;

extern f32 D_800D1898[];
void scriptBeginMove(void);
void func_15075650(void);
void actorStopActionList(void *arg0, s32 arg1);

extern u8  scriptOperand0;
extern u8  scriptOperand1;
extern u8  scriptOperand2;
extern u8  scriptOperand3;
void scriptJump(s32 target) {
    u8 count;
    u8 label;

    if (target < 0xF7) {
        *(u8 **)((u8 *)currentActor + 0x218) = (u8 *)((u32)*(u8 **)((u8 *)currentActor + 0x218) + (u32)target * 5U);
        return;
    }
    for (count = 0; count < 100; count++) {
        if (**(u8 **) ((u8 *) currentActor + 0x218) < 0xF7) {
            *(u8 **) ((u8 *) currentActor + 0x218) += 5;
        } else {
            label = **(u8 **) ((u8 *) currentActor + 0x218);
            *(u8 **) ((u8 *) currentActor + 0x218) += 1;
            if (target == label) {
                *(u8 **) ((u8 *) currentActor + 0x218) -= 5;
                return;
            }
        }
    }
}

void func_15075498(void) {
    u32 value;

    value = scriptOperand3;
    if ((value &= 0x7F) != 0x7F) {
        *(s16 *)((u8 *)currentActor + 0x244) = value;
    }
    *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) & ~0x143E);
    if (scriptOperand0 == 0xFA) {
        *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) | 0x22);
    } else if (scriptOperand0 == 0xFB) {
        *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) | 4);
    }
    if (scriptOperand3 & 0x80) {
        *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) | 0x10);
    }
}
extern f32 D_8009A13C;
extern u8 multiplayerActive;

void scriptBeginMove(void) {
    currentActor->pad223[0] = 0;
    *(s16 *)((u8 *)currentActor + 0x21C) = (s16) (scriptOperand0 * 0x64);
    if (scriptOperand2 != 0xFF) {
        *(f32 *)((u8 *)currentActor + 0x44) = (f32) (u32) scriptOperand2;
        if (*(f32 *)((u8 *)currentActor + 0x44) == 1.0f) {
            *(f32 *)((u8 *)currentActor + 0x44) = 0.5f;
        }
        if ((multiplayerActive != 0) && (currentActor->modelIndex == 0x28) && (*(u8 *)((u8 *)currentActor->nested_31C + 0x128) & 1)) {
            *(f32 *)((u8 *)currentActor + 0x44) = (f32) (*(f32 *)((u8 *)currentActor + 0x44) * D_8009A13C);
        }
    }
    func_15075498();
}
extern u8 *pathPointCounts;


#if 0 /* CONKER_DEFERRED_CANDIDATE func_15075650 CURRENT (3069) */
void func_15075650(void) {
    u8 count;
    u8 previous;
    u8 limit;
    u8 minimum;
    u8 override;
    u8 current;
    u8 selected;

    limit = pathPointCounts[currentActor->pad10F[0x30]] - 1;
    override = currentActor->pad21F[0];
    if (override != 0) {
        limit = override;
    }
    minimum = currentActor->pad21F[1];
    count = limit;
    count -= minimum;
    if (scriptOperand1 == 0xFF) {
        if (currentActor->pad223[0] != 13) {
            currentActor->field_21E = func_150ADA20() % count + currentActor->pad21F[1];
            goto reload_state;
        }
    } else if (scriptOperand1 == 0xFE) {
        if (currentActor->pad223[0] != 13) {
            current = currentActor->field_21E;
            previous = current - 1;
            if (minimum >= current) {
                previous = limit - 1;
            }
            selected = func_150ADA20() % count + currentActor->pad21F[1];
            if (previous != selected) {
                currentActor->field_21E = selected;
            }
        }
    } else {
        if (scriptOperand1 == 0xFF) {
            currentActor->field_21E = limit - 1;
        } else {
            currentActor->field_21E = scriptOperand1;
        }
    }
reload_state:
    currentActor->pad223[0] = 0;
    *(s16 *) ((u8 *) currentActor + 0x21C) = scriptOperand0 * 100;
    if (scriptOperand2 != 0xFF) {
        *(f32 *) ((u8 *) currentActor + 0x44) = (f32) (u32) scriptOperand2;
        if (*(f32 *) ((u8 *) currentActor + 0x44) == 1.0f) {
            *(f32 *) ((u8 *) currentActor + 0x44) = 0.5f;
        }
    }
    current = currentActor->pad21F[1];
    if (currentActor->field_21E < current) {
        currentActor->field_21E = current;
    }
    func_15075498();
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15075650 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/func_15075650.s")
typedef struct {
    u8 pad_0[8];
    s16 values[1][4];
} GameA28B0ValueGrid;

extern GameA28B0ValueGrid **pathPointTables;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void scriptOpMoveToPathPointInTime(void) {
    f32 x;
    f32 z;
    f32 distance;
    u8 *point;

    scriptBeginMove();
    point = (u8 *) pathPointTables[currentActor->pad10F[0x30]] + currentActor->pathIndex * 8;
    x = (f32) *(s16 *) (point + 8) - currentActor->position_x;
    z = (f32) *(s16 *) (point + 12) - currentActor->position_z;
    distance = sqrtf(x * x + z * z);
    x = (f32) (u32) scriptOperand1;
    *(f32 *) ((u8 *) currentActor + 0x44) = 2.0f * (distance / x);
}
void scriptOpJumpIfPathPosition(void) {
    s32 position;
    s32 desired;
    s32 matched;

    matched = 0;
    position = currentActor->pathIndex - (s8)currentActor->pad21F[2];
    if (position < 0) {
        position += pathPointCounts[currentActor->pad10F[0x30]] - 1;
    } else if (position >= pathPointCounts[currentActor->pad10F[0x30]] - 1) {
        position -= pathPointCounts[currentActor->pad10F[0x30]] - 1;
    }
    desired = scriptOperand1 == 0xFF ? pathPointCounts[currentActor->pad10F[0x30]] - 2 : scriptOperand1;
    if (scriptOperand2 == 0) {
        if (desired == position) {
            matched = 1;
        }
    } else if (scriptOperand2 == 1) {
        if (desired != position) {
            matched = 1;
        }
    } else if (scriptOperand2 == 2) {
        if (desired < position) {
            matched = 1;
        }
    } else if (position < desired) {
        matched = 1;
    }
    if (matched != 0) {
        scriptJump(scriptOperand0);
    }
}


void scriptOpJumpIfPathIndex(void) {
    u8 pathIndex;

    pathIndex = currentActor->pathIndex;
    if (((scriptOperand2 == 0) && (scriptOperand1 == pathIndex)) || ((scriptOperand2 == 1) && (scriptOperand1 != pathIndex))) {
        scriptJump((s32) scriptOperand0);
    }
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_15075AAC(void) {
    f32 absolute_x;
    f32 x;
    f32 z;
    u8 *point;

    scriptBeginMove();
    point = (u8 *) pathPointTables[currentActor->pad10F[0x30]] + scriptOperand1 * 8;
    x = (f32) *(s16 *) point - currentActor->position_x;
    z = (f32) *(s16 *) (point + 4) - currentActor->position_z;
    absolute_x = fabsf(x);
    if (fabsf(z) + absolute_x < 40.0f) {
        *(s16 *) ((u8 *) currentActor + 0x21C) = 0;
        *(f32 *) ((u8 *) currentActor + 0x3C) = 0.0f;
    }
}
void func_15075B60(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 0xA;
}
void func_15075B8C(void) {
    func_15075650();
    currentActor->pad223[0] = 0xA;
}
void func_15075BB8(void) {
    scriptBeginMove();
    *(u16 *)((u8 *)currentActor + 0x22C) =
        (u16) (*(u16 *)((u8 *)currentActor + 0x22C) | 2);
}

void func_15075BE8(void) {
    if (scriptOperand3 != 0) {
        *(u16 *)((u8 *)currentActor + 0x22C) = (u16) (*(u16 *)((u8 *)currentActor + 0x22C) | 0x80);
    }
    currentActor->pad233[0] = scriptOperand0;
}
void scriptOpSetYVelocityAndGravity(void) {
    if (scriptOperand3 != 1) {
        *(f32 *)((u8 *)currentActor + 0x20) = (f32) (s16) ((scriptOperand2 << 8) | scriptOperand0);
    }
    if (scriptOperand3 != 2) {
        *(f32 *)((u8 *)currentActor + 0x24) = (f32) (s8) scriptOperand1;
    }
}
void func_15075CA0(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 1;
}
void func_15075CCC(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 0x10;
    currentActor->pad22A[7] = scriptOperand1;
}
void func_15075D0C(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 0xF;
}
void func_15075D38(void) {
    func_15075CA0();
    currentActor->pad223[0] = 0xE;
}
void func_15075D64(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 0xC;
    currentActor->targetSlot = 0;
}
void func_15075D9C(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 9;
}
void func_15075DC8(void) {
    func_15075CA0();
}
s32 actorFindScript(s32, s32);

void scriptOpSwitchScript(void) {
    if (scriptOperand1 == 0) {
        scriptOperand1 = currentActor->field_232;
    }
    if (scriptOperand3 != 0) {
        currentActor->field_232 = scriptOperand3;
    }
    *(s32 *)((u8 *)currentActor + 0x218) =
        actorFindScript(0, scriptOperand1);
    *(s32 *)((u8 *)currentActor + 0x218) =
        *(s32 *)((u8 *)currentActor + 0x218) - 5;
}
void func_15075E6C(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 2;
}
void func_15075E98(void) {
    currentActor->field_235 = scriptOperand0;
}

void scriptOpJumpRandom(void) {
    if ((u32) (func_150ADA20() % 100U) < (u8) scriptOperand2) {
        scriptJump((s32) scriptOperand0);
    }
}


void func_15075F00(void) {
    currentActor->pad233[1] = scriptOperand0;
    currentActor->field_236 = scriptOperand1;
    currentActor->pad237 = scriptOperand2;
}
void func_15075F40(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 3;
}
void func_15075F6C(void) {
    if (scriptOperand0 != 0) {
        if (scriptOperand2 == 0) {
            *(f32 *)((u8 *)currentActor + 0x20) = (f32)(u32)scriptOperand0;
        } else {
            *(f32 *)((u8 *)currentActor + 0x20) = (f32)-(s32)scriptOperand0;
        }
    }
    if (scriptOperand1 != 0) {
        *(f32 *)((u8 *)currentActor + 0x24) = (f32)(u32)scriptOperand1;
    }
    currentActor->pad20[0x1A] = scriptOperand3;
}

extern f32 D_8009A140;

void scriptOpJumpToPathPoint(void) {
    f32 dz;
    f32 dx;
    f32 travelTime;
    void *point;

    scriptBeginMove();
    currentActor->pathIndex = scriptOperand1;
    point = (u8 *)pathPointTables[currentActor->pad10F[0x30]] + (scriptOperand1 * 8);
    dx = (f32) *(s16 *)((u8 *)point + 8) - currentActor->position_x;
    dz = (f32) *(s16 *)((u8 *)point + 0xC) - currentActor->position_z;
    travelTime = 2.0f * (sqrtf((dx * dx) + (dz * dz)) / *(f32 *)((u8 *)currentActor + 0x44));
    if (travelTime < 12.0f) {
        *(f32 *)((u8 *)currentActor + 0x44) *= travelTime * D_8009A140;
        travelTime = 12.0f;
    }
    *(s16 *)((u8 *)currentActor + 0x21C) = (s16) (u32) (travelTime * 100.0f);
    *(f32 *)((u8 *)currentActor + 0x20) = (f32) (*(f32 *)((u8 *)currentActor + 0x24) * travelTime * 0.5f);
    currentActor->pad223[0] = 4;
}
void func_150761C8(void) {
    func_15075650();
    currentActor->pad223[0] = 5;
}
void func_150761F4(void) {
    currentActor->pad223[0] = 6;
    *(u16 *)((u8 *)currentActor + 0x22C) = (u16) (*(u16 *)((u8 *)currentActor + 0x22C) & 0xFFFE);
}
void func_15076220(void) {
    func_150761F4();
    *(u16 *)((u8 *)currentActor + 0x22C) = (u16) (*(u16 *)((u8 *)currentActor + 0x22C) | 1);
}
void actorPlayTrackedSound(s32, GameA28B0State *, u16, s32, s32, s32, s32);

void scriptOpPlayTrackedSound(void) {
    s32 id;

    id = (scriptOperand0 << 8) | scriptOperand1;
    actorPlayTrackedSound(id, currentActor, 0x7D00, -100, 500, 2500, scriptOperand2);
}
extern void func_1000CBA8(u8);

void func_150762B0(void) {
    func_1000CBA8(scriptOperand0);
}

void func_150762D4(void) {
    func_151669A0((s32)currentActor->position_x,
                  (s32)(currentActor->position_y + 100.0f),
                  (s32)currentActor->position_z, 0.45f, 0xFF, 0);
}
void func_15076340(void) {
    if (currentActor->padB1[0x56] == 0) {
        scriptJump((s32) scriptOperand0);
    }
    if (scriptOperand1 != 0) {
        currentActor->padB1[0x56] = 0;
    }
}
void func_15076394(void) {
    currentActor->field_236 = scriptOperand0;
}
void func_150763B0(void) {
    if (scriptOperand0 == 0x80) {
        currentActor->pad1E5[0] = (*(u8 **)((u8 *)currentActor + 0x144))[0xF];
    } else {
        currentActor->pad1E5[0] = scriptOperand0;
    }
    currentActor->pad1E5[2] = 0;
    if (scriptOperand2 != 0) {
        currentActor->pad1E5[0] += func_150ADA20() % (u8) scriptOperand2;
    }
    if (scriptOperand3 == 1) {
        currentActor->pad1E5[1] = 0;
        currentActor->pad1E5[3] = 0;
        return;
    }
    if (scriptOperand3 == 2) {
        currentActor->pad1E5[1] = scriptOperand1;
        currentActor->pad1E5[3] = 0;
        return;
    }
    if (scriptOperand1 == 0) {
        currentActor->pad1E5[1] = currentActor->pad1E5[0];
        currentActor->pad1E5[3] = 0;
    }
}
void func_150764C8(void) {
    currentActor->field_238 = scriptOperand0;
}
void func_150764E4(void) {
    currentActor->field_239 = scriptOperand0;
}

void func_15076500(void) {
    *(s16 *)((u8 *)currentActor + 0x22E) = (s16) ((scriptOperand0 << 8) | scriptOperand1);
}
extern u8 D_800CC3F5[];

void func_1507652C(void) {
    if (scriptOperand1 != 0) {
        D_800CC3F5[*(u8 *)((u8 *)currentActor + 0x124) * 0x32C] = scriptOperand0;
        return;
    }
    *(u8 *)((u8 *)currentActor + 0x125) = scriptOperand0;
}
void scriptOpOffsetYPosition(void) {
    *(f32 *)((u8 *)currentActor + 0x18) = (f32) (*(f32 *)((u8 *)currentActor + 0x18) + (f32) (scriptOperand0 * 0x64));
    if (scriptOperand3 != 0) {
        *(f32 *)((u8 *)currentActor + 0x18) = 1800.0f;
    }
}
void func_15076600(void) {

}
void func_15076608(void) {
    currentActor->field_24A = scriptOperand0;
}
void func_15076624(void) {
    s32 mask = (scriptOperand0 << 24) | (scriptOperand1 << 16) | (scriptOperand2 << 8) | scriptOperand3;

    *(s32 *) ((u8 *) currentActor + 0xF8) |= mask;
}
void func_15076678(void) {
    s32 mask = (scriptOperand0 << 24) | (scriptOperand1 << 16) | (scriptOperand2 << 8) | scriptOperand3;

    *(s32 *) ((u8 *) currentActor + 0xF8) &= ~mask;
}
void scriptOpWaitUntilNearGround(void) {
    f32 temp_fv0;

    temp_fv0 = *(f32 *)((u8 *)currentActor + 0x28);
    if (((temp_fv0 > 0.0f) && (scriptOperand0 == 0)) || (((f32) (scriptOperand0 * 0x32) < temp_fv0) && (scriptOperand0 != 0))) {
        *(s16 *)((u8 *)currentActor + 0x21C) = 0x63;
        *(s32 *)((u8 *)currentActor + 0x218) = (s32) (*(s32 *)((u8 *)currentActor + 0x218) - 5);
    }
}
void func_15076760(void) {

}

void collisionHitFromState(void *, GameA28B0State *);
void func_1514B364(f32 *, void *, u8, s32);
void func_15197A7C();
void func_15076768(void) {
    f32 pos[3];
    f32 sp20[9];

    switch (scriptOperand0) {
    case 0:
        func_15197A7C(currentActor);
        break;
    case 1: {
        struct127 *a1 = (struct127 *)currentActor;
        pos[0] = a1->x_position;
        pos[1] = -390.0f;
        pos[2] = a1->z_position;
        dummy_label_222019: ;
        collisionHitFromState(sp20, (GameA28B0State *)a1);
        func_1514B364(pos, sp20, 0xFF, 0);
        break;
    }
    }
}
s32 yawFromXZDelta(f32, f32, s32);
extern s32 actors;
extern u16 D_800CC34A;

void func_150767F4(void) {
    GameA28B0State *other;
    u16 angle;

    other = (GameA28B0State *) ((u8 *)&actors + currentActor->targetSlot * 0x32C);
    angle = yawFromXZDelta(other->position_x - currentActor->position_x,
                        currentActor->position_z - other->position_z, 0);
    if ((((angle >> 8) -
           (*(u16 *)((u8 *)&D_800CC34A + currentActor->targetSlot * 0x32C) >> 8) +
          scriptOperand1) & 0xFF) < scriptOperand1 * 2) {
        scriptJump(scriptOperand0);
    }
}
typedef struct GameA28B0ObjectSlot {
    u8 bytes[0x32C];
} GameA28B0ObjectSlot;

extern void *modelInfoTable[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150768DC CURRENT (800) */
void func_150768DC(void) {
    f32 distance;
    f32 nearest;
    GameA28B0State *other;
    GameA28B0State *selected;
    s32 index;
    s32 current_index;
    s32 width;
    u8 direction;
    u8 *record;

    nearest = scriptOperand0 * 8;
    currentActor->field_A8 = 0;
    current_index = (GameA28B0ObjectSlot *)currentActor - (GameA28B0ObjectSlot *)&actors;
    other = (GameA28B0State *)&actors;
    index = 0;
    do {
        if ((other->field_0 != 0) && (*(u8 *)((u8 *)other + 0x1CA) != 0) &&
            (*(s32 *)((u8 *)other + 0xF8) & 0x20) && (index != current_index) &&
            ((scriptOperand1 != 0) || (other->modelIndex != currentActor->modelIndex)) &&
            !(fabsf(currentActor->position_y - other->position_y) > 50.0f)) {
            distance = actorDistance3D(currentActor, (s32 *)other);
            if (distance < nearest) {
                record = modelInfoTable[currentActor->modelIndex];
                width = record[0x17];
                direction = yawFromXZDelta(other->position_x - currentActor->position_x,
                    currentActor->position_z - other->position_z, 0) >> 8;
                if ((((s8)currentActor->pad255[0x75] + (currentActor->field_76 >> 8) -
                    direction + width / 2) & 0xFF) < width) {
                    currentActor->field_A8 = index + 0x80;
                    nearest = distance;
                }
            }
        }
        index++;
        other = (GameA28B0State *)((u8 *)other + 0x32C);
    } while (index != 25);
    if (currentActor->field_A8 != 0) {
        *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, scriptOperand3);
        *(s32 *)((u8 *)currentActor + 0x218) -= 5;
        if (scriptOperand2 != 0) {
            selected = (GameA28B0State *)((u8 *)&actors + (currentActor->field_A8 & 0x7F) * 0x32C);
            *(s32 *)((u8 *)selected + 0x218) = 0;
            selected->field_232 = scriptOperand2;
            selected->field_222 = current_index;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150768DC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/func_150768DC.s")
void func_15076B5C(void) {
    currentActor->targetSlot = currentActor->field_A8 & 0x7F;
}
void func_15076B78(void) {
    currentActor->field_5 = scriptOperand0;
}

void func_15076B94(void) {
    s32 i;

    i = (GameA28B0ObjectSlot *)currentActor - ((GameA28B0ObjectSlot *)&actors);
    if (scriptOperand1 != 0) {
        i = 25;
    }
    for (; i != 0; i--) {
        if ((scriptOperand0 == ((GameA28B0ObjectSlot *)&actors)[i - 1].bytes[4]) && (((GameA28B0ObjectSlot *)&actors)[i - 1].bytes[0x1CA] != 0)) {
                scriptBeginMove();
                currentActor->pad223[0] = 9;
                currentActor->targetSlot = i - 1;
                *(s16 *)((u8 *)currentActor + 0x21C) = 1000;
                return;
        }
    }
}
void func_1506160C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);

void func_15076C7C(void) {
    func_1506160C((u8 *)currentActor, 1, scriptOperand0, 0, 0);
}
void func_15076CB4(void) {
    currentActor->field_76 = currentActor->field_78;
}
/* Call context: actorDestroy: unique active project prototype */
void actorDestroy(u8 *, s32);

void func_15076CCC(void) {
    *(s16 *)((u8 *)currentActor + 0x21C) = 0x2710;
    actorDestroy((u8 *) currentActor, 1);
}
void scriptOpSetXZVelocity(void) {
    *(f32 *)((u8 *)currentActor + 0x3C) = (f32)(u32)scriptOperand0;
}

void scriptOpSetScale(void) {
    f32 scale = 0.01f;
    s16 x = scriptOperand0 | (scriptOperand1 << 8);
    s16 y = scriptOperand2 | (scriptOperand3 << 8);

    *(f32 *) ((u8 *) currentActor + 0x14C) = (f32) x * scale;
    *(f32 *) ((u8 *) currentActor + 0x150) = (f32) y * scale;
    *(f32 *) ((u8 *) currentActor + 0x154) = *(f32 *) ((u8 *) currentActor + 0x14C);
    *(f32 *) ((u8 *) currentActor + 0x158) = *(f32 *) ((u8 *) currentActor + 0x150);
    actorSetScale((u8 *)currentActor, *(f32 *) ((u8 *) currentActor + 0x14C), *(f32 *) ((u8 *) currentActor + 0x150));
}
void func_15076DF4(void) {
    currentActor->field_0 = scriptOperand0;
}
void func_15076E10(void) {
    currentActor->pad10F[0xC1] = scriptOperand0;
    *(u16 *)((u8 *)currentActor + 0x22C) = (u16) (*(u16 *)((u8 *)currentActor + 0x22C) | scriptOperand1);
}
void func_15076E48(void) {
}
/* Call context: scriptBeginMove: unique active project prototype */

void func_15076E50(void) {
    scriptBeginMove();
    *(f32 *)((u8 *)currentActor + 0x20) = (f32) ((f32) (func_150ADA20() % 20U) + 55.0f);
    *(f32 *)((u8 *)currentActor + 0x24) = 2.0f;
    currentActor->field_78 = (u16) (func_150ADA20(&currentActor) % 65535U);
    *(f32 *)((u8 *)currentActor + 0x3C) = (f32) ((func_150ADA20(&currentActor) % 20U) + 0xF);
    *(f32 *)((u8 *)currentActor + 0x44) = (f32) *(f32 *)((u8 *)currentActor + 0x3C);
    currentActor->pad223[0] = 7;
}
/* Call context: actorDestroy: unique active project prototype */

void func_15076F40(void) {
    *(s16 *)((u8 *)currentActor + 0x21C) = 0x3E8;
    actorDestroy((u8 *) currentActor, 1);
}
void func_15076F78(void) {
    s32 value;

    value = *(s8 *)&scriptOperand0;
    *(s16 *)((u8 *)currentActor + 0xCC) = value;
    value = *(s8 *)&scriptOperand1;
    *(s16 *)((u8 *)currentActor + 0xCE) = value;
}
void func_15076FA8(void) {
    f32 *actor;

    if (scriptOperand3 == 0) {
        s16 offset;

        offset = (func_150ADA20() % scriptOperand0) - ((s32)scriptOperand0 / 2);
        actor = (f32 *)currentActor;
        actor[5] += (f32)offset * 3.0f;
        offset = (func_150ADA20() % scriptOperand1) - ((s32)scriptOperand1 / 2);
        actor = (f32 *)currentActor;
        actor[7] += (f32)offset * 3.0f;
    } else {
        f32 minimum;

        actor = (f32 *)currentActor;
        minimum = (f32)(u32)scriptOperand3;
        if (actor[0xF] < minimum) {
            actor[0xF] = minimum;
        }
    }
}
extern f32 D_800CC30C;

void scriptOpJumpIfTargetSpeedBelow(void) {
    if (*(f32 *)((u8 *) &D_800CC30C + (currentActor->targetSlot * 0x32C)) < (f32)(u32)scriptOperand2) {
        scriptJump((s32) scriptOperand3);
    }
}
void func_15077174(void) {
    currentActor->field_10E = scriptOperand0;
}
void func_10010630(u16, GameA28B0State *, s32, s32, s32);

void func_15077190(void) {
    s32 value;
    s32 shiftedByte;

    value = (scriptOperand0 << 8) | scriptOperand1;
    if (value != 0) {
        shiftedByte = scriptOperand2 << 7;
        func_10010630(value, currentActor, shiftedByte, 0x1F4, 0x9C4);
    }
}
/* Call context: func_1502EA60: unique active project prototype */
/* Call context: func_1502EA7C: unique active project prototype */
/* Call context: func_1506160C: unique active project prototype */
void func_1502EA60(u8 *, s32);
void func_1502EA7C(u8 *, s32);

void func_150771F0(void) {
    s32 first;
    s32 second;
    s32 mode;

    if (scriptOperand3 == 0) {
        first = scriptOperand0;
        second = scriptOperand1;
        if (scriptOperand2 != 0) {
            mode = 1;
        } else {
            mode = 2;
        }
        func_1506160C((u8 *) currentActor, mode, first, second, 0U);
        return;
    }
    if (scriptOperand2 == 0) {
        func_1502EA60((u8 *) currentActor, (s32) scriptOperand0);
        return;
    }
    func_1502EA7C((u8 *) currentActor, (s32) scriptOperand0);
}
void func_15077294(void) {
    switch (scriptOperand1) {                           /* irregular */
    case 0:
        currentActor->pad10F[0xBB] = scriptOperand0;
        return;
    case 1:
        currentActor->pad10F[0xBB] -= 1;
        return;
    }
}
void func_150772E8(void) {
    func_1503DE70(currentActor, (s32) scriptOperand0, -1);
}
void func_15077318(void) {
    if (scriptOperand0 != 0) {
        currentActor->padB1[0x50] |= 1;
        return;
    }
    currentActor->padB1[0x50] &= 0xFFFE;
}
void func_1507735C(void) {
}
void func_15077364(void) {
    if (scriptOperand3 != 0) {
        scriptOperand0 += func_150ADA20() % (u8) scriptOperand3;
    }
    currentActor->pad23F[7] = scriptOperand0;
    currentActor->pad23F[0xA] = 0;
    currentActor->pad23F[8] = scriptOperand1;
    currentActor->pad23F[9] = scriptOperand2;
}
extern s32 frameTicks;

void func_15077404(void) {
    if (scriptOperand3 != 0) {
        s16 var_v0;
        s16 delta;

        var_v0 = currentActor->pad23F[0xA] + ((currentActor->pad23F[7] & 0x1F) << 8);
        delta = (scriptOperand1 << 8) + scriptOperand2;
        var_v0 += delta * frameTicks;
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        currentActor->pad23F[7] = (var_v0 >> 8) | 0x80;
        currentActor->pad23F[0xA] = (u8) var_v0;
    } else {
        currentActor->pad23F[7] = scriptOperand0;
    }
}
void func_150774B4(void) {
    u8 temp_v1;

    temp_v1 = currentActor->pad1E5[0x2C];
    if ((temp_v1 == currentActor->pad1E5[0x2A]) || (temp_v1 == 0xFF)) {
        *(s32 *)((u8 *)currentActor + 0x25C) = (s32) (*(s32 *)((u8 *)currentActor + 0x25C) | 0x800);
        scriptJump((s32) scriptOperand0);
    }
}
s32 getPathNodePosition(s32, f32 *, f32 *, f32 *);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 func_150ADA68(void);
extern u8 *pathNodes;
extern s32 D_800D2354;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15077508 CURRENT (8222) */
void func_15077508(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 first_flag;
    s8 second_flag;
    s32 index;
    s32 choice;
    f32 best;
    f32 random;
    f32 width;
    f32 dx;
    f32 dz;
    f32 length;
    u8 *node;

    target = 0xFF;
    if (scriptOperand0 != 1) {
        if (currentActor->pad1E5[0x2C] == currentActor->pad1E5[0x2A]) {
            *(s16 *)((u8 *)currentActor + 0x216) = 0;
            *(s32 *)((u8 *)currentActor + 0x25C) |= 0x800;
            return;
        }
        if (currentActor->pad1E5[0x2C] == 0xFF) {
            *(s16 *)((u8 *)currentActor + 0x216) = 0;
        }
    }
    *(s32 *)((u8 *)currentActor + 0x25C) &= ~0x800;
    if (pathPointCounts[currentActor->pad10F[0x30]] - 1 > 0) {
        second_flag = 0;
        first_flag = 0;
        if (currentActor->pad1E5[0x2C] != 0xFF) {
            first_flag = 1;
        }
        if (currentActor->pad1E5[0x2D] != 0xFF) {
            second_flag = 1;
        }
        if (currentActor->pad1E5[0x2A] == 0xFF) {
            if (scriptOperand0 == 1) {
                second_flag = 0;
                first_flag = 0;
                target = currentActor->pad1E5[0x2B];
            }
            if (target == 0xFF) {
                target = func_15086098(currentActor->position_x, currentActor->position_y,
                    currentActor->position_z, first_flag, second_flag,
                    &currentActor->pad1E5[0x2C], &currentActor->pad1E5[0x2D]);
            }
        } else if (currentActor->pad1E5[0x2A] != 0xFF) {
            if (scriptOperand0 == 1) {
                choice = 0xFF;
                if (currentActor->pad1E5[0x2B] != 0xFF) {
                }
                best = 10.0f;
                index = 0;
                node = pathNodes + currentActor->pad1E5[0x2A] * 16;
                do {
                    if (node[9] != 0xFF && currentActor->pad1E5[0x2B] != node[9]) {
                        random = func_150ADA68();
                        if (random < best) {
                            best = random;
                            choice = node[9];
                        }
                    }
                    index++;
                    node++;
                } while (index != 5);
                target = choice;
                if (choice == 0xFF) {
                    *(s32 *)((u8 *)currentActor + 0x25C) |= 0x800;
                    target = currentActor->pad1E5[0x2B];
                }
            } else {
                target = func_15086364(currentActor->pad1E5[0x2A], first_flag, second_flag,
                    &currentActor->pad1E5[0x2C], &currentActor->pad1E5[0x2D]);
            }
        }
        if (target != 0xFF) {
            currentActor->field_21E = 0;
            if (getPathNodePosition(target, &x, &y, &z) != 0) {
                *(s16 *)((u8 *)currentActor + 0x216) = D_800D2354;
                currentActor->pad1E5[0x2B] = currentActor->pad1E5[0x2A];
                currentActor->pad1E5[0x2A] = target;
                width = (f32)(u32)pathNodes[target * 16 + 8];
                dx = x - currentActor->position_x;
                dz = z - currentActor->position_z;
                width = 2.0f * width;
                length = sqrtf(dx * dx + dz * dz);
                if (length > 1.0f) {
                    length = func_150ADA68() * width / length;
                    x -= dz * length;
                    z += dx * length;
                }
                pathPointTables[currentActor->pad10F[0x30]]->values[0][0] = (s32)x;
                pathPointTables[currentActor->pad10F[0x30]]->values[0][1] = (s32)y;
                pathPointTables[currentActor->pad10F[0x30]]->values[0][2] = (s32)z;
            }
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15077508 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/func_15077508.s")
void scriptOpAdvancePathIndex(void) {
    u8 limit;
    u8 override;
    u8 minimum;

    limit = pathPointCounts[currentActor->pad10F[0x30]] - 1;
    override = currentActor->pad21F[0];
    if (override != 0) {
        limit = override;
    }
    currentActor->pathIndex += (s8) currentActor->pad21F[2];
    currentActor->pathIndex += limit;
    currentActor->pathIndex %= limit;
    minimum = currentActor->pad21F[1];
    if (currentActor->pathIndex < minimum) {
        currentActor->pathIndex = minimum;
    }
}
void func_150779A8(void) {
    func_15075650();
    currentActor->pad223[0] = 0xB;
}
extern u8 currentActorIndex;

void func_150779D4(void) {
    s32 *other;
    u8 slot;
    f32 distance;
    f32 threshold;

    slot = 0;
    if (scriptOperand2 != 0) {
        slot = currentActor->targetSlot;
    }
    if ((slot != *(u8 *) &currentActorIndex) && ((other = (s32 *) ((u8 *) &actors + slot * 0x32C), (*(s32 *)((u8 *)other + 0) != 1)) || (*(u8 *)((u8 *)other + 0x65) == 0)) && ((distance = actorDistanceXZ(currentActor, other)) < (threshold = (f32) (scriptOperand3 * 8)))) {
        scriptJump((s32) scriptOperand0);
    }
}
void func_15077AA0(void) {
    currentActor->field_239 = scriptOperand0;
}
void func_15077ABC(void) {
    *(u8 *)((u8 *)currentActor + 0x258) = (u8) scriptOperand0;
    *(u8 *)((u8 *)currentActor + 0x257) = scriptOperand1;
    currentActor->pad7C[0xA] = (u8) (func_150ADA20() % 255U);
}
void func_15077B14(void) {
    currentActor->pad24B[1] = scriptOperand0;
    currentActor->pad24B[2] = scriptOperand1;
}
void actorPlaySound();

void scriptOpPlaySound(void) {
    actorPlaySound((scriptOperand0 << 8) + scriptOperand1, currentActor);
}
void func_15077B80(void) {
    s32 mask;

    mask = (scriptOperand0 << 8) + scriptOperand1;
    *(s32 *)((u8 *)currentActor + 0x25C) |= mask;
}
struct127 *findActorById(s32);

void scriptOpStartScriptOnActorById(void) {
    void *actor;

    actor = findActorById(scriptOperand1);
    *(s32 *)((u8 *)actor + 0x218) = 0;
    *(u8 *)((u8 *)actor + 0x232) = (u8) scriptOperand0;
}
void func_15077BE4(void) {
    s32 mask;

    mask = (scriptOperand0 << 8) + scriptOperand1;
    mask = ~mask;
    *(s32 *)((u8 *)currentActor + 0x25C) &= mask;
}
void func_15077C1C(void) {
    currentActor->field_23D = scriptOperand0;
}
extern f32 D_8009A148;

void scriptOpFindTargetActor(void) {
    f32 distance;
    f32 best;
    s32 *entry;
    s32 i;

    best = D_8009A148;
    currentActor->targetSlot = 0;
    for (i = 0, entry = &actors; i != 25; i++, entry = (s32 *)((u8 *)entry + 0x32C)) {
        if (*entry != 0 && *(u8 *)((u8 *)entry + 0x1CA) != 0 &&
            (*(u8 *)((u8 *)entry + 0x125) == 0 || *(u8 *)((u8 *)entry + 0x125) == 0xFF) &&
            (*(u8 *)((u8 *)entry + 0x65) == 0 || scriptOperand2 != 0) &&
            (scriptOperand0 == *(u8 *)((u8 *)entry + 4) ||
             (scriptOperand1 == *entry && *(u8 *)((u8 *)entry + 0x104) == 0))) {
            if (scriptOperand3 == 0) {
                currentActor->targetSlot = i;
                return;
            }
            distance = actorDistance3D(currentActor, entry);
            if (distance < best) {
                best = distance;
                currentActor->targetSlot = i;
            }
        }
    }
}
void scriptOpSetPathIndex(void) {
    currentActor->pathIndex = scriptOperand0;
}
void scriptOpMoveToPathPoint(void) {
    if (scriptOperand0 != 0xFA) {
        currentActor->pathIndex = scriptOperand0;
    }
    currentActor->position_x = pathPointTables[currentActor->pad10F[0x30]]->values[currentActor->pathIndex][0];
    currentActor->position_y = pathPointTables[currentActor->pad10F[0x30]]->values[currentActor->pathIndex][1];
    currentActor->position_z = pathPointTables[currentActor->pad10F[0x30]]->values[currentActor->pathIndex][2];
}
/* Call context: func_10012718: unique active project prototype */
void func_10012718(u16, u8 *, s32, s16, s32);

void func_15077E9C(void) {
    s32 id = (scriptOperand0 << 8) + scriptOperand1;

    func_10012718(id, (u8 *) currentActor, 0x5DC0, 0x1F4, 0x9C4);
}
void func_15077EEC(void) {
    currentActor->field_254 = scriptOperand0;
}
void func_15077F08(void) {
    *(s16 *)((u8 *)currentActor + 0x1EA) = (s16) ((scriptOperand0 << 8) | scriptOperand1);
}
void func_15077F34(void) {
    currentActor->pad24B[4] = scriptOperand0;
    currentActor->pad24B[5] = scriptOperand1;
}
void func_15056A00(GameA28B0State *, u8, u8);
extern u8 D_80099A3C;

void func_15077F64(void) {
    s32 pad[2];
    u8 angle;
    u8 mode;
    s16 *point;
    f32 x;
    f32 z;

    mode = scriptOperand0 - 1;
    point = (s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + currentActor->pathIndex * 8);
    x = (f32)point[4] - currentActor->position_x;
    z = currentActor->position_z - (f32)point[6];
    currentActor->field_78 = yawFromXZDelta(x, z, 0);
    angle = (currentActor->field_78 - currentActor->field_76) >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if ((&D_80099A3C)[mode * 10] < angle) {
        currentActor->pad24B[5] = scriptOperand1;
        func_15056A00(currentActor, angle, mode);
    }
}

void scriptOpJumpIfAnyActorNear(void) {
    f32 range;
    s32 i;
    s32 *entry;

    range = (f32) (scriptOperand3 * 8);
    for (i = 0, entry = &actors; i < 0x19; i++, entry = (s32 *) ((u8 *) entry + 0x32C)) {
        if ((*entry != 0) && (i != currentActorIndex) && (actorDistanceXZ(currentActor, entry) < range)) {
            scriptJump((s32) scriptOperand0);
            return;
        }
    }
}
void scriptOpJumpIfTargetGone(void) {
    s32 index = currentActor->targetSlot;

    if (*(s32 *) ((u8 *) &actors + index * 0x32C) == 0) {
        scriptJump((s32) scriptOperand0);
    }
}
void func_150781A4(void) {
    currentActor->pad23F[0] = scriptOperand1;
    currentActor->pad23F[1] = scriptOperand2;
    currentActor->pad23F[2] = scriptOperand0;
    currentActor->pad23F[3] = scriptOperand3;
}
void scriptOpJumpIfPathPointDistance(void) {
    f32 x;
    f32 z;
    f32 distance;
    s16 *point;
    s32 index;

    index = scriptOperand1 + 1;
    point = (s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + index * 8);
    x = (f32)point[0] - currentActor->position_x;
    z = (f32)point[2] - currentActor->position_z;
    distance = sqrtf(x * x + z * z);
    x = (f32)(scriptOperand3 * 8);
    if (((scriptOperand2 == 0) && (distance < x)) ||
        ((scriptOperand2 != 0) && (x < distance))) {
        scriptJump(scriptOperand0);
    }
}
void func_150782CC(void) {
    currentActor->field_23E = scriptOperand0;
}
void scriptOpJumpIfUniqueId(void) {
    if (((scriptOperand2 == 0) && (scriptOperand1 == currentActor->pad20[0x1B])) || ((scriptOperand2 == 1) && (scriptOperand1 != currentActor->pad20[0x1B]))) {
        scriptJump((s32) scriptOperand0);
    }
}

void scriptOpSetTargetById(void) {
    s32 slot;

    slot = findActorIndexByUniqueId(scriptOperand0);
    currentActor->targetSlot = slot;
    if (slot == -1) {
        currentActor->targetSlot = 0;
    }
}
extern f32 D_800CC2E8;

void scriptOpJumpIfTargetDistance(void) {
    f32 measured;
    f32 threshold;

    if (scriptOperand2 == 0) {
        measured = actorDistanceXZ(currentActor, (s32 *)((u8 *)&actors + currentActor->targetSlot * 0x32C));
    } else if (scriptOperand2 == 1) {
        measured = actorDistance3D(currentActor, (s32 *)((u8 *)&actors + currentActor->targetSlot * 0x32C));
    } else {
        measured = fabsf(currentActor->position_y - *(f32 *)((u8 *)&D_800CC2E8 + currentActor->targetSlot * 0x32C));
    }
    threshold = (f32) (scriptOperand3 * 8);
    if (scriptOperand3 == 0xFF) {
        threshold = (f32) (currentActor->field_23D * 8);
    }
    if (((scriptOperand1 == 0) && (measured < threshold)) || ((scriptOperand1 == 1) && (threshold < measured))) {
        scriptJump((s32) scriptOperand0);
    }
}
void scriptOpJump(void) {
    scriptJump((s32) scriptOperand0);
}
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
f32 func_15047C00(f32);

void func_15078544(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 offset_x;
    f32 offset_z;
    f32 cosine;
    f32 sine;
    f32 radians;
    u8 angle;
    s32 mode;
    s32 command;

    command = scriptOperand0;
    mode = command >> 6;
    scriptOperand0 = command & 0x3F;
    y = ((GameA28B0State *)((u8 *)&actors + currentActor->targetSlot * 0x32C))->position_y;
    x = ((GameA28B0State *)((u8 *)&actors + currentActor->targetSlot * 0x32C))->position_x;
    z = ((GameA28B0State *)((u8 *)&actors + currentActor->targetSlot * 0x32C))->position_z;
    offset_x = (((s8)scriptOperand1 * 16) | (scriptOperand3 >> 4)) * 8;
    offset_z = (((s8)scriptOperand2 * 16) | (scriptOperand3 & 15)) * 8;
    if (mode == 0) {
        angle = (u8)(((GameA28B0State *)((u8 *)&actors + currentActor->targetSlot * 0x32C))->field_7A >> 8) - 0x40;
        cosine = func_15048A40(angle);
        sine = func_150489B0(angle);
    } else if (mode == 1) {
        cosine = 0.0f;
        sine = 1.0f;
    } else {
        radians = func_150484A0(currentActor->position_x - x, currentActor->position_z - z);
        cosine = func_15047D60(radians);
        sine = func_15047C00(radians);
    }
    x += offset_x * sine + offset_z * cosine;
    z += offset_z * sine - offset_x * cosine;
    *(s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + scriptOperand0 * 8 + 8) = (s32)x;
    *(s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + scriptOperand0 * 8 + 10) = (s32)y;
    *(s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + scriptOperand0 * 8 + 12) = (s32)z;
}
extern u8 D_800CC5A0[];

void func_1507879C(void) {
    f32 value;
    f32 *state;

    state = *(f32 **)(D_800CC5A0 + currentActor->targetSlot * 0x32C);
    value = state[2];
    if (((scriptOperand2 == 0) && (value < (f32)(u32)scriptOperand1)) ||
        ((scriptOperand2 == 1) && ((f32)(u32)scriptOperand1 < value))) {
        scriptJump(scriptOperand0);
    }
}
void func_15078874(void) {
    currentActor->field_251 = scriptOperand0;
}
void func_15078890(void) {
    u32 mode = scriptOperand2;

    if (((mode == 0) && (scriptOperand1 == *(u8 *)((u8 *)currentActor + 0x251))) || ((mode == 1) && (scriptOperand1 != *(u8 *)((u8 *)currentActor + 0x251)))) {
        scriptJump((s32) scriptOperand0);
    }
}
extern u8 D_800CC521;

void func_15078900(void) {
    if (scriptOperand3 != 0) {
        if (currentActor->targetSlot == 0) {
            scriptJump((s32) scriptOperand0);
        }
    } else if (((scriptOperand2 == 0) && (scriptOperand1 == *(&D_800CC521 + (currentActor->targetSlot * 0x32C)))) || ((scriptOperand2 == 1) && (scriptOperand1 != *(&D_800CC521 + (currentActor->targetSlot * 0x32C))))) {
        scriptJump((s32) scriptOperand0);
    }
}

void func_15078A08(void) {
    void *source;
    void *dest;

    dest = *(void **)((u8 *)currentActor + 0x2D0);
    source = *(void **)(D_800CC5A0 + (currentActor->targetSlot * 0x32C));
    *(f32 *)((u8 *)dest + 8) = *(f32 *)((u8 *)source + 8);
    *(f32 *)((u8 *)dest + 0xC) = *(f32 *)((u8 *)source + 0xC);
}
extern f32 D_8009A198;
extern u8 D_800BE9EC;
extern f32 D_800CC2F8;
extern f32 D_800CC314;
extern u8 D_800CC359;
extern u8 D_800CC3D2;
extern u8 D_800CC3D4[];
extern u8 D_800CC40C;
extern u8 D_800CC49A;
extern u8 D_800CC502;
extern s32 D_800CC5B4;
extern s32 D_800CC5B8;
extern s32 D_800CC5BC;
extern void *D_800CC5EC;
extern u8 D_800CC2D4;

#if 0 /* CONKER_DEFERRED_CANDIDATE scriptEvalActorCondition CURRENT (1620) */
s32 scriptEvalActorCondition(s32 arg0) {
    s32 value;
    u8 heading;
    s32 difference;
    GameA28B0State *other;
    u8 *nested;

    switch (scriptOperand2) {
    case 0:
        value = (s32)*(f32 *)((u8 *)&D_800CC30C + arg0 * 0x32C);
        break;
    case 1:
        value = *(s32 *)((u8 *)&D_800CC5B4 + arg0 * 0x32C);
        break;
    case 2:
        value = *(s32 *)((u8 *)&D_800CC5B8 + arg0 * 0x32C);
        break;
    case 3:
        value = *(s32 *)((u8 *)&D_800CC5BC + arg0 * 0x32C);
        break;
    case 4:
        value = (s32)*(f32 *)((u8 *)&D_800CC2E8 + arg0 * 0x32C);
        break;
    case 5:
        value = (s32)*(f32 *)((u8 *)&D_800CC314 + arg0 * 0x32C);
        break;
    case 6:
        other = (GameA28B0State *)((u8 *)&actors + arg0 * 0x32C);
        heading = (other->field_7A >> 8) - 0x40;
        difference = ((u32)(func_150484A0(other->position_x - currentActor->position_x,
            other->position_z - currentActor->position_z) * D_8009A198) - heading) & 0xFF;
        value = difference;
        if (difference > 128) {
            value = 256 - difference;
        }
        break;
    case 7:
        value = *((u8 *)&D_800CC40C + arg0 * 0x32C);
        break;
    case 8:
        value = D_800CC3D4[arg0 * 0x32C];
        break;
    case 9:
        nested = *(u8 **)((u8 *)&D_800CC5EC + arg0 * 0x32C);
        value = 0;
        if (*(s16 *)(nested + 8) != 0 && nested[0x16] != 0) {
            value = 2;
        }
        break;
    case 10:
        value = (s32)*(f32 *)((u8 *)&D_800CC2F8 + arg0 * 0x32C);
        break;
    case 11:
        value = *((u8 *)D_800CC5EC + 0x78);
        break;
    case 12:
        value = *((u8 *)D_800CC5EC + 0x7D);
        break;
    case 13:
        value = D_800CC3D2;
        break;
    case 14:
        value = D_800BE9EC;
        break;
    case 15:
        value = *((u8 *)&D_800CC2D4 + currentActor->field_222 * 0x32C);
        break;
    case 16:
        value = *((u8 *)&D_800CC49A + arg0 * 0x32C);
        break;
    case 17:
        value = *((u8 *)&D_800CC502 + currentActor->field_222 * 0x32C);
        break;
    case 18:
        value = *((u8 *)&D_800CC359 + arg0 * 0x32C);
        break;
    }
    if (((scriptOperand1 == 0) && (value == scriptOperand3)) ||
        ((scriptOperand1 == 1) && (value != scriptOperand3)) ||
        ((scriptOperand1 == 2) && (value < scriptOperand3)) ||
        ((scriptOperand1 == 3) && (scriptOperand3 < value)) ||
        ((scriptOperand1 == 4) && (scriptOperand3 >= value)) ||
        ((scriptOperand1 == 5) && (value >= scriptOperand3))) {
        return 1;
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE scriptEvalActorCondition */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/scriptEvalActorCondition.s")
s32 scriptEvalActorCondition(s32);

void scriptOpJumpIfPlayerCondition(void) {
    if (scriptEvalActorCondition(0U) != 0) {
        scriptJump((s32) scriptOperand0);
    }
}

void scriptOpSwitchScriptIfPlayerCondition(void) {
    if (scriptEvalActorCondition(0U) != 0) {
        *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, scriptOperand0);
        *(s32 *)((u8 *)currentActor + 0x218) = *(s32 *)((u8 *)currentActor + 0x218) - 5;
    }
}

void scriptOpJumpIfSelfCondition(void) {
    if (scriptEvalActorCondition(currentActorIndex) != 0) {
        scriptJump((s32) scriptOperand0);
    }
}

void scriptOpSwitchScriptIfSelfCondition(void) {
    if (scriptEvalActorCondition(currentActorIndex) != 0) {
        *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, scriptOperand0);
        *(s32 *)((u8 *)currentActor + 0x218) -= 5;
    }
}
void scriptOpJumpIfPositionBelow(void) {
    s16 threshold;
    s16 coordinate;
    u8 index;

    threshold = (scriptOperand1 << 8) | scriptOperand2;
    index = scriptOperand3 & 1;
    if (index) {
        index = currentActorIndex;
    }
    coordinate = (s32)((GameA28B0State *)((u8 *)&actors + index * 0x32C))->position_y;
    if (scriptOperand3 & 2) {
        coordinate = (s32)((GameA28B0State *)((u8 *)&actors + index * 0x32C))->position_x;
    }
    if (coordinate < threshold) {
        scriptJump(scriptOperand0);
    }
}
/* Semantic role: actor_script_set_representation_override.
 * Script operand scriptOperand0 is stored at actor +1C9, or 0xFF if it exceeds
 * total count +2C9. Zero is stored unchanged; this handler does not apply it.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_150791F0(void) {
    if ((s32) *(u8 *)((u8 *)currentActor + 0x2C9) < (s32) scriptOperand0) {
        currentActor->pad10F[0xBA] = 0xFF;
        return;
    }
    currentActor->pad10F[0xBA] = scriptOperand0;
}
/* Call context: func_1505D024: unique active project prototype */
s32 func_1505D024();
extern s32 scenePointTable;

void func_15079228(void) {
    f32 pointX;
    f32 pointZ;
    struct178 *point;
    s32 rawAngle;
    s32 angle;

    point = (struct178 *)((u8 *)scenePointTable + (((struct127 *)currentActor)->unk251 * sizeof(struct178)));
    pointX = point->unk0;
    pointZ = point->unk4;
    rawAngle = yawFromXZDelta(((struct127 *)currentActor)->x_position - pointX, pointZ - ((struct127 *)currentActor)->z_position, 0);
    angle = rawAngle & 0xFFFF;
    if (rawAngle == 0) {
        angle = 1;
    }
    func_1505D024(currentActor, scriptOperand0, angle, -1);
    ((struct127 *)currentActor)->unk218 -= 1;
    ((struct127 *)currentActor)->unk21C = 1;
}
void scriptOpSetScriptId(void) {
    currentActor->field_232 = scriptOperand0;
}
void func_150792FC(void) {
    *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) & 0xFFF8);
    *(u16 *)((u8 *)currentActor + 0x2F8) = (u16) (*(u16 *)((u8 *)currentActor + 0x2F8) | scriptOperand0);
}
void func_15079334(void) {
    u8 *target;
    u32 selected;

    selected = currentActor->field_A8;
    if (selected != 0) {
        target = (u8 *) &actors + ((selected & 0x7F) * 0x32C);
        *(s32 *)((u8 *)target + 0x218) = 0;
        *(u8 *)((u8 *)target + 0x232) = (u8) scriptOperand0;
    }
}
/* Raw callee sign-extends arg1 to 16 bits and returns its result in v0. */
extern s32 actorEffectsCommand(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void scriptOpActorEffectsCommand(void) {
    s32 first;
    s32 second;
    s32 third;

    first = scriptOperand0;
    second = scriptOperand1;
    third = scriptOperand2;
    actorEffectsCommand(currentActor, first, second, third);
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_150793D8(void) {
    f32 offset_x;
    f32 offset_z;
    f32 offset_y;
    u32 random;
    u16 angle;
    s16 x;
    s16 z;

    x = (s32)((GameA28B0State *)&actors)->position_x;
    z = (s32)((GameA28B0State *)&actors)->position_z;
    if ((x < -1180) || (x > 1180) || (z < -1180) || (z > 1180)) {
        x = 0;
        z = 0;
    }
    random = func_150ADA20();
    angle = random;
    func_1505A184(angle, 550.0f, 0.0f, &offset_x, &offset_z, &offset_y);
    x = (s32)(x + offset_x);
    z = (s32)(z + offset_z);
    if (x < -1200) {
        x = -1200;
    }
    if (x > 1200) {
        x = 1200;
    }
    if (z < -1200) {
        z = -1200;
    }
    if (z > 1200) {
        z = 1200;
    }
    *(s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + scriptOperand0 * 8 + 8) = x;
    *(s16 *)((u8 *)pathPointTables[currentActor->pad10F[0x30]] + scriptOperand0 * 8 + 0xC) = z;
}

void scriptOpSetJumpVelocityToTarget(void) {
    f32 distance;
    f32 travelTime;

    distance = actorDistanceXZ(currentActor, (s32 *) ((u8 *) &actors + currentActor->targetSlot * 0x32C));
    *(f32 *)((u8 *)currentActor + 0x44) = (f32) *(f32 *)((u8 *)currentActor + 0x3C);
    travelTime = 2.0f * (distance / *(f32 *)((u8 *)currentActor + 0x44));
    *(f32 *)((u8 *)currentActor + 0x20) = (f32) (*(f32 *)((u8 *)currentActor + 0x24) * travelTime * 0.5f);
    *(f32 *)((u8 *)currentActor + 0x20) += 2.0f * ((*(f32 *) ((u8 *) &D_800CC2E8 + currentActor->targetSlot * 0x32C) - currentActor->position_y) / travelTime);
}
typedef struct GameA28B0ResetState {
    u8 pad0[0x218];
    s32 timer;
    u8 pad21C[0x16];
    u8 mode;
    u8 pad233[7];
    s8 flag;
} GameA28B0ResetState;

void func_1507965C(void) {
    s32 index;
    GameA28B0ResetState *state;

    index = findActorIndexByUniqueId(scriptOperand0);
    if (index != -1) {
        state = (GameA28B0ResetState *) ((u8 *) &actors + index * 0x32C);
        state->mode = scriptOperand1;
        state->timer = 0;
        state->flag = 0;
    }
}

void func_150796CC(void) {
    s32 index;

    index = findActorIndexByUniqueId(scriptOperand0);
    if (scriptOperand2 != 0) {
        if (index != -1) {
            D_800CC3F5[index * 0x32C] = scriptOperand1;
        }
    } else if (index != -1 && D_800CC3D4[index * 0x32C] != 0) {
        scriptJump(scriptOperand1);
    }
}
void func_15079790(void) {
    s16 x;
    s16 z;

    if (scriptOperand2 != 0) {
        currentActor->modelIndex = 0xFF;
        return;
    }
    currentActor->modelIndex = 0x3A;
    x = (func_150ADA20() % 500U) - 250;
    z = (func_150ADA20() % 500U) - 250;
    currentActor->position_x = (f32) (*(s16 *) pathPointTables[currentActor->pad10F[0x30]] + x);
    currentActor->position_z = (f32) (*(s16 *) ((u8 *) pathPointTables[currentActor->pad10F[0x30]] + 4) + z);
}

void scriptOpBeginMoveAtPlayerSpeed(void) {
    s32 value;

    value = (s32) (*(f32 *)&D_800CC30C + (f32) (s8) scriptOperand2);
    if (value < (s32) scriptOperand1) {
        value = (s32) scriptOperand1;
    } else if (value >= 0xFB) {
        value = 0xFA;
    }
    scriptOperand2 = (u8) value;
    scriptBeginMove();
}

void scriptOpJumpIfCurrentPathPointDistance(void) {
    scriptOperand1 = currentActor->pathIndex;
    scriptOpJumpIfPathPointDistance();
}
void func_1507E7E4(GameA28B0State *, u8, u8, s32, s32);

void func_15079928(void) {
    s32 value;

    value = (scriptOperand1 << 16) + scriptOperand2;
    if ((value &= 0xFFFF) == 0) {
        value = 0xFFFF;
    }
    func_1507E7E4(currentActor, scriptOperand0, scriptOperand3, value, 0);
}
/* Call context: func_1507EB4C: unique active project prototype */
void func_1507EB4C();

void func_15079988(void) {
    func_1507EB4C(currentActor, (s32) scriptOperand0);
}
void scriptOpPlaySoundRandomVariant(void) {
    s32 var_a0;

    var_a0 = (scriptOperand0 << 8) + scriptOperand1;
    if (scriptOperand2 != 0) {
        var_a0 += func_150ADA20(var_a0) % (u8) scriptOperand2;
    }
    actorPlaySound(var_a0, currentActor);
}
void func_15079A28(void) {
    currentActor->pad252[0] = scriptOperand0;
    currentActor->pad252[1] = scriptOperand1;
}
extern s16 *D_800D2110;

void func_15079A58(void) {
    D_800D2110[currentActor->pad10F[0x30]] = (scriptOperand0 << 8) + scriptOperand1;
}


s32 func_15079A98(s32 slot) {
    u8 *point;
    u8 *actor;

    point = (u8 *)pathPointTables[currentActor->pad10F[0x30]];
    actor = (u8 *)&actors + (slot * 0x32C);
    return yawFromXZDelta((f32)*(s16 *)((u8 *)point + 0) - *(f32 *)(actor + 0x14),
                  *(f32 *)(actor + 0x1C) - (f32)*(s16 *)((u8 *)point + 4),
                  0);
}
extern s16 D_800CC264;
extern f32 D_800CC388;
extern f32 D_800CC398;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15079B30 CURRENT (1230) */
void func_15079B30(void) {
    s32 selection;
    s32 *counter;
    GameA28B0State *saved_state;
    s32 saved_index;
    u16 angle;
    s32 index;

    selection = scriptOperand1;
    if ((selection == 0) || (selection == 1)) {
        index = currentActorIndex;
    } else {
        selection = findActorIndexByUniqueId((selection - 2) & 0xFF);
        index = selection;
        if (selection == -1) {
            return;
        }
    }
    switch (scriptOperand2) {
    case 1:
        counter = (s32 *)(index * 0x32C + 0x2E4 + (u8 *)&actors);
        break;
    case 2:
        counter = (s32 *)(index * 0x32C + 0x2E8 + (u8 *)&actors);
        break;
    case 3:
        counter = (s32 *)(index * 0x32C + 0x2EC + (u8 *)&actors);
        break;
    case 4:
    case 5:
        saved_state = currentActor;
        saved_index = currentActorIndex;
        currentActor = (GameA28B0State *)((u8 *)&actors + index * 0x32C);
        currentActorIndex = index;
        if (currentActor->field_232 != scriptOperand0) {
            currentActor->field_232 = scriptOperand0;
            *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, currentActor->field_232);
            *(s16 *)((u8 *)currentActor + 0x21C) = 0;
        }
        currentActorIndex = saved_index;
        currentActor = saved_state;
        return;
    case 6:
        *(f32 *)((u8 *)&D_800CC398 + index * 0x32C) = (f32)(u32)scriptOperand0;
        return;
    case 7:
        *(f32 *)((u8 *)&D_800CC388 + index * 0x32C) = 0.0f;
        return;
    case 8:
        angle = func_15079A98(currentActor->field_222);
        if ((func_15079A98(currentActorIndex) - angle) & 0x8000) {
            currentActor->pad21F[2] = scriptOperand0;
        }
        return;
    case 9:
        *(s16 *)((u8 *)currentActor + 0x244) = (scriptOperand3 << 8) | scriptOperand0;
        return;
    case 10:
        currentActor->field_236 = currentActor->field_23D + (s8)scriptOperand0;
        return;
    case 11:
        currentActor->pad22A[0] = scriptOperand0;
        return;
    }    switch (scriptOperand3) {
    case 0:
        *counter = scriptOperand0;
        break;
    case 1:
        *counter -= 1;
        break;
    case 2:
        *counter += frameTicks;
        break;
    case 3:
        *counter += 1;
        break;
    case 4:
        *counter -= frameTicks;
        break;
    case 5:
        *counter -= D_800CC264;
        break;
    case 6:
        *counter += D_800CC264;
        break;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15079B30 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/func_15079B30.s")

void func_15079F24(void) {
    *(f32 *)((u8 *)currentActor + 0x48) = D_800D1898[scriptOperand0];
}
void func_15079F50(void) {
    currentActor->field_23B = scriptOperand0;
}
void func_15079F6C(void) {
    unsigned tmp0 = scriptOperand0;
    unsigned tmp1 = scriptOperand1 & 0xFFu;

    ((struct127 *)currentActor)->unk224 = (tmp0 << 8) | tmp1;
    ((struct127 *)currentActor)->unk22B = scriptOperand2;
    ((struct127 *)currentActor)->unk226 = scriptOperand3;
}
extern f32 D_8009A1E4;

void func_15079FBC(void) {
    s16 speed;

    if ((*(u8 *)((u8 *)&actors + 0x65) == 0) ||
        (*(f32 *)((u8 *)&actors + 0x44) < 5.0f)) {
        currentActor->field_232 = scriptOperand1;
        *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, currentActor->field_232);
        *(s32 *)((u8 *)currentActor + 0x218) -= 5;
        return;
    }
    currentActor->field_78 = *(u16 *)((u8 *)((GameA28B0State *)&actors)->nested_31C + 0x4C);
    if (*(s8 *)((u8 *)((GameA28B0State *)&actors)->nested_31C + 0x4A) != 0) {
        speed = (s32)*(f32 *)((u8 *)&actors + 0x44);
    } else {
        speed = (s32)(*(f32 *)((u8 *)&actors + 0x44) * D_8009A1E4);
    }
    if (speed < 17) {
        scriptOperand3++;
        scriptOperand0 = 8;
    }
    scriptOperand2 = speed;
    func_15075F40();
    *(s32 *)((u8 *)currentActor + 0xF4) |= 0x40;
}
void func_1507A100(void) {
    s32 value;

    value = ((s8)scriptOperand2 << 8) | scriptOperand3;
    pathPointTables[currentActor->pad10F[0x30]]->values[scriptOperand0][scriptOperand1] =
        value;
}

void scriptOpMatchPlayerSpeed(void) {
    s32 speed;
    s32 var_v1;

    speed = (s32) (*(f32 *) &D_800CC30C + (f32) (s8) scriptOperand2);
    var_v1 = scriptOperand1;
    if (speed < var_v1) {
        speed = var_v1;
    } else {
        var_v1 = scriptOperand0;
        if (var_v1 < speed) {
            speed = var_v1;
        }
    }
    *(f32 *)((u8 *)currentActor + 0x44) = (f32) speed;
    if (*(f32 *)((u8 *)currentActor + 0x44) == 1.0f) {
        *(f32 *)((u8 *)currentActor + 0x44) = 0.5f;
    }
}
void scriptOpWait(void) {
    currentActor->pad223[0] = 0;
    *(s16 *)((u8 *)currentActor + 0x21C) = (s16) (scriptOperand0 * 0x64);
    *(u16 *)((u8 *)currentActor + 0x22C) = (u16) (*(u16 *)((u8 *)currentActor + 0x22C) & 0xFD);
    func_15075498();
}
void func_1507A270(void) {
    func_1503DE70(currentActor, (s32) scriptOperand0, (s32) (s8) scriptOperand1);
}

void func_1507A2A4(void) {
    scriptOperand3 = (func_150ADA20() % (u8) scriptOperand1) + scriptOperand3;
    func_15075CA0();
}
void scriptOpTargetRandomActorOfKind(void) {
    s32 index;
    u32 count;
    u8 candidates[25];
    u8 *state;

    count = 0;
    for (index = 0, state = (u8 *) &actors; index < 25; index++) {
        if (*(s32 *) state != 0 && scriptOperand0 == state[4]) {
            candidates[count++] = index;
        }
        state += 0x32C;
    }
    if (count != 0) {
        index = func_150ADA20() % count;
        currentActor->field_A8 = currentActor->targetSlot;
        currentActor->targetSlot = candidates[index];
    }
}
void func_1507A3B4(void) {
    currentActor->targetSlot = currentActor->field_A8;
}
void func_1507A3CC(void) {
    currentActor->field_229 = scriptOperand0;
}

s32 scriptReadOperandWord(void) {
    return (((((scriptOperand0 << 12) << 12) | ((scriptOperand1 << 8) << 8)) | ((scriptOperand2 << 4) << 4)) | (scriptOperand3 & 0xFF));
}
void scriptOpShowOnlyParts(void) {
    s32 tmp = ((((scriptOperand0 << 12) << 12) | ((scriptOperand1 << 8) << 8)) | ((scriptOperand2 << 4) << 4)) | (scriptOperand3 & 0xFF);
    ((struct127 *)currentActor)->hiddenPartMask = ~(tmp | 1);
}
void scriptOpShowParts(void)
{
  struct127 *new_var;
  s32 tmp = ((((scriptOperand0 << 16) << 8) | (((((((((((scriptOperand1 & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) << 0x10)) | ((scriptOperand2 << 3) << 5)) | (scriptOperand3 & 0xFFu);
  new_var = (0, (struct127 *)currentActor);
  new_var->hiddenPartMask &= ~tmp;
}
void scriptOpHideParts(void) {
    s32 tmp = ((((scriptOperand0 << 12) << 12) | ((scriptOperand1 << 8) << 8)) | ((scriptOperand2 << 4) << 4)) | (scriptOperand3 & 0xFF);
    ((struct127 *)currentActor)->hiddenPartMask |= tmp;
}
void scriptOpSetPathStep(void) {
    s32 index;
    s8 step;
    s32 count;

    if (scriptOperand0 == 0) {
        currentActor->pad21F[2] = scriptOperand1;
        return;
    }
    if (scriptOperand0 == 1) {
        currentActor->pad21F[2] = (u8) -(s8) currentActor->pad21F[2];
        return;
    }
    if (scriptOperand0 == 2) {
        count = scriptOperand2 ? scriptOperand2 : pathPointCounts[currentActor->pad10F[0x30]] - 1;
        currentActor->pad21F[2] = -(s8)currentActor->pad21F[2];
        step = (s8) currentActor->pad21F[2];
        index = currentActor->pathIndex + step;
        if (step > 0) {
            index += scriptOperand3;
        } else {
            index -= scriptOperand3;
        }
        if (index >= (s32) count) {
            index -= count;
        } else if (index < 0) {
            index += count;
        }
        currentActor->pathIndex = (u8) index;
    }
}

void func_1507A620(void) {
    GameA28B0State *other;
    GameA28B0State *state;
    u16 angle;

    state = currentActor;
    angle = state->targetSlot;
    if (scriptOperand1 != 0) {
        angle = state->field_78 >> 8;
    } else {
        other = (GameA28B0State *) ((u8 *)&actors + angle * 0x32C);
        angle = (currentActor->field_7A - yawFromXZDelta(other->position_x - state->position_x,
                           state->position_z - other->position_z, 0)) >> 8;
    }
    if (((angle - scriptOperand2) & 0xFF) < ((scriptOperand3 - scriptOperand2) & 0xFF)) {
        scriptJump(scriptOperand0);
    }
}
typedef struct GameA28B0Entry {
    u16 field_0;
    u8 pad2[4];
} GameA28B0Entry;

extern GameA28B0Entry D_800BE748[];

u16 func_1507A6FC(s32 index) {
    return D_800BE748[index].field_0;
}
void func_1507A71C(void) {
    s32 flags;
    u16 mask;

    flags = func_1507A6FC(scriptOperand0);
    mask = (scriptOperand1 << 8) | scriptOperand2;
    if (((flags & 0xFFFF) & mask) == mask) {
        scriptJump(scriptOperand3);
    }
}
extern s32 currentLevel;

void scriptOpJumpIfLevel(void) {
    u16 value;

    value = (scriptOperand1 << 8) | scriptOperand2;
    if (value == currentLevel) {
        scriptJump((s32)scriptOperand0);
    }
}
void func_1507A7C0(void) {
    currentActor->field_89 = scriptOperand0;
}
void scriptOpStopActionList(void) {
    actorStopActionList(currentActor, scriptOperand0);
}
void func_1507A808(void) {
    *(u16 *)((u8 *)currentActor + 0x22C) = (u16) ((*(u16 *)((u8 *)currentActor + 0x22C) & scriptOperand0) | scriptOperand1);
}
void func_1507A838(void) {
    if (scriptOperand1 == currentActor->pad10F[0xBB]) {
        scriptJump((s32) scriptOperand0);
    }
}
void func_1512D748(void *arg0, s32 arg1, s32 arg2);

void func_1507A878(void) {
    func_1512D748(0, (s32) scriptOperand0, (s32) scriptOperand1);
}
extern u8 D_800CC335;

void func_1507A8A8(void) {
    if ((D_800CC335 != 0) || (multiplayerActive != 0)) {
        scriptJump((s32) scriptOperand0);
    }
}

void func_1507A8EC(void) {
    if (scriptOperand1 == *(&D_800CC2D4 + (currentActor->targetSlot * 0x32C))) {
        scriptOperand2 ^= 1;
    }
    if (scriptOperand2 != 0) {
        scriptJump((s32) scriptOperand0);
    }
}
void *findActorByUniqueId(u8);

void func_1507A984(void) {
    void *target;

    if (scriptOperand0 != 0) {
        target = findActorByUniqueId(scriptOperand0);
        if (target != 0) {
            if (scriptOperand2 == 0) {
                currentActor->padB1[0x50] |= 4;
            }
            if (scriptOperand3 != 0) {
                currentActor->padB1[0x50] |= 0x40;
            }
            currentActor->pad20[0x45] = ((s32) ((u8 *)target - (u8 *)&actors) / 812) + 1;
            *(s32 *)((u8 *)currentActor + 0x5C) = (s32) scriptOperand1;
        }
    } else {
        currentActor->pad20[0x45] = 0;
    }
}
extern f32 D_8009A20C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1507AA48 CURRENT (620) */
void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameA28B0ValueGrid *points;
    s16 *second;
    s16 *first;

    angle = (scriptOperand0 << 8) | scriptOperand1;
    switch (scriptOperand2) {
    case 0:
        currentActor->field_78 = currentActor->field_76 + angle;
        break;
    case 1:
        currentActor->field_78 = currentActor->field_76 - angle;
        break;
    case 2:
        currentActor->field_78 = angle;
        break;
    case 3:
        currentActor->field_76 = currentActor->field_78;
        currentActor->field_7A = currentActor->field_78;
        break;
    case 4:
        points = pathPointTables[currentActor->pad10F[0x30]];
        second = (s16 *)((u8 *)points + scriptOperand1 * 8);
        first = (s16 *)((u8 *)points + scriptOperand0 * 8);
        rotation = (u16)(func_150484A0(second[4] - first[4], second[6] - first[6]) * D_8009A20C) + (scriptOperand3 << 8);
        currentActor->field_78 = rotation + 0x4000;
        break;
    case 5:
        currentActor->field_78 = func_150ADA20();
        break;
    case 6:
        currentActor->field_78 = currentActor->field_76;
        break;
    case 7:
        currentActor->field_76 = *(u16 *)((u8 *)&D_800CC34A + currentActor->field_222 * 0x32C) + angle;
        break;
    case 8:
        currentActor->field_76 = currentActor->field_7A;
        break;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1507AA48 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A28B0/func_1507AA48.s")
void scriptOpSetPathRange(void) {
    currentActor->pad21F[1] = scriptOperand0;
    currentActor->pad21F[0] = scriptOperand1;
}
void func_1507ACE0(void) {
    currentActor->pad1E5[0] = scriptOperand0;
    currentActor->pad1E5[1] = scriptOperand0;
    currentActor->pad1E5[2] = scriptOperand1;
    currentActor->pad1E5[3] = scriptOperand1;
}
void func_1507AD30(void) {
    *(u8 *)((u8 *)currentActor + 0x255) = scriptOperand0;
    *(u8 *)((u8 *)currentActor + 0x256) = scriptOperand1;
}
void func_1507AD60(void) {
    currentActor->field_1E4 = scriptOperand0;
}
void scriptOpAddMoveFlags(void) {
    s32 mask;

    mask = scriptReadOperandWord();
    *(s32 *)((u8 *)currentActor + 0xF4) |= mask;
}
void scriptOpClearMoveFlags(void) {
    s32 mask;

    mask = ~scriptReadOperandWord();
    *(s32 *)((u8 *)currentActor + 0xF4) = (s32) (*(s32 *)((u8 *)currentActor + 0xF4) & mask);
}
void func_1507ADE0(void) {
    s32 previous;
    s32 current;
    s32 difference;
    s32 step;

    previous = currentActor->field_7A;
    current = currentActor->field_78;
    difference = current - previous;
    if (difference < 0) {
        difference = -difference;
    }
    if (difference >= 0x8001) {
        difference += 0xFFFF0000;
    }
    if (difference < 0) {
        difference = -difference;
    }
    step = difference / (s32) scriptOperand0;
    currentActor->pad1E5[1] = (u8) (step >> 8);
    currentActor->pad1E5[3] = step & 0xFF;
}
void func_1507AE78(void) {
    currentActor->field_229 = scriptOperand0;
}
void func_1507AE94(void) {
    *(s16 *)((u8 *)currentActor + 0xD2) = (s16) ((scriptOperand0 << 8) | scriptOperand1);
    *(s16 *)((u8 *)currentActor + 0xD4) = (s16) ((scriptOperand2 << 8) | scriptOperand3);
    *(s16 *)((u8 *)currentActor + 0xD2) = (s16) (s32) (*(f32 *)((u8 *)currentActor + 0x14C) * (f32) *(s16 *)((u8 *)currentActor + 0xD2));
    *(s16 *)((u8 *)currentActor + 0xD4) = (s16) (s32) (*(f32 *)((u8 *)currentActor + 0x150) * (f32) *(s16 *)((u8 *)currentActor + 0xD4));
}
void func_1507AF3C(void) {
    *(s16 *)((u8 *)currentActor + 0xD6) = (s16) ((scriptOperand0 << 8) | scriptOperand1);
    *(s16 *)((u8 *)currentActor + 0xD6) = (s16) (s32) (*(f32 *)((u8 *)currentActor + 0x150) * (f32) *(s16 *)((u8 *)currentActor + 0xD6));
}
void func_1507AF98(void) {
    *(s16 *)((u8 *)currentActor + 0xD8) = (s16) ((scriptOperand0 << 8) | scriptOperand1);
    *(s16 *)((u8 *)currentActor + 0xDA) = (s16) ((scriptOperand2 << 8) | scriptOperand3);
    *(s16 *)((u8 *)currentActor + 0xD8) = (s16) (s32) (*(f32 *)((u8 *)currentActor + 0x14C) * (f32) *(s16 *)((u8 *)currentActor + 0xD8));
    *(s16 *)((u8 *)currentActor + 0xDA) = (s16) (s32) (*(f32 *)((u8 *)currentActor + 0x14C) * (f32) *(s16 *)((u8 *)currentActor + 0xDA));
}
void func_1507B040(void) {
    currentActor->field_76 = currentActor->field_7A;
}
void *findOwnedActor(void *, s32);

void func_1507B058(void) {
    GameA28B0State *savedActor;
    s32 savedIndex;

    savedActor = currentActor;
    savedIndex = (s32) currentActorIndex;
    currentActor = findOwnedActor(currentActor, 0);
    currentActorIndex = (u8) ((s32) ((u8 *) currentActor - (u8 *) &actors) / 812);
    if (currentActor != 0) {
        switch (scriptOperand0) {
        case 0:
            func_1506160C((u8 *) currentActor, 1, (s32) scriptOperand1, 0, 0U);
            break;
        case 1:
            currentActor->field_232 = scriptOperand1;
        case 2:
            *(s32 *) ((u8 *) currentActor + 0x218) = actorFindScript(0, scriptOperand1);
            *(s16 *) ((u8 *) currentActor + 0x21C) = 0;
            break;
        }
    }
    currentActorIndex = (u8) savedIndex;
    currentActor = savedActor;
}
void func_1507B15C(void) {
    currentActor->field_8A = scriptOperand0;
}
/* Call context: actorSetWidthFromScale: unique active project prototype */
/* Call context: actorSetHeightFromScale: unique active project prototype */
void actorSetWidthFromScale(void *, f32);
void actorSetHeightFromScale(void *, f32);

typedef struct GameA28B0ScaleState {
    u8 pad0[0xE8];
    s16 value;
    u8 padEA[0x66];
    f32 scale;
} GameA28B0ScaleState;

void scriptOpSetDimensionFromScale(void) {
    s16 value;

    value = (scriptOperand1 << 8) | scriptOperand0;
    if (scriptOperand3 == 2) {
        ((GameA28B0ScaleState *)currentActor)->value = (s16) (s32) ((f32) value * ((GameA28B0ScaleState *)currentActor)->scale);
        return;
    }
    if (scriptOperand3 == 1) {
        actorSetHeightFromScale(currentActor, (f32) value);
        return;
    }
    actorSetWidthFromScale(currentActor, (f32) value);
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */
void func_1506BAD8(s32, s32);
s32 actorResolveSoundCommand(u8 *, s32 *, s32);
extern s32 commandArg;

void func_1507B234(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B280(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */
void actorPlayCommandSound(s32, s32);

void func_1507B2CC(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x12C, 0x708);
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B318(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B364(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B3B0(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B3FC(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B448(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B494(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0xBE, 0x514);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B4E0(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
/* Call context: actorPlayCommandSound: unique active project prototype */
/* Call context: actorResolveSoundCommand: unique active project prototype */

void func_1507B52C(void) {
    commandArg = scriptReadOperandWord();
    if (actorResolveSoundCommand((u8 *) currentActor, &commandArg, 0) != 0) {
        actorPlayCommandSound(0x64, 0x320);
    }
}
void func_1507B578(void) {
    currentActor->padB1[0x1F] = scriptOperand0;
    *(f32 *)((u8 *)currentActor + 0x114) = (f32)(u32)scriptOperand1;
}
void func_1507B5C4(void) {
    if (scriptOperand1 == *(u8 *)((u8 *)currentActor->nested_31C + 0x75)) {
        scriptOperand2 ^= 1;
    }
    if (scriptOperand2 != 0) {
        scriptJump((s32)scriptOperand0);
    }
}
void func_1507B630(void) {
    GameA28B0NestedState *nested;

    if ((currentActor->field_89 == 0) && (*(f32 *)((u8 *) currentActor + 0x28) == 0.0f)) {
        if (*(u8 *)((u8 *) currentActor->nested_31C + 0x78) != 0) {
            scriptOperand0 ^= 1;
        }
        if (scriptOperand0 != 0) {
            nested = currentActor->nested_31C;
            *(u16 *)((u8 *) nested + 0x8C) = (u16) (*(u16 *)((u8 *) nested + 0x8C) | 0x4000);
            *(s8 *)((u8 *) currentActor->nested_31C + 0x8F) = 0;
        }
    } else {
        *(s32 *)((u8 *) currentActor + 0x218) = (s32) (*(s32 *)((u8 *) currentActor + 0x218) - 5);
    }
    *(s16 *)((u8 *) currentActor + 0x21C) = 0x64;
}
void func_1507B6E0(void) {
    if ((currentActor->field_89 != 0) || (*(f32 *)((u8 *)currentActor + 0x28) > 5.0f)) {
        *(s32 *)((u8 *)currentActor + 0x218) = (s32) (*(s32 *)((u8 *)currentActor + 0x218) - 5);
        *(s16 *)((u8 *)currentActor + 0x21C) = 0x64;
    }
}
void func_1507B734(void) {
    s32 value;

    value = ((scriptOperand0 << 8) | scriptOperand1) & 0xFFFF;
    if (scriptOperand3 != 0) {
        *(s16 *) ((u8 *) currentActor->nested_31C + 0x8C) = value;
        *(u8 *) ((u8 *) currentActor->nested_31C + 0x8F) = (u8) scriptOperand2;
        return;
    }
    *(s16 *) ((u8 *) currentActor->nested_31C + 0x8A) = value;
    *(u8 *) ((u8 *) currentActor->nested_31C + 0x8E) = (u8) scriptOperand2;
}
void func_1507B7BC(void) {
    scriptBeginMove();
    currentActor->pad223[0] = 0x11;
}
void func_1507B7E8(void) {
    void *target;

    target = (u8 *)&actors + (currentActor->targetSlot * 0x32C);
    if ((*(u8 *)((u8 *)target + 0x104) != 0) || (*(u8 *)((u8 *)target + 0x1CA) == 0)) {
        scriptOperand1 ^= 1;
    }
    if (scriptOperand1 != 0) {
        scriptJump((s32) scriptOperand0);
    }
}
typedef void (*GameA28B0Callback)(s32);

extern GameA28B0Callback actorEffectHandlers[];

void scriptOpRunEffectHandler(void) {
    GameA28B0State *saved_state;
    s32 saved_index;
    u8 selector;
    GameA28B0Callback callback;

    selector = scriptOperand0;
    callback = actorEffectHandlers[selector];
    if (callback != 0) {
        saved_state = currentActor;
        saved_index = currentActorIndex;
        callback(selector);
        currentActor = saved_state;
        currentActorIndex = saved_index;
    }
}
void func_1507B8F4(void) {
    void *nested;

    if ((multiplayerActive != 0) && ((scriptOperand1 != 0) || ((nested = *(void **)((u8 *)currentActor + 0x31C), (nested != 0)) && (*(u8 *)((u8 *)nested + 0x84) != 0)))) {
        scriptJump((s32) scriptOperand0);
    }
}
void func_1507B958(void) {
    currentActor->field_B0 = scriptOperand0;
}
void func_1507B974(void) {
    GameA28B0State *pathActor;
    s32 linkedSlot;

    linkedSlot = currentActor->pad20[0x45];
    pathActor = currentActor;
    if (linkedSlot != 0) {
        pathActor = (GameA28B0State *) ((linkedSlot * 0x32C - 0x32C) + (u8 *)&actors);
    }
    if (scriptOperand1 == *(u16 *) (((u8 *)pathPointTables[pathActor->pad10F[0x30]] + (pathActor->pathIndex * 8) + (scriptOperand3 * 8)) + 6)) {
        scriptOperand2 ^= 1;
    }
    if (scriptOperand2 != 0) {
        scriptJump((s32) scriptOperand0);
    }
}
void func_15060A9C();

void func_1507BA48(void) {
    u16 value;

    value = (scriptOperand2 << 8) | scriptOperand3;
    if (scriptOperand0 != 0) {
        value += func_150ADA20() % scriptOperand0;
    }
    func_15060A9C(value, currentActor);
}

void func_1507BAD0(void) {
    *(s32 *)((u8 *)currentActor + 0xFC) = scriptReadOperandWord();
}
void func_1507BAF8(void) {
    *(s32 *)((u8 *)currentActor + 0x2CC) = scriptReadOperandWord();
}
void func_1507BB20(void) {
}
typedef struct GameA28B0ScriptEntry {
    s32 value;
    u8 key;
    u8 pad5[3];
} GameA28B0ScriptEntry;

extern void *modelDataTable[];
extern GameA28B0ScriptEntry defaultScriptEntries[];
extern u8 D_8009A120[];

s32 actorFindScript(s32 unused, s32 scriptId) {
    void *data;
    GameA28B0ScriptEntry *entries;
    s32 index;

    data = modelDataTable[currentActor->modelIndex];
    if (data == NULL) {
        return (s32)D_8009A120;
    }
    entries = *(GameA28B0ScriptEntry **)((u8 *)data - 0x10);
    if (entries == NULL) {
        return (s32)D_8009A120;
    }
    for (index = 0; scriptId != entries[index].key; index++) {
        if (entries[index].value == 0) {
            index = 0;
            entries = defaultScriptEntries;
            while (scriptId != entries[index].key) {
                if (entries[index].value == 0) {
                    for (;;) {
                    }
                }
                index++;
            }
            return entries[index].value;
        }
    }
    return entries[index].value;
}

typedef struct GameA28B0ScriptState {
    u8 pad0[0xF4];
    s32 flags;
    u8 padF8[0x120];
    u8 *command;
    u16 timer;
    u8 pad21E[0x14];
    u8 script;
} GameA28B0ScriptState;

typedef void (*GameA28B0ScriptCommand)(void);
extern GameA28B0ScriptCommand scriptOpcodeHandlers[];

void actorRunScript(GameA28B0ScriptState *state) {
    if ((state->timer != 0) && (state->command != 0)) {
        if (state->timer != 25500) {
            state->timer -= D_800CC264;
        }
        if ((state->timer >= 50000) || (state->timer == 0)) {
            state->timer = 0;
            if (state->flags & 0x400) {
                state->timer = 20000;
                state->flags &= ~0x400;
                state->flags |= 4;
            }
        } else {
            return;
        }
    }
    if (state->command == 0) {
        state->command = (u8 *)actorFindScript(0, state->script);
        state->timer = 0;
    }
    while (state->timer == 0) {
        if (*state->command >= 0xF7) {
            state->command++;
        } else {
            scriptOperand0 = state->command[1];
            scriptOperand1 = state->command[2];
            scriptOperand2 = state->command[3];
            scriptOperand3 = state->command[4];
            scriptOpcodeHandlers[*state->command]();
            state->command += 5;
        }
    }
}

// func_150768DC (src/game/game_A28B0.c): stage 6: full=10 text=10 reloc=0 shape=0; only s-register permutation left: target selfIndex=s8, &scriptOperand1=s5, 25=s6 (ours s5/s6/s8). uopt -l5: selfIndex, &op1, &modelInfoTable, const 25 all tie at adjsave 2.0 (selfIndex bit 9 wins); target needs selfIndex lowest and 25 before modelInfoTable. Fixed so far: for-loop (post-loop s0), direction reused for field_A8 (v1 var + op2 CSE in a0), 0x218 store before field_232, s8 view field at 0x2CA (lhu-first ring), other->modelIndex first. Tried: continue form, nested fabs if, assignment in condition, byte-diff division.
typedef struct D4B2ActorView {
    u8 pad0[0x2CA];
    s8 field_2CA;
} D4B2ActorView;

void func_150768DC(void) {
    f32 distance;
    f32 nearest;
    GameA28B0State *other;
    GameA28B0State *target;
    s32 index;
    s32 selfIndex;
    s32 width;
    u8 direction;
    u8 *record;

    nearest = scriptOperand0 * 8;
    currentActor->field_A8 = 0;
    selfIndex = (GameA28B0ObjectSlot *)currentActor - (GameA28B0ObjectSlot *)&actors;
    other = (GameA28B0State *)&actors;
    for (index = 0; index != 25; index++) {
        if (other->field_0 != 0 && *((u8 *)other + 0x1CA) != 0 && (*(s32 *)((u8 *)other + 0xF8) & 0x20) &&
            index != selfIndex && (scriptOperand1 != 0 || other->modelIndex != currentActor->modelIndex) &&
            !(fabsf(currentActor->position_y - other->position_y) > 50.0f)) {
            distance = actorDistance3D(currentActor, other);
            if (distance < nearest) {
                record = modelInfoTable[currentActor->modelIndex];
                width = record[0x17];
                direction = yawFromXZDelta(other->position_x - currentActor->position_x,
                                           currentActor->position_z - other->position_z, 0) >> 8;
                if ((((currentActor->field_76 >> 8) + ((D4B2ActorView *)currentActor)->field_2CA - direction +
                      width / 2) & 0xFF) < width) {
                    currentActor->field_A8 = index + 0x80;
                    nearest = distance;
                }
            }
        }
        other = (GameA28B0State *)((u8 *)other + 0x32C);
    }
    if (currentActor->field_A8 != 0) {
        *(s32 *)((u8 *)currentActor + 0x218) = actorFindScript(0, scriptOperand3);
        *(s32 *)((u8 *)currentActor + 0x218) -= 5;
        if (scriptOperand2 != 0) {
            direction = currentActor->field_A8;
            target = (GameA28B0State *)((u8 *)&actors + (direction & 0x7F) * 0x32C);
            *(s32 *)((u8 *)target + 0x218) = 0;
            target->field_232 = scriptOperand2;
            target->targetSlot = selfIndex;
        }
    }
}

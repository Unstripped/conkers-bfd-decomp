// func_15079B30 (src/game/game_A28B0.c): stage 5: full=10 text=4 reloc=4 shape=10 (reloc = own jtbl_8009A19C 11 words + jtbl_8009A1C8 7 words). D8AO lever pass: only the entry differs: as1 fills the lbu scriptOperand1 -> beqz load stall with 'li at,1' (bne block) and 'lui t2' (case 0/1 block); the target leaves the stall. Rule (as1probe try): a LABEL between 'lbu $3,scriptOperand1' and the switch-temp 'move $2,$3' (rec 55) gives text-identical (only jtbl relocs left); .alias/noop/.loc/.livereg there or a label at 56/57 do not: the target's CSE'd selector load sits in its own as1 block ahead of the switch dispatch. C tried, all same/worse: declaration at the switch-body top (.bgnb lands after the dispatch, 17); do{}while(0) around the first switch (labelopt drops the label, 10); u8/u16/s32 selector local assigned before an inner '{ s32 pad; switch (op) }' scope (entry schedule matches but frame 0x30->0x38 and v0/v1 swap, 14); index=op1 + scope (no temp move, 11); switch (index = op1) (12); case 1/0 order, (s32)/&0xFF selector (10/13); scope in case 0/1 (18); permuter 600s -j2 no gain (base 120). The six local words 0x18-0x2C are all taken, so a selector local needs a frame word the target does not have.
extern s16 actorFrameDeltaPercent;
extern f32 D_800CC388;
extern f32 D_800CC398;

void func_15079B30(void) {
    s32 index;
    s32 *counter;

    switch (scriptOperand1) {
    case 0:
    case 1:
        index = currentActorIndex;
        break;
    default:
        index = findActorIndexByUniqueId(scriptOperand1 - 2);
        if (index == -1) {
            return;
        }
        break;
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
    case 5: {
        GameA28B0State *saved_state;
        s32 saved_index;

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
    }
    case 6:
        *(f32 *)((u8 *)&D_800CC398 + index * 0x32C) = (f32)(u32)scriptOperand0;
        return;
    case 7:
        *(f32 *)((u8 *)&D_800CC388 + index * 0x32C) = 0.0f;
        return;
    case 8: {
        u16 angle;

        angle = func_15079A98(currentActor->targetSlot);
        if ((func_15079A98(currentActorIndex) - angle) & 0x8000) {
            currentActor->pad21F[2] = scriptOperand0;
        }
        return;
    }
    case 9: {
        u16 value;

        value = (scriptOperand3 << 8) | scriptOperand0;
        *(s16 *)((u8 *)currentActor + 0x244) = value;
        return;
    }
    case 10:
        currentActor->field_236 = currentActor->field_23D + (s8)scriptOperand0;
        return;
    case 11:
        currentActor->pad22A[0] = scriptOperand0;
        return;
    }
    switch (scriptOperand3) {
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
        *counter -= actorFrameDeltaPercent;
        break;
    case 6:
        *counter += actorFrameDeltaPercent;
        break;
    }
}

// func_15135480 (src/game/effects/blood.c): stage 6: full=1 text=1 reloc=0 shape=0; parked NON_MATCHING (D4R). Only the default arm's beq operand order differs (target beq t1,v0 = event[0] ring temp left, owner v0 right; ours beq v0,t1). void *arg1 + typed 's32 *event = arg1' fixed part 1 (2 -> 1, permuter hint). uopt puts an isvar operand left of a non-var in uequ (trace: uequ{owner}{ilod}); assignment-in-condition, block-scoped owner, void* owner, arg1 direct, separate var (order ok but coloured v1), expr-expr (field ring temp, 6), dead-read FAKEs (5/8), permuter 600s x2 all >= 1
void func_15135480(void *arg0, void *arg1, u8 arg2) {
    s32 *event;
    s32 owner;

    event = arg1;
    if (arg2 == 0x2D) {
        if (event[0] == *(s32 *)((u8 *)arg0 + 0x1C)) {
            *(s32 *)((u8 *)arg0 + 0x1C) = event[1];
            *((u8 *)arg0 + 0x18) = *((u8 *)event + 9);
        } else if (event[1] == *(s32 *)((u8 *)arg0 + 0x1C)) {
            *(s32 *)((u8 *)arg0 + 0x1C) = event[0];
            *((u8 *)arg0 + 0x18) = *((u8 *)event + 8);
        }
    }
    switch (*((u8 *)arg0 + 0x50)) {
    case 1:
        func_151355B8(arg0, event, arg2);
        break;
    case 2:
        func_1513555C(arg0, event, arg2);
        break;
    default:
        if (arg2 == 0) {
            owner = *(s32 *)((u8 *)arg0 + 0x1C);
            if ((event[0] == owner) || (*((u8 *)event + 4) == *((u8 *)arg0 + 0x18))) {
                effectNodeDestroy(arg0);
            }
        }
        break;
    }
}

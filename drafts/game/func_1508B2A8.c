// func_1508B2A8 (src/game/game_B4080.c): stage 6: full=1 text=1 reloc=0 shape=1 (K&R def + FAKE dead read 'if (neighborIndex) {}' in bb5; ANSI park in src = 3, K&R w/o dead read = 2). D8AG rule (uopt_trace -l5/-l6 + as1probe keep): the target's unfolded 'andi v1,a0,0xff' in the beq delay slot proves ugen emitted the mask in the fall-through block bb6 (as1 rewrites 'and rX,rY,255' to 'move' when rY's lbu is in the same as1 block: every bb5 definition shows 'move v1,a0'). A mask defined in bb6 with its two uses there is a 1-block range: adjsave = 3 refs x10 / 1 = 30, above ucvt(neighbor) (3 refs / nlive 2 = 15) and the a0-preferred u8 var (15); colouring is descending adjsave (ties -> lower bit), so it always takes v0 (unconstrained/lowest reg). v1 needs mask <= 15 (nlive >= 2: def in bb5 -> as1 fold) or ucvt >= 30 (6 refs in <=5 blocks; ucvt bit 65 < mask bit 66 wins the tie). No natural statement adds ucvt refs without new blocks; dead ifs on the var add blocks and refs to the var, not ucvt (B: 4). Tried this pass: label split of bb6 (A, 6: copy-prop sinks the mask past the label), dead reads before/after the call (no change / s-reg blowup 39), compare on mask ANSI (4), continue form (8), permuter 600s -j2 26k iterations on the ANSI park (nothing below base). Remaining diff (this draft): 'move v1,a0' vs 'andi v1,a0,0xff' (as1 lbu fold). K&R def conflicts with B3F8's draft prototype void func_1508B2A8(u8, u8 *).
void func_1508B2A8(arg0, state)
    u8 arg0;
    u8 *state;
{
    u8 *entry;
    s32 i;
    s32 neighborIndex;
    u8 neighbor;
    u8 *mark;
    f32 dx;
    f32 dz;

    mark = (u8 *)state + (arg0 >> 3);
    mark[0x36] |= 1 << (arg0 & 3);
    entry = pathNodes + arg0 * 0x10;
    dx = (f32)*(s16 *)entry - *(f32 *)state;
    dz = (f32)*(s16 *)(entry + 4) - *(f32 *)(state + 4);
    dz = dx * dx + dz * dz;
    if (*(f32 *)(state + 8) < dz) {
        if (*(s16 *)(state + 0x2C) < 8) {
            state[0x2E + *(s16 *)(state + 0x2C)] = arg0;
            *(f32 *)(state + 0xC + *(s16 *)(state + 0x2C) * 4) = dz;
            *(s16 *)(state + 0x2C) += 1;
        }
    } else {
        for (i = 0; i < 5; i++) {
            neighbor = entry[9 + i];
            neighborIndex = neighbor & 0xFF;
            if (neighborIndex) {}
            if (neighbor != 0xFF &&
                !(((u8 *)state + (neighborIndex >> 3))[0x36] & (1 << (neighborIndex & 3)))) {
                func_1508B2A8(neighbor, state);
            }
        }
    }
}

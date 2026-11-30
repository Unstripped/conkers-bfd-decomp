// func_1508B2A8 (src/game/game_B4080.c): stage 6: full=2 text=2 reloc=0 shape=2 (deadsweep; ANSI park in src = 3); D4A diagnosis (uopt_trace -l5/-l6): ANSI base colours uand(ucvt(neighbor),255) first (adjsave 30, bb6 only) -> v0, neighbor var a0, ucvt(neighbor) v1; target needs ucvt v0 / uand v1 (invisible ucvt copy). K&R definition (this draft) reproduces the entry identically and turns the u8 neighbor var into the invisible v0 with ucvt precoloured a0 as the promoted call arg; with the compare on neighborIndex (computed in bb5) the and gets v1 like the target, but as1 then folds it to move v1,a0 + beq s3,v1 (target: beq s3,a0 then andi v1 in the delay slot = and after the branch). K&R + compare on neighbor: uand back to v0 (no interference with the bb5-only neighbor var) = 6. Tried this unit: ilod-def neighborIndex (7), s32 neighbor + u8 idx narrowing (4/5), continue form (3/6), Q1832 redefinition (5/9), deadsweep --extra locals 2 rounds (none). NOTE: a K&R definition conflicts with B3F8's draft prototype void func_1508B2A8(u8, u8 *).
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
            if (neighborIndex != 0xFF &&
                !(((u8 *)state + (neighborIndex >> 3))[0x36] & (1 << (neighborIndex & 3)))) {
                func_1508B2A8(neighbor, state);
            }
        }
    }
}

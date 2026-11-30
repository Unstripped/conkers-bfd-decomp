// func_150883B0 (src/game/game_B4080.c): stage 6: full=6 text=6 reloc=0 shape=0 (unchanged; D4A). uopt_trace -l6: every candidate is UNCONSTRAINED and coloured in bit (first-appearance) order; the FAKE early byteOffset def gives byteOffset bit 22 -> v0 (target: byteOffset t2, other->actor31 ilod v0). For the target, byteOffset must be coloured after actor31 (bit 85) while a v0 ghost holds group in the join block (forces actor to a0, group copy to a1). No-FAKE forms: arg1=group early/late (34), s8 group local (31/37), index*0x84 IV / SR (29-32: IV increment lands at the loop top, target at the bottom). Draft names are pre-rename (D_800872A0=pathProgressEntries, D_800D2398=progressBoundCount). | stage 6: full=6 text=6 reloc=0 shape=0; frame 0x20 + fs0/fs1 + all FP regs + a1/a2/a3/t0/t1 match; only byteOffset v0 (target t2) and the actor31 ring temp (target v0) swap. Needs early byteOffset=group (FAKE, permuter) + arg1 reused as group + merged actor local + px/pz locals; deadsweep sweep and separate group/id/IV spellings tried (see report)
void *func_150883B0(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    GameB4080SearchEntry *entry;
    GameB4080SearchEntry *other;
    GameB4080SearchActor *actor;
    GameB4080SearchActor *winner;
    f32 px;
    f32 pz;
    f32 best;
    f32 baseline;
    f32 dz;
    f32 dx;
    f32 sign;
    f32 distance;
    s32 index;
    s32 byteOffset;
    s8 actorIndex;

    if (D_800872A0 == 0) {
        return 0;
    }
    entry = (GameB4080SearchEntry *) (D_800872A0 + (arg0 * 0x84));
    if (arg1 >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    byteOffset = entry->group2F; // FAKE: early first definition numbers byteOffset first so group colours into a1 (found by permuter)
    actor = (GameB4080SearchActor *) (((u8 *) (&actors)) + (entry->actor31 * 0x32C));
    px = actor->field14;
    pz = actor->field1C;
    dx = entry->directionC * sign;
    dz = entry->direction10 * sign;
    arg1 = byteOffset; // FAKE: parameter reused as the group web (a1)
    actorIndex = (s8) (actor->field124 - 1);
    baseline = -((dx * px) + (dz * pz));
    winner = 0;
    best = D_8009DA00;
    index = 0;
    if (D_800D2398 > 0) {
        byteOffset = 0;
        do {
            other = (GameB4080SearchEntry *) (byteOffset + D_800872A0);
            index++;
            if ((actorIndex != other->actor31) && ((arg1 == 0) || (arg1 == other->group2F))) {
                actor = (GameB4080SearchActor *) (((u8 *) (&actors)) + (other->actor31 * 0x32C));
                px = actor->field14;
                pz = actor->field1C;
                distance = ((dx * px) + (dz * pz)) + baseline;
                if ((distance > 0.0f) && (distance < best)) {
                    best = distance;
                    *arg2 = other->value0;
                    *arg3 = other->group2F;
                    winner = (GameB4080SearchActor *) (((u8 *) (&actors)) + (other->actor31 * 0x32C));
                }
            }
            byteOffset += 0x84;
        } while (index < D_800D2398);
    }
    return winner;
}

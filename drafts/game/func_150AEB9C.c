// func_150AEB9C (src/game/game_DBA60.c): stage 6: full=11 text=8 reloc=1 shape=5; frame 0x38, s0-s3 match (s3 = set index kept unpropagated only because the latch sits in its own uopt node: for loop with 'if (effect != NULL) {...; continue;} return;'; checksum ^= / <<= as two statements fixes v0/v1). Remaining: (1) checksum la luis use a1/a2 in target (lda candidates kept off a0), ours a0/a1; (2) latch sll t8,s3,3 should fill the beqz delay slot - as1probe: an as1 label before the latch .loc fixes it (full 7), C if/else-join/do-while/block-scope variants did not. Base b28171d3.
typedef struct D6PEffectSet {
    s32 count;
    GameDBA60Entry *entries;
} D6PEffectSet;

#define D6PEffectSets ((D6PEffectSet *)&D_800886E0)

void func_150AEB9C(GameDBA60Owner *arg0) {
    u32 checksum;
    u32 *cursor;
    s32 set;
    s32 i;

    set = 0;
    if (arg0 == NULL) {
        return;
    }
    checksum = 0;
    for (cursor = (u32 *)func_15001A08; cursor < &D_15001B08; cursor++) {
        checksum ^= *cursor;
        checksum <<= 1;
    }
    if (checksum != 0xB4E42D60) {
        *(s32 *)(effectListHeads + 0x8C) = 0;
        *(s32 *)(effectListHeads + 0x22C) = 0;
    }
    for (i = 0; i < D6PEffectSets[set].count; i++) {
        GameDBA60Emitter *effect = effectTimedCreateNoDraw(D6PEffectSets[set].entries[i].field_2, 0, -1, 1, 0x27, 8, 0xFF, 0);

        if (effect != NULL) {
            effect->link.owner = arg0;
            effect->link.ownerId = arg0->field3B;
            effect->link.attachPoint = D6PEffectSets[set].entries[i].field_0;
            continue;
        }
        return;
    }
}

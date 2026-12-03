# sightFlashMessage (game, src/game/effects/effects_sight.c)
## Sites
game:151CC2BC:other:07d9e2 other: (*state).owner_word spelling (offset-0 field read as a bare deref) kept the message word load first. Fixed.
## Attempts
2026-11-28 Polishgamesight: state->owner_word -> fdiff 1.
2026-12-02 Cleanfunc_151C899C anthropic/claude-opus-5-5: state->owner_word vs *(s32 *)message, swapped, (s32)*message (both orders), ((s32 *)message)[0], *message == (void *)state->owner_word (both orders), s32 *owner local, s32 *message parameter, ((SightFlashRequest *)message)->owner -> all full 2 (state loaded first); SightFlashRequest *message parameter with message->owner == state->owner_word -> 2; state->owner_word == message->owner -> 0, fdiff 0 (kept).
## Untried ideas
none.
## Evidence
0x5134 lw t7,0(a1) (message word) before 0x5138 lw t8,0(v0) (state->owner_word), bne t7,t8 at 0x5140.

# func_150F64DC (game, src/done/game/game_123960.c)
## Sites
game:150F64DC:punned-cast:u5b825 punned-cast: `(u8 *)&light` passed a file-local light record to lightEffectCreate declared with u8 *. FIXED.
## Attempts
2026-12-03 2026-12-02 cleanup Cleanfunc_150F20F0 anthropic/claude-opus-5-5: sweep plain/recipe nohit (no rewrite); shared GameLightDescriptor + owner prototype for lightEffectCreate -> fdiff 0.
2026-12-03 2026-12-02 cleanup Cleanfunc_150F20F0 anthropic/claude-opus-5-5: review: Game133190Color colour record (shadow game_functions.h) -> fdiff 0, header move declined for this merge (types stream).
## Untried ideas
Move Game133190Color into include/game_functions.h (header-request.md) to drop the (struct Game133190Color *)color cast (review).
## Evidence
Descriptor at sp+0xA8: sb 0xA8 (flags), sb 0xA9 (updateIndex), sh 0xAA (lifetime), sb 0xAC (typeIndex). Colour bytes sb 0x98..0x9B. count is s8: sll/sra 24 at 0x148/0x14C.

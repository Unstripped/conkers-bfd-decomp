# func_150EEF40 (game, src/game/game_11C2B0.c)
## Sites
none
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: review: m2c local sp18 {field0, field4, field5} renamed message {actor, group, value} -> fdiff 0
## Untried ideas
arg0 0x3B group byte read through a byte view (types stream: actor record)
## Evidence
message at sp+0x18 passed to func_151403A8 (generic void * payload: other callers pass s8[12] and {owner, value} records)

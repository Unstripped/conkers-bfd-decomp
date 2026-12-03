# func_150EEF80 (game, src/game/game_11C2B0.c)
## Sites
game:150EEF80:punned-cast:uc838c punned-cast: (u8 *)&trail passed to func_151A7950(u8 *, ...) whose definition casts it to its own descriptor view -> OPEN (diagnose blocked): needs the shared GameTrailDescriptor header and the func_151A7950 retype in game_1D4E00.c
## Attempts
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: GameTrailDescriptor (new header, shadow) for trail, func_151A7950 definition + func_151A8624 descriptor retyped in game_1D4E00.c owner copy -> fdiff --shadow 0 (both objects); header declined for this merge (game_1D4E00.c held by the names-polish lead), bundle kept in typesstream/
2026-12-02 continue unit (decomp-lead-3) Cleanfunc_150EEE00 anthropic/claude-opus-5-5: return type s32 -> void * (return beam; no C caller uses the result) -> fdiff 0
## Untried ideas
func_1513D2F0 (game_169510.c) s32 packet/colour params -> pointers (5 callers cast (s32)&x); func_150EFEC8/func_150F0198 (game_11D030.c) s32 owner param / s32 return -> void *
## Evidence
0x474-0x4bc: owner.index loop counter lives in memory (lbu 120(sp), sb 120(sp)): the record field is the counter; 0x48c sw v0,28(t3) then 0x494 lw v1,28(t5): trails[i] reloaded after the store (re-read is real); 0x4a4 lw a0,0x60(v1) = trail end pointer (D5B2Trail.end)

# func_150CCA7C (game, src/game/game_F9430.c)
## Sites
game:150CCA7C:punned-cast:ufe689 punned-cast: ((s16 *)&arg8)[1] read the arg8 home low half (lh a0,0xCA(sp)) for yawPitchRadiusToVector a0
game:150CCA7C:punned-cast:u54b24 punned-cast: ((u8 *)&arg14)[3] read the arg14 home low byte (lbu t9,0xE3(sp)) for effectSpawn's stack-passed fifth argument
## Attempts
2026-12-02 2026-12-02 Cleanfunc_150CB800 anthropic/claude-opus-5-5: sweep base copy: ufe689 plain/recipe hit, u54b24 plain/recipe nohit (s32 arg14 loads lw 0xE0)
2026-12-02 2026-12-02 Cleanfunc_150CB800 anthropic/claude-opus-5-5: s16 arg8 + u8 arg14 parameters (family signature, Q2096) -> fdiff 0
## Untried ideas
share GameF9430TransformParticle with the identical F8590/FB060 packet types (types stream)
## Evidence
lh a0,0xCA(sp) at 0x150CCB00; lbu t9,0xE3(sp) at 0x150CCC30; sw t9,0x10(sp) at 0x150CCC9C; packet at sp+0x28 (0x7C), random 0x20; size 0xA4 and magnitude 0x24 slots inferred from declaration order (never stored)

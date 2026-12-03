# func_150CBABC (game, src/game/game_F8590.c)
## Sites
game:150CBABC:punned-cast:u69191 punned-cast: ((s16 *)&arg8)[1] read the arg8 home low half (lh a0,0xCA(sp)) for yawPitchRadiusToVector a0
game:150CBABC:punned-cast:uab937 punned-cast: ((u8 *)&arg14)[3] read the arg14 home low byte (lbu a3,0xE3(sp)) for func_15130374 a3
## Attempts
2026-12-02 2026-12-02 Cleanfunc_150CB800 anthropic/claude-opus-5-5: sweep base copy: both plain/recipe hit (register arguments narrow an s32 parameter too, Q1811)
2026-12-02 2026-12-02 Cleanfunc_150CB800 anthropic/claude-opus-5-5: s16 arg8 + u8 arg14 parameters (family signature, Q2096) -> fdiff 0; review renames/casts -> fdiff 0
## Untried ideas
type the 0xA8 damping word of the particle func_15130374 returns (types stream)
## Evidence
lh a0,0xCA(sp) at 0x150CBBCC; lbu a3,0xE3(sp) at 0x150CBCA8 (frame 0xA8, homes 0xC8/0xE0)

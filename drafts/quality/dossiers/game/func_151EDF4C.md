# func_151EDF4C (game, src/game/game_215960.c)
## Sites
game:151EDF4C:other:e1897a other: `s32 pad1;` (isvar -24) after opcode; with pad2 it makes the 0x70 frame (resourceId home sp+0x6C) and puts block-scoped vertex at -32. Now part of untagged `s32 pad[2];`.
game:151EDF4C:other:a66f8b other: `s32 pad2;` (isvar -28). Now part of untagged `s32 pad[2];`.
## Attempts
2026-11-30 Polishgamegame_215960 anthropic/claude-sonnet-5-5: review nohit, pads kept tagged.
2026-12-02 unit 2026-12-02 Cleanfunc_151EB96C anthropic/claude-opus-5-5: pads deleted -> score 4 (frame 0x68, resourceId home 0x64, t2 spill stays 0x48); `Game215960ResourceState *state` local for the func_10003C40 result + one pad -> 15; `for (i = 0; i < 2; i++)` vertex loop + one pad -> 80; state + i -> 88 (either decl order); `s32 pad; s32 pad2;` -> 0; `s32 pad[2];` -> 0 (kept, untagged).
## Untried ideas
none worth a run: no real local of the body adds a word without changing code (D_80090138 reloads rule out an entry pointer).
## Evidence
Target 0x5A9C: `addiu sp,-0x70`; s0..s8/ra saved at 0x20..0x44; 0x5B58 `sw t3,0x6C(sp)` / 0x5BD0 `lw t3,0x6C(sp)` = resourceId home (-4); 0x5B50 `sw t2,0x48(sp)` / 0x5B64, 0x5BB8 `lw t2,0x48(sp)` = index*12 IV spill temp. uopt_trace -l 5 isvar: resourceId -4, index -8, resource -12, command -16, opcode -20, vertex (block) -32 (Q0361, Q2048, Q2089).

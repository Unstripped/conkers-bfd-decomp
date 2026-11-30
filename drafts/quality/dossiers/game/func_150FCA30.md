# func_150FCA30 (game, src/done/game/game_129EE0.c)
## Sites
game:150FCA30:punned-cast:u47838 punned-cast: *(s16 *)&spawn[2] = 0x64 on an s8[11] buffer (sh t2,0x46(sp) at 0x158)
## Attempts
2026-11-30 cleanup Cleanfunc_150F97EC anthropic/claude-opus-5-5: spawn typed as the 8-byte func_151D8868 descriptor (Game205C90Descriptor layout: flags/timer/level/playerMask/updateIndex), s32 pad declared above it for the 0x50 frame (spawn stays at 0x44; without the pad full=6), func_151D8868 declared with the descriptor pointer -> fdiff 0; also func_15164F0C declared (u8, u8, void *, u8, s32) as game_114740/game_115D70 do, so the (u8)index cast goes (andi a1,s0,0xff from the prototype) -> fdiff 0
## Untried ideas
- none
## Evidence
- target stores sb 0x44 / sh 0x46 / sb 0x49 / sb 0x48 / sb 0x4A at 0x154-0x164; frame 0x50

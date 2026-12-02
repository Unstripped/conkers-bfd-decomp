# func_150CDF10 (game, src/done/game/game_FB060.c)
## Sites
game:150CDF10:punned-cast:u6434d punned-cast: ((s16 *)&arg8)[1] low half of stack slot 0xc8 (lh a0,0xca(sp) at 0x3e4)
game:150CDF10:punned-cast:u54b24 punned-cast: ((u8 *)&arg14)[3] low byte of stack slot 0xe0 (lbu t9,0xe3(sp) at 0x514), stored as effectSpawn 5th stack argument (sw t9,0x10(sp) at 0x580)
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: sweep plain arg14 under s32 parameter -> nohit: lw t9,0xe0(sp) at 0x514 (unnarrowed stack argument, Q2011); parameters declared s16 arg8 / u8 arg14 -> fdiff 0, both sites removed; (s16) argument cast dropped -> fdiff 0
## Untried ideas
none (no sites left)
## Evidence
0x3e4 lh a0,0xca(sp); 0x514 lbu t9,0xe3(sp); 0x580 sw t9,0x10(sp) in the effectSpawn jal delay slot

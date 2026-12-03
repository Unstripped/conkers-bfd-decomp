# ambientParticleRetireNewest (game, src/done/game/game_1A6360.c)
## Sites
game:15179AB8:other:8d0292 other: `index = lastIndex; // FAKE` redundant int alias of count-1 inside an m2c byte-offset/slot emulation of the loop — REMOVED (natural for loop).
## Attempts
2026-12-02 Polish_game_1A6360: plain nohit, recipe nohit.
2026-12-03 2026-12-02 Cleanfunc_15147A80 claude-opus: alias removed, emulation kept -> variants.py try full=6.
2026-12-03 ... `for (i = ambientParticleCount - 1; i >= 0; i--) { node = ambientParticleNodes[i]; ... }` (flags local, or `node != NULL && !(...& 2)` plus `|= 2`) -> score 0, fdiff 0: uopt strength-reduces i into the byte offset v1 and the slot pointer a0 itself (Q1960, Q0787).
## Untried ideas
Type the node record (flags at 0x90) for the whole file. (views, file scope)
## Evidence
0x179AC4 addiu v0,v0,-1; 0x179AC8 bltz v0; 0x179AD4 sll v1,v0,2; 0x179AD8 addu a0,t6,v1; loop 0x179ADC-0x179B08: addiu v1,v1,-4, bgez v1, addiu a0,a0,-4 (delay slot).

# func_151EB96C (game, src/game/game_215960.c)
## Sites
game:151EB96C:other:e1897a other: `s32 pad1;` (isvar -4), first named word; with pad2 it put count's home at -12 = sp+0x3C of the 0x48 frame (count/v0 spills there across func_1504332C). Removed.
game:151EB96C:other:a66f8b other: `s32 pad2;` (isvar -8), second named word above count. Removed.
## Attempts
2026-11-30 Polishgamegame_215960 anthropic/claude-sonnet-5-5: review, pads kept tagged (frame pads).
2026-12-02 unit 2026-12-02 Cleanfunc_151EB96C anthropic/claude-opus-5-5: pads deleted -> score 5 (frame 0x40, dl home 0x40); declaration orders with two real words before count (x,firstX / spacing,text / index+alpha,x / x,spacing / text,x) -> all 0; kept x, firstX, count, ... -> fdiff 0. One-line `alpha = (0x1A9 - menuStateTimer) * 4;` -> 36 (the split refinement is load-bearing).
## Untried ideas
none (no sites left)
## Evidence
Target 0x34BC: `addiu sp,-0x48`; s0..s6/ra saved at 0x18..0x34; dl home sw a0,0x48(sp); 0x35DC `sw v0,0x3C(sp)` in the func_1504332C delay slot and 0x35E0 `lw v0,0x3C(sp)` (count). uopt_trace -l 5 isvar: count -12, index -14, alpha -16, x -20, firstX -24, opacity -25, spacing -32, text -36 (base copy with pads at -4/-8). Frame cut at the lowest referenced home (count) (Q0325, Q0353, Q1679, Q2048).

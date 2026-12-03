# actorCmdPlaySound (game, src/game/game_981E0.c)
## Sites
game:1506BF5C:other:e3d434 `speed *= 0.50f / limit; // FAKE`: a second spelling of 0.5f so the div.s numerator (mtc1 $f18 at 0x1458) and the later add.s constant (mtc1 at,$f4 at 0x148c, same `at` from the one lui at 0x1458) stay two constant webs; one spelling CSEs both into $f18. KEPT.
## Attempts
2026-12-02 2026-12-02 continue unit Cleanfunc_1506B3B8 anthropic/claude-opus-5-5: plain speed *= 0.5f / limit -> 26; speed = speed * (0.5f / limit) + 0.5f -> 26; speed = 0.5f + speed * (0.5f / limit) -> 26; one volume expression (u32)((f32)(u32)volume * (speed * (0.5f / limit) + 0.5f)) -> 34; speed += 0.5 (double) -> 19 (add.d); (f32)0.5 on either use -> 0 (still a second spelling, not applied)
## Untried ideas
A real second source of 0.5 (Q0473: a double literal passed to a prototyped f32 parameter converts at compile time): look for a helper/macro the volume scaling may come from in sibling sound code (func_10010154/func_10010630 callers in other files).
## Evidence
0x1458 lui at,0x3f00; mtc1 at,$f18; 0x1468 div.s $f6,$f18,$f2 (limit 10.0/30.0 in $f2); 0x1484 mul.s $f0,$f0,$f6; 0x148c mtc1 at,$f4; 0x1498 add.s $f0,$f0,$f4; 0x14a0 cvt.s.w + 0x149c bgez unsigned fixup of the u16 volume.

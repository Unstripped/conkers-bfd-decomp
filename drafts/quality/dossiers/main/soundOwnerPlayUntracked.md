# soundOwnerPlayUntracked (main, src/main/init_EB00.c)
## Sites
main:80010630:dead-if:a89a77: `if (volume && volume && volume) {}` raises volume's adjsave (1.0 -> 1.67 in uopt -l 5) so it takes s1 (move s1,a2 at 0x1B40, andi a1,s1 at 0x1B60, sw s1,16(sp) at 0x1BDC) instead of staying in its home 0x48(sp).
## Attempts
2026-12-03 PolishmainEB00b: review nohit.
fakehunt recipes: best 50.
2026-12-05 continue unit CleanEB00 claude-opus: removal -> 50 (volume "not colored, not splittable", adjsave 1.0, s1 never saved); classify: `if (1) {}`, `if (owner && owner && owner) {}`, `if (volume) {}`, `if (volume && volume) {}` -> 50, `if (sound && sound && sound) {}` -> 45: only three volume reads work (use-count/availability class); shapes: early return 50, return in the field318 arm 43, both 43, mix local 41, mixFlags inline/function-scope 50, (u16)volume 29, `&&`-combined field0/field318 40, block-scoped volume copy 50, volume &= 0xFFFF / volume = (u16)volume in the arm 50/47, refine without mixFlags 42/41; permuter (see ledger).
## Untried ideas
none known; needs a real third use of volume the target hides.
## Evidence
Frame 64 saves s0 (owner) and s1 (volume); no value is live across a call; volume used once per arm (andi a1,s1,0xffff hoisted to 0x1B60 before the field318 branch; sw s1,16(sp) at 0x1BDC).

# func_151AD92C (game, src/game/game_1D9F10.c)
## Sites
game:151AD92C:other:9ec698 other: `f32 dy = 0.0f;` dead declaration default (both arms of `if (i != count - 1)` store dy before the sqrtf read). It only makes dy's uopt candidate first appear before `y = p->y` / `z = p->z`, so dy (bit 33) colours ahead of the p->y/p->z load candidates (bits 48/52) on an exact adjsave tie: dy f2, y load f12, z load f14 (0x151AD9FC, 0x151ADA0C, then-arm sub.s f2 at 0x151ADA2C, else-arm mtc1 f2 at 0x151ADA38).
game:151AD92C:noop-arith:u20874 / u11d74 / ufd2a6: `(drawBufferIndex * count + i) * 4 + 0` vertex index: removed (sweep plain hit, fdiff 0).
## Attempts
2026-12-05 continue unit Cleanfunc_151AD92C anthropic/claude-opus-5-5: drop the three `+ 0` -> fdiff 0 (kept).
2026-12-05 continue unit Cleanfunc_151AD92C anthropic/claude-opus-5-5: remove `= 0.0f` -> fdiff 1, 8 lines (f2/f12/f14 rotate: y f2, z f12, dy f14).
2026-12-05 continue unit Cleanfunc_151AD92C anthropic/claude-opus-5-5: variants scan (120) + declswap/splitlocal/unalias on the init-free body -> best 8, no zero.
2026-12-05 continue unit Cleanfunc_151AD92C anthropic/claude-opus-5-5: variants try (init-free): x/y/z after the if/else 128; x before, y/z after 94; x/y before, z after 91; x/z before, y after 90; then-arm reads x/y/z locals 110; dy declared before dx 128 (with loads after); all three defaults before p 85 / after loads 90; ternaries 101; dy-first then-arm 11; `f32 dy = 1.0f` live default with dy dropped from the else arm 2 (colours match, but the mtc1 f2 moves before the beq; the target keeps it in the else block 0x151ADA38); arms swapped with loads before/after/split 16/141/96; direct `line->points[i]` indexing without p 8 (pad kept) / 30.
## Untried ideas
- permuter on the init-free body (hack-free weights cannot add an early dy reference; low value).
- a real earlier role for a dy-like float local before the loop (none exists: the function has no float work before the loop).
## Evidence
- uopt -l6 (tools/uopt_trace.sh): candidate bits follow first ucode appearance (Q0900/Q0584), not declaration order (Q0474): with the init dy is bit 33 before p 36, x 42, y 46, z 50, uilod 44/48/52; without it dy is bit 60 after the loads 41/45/49, and the tie colours the loads first.
- x stays in fs5 (f30); y/z are split and spilled to their homes 0x104/0x100(sp) right after the loads.
- arg2 is unused but homed: sw a2,0x138(sp) at 0x151AD980; no C caller.

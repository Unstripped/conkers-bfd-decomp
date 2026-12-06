# actorCurveFollowUpdate (game, src/game/game_1D9F10.c)
## Sites
game:151ACB60:other:6bcb16 other: dead `if (record) {}` after the call keeps record live past jal actorCurveFollowPlace, so ugen caller-saves a0 to its home 0x18(sp) in the jal delay slot (0x120) with no reload (Q2105).
## Attempts
2026-12-03 cleanup Polishgame1D9F10n sonnet: review, natural form 1 (variants.py best 1).
2026-12-05 continue unit Cleanfunc_1511DF6C anthropic/claude-opus-5-5: classify (Q0908) if (1) {} full=1, if (model) {} full=3 (availability class: only a use of record works); natural model local + test full=1; early return full=1; self = record copy full=1; block-scope unprototyped callee declaration full=1; no model local full=3; holder pointer local full=5.
## Untried ideas
actorCurveFollowPlace prototype taking the record pointer (cosmetic, the (s32) cast; no liveness effect expected)
## Evidence
0x108-0x110 load chain via a0 (lw 0x1c, 0x31c, 0x9c), beqzl v0 at 0x114; jal 0x11c with sw a0,0x18(sp) in its slot (0x120); no lw of 0x18(sp) anywhere.

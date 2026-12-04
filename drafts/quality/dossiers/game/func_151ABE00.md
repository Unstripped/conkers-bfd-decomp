# func_151ABE00 (game, src/done/game/game_1D92B0.c)
## Sites
game:151ABE00:punned-cast:ub0857 punned-cast: `(s8 *) &sp18` passed to a per-file `effectBroadcastColumn(s32, s8 *, u8, void *)` declaration; the cast is a pointer conversion that emits no code (`addiu a1,sp,24` at 0x18)
## Attempts
2026-12-03 continue-unit CleanBundleDone2 claude-opus-5-5: per-file declaration replaced by the definition's `void effectBroadcastColumn(s32, void *, u8)` (game_1944C0.c), call `effectBroadcastColumn(0x20, &message, 0xC)` without cast and without the stray 4th argument, m2c `sp18` -> `message { void *object; u8 kind; }` (sibling effectBroadcastObjectColumn layout) -> fdiff 0
2026-12-03 continue-unit CleanBundleDone2 claude-opus-5-5: trial with the 3-argument declaration alone (4th argument dropped) -> fdiff 0, same `move a3,a0` at 0x8
## Untried ideas
a shared record for the object (kind byte at +0x3B; same unknown owner as func_150CE150 and effectBroadcastObject) (review)
## Evidence
0x8 `move a3,a0`: uopt moves the parameter out of a0 (needed for 0x20) into a3 also with the 3-parameter callee, so the m2c 4th argument `arg0` was never load-bearing (Q0640, Q0653)
0xc `sw a3,24(sp)` message.object, 0x10 `lbu t6,59(a3)` + 0x24 `sb t6,28(sp)` message.kind, 0x18 `addiu a1,sp,24`, 0x1c `li a2,12` message type
effectBroadcastColumn (game_1944C0.c 0x243c) homes a2 only (`sw a2,72(sp)` at 0x2470), never reads a3

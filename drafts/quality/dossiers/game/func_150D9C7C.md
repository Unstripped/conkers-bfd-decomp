# func_150D9C7C (game, src/game/game_105FC0.c)
## Sites
game:150D9C7C:punned-cast:ua952c punned-cast: `(void **)&vtx` passed to doubleBufferAcquire's generic `void **out` (game_200930.c:1226); vtx home sp+0xBC is the out-parameter (addiu a3,sp,0xBC at 0x150D9D18) and is reloaded for the NULL test (lw a0,0xBC(sp) at 0x150D9D1C). Ordinary C per rulings.
## Attempts
2026-12-02 cleanup Polishgame105FC0: names fixed, review nohit.
2026-12-05 continue unit Cleanfunc_151AD92C anthropic/claude-opus-5-5: callee parameter confirmed void **; arg1 renamed gdl (fdiff 0).
## Untried ideas
- views: retype `u8 *effect` as D9ACTrail * (count 0x2C, stop 0x2D, current 0x2E, capacity 0x25, flags 0x1E, origin 0x10, records 0x94, state 0x98 all match; 0x84 double buffer and the Game105FC0TrailRecord element type would need fields): a prototype change (PROTO_SKIP stand-in + callers).
## Evidence
- 0x150D9D14 jal doubleBufferAcquire, 0x150D9D18 addiu a3,sp,0xBC, 0x150D9D1C lw a0,0xBC(sp), 0x150D9D20 bnez a0.

# func_151CEC10 (game, src/done/game/game_1FC0C0.c)
## Sites
game:151CEC10:noop-arith:u3d5d7 noop-arith: `*(f32 *)((u8 *)arg0 + 0)` byte view of the out vector; no codegen role (swc1 f4,0(a0) at 0x28).
## Attempts
2026-12-03 2026-12-02 Cleanfunc_151CEC10 claude-opus: Vec3f *out view + body-local Owner {pad 0x14; Vec3f pos} / Source {pad 0x40; Vec3f pos} records, var_v0 constant local -> return 1, parameters named dst/ownerObj/sourceObj -> fdiff 0, uninit 0.
## Untried ideas
Retype the definition to (Vec3f *, owner *, source *): blocked by include/game_functions.h:237 `s32 func_151CEC10(void *, void *, void *)` (header move declined this unit); callers game_1FBED0 func_151CEAAC and game_1FC0C0 func_151CEC54.
## Evidence
0x0 beqz a2 with li v0,1 in the delay slot; 0x8-0x20 lw/sw at word copy of 0x40(a2) (struct assignment of a 4-aligned 12-byte record, float members too); 0x24-0x38 lwc1/swc1 of 0x14/0x18/0x1C(a1).

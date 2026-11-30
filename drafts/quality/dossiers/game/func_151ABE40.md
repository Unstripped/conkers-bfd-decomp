# func_151ABE40 (game, src/done/game/game_1D92F0.c)
## Sites
game:151ABE40:punned-cast:u99f70 punned-cast: `((u8 *)&arg3)[3]` low byte of the a3 home (sw a3,140(sp); lbu t4,143(sp) at 0xc0) for func_1514C678's u8 last param -- removed
game:151ABE40:punned-cast:u9af78 punned-cast: same, lbu t0,143(sp) at 0x174 -- removed
game:151ABE40:punned-cast:ue108d punned-cast: same, lbu t7,143(sp) at 0x1f0 for func_151DBE80's 9th u8 param -- removed
## Attempts
fakehunt (before 2026-11-30): plain `arg3` with s32 param -> best=1 (each site)
2026-11-30 cleanup Cleanfunc_15007830 claude-opus-5-5: definition `u8 arg3` (ANSI narrow register param never kept in a register, Q1894/Q1649) + plain uses -> fdiff 0; callers' local declarations retyped `u8` in stand-ins (game_1DBB60.c, effects_sight.c, game_1D6E80.c, game_1ED0F0.c) -> fdiff 0 each
2026-11-30 same: dropped `(u32)` in `randomU32() % (u32)(range + 1)` x2 -> fdiff 0
## Untried ideas
none (no hack site left); arg3 name: callers pass actor->screen (game_1ED0F0) and effect->trailA (game_1D6E80)
## Evidence
0x20 `sw a3,140(sp)` (no entry andi); 0xc0/0x174/0x1f0 `lbu tN,143(sp)` (home+3) before each callee store; no caller-side andi needed: each caller passes an lbu-loaded byte or an ANSI u8 param

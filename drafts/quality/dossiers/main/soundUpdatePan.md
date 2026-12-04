# soundUpdatePan (main, src/main/init_EB00.c)
## Sites
main:8000F9D4:punned-cast:ub9a9f punned-cast: `(u16)((u32 *)&handle)[0]` as soundSetParam's a0 reproduced `lhu a0,0x32(sp)` (home+2 of the s32 handle) at 0xf28 instead of a CSE'd spill slot; removed (u16 handle parameter).
main:8000F9D4:punned-cast:ub72e0 punned-cast: same pun for the second call, `lhu a0,0x32(sp)` at 0xf40; removed (u16 handle parameter).
## Attempts
2026-11-27 PolishmainEB00 sonnet-5-5: names only; review nohit (casts=2).
2026-12-03 PolishmainEB00b sonnet-5-5: arg0 -> handle; review (casts=2).
2026-12-03 sweep plain/recipe: nohit (no rewrite / no removal).
2026-12-03 CleansoundUpdatePan opus-5-5: s32 handle + plain `handle` args -> full=3; s32 handle + `(u16)handle` -> full=3; s16 handle -> full=3; u16 handle + plain `handle` -> fdiff exit 0 (whole object). Kept: u16 retype.
## Untried ideas
none (function has no hack site left).
## Evidence
0xf00 sw a0,0x30(sp) (handle homed after the s16 sll/sra narrowing of a1-a3 at 0xee4-0xef8).
0xf28 lhu a0,0x32(sp) before jal soundSetParam (0xf34); 0xf40 lhu a0,0x32(sp) before the second jal (0xf4c): a u16 parameter reloaded from its home low half per call (Q1118's prototyped form, Q1649).
s32 forms instead: one lhu 0x32 CSE'd into a0, `sw a0,0x28(sp)` in the delay slot of the first jal, `lw a0,0x28(sp)` before the second (extra move a2,t5 out of the delay slot).
No callers: soundUpdatePan appears only in its definition, config/symbols/us.txt and include/proto/main/init_EB00.h (no includer), reference/us/asm/EB00.s glabel only.

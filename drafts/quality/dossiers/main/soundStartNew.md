# soundStartNew (main, src/main/init_EB00.c; was func_80010F30)
## Sites
main:80010F30:punned-cast:u061f6 punned-cast: K&R `s32 arg4` read as `((u8 *)&arg4)[3]` = lbu t7,59(sp) from the 5th argument home at 0x80010F60
## Attempts
2026-11-29 H4 lead-measure.H4 claude-opus: K&R `u8 mix` (hit _28) -> fdiff 0 but cfe warning 642 (file prototype `s32 soundStartNew(s32, int, int, int, s32)`: s32 is long, promoted u8 is int); file prototype last parameter -> int -> fdiff 0, cwarn 0. `s32 mix` passed plain / as (u8)mix / u32 mix -> variants try 1 each
## Untried ideas
none
## Evidence
target: sw a3..; lbu a3,51(sp) (pan), lhu a2,46(sp) (volume), lh t6,54(sp) (cents), lbu t7,59(sp) (mix) = K&R narrow parameters read from homes (Q0025)

# soundStartAtPosition (main, src/main/init_EB00.c)
## Sites
main:80010E78:punned-cast:u8dd89 (removed 2026-12-05): ((s16 *)&cents)[1], low half of an s32 parameter's home.
## Attempts
2026-11-27/12-03 PolishmainEB00(b): review only.
2026-12-05 continue unit CleanEB00 claude-opus: (s16)cents on the s32 parameter -> full=1; parameter retyped s16 cents -> fdiff 0 (whole object, both in-file callers); redundant (s16)x/y/z and (u16)volume casts dropped (prototype conversions) -> 0.
## Untried ideas
x, y, z, nearDistance, farDistance are read only as s16 (lh at home + 2): may be s16 parameters too (not needed for any site).
## Evidence
Entry sw a3,60(sp) at 0x238C, single read lh t3,62(sp) at 0x23CC; u16 handle/baseVolume read the same way (lhu 50/58(sp)). Callers soundStartNewAtPosition and soundStartForOwner pass s16 cents.

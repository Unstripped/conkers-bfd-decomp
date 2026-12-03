# func_1512ABF8 (game, src/game/game_157840.c)
## Sites
game:1512ABF8:punned-cast:u59eae(#2), uf3fc0(#2), u2011f(#2), ud615d(#2) (base): *(s16 *)&rec.bytes[0|2] halfword views of the u8[8] record; removed by the record type.
## Attempts
2026-11-28 hack-stream H2 claude-opus: union Game157840Record {u8 bytes[8]; s16 halves[4];} + halves[n] *= k -> fdiff 0 (8 -> 0).
2026-11-28 H2: struct {s16 halves[4];} + func_1512B730 respelled -> fdiff 0 (not kept: edits another function).
2026-11-28 H2: inner for loop instead of column = 0; while (...) { ...; column++; } -> score 60.
2026-12-02 continue unit Cleanfunc_1512B730 claude-opus: struct {s16 halves[4];} with func_1512B730 reading halves[0] (both owned by one worker now) -> fdiff --reloc-ok 0 (kept); clear call passes D_800DC0C0 (Game157840ProbeSet[4]) and sizeof(D_800DC0C0) = 0x130 (kept).
## Untried ideas
Name the record fields once a reader of bytes 4..7 is decompiled (func_1512A390/func_1512AD54 are still GLOBAL_ASM); halves[2]/[3] are the probe thresholds func_1512B630 reads.
## Evidence
0x8C0-0x8EC: 8-byte record copy as lwl/lwr+swl/swr pairs (2-aligned struct copy, Q0246); 0x8F8/0x8FC lh 0/2(v0), 0x92C/0x930 sh 0/2(v0); 0x9AC jal func_100226F0 with li a1,304.

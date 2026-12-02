# func_151BB0E0 (game, src/game/game_1E73B0.c)
## Sites
game:151BB0E0:dead-if:50d6a3 dead-if: `if (mode && mode && mode) {}` in the else arm after the soundPickVariant (func_1000F568) call; class 2 (sweep classify). uopt -l5: it adds three one-use blocks of mode (bb 21-23) inside newSound's live range, so mode (cand 12, home -8 = sp+0x58) rises 10/14 -> 13/14 adjsave and newSound (cand 15, home -16 = sp+0x50) drops 9/9 -> 9/10 (bucket rule Q1417); mode is coloured first and takes v1, newSound t0. Without it the two swap (v1 <-> t0 everywhere, 34 lines).
game:151BB0E0:goto:u72d9b goto (FIXED): `goto done` after the newSound != 0 soundRecordCreate call gave the shared return-1 block (0x1704) its second predecessor; an if/else (`if (newSound != 0) {call} else {rest; return 0;}`) does the same.
## Attempts
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: goto -> if (sound != 0) {call} else {...; return 0;} falling to the outer return 1 -> fdiff 0 (kept)
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: dead-if removed (with or without the goto) -> 34 (pure mode/sound v1<->t0 swap)
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: removal + sound as one ternary -> 34; + `changed = (mode ^ kind) & 0x7F` local -> 34; both -> 34
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: removal + `sound = 0` before `mode = 0` -> 32; sound init above the owner test -> 38; both inits above it -> 39
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: removal + single `sound = 0` at the join -> 39; first role as its own local `sfx` (join zero 83, top zero 194); `else sound = 0;` arm on the later chain -> 45
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: dead-if position/term probes: then arm 40, before the soundOwnerSecondaryIsPlaying test 34, after the play block 34, block top 36, before the call in the else arm 36; one term 34, two 34, four 1; `1 && 1 && 1` 34, `kind && kind && kind` 36
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: variants.py scan --max 0 on the removal (96 variants) -> best 34
2026-12-02 2026-12-02 Cleanfunc_151BB0E0 claude-opus: review: (s32) float casts on the record x/y/z stores and soundRecordCreate x/y/z args dropped (fdiff 0, cwarn 0); params named from SoundRecordCallback (src/main/init_EB00.c:1254/1333), locals sound/volume/kind -> newSound/newVolume/prevMode -> fdiff 0
## Untried ideas
none beyond the permuter run recorded in the ledger
## Evidence
0x1220 move v1,zero (mode) and 0x1254 move t0,zero (sound) in the entry block; 0x1380/0x1390 sw/lw v1,0x58(sp) around soundPickVariant; 0x139c move t0,v0; 0x1400 move t0,zero (block-end reset); 0x1404 beqz v1 / 0x142c bnez v1 (mode tests); 0x14c0 or t7,v1,at (mode | 0x12CFF00); 0x1688 or t8,t7,v1 (state rebuild).
Shared return-1 block at 0x1704 (li v0,1), reached by the entry beqzl s0/t7 delay copies (0x1204/0x1210) and the b 0x1708 + li v0,1 copies at 0x1458, 0x14f8, 0x1580.

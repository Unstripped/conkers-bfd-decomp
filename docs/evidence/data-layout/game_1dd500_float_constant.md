# US game_1DD500 quarter-turn constant

`func_151B14AC` builds a rotated quad and offsets its angle by a quarter turn. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_1DD500/func_151B14AC.s` (`151B15C0`/`151B15C4`) addresses the word `0x800AA2FC`.
No other reference function touches it. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3FC90FDB` there, the single-precision value of the
literal `1.5707964f` (pi / 2) used in the C source. With `extern f32 D_800AA2FC` the same body scores CURRENT 330
(the `0.25f` constant is scheduled before the limit load); as a literal the function is `CURRENT (0)`.

The generated `game_1DD500.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800AA2FC` with a 0x10 extent assertion and a
0x4 payload; `config/data/us.json` records the owner. The informational alignment bytes cover `0x800AA300..0x800AA30B`,
which belong to the next unit's unmatched `func_151B1B34` (game_1DEF60) and are still supplied by the game-data
archive. No reference assembly, compiler flag or verifier change is involved.

## func_151B118C's literals (mapping moved to `0x800AA2F0`)

`func_151B118C` reads `0x800AA2F0`, `0x800AA2F4` and `0x800AA2F8` through raw HI16/LO16 pairs. The ROM holds
`3F34BC6B`, `3FD9999A` and `3F2E147B` there: `0.70600003f`, `1.7f` and `0.68f`. The first must be a C literal: the
target keeps it in `fa1` across three pointer stores, which `extern f32 D_800AA2F0` does not reproduce (CURRENT 2095).
The other two lie between that literal and this unit's quarter-turn constant; IDO emits a unit's literals
contiguously in first-use order, so they are this unit's literals too, and nothing else in `src/` or `asm/` references
the three labels.

With func_151B118C matched, `game_1DD500.o` has 0x10 bytes of `.rodata`, `3F34BC6B 3FD9999A 3F2E147B 3FC90FDB`, with
no alignment bytes and no data relocations; all four words equal the ROM at `0x800AA2F0..0x800AA2FF`. The INFO mapping
now starts at `0x800AA2F0` with the same 0x10 extent assertion and a 0x10 payload, and the owner record in
`config/data/us.json` moves to `0x800AA2F0`. The earlier alignment bytes over `0x800AA300..0x800AA30B` are no longer
part of the mapping.

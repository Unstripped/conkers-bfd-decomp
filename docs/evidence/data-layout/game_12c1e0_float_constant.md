# US game_12C1E0 float constants

[Data and section layout](README.md)

`func_150FF2D4` compares a ray length against a small epsilon. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_12C1E0/func_150FF2D4.s` (`150FF33C`/`150FF340`) addresses the word `0x800A2120`.
`func_150FF474` spawns six particles; it loads `0x800A2124`, `0x800A2128` and `0x800A212C` once each through raw
HI16/LO16 pairs (`150FF558`/`150FF55C`, `150FF560`/`150FF564`, `150FF578`/`150FF588`) into callee-saved FP
registers kept across the loop's calls. No other reference function touches these four words. The checksum-validated
US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `38D1B717 401EE979
3F7FBE78 4131999A` there: the single-precision values of `0.0001f`, `2.483f`, `3.482f - 2.483f` and `11.1f`.

`0x3F7FBE78` is one ulp above `0.999f` (`0x3F7FBE77`); IDO's cfe folds the single-precision difference
`(3.482f - 2.483f)` to exactly that word, so the C writes the magnitude as `randomUnitFloat() * (3.482f - 2.483f) +
2.483f` (continue unit 2026-12-01, D7C). With `extern f32 D_800A2120` the first function scores CURRENT 60 (one
`lw a2` is scheduled early); as literals both functions are text-identical to the target (`5.0f` is a `lui`
immediate and owns no word).

The generated `game_12C1E0.o` has 0x10 bytes of `.rodata`, the four constants in that order, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A2120` with a 0x10 extent assertion and a
0x10 payload; `config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change is
involved.

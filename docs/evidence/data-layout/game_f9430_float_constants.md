# US game_F9430 particle constants

`func_150CC6B8` builds a particle packet from four float constants at 0x800A06CC..0x800A06D8. The first (`D_800A06CC`, 401.0) keeps its extern symbol: as a literal IDO rotates the following FP temporaries, while the extern reproduces the raw registers. The other three must be literals: with extern symbols IDO schedules the later loads into different registers (`$f4`/`$f6` instead of raw `$f6`/`$f8`).

The checksum-validated US game-data archive contains big-endian `3DCCCCCD 3F851EB8 3F66A7F0` at 0x800A06D0, reproduced by `0.1f`, `1.04f` and `0.901f`. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

Before `func_150CBF80` was matched, the generated `game_F9430.o` had rodata `3dcccccd3f851eb83f66a7f000000000`: the three constants in load order followed by four zero alignment bytes, with no data relocations, mapped whole at 0x800A06D0. 0x800A06CC and the words from 0x800A06DC (read by later functions of the unit through extern symbols) are outside the unit's owned rodata and are not treated as padding or replaced.

For `func_150CC6B8` the full registered instruction comparison reached CURRENT (0) with focused layout, progress and whitespace checks passed; the clean linked verify-batch result is recorded in the commit that added the original whole-object mapping. No reference assembly, compiler flag or verifier changes are involved.

## func_150CBF80's literals and the split (continue unit 2026-12-03)

`func_150CBF80` (text base `0x150CBF80`) loads `0x800A06C4` (raw HI16/LO16 `150CC4A4`/`150CC4A8`) and `0x800A06C8`
(`150CC4E4`/`150CC4E8`) for the radial splash it spawns; no other reference function or `src/` file reads either word.
The checksum-validated ROM holds `415E6667 428D3333` there, exactly `13.900001f` (the grow and shrink rate numerator)
and `70.6f` (the speed). With both written as C literals the function is CURRENT (0) (continue unit 2026-12-03, D9Q).

The generated `game_F9430.o` now has 0x20 bytes of rodata: `415e6667 428d3333` (func_150CBF80, object `.text` sites
0x524/0x528 and 0x564/0x568, addends 0x0 and 0x4), `3dcccccd 3f851eb8 3f66a7f0` (func_150CC6B8, sites 0x860/0x864,
0x8D4/0x8D8 and 0x8DC/0x8E0, addends 0x8..0x10) and 12 zero alignment bytes, with no data relocations. The ROM keeps
`43C88000` (`401.0f`, `D_800A06CC`, still an extern read of func_150CC6B8) between the two pools, so the object cannot
be mapped at one address. `scripts/split_game_rodata.py` splits it into `.rodata.f9430_0` (0x8 at 0x800A06C4) and
`.rodata.f9430_8` (0xC at 0x800A06D0), each mapped in `config/game/us-rodata.ld` with an exact size assertion (see
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); the whole-object section, its 0x10 extent assertion
and 0xC payload symbol are retired, and `config/data/us.json` records both owners. Linked with `.text` at 0x150CBF80,
the five rebound pairs encode `3C01800A` with `C42006C4`, `C42806C8`, `C43006D0`, `C42606D4` and `C42806D8`, the raw
words of func_150CBF80 and the HEAD object's func_150CC6B8 sites.

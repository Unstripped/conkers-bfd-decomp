# US characterflamethrower preset scale constants

`func_1519C9C4` fills a flamethrower preset and starts with two scale factors.
Its raw HI16/LO16 pairs in
`asm/nonmatchings/effects/characterflamethrower/func_1519C9C4.s` load
`0x800A8AFC` and `0x800A8B00`, and no other reference function touches those
words. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`3DCCCCCD` (`0.1f`) and `3D4CCCCD` (`0.05f`) there; the C source writes them as
the literals `0.1f` and `0.05f`.

The generated `characterflamethrower.o` has 0x10 bytes of `.rodata`
(`3dcccccd 3d4ccccd 00000000 00000000`): the two constants and 8 zero
alignment bytes, with no data relocations. The alignment bytes fall on
`0x800A8B04..0x800A8B0B` (`0.87f`, ...), which the same function still reads
through extern symbols together with the rest of the preset words up to
`0x800A8B70`; only the 0x8 payload is owned and compared.
`config/game/us-rodata.ld` maps the object as an INFO section at `0x800A8AFC`
with a 0x10 extent assertion and a 0x8 payload; `config/data/us.json` records
the owner. No reference assembly, compiler flag or verifier change is involved.

## func_151987CC sub-pool (round-24)

`func_151987CC` tests the flamethrower's recorded points against every
collision actor and adds `2500.0f` to the squared actor radius. Its raw
HI16/LO16 pair (`0x151987D8`/`0x151987DC`) loads `0x800A8ADC`, which the
checksum-validated archive holds as `451C4000` (2500.0). With the extern symbol
the deferred body scored CURRENT 1088; as a literal the function is
`CURRENT (0)`. Its loop bound is written as the 25-entry `D_800CC2D0` array
instead of the reference's end symbol `D_800D121C`
(`D_800CC2D0 + 25 * 0x32C`); the linked-alias proof resolves that address at
`finish`, so the now-unused `D_800D121C` declaration was removed.

`func_151987CC` precedes `func_1519C9C4`, so the object's `.rodata` is now
`451c4000 3dcccccd 3d4ccccd 00000000` (0x10 bytes, 0xC payload). The words
0x800A8AE0..0x800A8AF8 between the two pools stay extern reads of other members
(`func_15199C34`, `func_1519A9A4`, `func_1519B4B8`), so characterflamethrower
becomes a split unit: `scripts/split_game_rodata.py` splits it into
`.rodata.characterflamethrower_0` (0x4 at 0x800A8ADC) and
`.rodata.characterflamethrower_4` (0x8 at 0x800A8AFC), each with an exact
linker size assertion, as described in
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md). The object
joins `GAME_SPLIT_RODATA_OBJS`, and `config/data/us.json` records both
sections. The earlier string and literal words (`D_800A8A84` and the
`D_800A8AA4..D_800A8AD8` constants) stay extern reads of other members.

## func_1519B4B8 sub-pool (round-27)

`func_1519B4B8` draws the flame trail as a camera-facing strip. Before drawing
it culls the trail's bounding volume with `func_150A6360`, passing `20000.0f`
as its last argument. Its raw HI16/LO16 pair (`0x1519B628`/`0x1519B630`)
loads `0x800A8AF4`, which the checksum-validated archive holds as `469C4000`
(20000.0). No other reference function loads that word. The other float
operands (`0.5f`, `0.0f`) are built with `lui` or `$zero` and need no rodata.

`func_1519B4B8` lies between `func_151987CC` and `func_1519C9C4`, so the
object's `.rodata` is now `451c4000 469c4000 3dcccccd 3d4ccccd` (0x10 bytes,
all payload, no data relocations). The splitter layout becomes three pools:
`.rodata.characterflamethrower_0` (0x4 at 0x800A8ADC),
`.rodata.characterflamethrower_4` (0x4 at 0x800A8AF4, new) and
`.rodata.characterflamethrower_8` (0x8 at 0x800A8AFC, the preset pool formerly
named `_4`), each with an exact linker size assertion and a matching
`config/data/us.json` record. The words 0x800A8AE0..0x800A8AF0 and 0x800A8AF8
stay extern reads of other members (`func_1519A9A4` reads `D_800A8AF0`).

The match also names three fields that the trail reads and that were padding:
`CharacterFlamethrowerState.width` (+0x2C), `alpha3A` (+0x3A) and `texture144`
(+0x144), and the moving point's `alpha` (+0x20) and `texture` (+0x24). The
record sizes do not change.

## func_1519A9A4 sub-pool (continue unit 2026-11-26)

`func_1519A9A4` keeps `16383.0f` in `$fs0` across two calls and hoists
`24.222889f` into `$fs2`; an extern load would be reloaded after each call, so
the three constants it reads are C literals. Its raw HI16/LO16 pairs load
`0x800A8AE8`, `0x800A8AEC` and `0x800A8AF0` (first use in that order), which the
checksum-validated archive holds as `467FFC00` (16383.0), `41C1C87A`
(24.222889) and `405C3079` (3.4404585); no other reference function loads
those words. The literals compile byte-exact.

`func_1519A9A4` precedes `func_1519B4B8`, so the object's `.rodata` becomes
`451c4000 467ffc00 41c1c87a 405c3079 469c4000 3dcccccd 3d4ccccd 00000000`
(0x20 bytes, 0x1C payload, no data relocations). The words 0x800A8AE8..0x800A8AF7
are contiguous, so the splitter layout keeps three pools:
`.rodata.characterflamethrower_0` (0x4 at 0x800A8ADC),
`.rodata.characterflamethrower_4` (0x10 at 0x800A8AE8: `func_1519A9A4`'s three
literals and `func_1519B4B8`'s 20000.0) and `.rodata.characterflamethrower_14`
(0x8 at 0x800A8AFC, the preset pool formerly named `_8`), each with an exact
linker size assertion and a `config/data/us.json` record. The words
0x800A8AE0/0x800A8AE4 (`func_15199C34`) and 0x800A8AF8 stay extern reads.

## func_15199C34 literals (continue unit 2026-11-26)

`func_15199C34` (the per-frame flamethrower ribbon update) reads `0x800A8AE0`
and `0x800A8AE4` through raw HI16/LO16 pairs; the checksum-validated archive
holds `3D03126F` (0.032) and `C61C4000` (-10000.0) there, and no other
reference function loads those words. As C literals the function is
text-identical (with an extern `0.032f` the `33.0f` `lui` is scheduled first),
so they are owned rodata of the unit.

`func_15199C34` lies between `func_151987CC` and `func_1519A9A4`, so the
object's `.rodata` becomes `451c4000 3d03126f c61c4000 467ffc00 41c1c87a
405c3079 469c4000 3dcccccd 3d4ccccd` plus 0xC alignment bytes (0x30 extent,
0x24 payload, no data relocations). 0x800A8ADC..0x800A8AF7 is now contiguous,
so the splitter layout has two pools: `.rodata.characterflamethrower_0` (0x1C at
0x800A8ADC) and `.rodata.characterflamethrower_1c` (0x8 at 0x800A8AFC, the
preset pool), each with an exact linker size assertion and a
`config/data/us.json` record. The word 0x800A8AF8 stays an extern read.

## func_15198110 literals (continue unit 2026-11-29)

`func_15198110` (at 0x15198110, ahead of every other literal user in the
object) loads eleven single-precision constants through HI16/LO16 pairs
addressing `D_800A8AB0..D_800A8AD8`: 25137.0, 6733.0, 0.828, 0.753, -0.012,
30.090544, 18.355232, 3.96174, 2.919177, 8.116549 and 0.8. They are C
literals: with externs, the constants' colouring puts 0.8 and the 25137/6733
pair in the wrong FPRs (extern loads become CSE candidates with more adjsave);
as literals they colour after the three-use 0.5f exactly as the target does.
The object's `.rodata` is now 0x50 bytes: this 0x2C pool first, then the
earlier pools shifted by 0x2C (`.rodata.characterflamethrower_2c` at
0x800A8ADC, `.rodata.characterflamethrower_48` at 0x800A8AFC). The ROM words
at 0x800A8AB0..0x800A8ADB are compared with the linked pool by the gate's
verifier.

# US game_E8C10 particle float constants

`func_150BCBBC` randomly spawns at most one debris particle around an object of
kind `0x20`. The raw function loads five float constants through one HI16/LO16 pair
each: `D_8009FEE4` for the initial particle scale and two `0.03f * rand + 0.01f`
size draws inside the spawn loop (`D_8009FEE8`/`D_8009FEEC`,
`D_8009FEF0`/`D_8009FEF4`).

With `extern f32` symbols IDO hoists the loop-invariant loads out of the loop
and the register allocation diverges (CURRENT 60 at best). Writing the
constants as C literals gives each use its own function-local pool entry, as
IDO emits for repeated literals, and reproduces the raw schedule exactly.

The checksum-validated US game-data archive (game-data base 0x80082B20)
contains big-endian `3E99999A 3CF5C28F 3C23D70A 3CF5C28F 3C23D70A` at
0x8009FEE4, exactly the literals `0.3f`, `0.03f`, `0.01f`, `0.03f`, `0.01f`.

The generated `build/us/src/game/game_E8C10.o` has a 32-byte `.rodata` section:
the same 20 payload bytes followed by 12 zero alignment bytes, with no data
relocations. The neighbouring ROM words (0x8009FEE0 `BFCCCCCD`, 0x8009FEF8
`3F8CCCCD`) belong to other functions still referenced through externs or
assembly and stay outside this mapping's owned payload.

The INFO mapping in `config/game/us-rodata.ld` places the section at
`0x8009FEE4` with `SUBALIGN(4)`, a 0x20 size assertion and a 0x14 payload-size
symbol, so the existing verifier compares every payload byte with the ROM and
checks that the alignment bytes are zero. `config/data/us.json` records the
`.rodata` owner. The function reached full registered CURRENT (0) with focused
layout, progress and whitespace checks; the clean verify-batch result is
recorded with the commit that adds this mapping. No reference assembly,
compiler flag or verifier changes are involved.

## Spray constants (func_150BC488)

`func_150BC488`, the member before `func_150BCBBC` in text order, loads ten
literals in first-use order: `0.4f`, `0.05f`, `0.04f`, `0.02f`, `0.04f`,
`0.02f`, `0.2f`, `1.6f`, `0.6f` and `-1.6f` (repeated values are separate
words, one per use). As externs IDO schedules their loads differently; as
literals the function reaches CURRENT (0). The checksum-validated archive
holds big-endian `3ECCCCCD 3D4CCCCD 3D23D70A 3CA3D70A 3D23D70A 3CA3D70A
3E4CCCCD 3FCCCCCD 3F19999A BFCCCCCD` at 0x8009FEBC..0x8009FEE3, immediately
before the 0x8009FEE4 words above. The mapping now starts at 0x8009FEBC: the
object `.rodata` is 0x40 bytes, 0x3C of payload and 4 zero alignment bytes.

## func_150BBB5C's literals (mapping moved to `0x8009FEA8`)

`func_150BBB5C` reads `0x8009FEA8..0x8009FEB8` through raw HI16/LO16 pairs; no other reference function or `src/`
file names them. The ROM holds `3ECCCCCD 3CF5C28F 3E4CCCCD 3F19999A BFCCCCCD` there: `0.4f`, `0.03f`, `0.2f`, `0.6f` and
`-1.6f`. 0.03f is loaded once before the first loop and kept in a callee-saved FP register across the loop's calls, so
these are C literals; IDO emits a unit's literals in function order, so they precede the existing pool.

With func_150BBB5C matched, `game_E8C10.o` has 0x50 bytes of `.rodata` (the five new words, then the existing 0x3C
payload), no alignment bytes and no data relocations; every word equals the ROM at `0x8009FEA8..0x8009FEF7`. The INFO
mapping now starts at `0x8009FEA8` with a 0x50 extent assertion and a 0x50 payload, and the owner record in
`config/data/us.json` moves to `0x8009FEA8`.

## The whole unit's pool (mapping moved to `0x8009FE90`)

With func_150BD070 matched (continue unit 2026-12-03, D9AE), every word from `0x8009FE90` to `0x8009FF3B` belongs to
`game_E8C10.o`: `func_150BD070`'s two-byte id template `const u8 ids[2] = {0x4C, 0x4D}` (ROM `4C4D0000`; a
function-local `const` aggregate goes to the head of the object's `.rodata`, Q1823/Q0834), `func_150BB760`'s literals
`0.05f 0.01f 0.05f 0.01f 0.2f` (`3D4CCCCD 3C23D70A 3D4CCCCD 3C23D70A 3E4CCCCD` at `0x8009FE94..0x8009FEA4`), the
existing `0x8009FEA8..0x8009FEF7` pool, `func_150BCFB8`'s `1.1f` (`3F8CCCCD` at `0x8009FEF8`) and `func_150BD070`'s 16
literals `0x8009FEFC..0x8009FF38` (`C1B5DD30 4235DD30 3E7CED92 3E4FDF3C 41AE6667 41F1999A 3F908313 BFF45A1D 3F819AD0
3F6AC17F 42366667 449DC000 443CC000 41966667 3F0F1AA0 BF46E979`; five are hoisted into callee-saved FP registers before
its loops, the rest are interleaved in first-load order, so all are literals). The earlier functions keep identical
text with these words written as literals instead of externs.

`game_E8C10.o` now has 0xB0 bytes of `.rodata`: a 0xAC payload and one zero alignment word, which equals the ROM word at
`0x8009FF3C`; `0x8009FF40` (`C3870000`) is another unit's. The INFO mapping starts at `0x8009FE90` with a 0xB0 extent
assertion and a 0xAC payload, and the owner record in `config/data/us.json` moves to `0x8009FE90`.

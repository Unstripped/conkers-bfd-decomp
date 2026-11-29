# US game_AC030 search-radius constant

`func_1507FFD8` scans three target groups for the nearest visible target and
starts each comparison with an initial squared-distance limit loaded from
`D_8009BD04`, a per-function rodata literal reached through a HI16/LO16 pair.

The checksum-validated US game-data archive contains big-endian `49742400`
(1000000.0) at `0x8009BD04`. ROM SHA1 is
`4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base `0x80082B20`.
With the extern symbol the function scores CURRENT 340; the `1000000.0f`
literal reproduces the raw function (CURRENT 0).

Before `func_1507F640` was matched, the generated `game_AC030.o` had rodata
`49742400000000000000000000000000`: the constant followed by twelve zero
alignment bytes, with no data relocations. The ROM words at `0x8009BD08` and
`0x8009BD0C` are also zero.

The unit also references `D_8009BBF0` (used by matched C) as an external that
this mapping does not own; it precedes `0x8009BBFC`, so there is no overlap.

## func_1507F640 table and literals (continue unit 2026-11-29)

`func_1507F640` is matched in C. Its 64-entry `switch` on byte 0x78 of the
nested state at `currentActor+0x31C` (minus 2) emits `jtbl_8009BBFC` (0x100
bytes), followed by its two literals `0.01f` (`3C23D70A`, `D_8009BCFC`) and
`0.1f` (`3DCCCCCD`, `D_8009BD00`); `func_1507FFD8`'s `1000000.0f` follows at
`0x8009BD04`. They must be literals: they sit between the table and that
constant, and an object's `.rodata` is one contiguous block. The object's
`.rodata` is now 0x110 bytes (payload 0x10C plus four zero alignment bytes)
and the mapping moved from `0x8009BD04` to `0x8009BBFC`, covering ROM
`0x8009BBFC..0x8009BD0B`; the ROM zeros at `0x8009BD0C..0x8009BD13` that the
old 0x10-byte extent covered are no longer owned by this unit.

The INFO mapping retains linked bytes for verification without appending to
the code-only payload. A size assertion detects unexpected constant-pool
growth. No reference assembly, compiler flag or verifier changes are involved.
Focused matching, source-unit integration and clean batch verification remain
separate required checks.

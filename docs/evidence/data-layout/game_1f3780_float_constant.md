# US game_1F3780 func_151C6A28 constant

[Data and section layout](README.md)

`func_151C6A28` (game_1F3780) loads one word through a HI16/LO16 pair at `0x800AAC04`; no other reference function
reads it. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3F8CCCCD` (`1.1f`). As an `extern f32` used
three times it is an expression candidate that takes `$f0` ahead of the deltas; as a C literal it is a constant
candidate coloured after them and takes `$f14` as in the target, and the function is text-identical (continue unit
2026-12-02, D8O/D8Y).

The generated `game_1F3780.o` has a 0x10-byte `.rodata`: the literal and 12 zero alignment bytes. The following words
(`0x800AAC08..0x800AAC13`) are this unit's own constants, still read through extern symbols by the unmatched
`func_151C62D0`. `config/game/us-rodata.ld` maps the object as `.game_rodata_1f3780 0x800AAC04 (INFO)` with a 0x10
extent assertion and a 4-byte payload, so verification covers only the literal; `config/data/us.json` records the
owner.

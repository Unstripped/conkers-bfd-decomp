# US game_157840 func_1512B1B8 constant

[Data and section layout](README.md)

`func_1512B1B8` (game_157840) loads one word through a HI16/LO16 pair at `0x800A3678`; no other reference function
reads it. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3D4CCCCD` (`0.05f`). As an `extern f32`
assigned in the first statement it takes candidate 0 and wins a priority tie for `$f0`; as a C literal it is numbered
late and takes `$f12` as in the target, and the function is text-identical (continue unit 2026-12-02, D8S/D8W).

The generated `game_157840.o` has a 0x10-byte `.rodata`: the literal and 12 zero alignment bytes. The next words
(`0x800A367C..0x800A3687`, `3BA3D70A 3DCCCCCD 43898000`) are this unit's own constants, still read by the matched
`func_1512B730` through extern symbols. `config/game/us-rodata.ld` maps the object as `.game_rodata_157840 0x800A3678
(INFO)` with a 0x10 extent assertion and a 4-byte payload, so verification covers only the literal;
`config/data/us.json` records the owner.

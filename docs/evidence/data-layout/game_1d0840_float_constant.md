# US game_1D0840 func_151A37C0 constant

[Data and section layout](README.md)

`func_151A37C0` (game_1D0840) loads one word through a HI16/LO16 pair at `0x800A8D58`; no other reference function
reads it. The checksum-validated US ROM (game-data base `0x80082B20`) holds `38D1B717` (`0.0001f`). As an `extern f32`
load candidate it is coloured before `dy`/`dz` and takes `$f2`; as a C literal it is coloured after them and takes
`$f14` as in the target, and the function is text-identical (continue unit 2026-12-02, D8V).

The generated `game_1D0840.o` has a 0x10-byte `.rodata`: the literal and 12 zero alignment bytes. The surrounding
words (`0x800A8D50`, `0x800A8D54`, `0x800A8D5C..0x800A8D67`) are this unit's own constants, still read through extern
symbols by the unmatched `func_151A3390`. `config/game/us-rodata.ld` maps the object as
`.game_rodata_1d0840 0x800A8D58 (INFO)` with a 0x10 extent assertion and a 4-byte payload, so verification covers
only the literal; `config/data/us.json` records the owner. When `func_151A3390` matches with its literals the object
pool grows and the mapping moves to `0x800A8D50`.

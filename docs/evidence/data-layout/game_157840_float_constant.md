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

## func_1512A390's pool (split unit)

`func_1512A390` reads `0x800A3650..0x800A3670` through HI16/LO16 pairs; the ROM holds `C61C4000` x5, `461C4000`,
`C61C4000` x2 and `3F59999A` there (`-10000.0f`, `10000.0f`, `0.85f`). The code reloads `-10000.0f` from a fresh label
after each call (one pool word per use, Q1807), so these are C literals; `0x800A3654` is unreferenced in both the ROM
and the compiled pool (an unreferenced word inside a literal run is not evidence of externs). With func_1512A390 matched
(continue unit 2026-12-03, D9AI) the object's `.rodata` is 0x30 bytes: the 0x24-byte pool, func_1512B1B8's `0.05f` at
offset 0x24 and 8 zero alignment bytes. `0x800A3674` (`3F99999A`, 1.2f) is read through an extern by the unmatched
`func_1512AD54`, so `scripts/split_game_rodata.py` splits the object into `.rodata.157840_0` (0x24 at `0x800A3650`) and
`.rodata.157840_24` (0x4 at `0x800A3678`), each with an exact extent assertion; `config/data/us.json` records both.

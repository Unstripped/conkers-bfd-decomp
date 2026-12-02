# US game_124260 sprite scale constant

[Data and section layout](README.md)

`func_150F6DE4` (game_124260) fills a sprite descriptor. It loads one constant through a raw HI16/LO16 pair
addressing `D_800A1BB0` (`asm/nonmatchings/game_124260/func_150F6DE4.s`) and stores it to two fields; no other
reference function names that label. The checksum-validated US ROM (game-data base `0x80082B20`) holds `44BCE000`
there, the single-precision value of the literal `1511.0f`. As a C literal the function is text-identical to the
target; with `extern f32 D_800A1BB0` the value read once for two stores stays a coloured load candidate that
reserves spill words (frame +8; continue unit 2026-12-01, D7H; Q1979).

The generated `game_124260.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_124260 0x800A1BB0 (INFO)` with an exact size
assertion and `__game_rodata_124260_payload_size = 0x4`: only the payload word is compared; the alignment bytes fall
over `0x800A1BB4` onward (`3A83126F 459C4000`, other objects' constants) and do not describe ROM contents.
`config/data/us.json` records the owner.

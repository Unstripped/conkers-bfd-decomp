# US game_EF410 func_150C2C00 constants

[Data and section layout](README.md)

`func_150C2C00` (game_EF410) loads twenty consecutive words at `0x800A02C0..0x800A030F` through HI16/LO16
pairs; no other reference function touches them. Two of them (`D_800A02C0` and the next) are hoisted out of
its loop into callee-saved FP registers, the sign of C literals (Q1648/Q1656), and with all twenty written as
literals the function is text-identical (continue unit 2026-12-02, D8L/D8O). The checksum-validated US ROM
(game-data base `0x80082B20`) holds, in first-use order:

`3089705F 4C0B0985 4A189680 3D3851EC 3F333333 3ECCCCCD 3F750B52 40BBB5CD 3A83126F 449FC000
4573C000 44F8E000 44F82000 41B4CCCD 415C9375 44BAA000 453B8000 4267E042 422ADB23 42ED86A8`

The generated `game_EF410.o` has an 0x50-byte `.rodata` holding exactly these twenty words (no alignment bytes, no
data relocations), each equal to its ROM word. `config/game/us-rodata.ld` maps it as
`.game_rodata_ef410 0x800A02C0 (INFO)` with an exact 0x50 extent assertion and payload; `config/data/us.json`
records the owner.

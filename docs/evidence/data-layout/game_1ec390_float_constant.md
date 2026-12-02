# US game_1EC390 fade scale constant

[Data and section layout](README.md)

`func_151BEEE0` (game_1EC390) creates a fading effect node. It loads one constant through a raw HI16/LO16 pair
addressing `D_800AA8E4` (`asm/nonmatchings/game_1EC390/func_151BEEE0.s`); no other reference function names that
label. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3F6C49BB` there, the single-precision value
of the literal `0.92300004f` (`0.923f` rounds to `3F6C49BA`, one ulp lower). The word at `0x800AA8E0` holds the same
value for another object and stays external.

As a C literal the function is text-identical to the target: uopt loads a coloured float literal with the node's
other constants (`1.0`, `0.0`), ahead of the block-scope `.bgnb` that keeps the stores in source order, while an
extern f32 is loaded at its first use (continue unit 2026-12-01, D7E).

The generated `game_1EC390.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_1ec390 0x800AA8E4 (INFO)` with an exact size
assertion and `__game_rodata_1ec390_payload_size = 0x4`: only the payload word is compared; the alignment bytes fall
over `0x800AA8E8` onward (other objects' constants) and do not describe ROM contents. `config/data/us.json` records
the owner.

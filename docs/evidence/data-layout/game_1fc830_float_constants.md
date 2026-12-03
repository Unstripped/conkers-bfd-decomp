# US game_1FC830 func_151D09A8 constants

[Data and section layout](README.md)

`func_151D09A8` (game_1FC830, text base `0x151CF380`, `[0x1CF380, c, game/game_1FC830]`) loads fifteen words through
HI16/LO16 pairs at `0x800AB06C..0x800AB0A7` (object `.text` LO16 sites 0x16F8 .. 0x1A90); no other reference function
reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `443B8000 3D23D70A 3CF5C28F BFBBC6A9
3F418938 43C98000 43E38000 3FA0624E 3F52B021 3D0F5C29 3D03126E 461C4000 C0150E56 3FAB851F 3D4CCCCC` there (`750.0f`,
`0.04f`, `0.03f`, `-1.4670001f`, `0.75600004f`, `403.0f`, `455.0f`, `1.253f`, `0.823f`, `0.035f`, `0.031999998f`,
`10000.0f`, `-2.329f`, `1.34f`, `0.049999997f`). Written as C literals (spelled from the ROM words where they are one
ulp off a round value) the function is text-identical (continue unit 2026-12-02, D8AP); it is the only member of the
unit that emits rodata.

The generated object's `.rodata` is 0x40 bytes: the fifteen words, each equal to its ROM word, and 4 zero alignment
bytes. The ROM word after the payload, `0x800AB0A8` (`41AECCCD`, `21.85f`), is read by game_1FEA80's `func_151D15D0`
through `extern f32 D_800AB0A8`, so a whole-object mapping would overlap it. `scripts/split_game_rodata.py` therefore
splits the object into `.rodata.1fc830_0` (0x3C bytes at object offset 0, every literal site rebound to
`__game_rodata_1fc830_0_base`), mapped at `0x800AB06C` with an exact extent assertion in `config/game/us-rodata.ld`;
`config/data/us.json` records its owner.

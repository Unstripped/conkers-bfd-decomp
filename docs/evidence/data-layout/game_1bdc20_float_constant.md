# US game_1BDC20 func_15190898 constant

[Data and section layout](README.md)

`func_15190898` (game_1BDC20) loads one word through a HI16/LO16 pair at `0x800A8014`, twice, at the start of its
if-body block (the sign of a coloured C literal; as `extern f32` six schedule lines differ, continue unit 2026-12-03,
D9AJ). The checksum-validated US ROM (game-data base `0x80082B20`) holds `3E4CCCCD` (`0.2f`) there. The surrounding
words are this unit's other functions' constants, still read through extern symbols: `0x800A8010` (`00000020`,
func_15191B8C), `0x800A8018` (`3FC90FDB`, func_1519108C), `0x800A801C`/`0x800A8020` (`3E19999A`/`3D4CCCCD`,
func_15191520), then zero padding to `0x800A802F`.

The generated object `.rodata` is 0x10 bytes: the literal and 12 zero alignment bytes, which would overlap the non-zero
words from `0x800A8018`. `scripts/split_game_rodata.py` therefore splits it into `.rodata.1bdc20_0` (0x4 bytes at object
offset 0), mapped at `0x800A8014` with an exact extent assertion (`config/game/us-rodata.ld`); `config/data/us.json`
records its owner.

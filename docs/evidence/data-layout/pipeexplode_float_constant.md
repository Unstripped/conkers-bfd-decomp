# US pipeexplode func_150B2740 constant

[Data and section layout](README.md)

`func_150B2740` (effects/pipeexplode.c) loads one word through a HI16/LO16 pair at `0x8009FB5C` before its loop and
keeps it in a callee-saved FP register across the loop's calls, the sign of a C literal (Q1648/Q1656); declared
`extern f32` the function does not match. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3C1D89D9`
(`0.009615385f`, 1/104) there; the neighbouring words `0x8009FB40..0x8009FB58` and `0x8009FB60..0x8009FB88` are read by
the same function as `extern f32` declarations and stay unowned by this object (continue unit 2026-12-03, D9Z).

The generated object `.rodata` is 0x10 bytes: the literal and 12 zero alignment bytes, which would overlap the non-zero
words from `0x8009FB60`. `scripts/split_game_rodata.py` therefore splits it into `.rodata.pipeexplode_0` (0x4 bytes at
object offset 0), mapped at `0x8009FB5C` with an exact extent assertion (`config/game/us-rodata.ld`);
`config/data/us.json` records its owner.

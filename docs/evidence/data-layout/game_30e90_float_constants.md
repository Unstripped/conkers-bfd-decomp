# US game_30E90 func_150045C4 constants

[Data and section layout](README.md)

`func_150045C4` (game_30E90) loads two words through HI16/LO16 pairs at `0x800959D0` and `0x800959D4`; no other
reference function reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `C61C4000`
(`-10000.0f`) and `469C4000` (`20000.0f`), followed by eight zero bytes; `game_32740`'s constants start at
`0x800959E0`. As `extern f32` symbols their addresses are hoisted into callee-saved registers across the loop,
which the target does not do; as C literals the function is text-identical (continue unit 2026-12-02, D8R).

The generated `game_30E90.o` has a 0x10-byte `.rodata`: the two words, equal to their ROM words, and 8 zero alignment
bytes, equal to the ROM's zero bytes at `0x800959D8..0x800959DF`. `config/game/us-rodata.ld` maps it as
`.game_rodata_30e90 0x800959D0 (INFO)` with a 0x10 extent assertion and an 8-byte payload; `config/data/us.json`
records the owner.

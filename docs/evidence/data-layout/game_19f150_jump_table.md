# US game_19F150 func_151720C4 switch table

[Data and section layout](README.md)

`func_151720C4` (game_19F150, text base `0x15171CA0`, `[0x171CA0, c, game/game_19F150]`) dispatches a `switch` over
81 command values through `jtbl_800A7000_game` (HI16 at object `.text` 0x6F8, LO16 at 0x700). With the function in C
(continue unit 2026-12-02, D8AD) the generated object's `.rodata` holds 81 `R_MIPS_32` words against `.text`
(0x144 bytes) and 12 zero alignment bytes. Resolved at the text base, every word equals the checksum-validated ROM
word at `0x800A7000..0x800A7143` (game-data base `0x80082B20`; e.g. `151723AC 15172490 15172474` at the end). The
words after the table (`0x800A7144`: `3A83126F 4CBEBC20 4CBEBC20 ...`) are constants other functions still read
through extern symbols, so a whole-object mapping would overlap them.

`scripts/split_game_rodata.py` therefore splits the object into `.rodata.19f150_0` (0x144 bytes at object offset 0,
the table's one reviewed dispatch site), mapped at `0x800A7000` with an exact extent assertion in
`config/game/us-rodata.ld`; `config/data/us.json` records its owner.

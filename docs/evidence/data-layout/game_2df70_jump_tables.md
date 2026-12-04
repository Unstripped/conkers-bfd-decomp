# US game_2DF70 func_15000AD0 switch tables

[Data and section layout](README.md)

`func_15000AD0` (game_2DF70) dispatches three `switch` statements over the level id (cases 36-48 through a table,
case 0 tested ahead of the range check) and loads their targets from `jtbl_80091A50_game`, `jtbl_80091A84_game` and
`jtbl_80091AB8_game`, 13 words each. With the function matched, `game_2DF70.o` has 0xA0 bytes of `.rodata`: the three
tables back to back (0x9C bytes, `R_MIPS_32` against `.text`) and 4 zero alignment bytes. Every table word plus the
unit's text base equals the checksum-validated ROM word at `0x80091A50..0x80091AEB` (`15000D4C 15000D70 ... 15001090`),
and `0x80091AEC` is zero; the next word, `0x80091AF0` (`00003A98`), belongs to the following object. No other reference
function or `src/` file reads `0x80091A50..0x80091AEF`. `config/game/us-rodata.ld` maps the object as an INFO section at
`0x80091A50` with a 0xA0 extent assertion and a 0x9C payload, directly after game_2D540's table (`0x80091A30..0x80091A4F`);
`config/data/us.json` records the owner.

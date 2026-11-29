# US game_3C740 path-segment constants

`func_1500F40C` builds a run of path segments from 51 single-precision
constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_3C740/func_1500F40C.s` address the labels
`D_80096250..D_80096318`, and no other function references them. Two of them
prove C literals: `-1692.0f` (`D_80096250`) and `40.743664f` (`D_80096284`,
128/pi) stay in `fs0` across calls. Values the ROM repeats (for example
`0.24000002f`, `0.497f`, `0.31500003f`) are separate loads of separate words,
so they are separate literals with distinct spellings (identical literal text
merges into one pool word).

The matching `game_3C740.o` has 0xD0 bytes of `.rodata`: the 51 words (0xCC
bytes) and one zero alignment word, with no data relocations. The
checksum-validated US ROM (game-data base `0x80082B20`) holds the same 0xCC
bytes at `0x80096250..0x8009631B`.

`config/game/us-rodata.ld` maps `game_3C740.o(.rodata)` as the INFO section
`.game_rodata_3c740` at `0x80096250` with a 0xD0 extent assertion and a 0xCC
payload; `config/data/us.json` records the owner.

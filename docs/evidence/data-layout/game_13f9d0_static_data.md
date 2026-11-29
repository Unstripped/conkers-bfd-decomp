# US game_13F9D0 function-local static

`func_15112520` keeps a turn-state halfword across calls: it reads it with
`lh`, writes `-1` or decrements it with `sh`, always through its own HI16/LO16
pair at `0x80089234`, and no other function references that address. The
matching C is a function-local `static s16 D_80089234 = 0;` (the per-access
`lui`/`lh` form; a global or a file-scope copy colours differently).

With the `= 0` initializer IDO 5.3 emits the halfword in the object's `.data`
(0x10 bytes: the halfword and 14 zero alignment bytes); without it the static
goes to `.bss`. The checksum-validated US ROM (game-data base `0x80082B20`)
holds `00000000` at `0x80089234..0x80089237`, so the 4-byte payload (halfword
plus the zero halfword after it) matches.

`config/game/us-rodata.ld` maps `game_13F9D0.o(.data)` as the INFO section
`.game_rodata_13f9d0_data` at `0x80089234` with a 0x10 extent assertion and a
4-byte payload; `config/data/us.json` records the owner.

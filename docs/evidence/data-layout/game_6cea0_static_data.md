# US game_6CEA0 function-local static

[Data and section layout](README.md)

`func_1503F9F0` (game_6CEA0) throttles a controller-axis sample: it pre-decrements a halfword counter, returns zeros
while it is non-zero, and resets it to 5 otherwise. Every access goes through its own HI16/LO16 pair at
`0x80084484` (`lh`/`sh`), the reset constant stays in a register, and no other reference function names that
address. The matching C is a function-local `static s16 D_80084484 = 5;` (`if (--D_80084484 != 0) {...; return;}
D_80084484 = 5;`): an extern global keeps the address in `a3` across the three accesses under every spelling
(continue unit 2026-11-30b, D6R; Q2075 and Q0761).

With the `= 5` initializer IDO 5.3 emits the halfword in the object's `.data` (0x10 bytes: `0005` and 14 zero
alignment bytes). The checksum-validated US ROM (game-data base `0x80082B20`) holds `00050000` at
`0x80084484..0x80084487`, so the 4-byte payload (the halfword plus the zero halfword after it) matches.

`config/game/us-rodata.ld` maps `game_6CEA0.o(.data)` as the INFO section `.game_rodata_6cea0_data` at
`0x80084484` with a 0x10 extent assertion and a 4-byte payload; `config/data/us.json` records the owner.

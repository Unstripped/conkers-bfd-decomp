# US game_E6A10 func_150B963C literal

[Data and section layout](README.md)

`func_150B963C` reads `0x8009FE00` through a raw HI16/LO16 pair and keeps the value in an FP register across three
lerp stores through a pointer (an `extern f32` is reloaded after every store), so it is a C literal; no other reference
function or `src/` file names the word. The checksum-validated ROM holds `3E4CCCCD` (`0.2f`) there and zero at
`0x8009FE04..0x8009FE0F`; the next word, `0x8009FE10` (`4428C000`), belongs to another object.

With func_150B963C matched, `game_E6A10.o` has 0x10 bytes of `.rodata`: the one literal and 12 zero alignment bytes,
no data relocations. `config/game/us-rodata.ld` maps the object as an INFO section at `0x8009FE00` with a 0x10 extent
assertion and a 0x4 payload, below game_E7970's mapping at `0x8009FE30`; `config/data/us.json` records the owner.

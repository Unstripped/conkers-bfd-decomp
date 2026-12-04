# US game_1EF500 func_151C3B0C local initializers

[Data and section layout](README.md)

`func_151C3B0C` (game_1EF500) reads five function-local initialised tables through HI16/LO16 pairs; IDO places local
initialised aggregates in the translation unit's `.data` (Q1241/Q1485/Q1823), in declaration order. The
checksum-validated US ROM (game-data base `0x80082B20`) holds them at `0x800AA9D0..0x800AAA2F`, word for word equal to
the generated object's `.data` (continue unit 2026-12-03, D9AI):

| Object offset | Address | Contents |
|---|---|---|
| 0x00 | `0x800AA9D0` | `s32[6]` 0x6F 0x6F 0x70 0x70 0x4F 0x76 |
| 0x18 | `0x800AA9E8` | `s32[6]` 0x6D 0x6D 0x6E 0x6E 0x6D 0x6D |
| 0x30 | `0x800AAA00` | `u8[6][3]` B7 77 34, B7 77 34, AA 52 1E, AA 52 1E, 98 92 79, FF C0 00, 2 pad bytes |
| 0x44 | `0x800AAA14` | `u8[6][3]` 5C 30 00, 5C 30 00, 0, 0, 0, 8D 8D 00, 2 pad bytes |
| 0x58 | `0x800AAA28` | `u8[2][3]` FF FF FF, FF A7 A7, 2 pad bytes |

`game_1EF500.o` has 0x60 bytes of `.data` and no data relocations; `config/game/us-rodata.ld` maps it as an INFO section
at `0x800AA9D0` with a 0x60 extent assertion and payload, ending where the next word (`0x800AAA30`, `3DCCCCCD`) begins;
`config/data/us.json` records the owner.

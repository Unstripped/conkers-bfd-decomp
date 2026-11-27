# US game_1DEF60 emitter constants

`func_151B1B34` reads seven single-precision constants through raw HI16/LO16 pairs in
`asm/nonmatchings/game_1DEF60/func_151B1B34.s`, in first-use order `0x800AA300` .. `0x800AA318`
(code offsets `0x151B1B8C`/`0x151B1B90` through `0x151B1E68`/`0x151B1E6C`). No other reference function touches
them. `0x800AA310` stays in `$f30` across the function's calls, which only a C literal produces (an `extern f32` is
reloaded after each call), and the seven words are contiguous and in the order of their first use, the layout of one
literal pool.

| Address | Word | Value |
| --- | --- | --- |
| `0x800AA300` | `442E4000` | `697.0f` |
| `0x800AA304` | `3A83126F` | `0.001f` |
| `0x800AA308` | `3F8374BD` | `1.027f` |
| `0x800AA30C` | `3F6C8B44` | `0.924f` |
| `0x800AA310` | `44BB2000` | `1497.0f` |
| `0x800AA314` | `4478C000` | `995.0f` |
| `0x800AA318` | `3C23D70A` | `0.01f` |

All words were read from the checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) with
`rom_game_data` from `scripts/verify_game_rodata.py` (game-data base `0x80082B20`); the word after the pool,
`0x800AA31C`, is zero.

The generated `game_1DEF60.o` has 0x20 bytes of `.rodata`: the seven constants and four zero alignment bytes. It is
mapped in `config/game/us-rodata.ld` as an INFO section at `0x800AA300` with a 0x20 extent assertion and a 0x1C
payload; `config/data/us.json` records the owner. The preceding `game_1DD500` section keeps its 0x10 extent: its
informational alignment bytes (`0x800AA300..0x800AA30B`) overlap this pool and are checked as zero in that object
only. No reference assembly, compiler flag or verifier change is involved.

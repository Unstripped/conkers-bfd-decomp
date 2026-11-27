# US game_1028F0 func_150D54C8 constants

`func_150D54C8` loads ten single-precision constants through raw HI16/LO16 pairs in
`asm/nonmatchings/game_1028F0/func_150D54C8.s`, in first-use order `0x800A0A3C` .. `0x800A0A60` (first pair
`0x150D5568`/`0x150D556C`). No other reference function touches them. `0x800A0A44` stays in a callee-saved FP register
across the spawn loop's calls, which only a C literal produces, and the ten words are contiguous in first-use order, the
layout of one literal pool.

| Address | Word | Value |
| --- | --- | --- |
| `0x800A0A3C` | `40400001` | `3.0000002f` |
| `0x800A0A40` | `3C8EFA35` | `0.017453292f` (pi/180) |
| `0x800A0A44` | `403A0C4A` | `2.907f` |
| `0x800A0A48` | `40C00001` | `6.0000005f` |
| `0x800A0A4C` | `40C00001` | `6.0000005f` (second literal) |
| `0x800A0A50` | `3F10624E` | `0.564f` |
| `0x800A0A54` | `4049FBE8` | `3.1560001f` |
| `0x800A0A58` | `3F10624E` | `0.564f` (second literal) |
| `0x800A0A5C` | `3E20C49C` | `0.157f` |
| `0x800A0A60` | `C0071AA0` | `-2.111f` |

All words were read from the checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) with
`rom_game_data` from `scripts/verify_game_rodata.py` (game-data base `0x80082B20`). Two values occur twice: IDO merges
identical literal text into one pool word, so the C spells the second occurrence of each differently (`6.00000048f`,
`0.56400001f`, same f32 bits) to keep the ten-word layout.

The generated `game_1028F0.o` has 0x30 bytes of `.rodata`: the ten constants and eight zero alignment bytes, with no
data relocations; no other member of the unit emits rodata. `config/game/us-rodata.ld` maps it as an INFO section at
`0x800A0A3C` with a 0x30 extent assertion and a 0x28 payload; `config/data/us.json` records the owner. No reference
assembly, compiler flag or verifier change is involved.

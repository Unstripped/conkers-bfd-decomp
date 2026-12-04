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

## func_150D5A6C's template and literals (mapping moved to `0x800A0A30`)

`func_150D5A6C` copies a block-local `const s32 kinds[3] = {0x6C, 0x6D, 0x6E}` whose template IDO emits at the head of
the object's `.rodata` (Q1823/Q0834), ahead of func_150D54C8's literals: ROM `0000006C 0000006D 0000006E` at
`0x800A0A30`. Its own 19-word literal pool follows func_150D54C8's ten words, in first-use order, at
`0x800A0A64..0x800A0AAC`: `43C68000 3C5844D0 3CF41F21 443DC000 4219C6A8 C199C6A8 4219C6A8 C199C6A8 3F25E354 BFB2D0E6
3CA3D70A 3BAA64C3 4434C000 4221CCCD C1A1CCCD 4221CCCD C1A1CCCD 3F20418A BF8B645B` (repeated values are separate pool
words, written as distinct spellings of the same value). As `extern f32` the loop's hoisted address register goes to an
extern instead of `&cosv`, so these are literals (continue unit 2026-12-03, D9AS). With func_150D5A6C matched
`game_1028F0.o` has exactly 0x80 bytes of `.rodata`, equal to the ROM at `0x800A0A30..0x800A0AAF` with no alignment
tail; the INFO mapping starts at `0x800A0A30` with a 0x80 extent assertion and payload, and the owner record in
`config/data/us.json` moves to `0x800A0A30`.

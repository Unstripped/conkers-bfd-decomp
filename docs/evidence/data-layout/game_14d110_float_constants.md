# US game_14D110 func_1511FC60 constants

`func_1511FC60` loads three single-precision constants through raw HI16/LO16 pairs in
`asm/nonmatchings/game_14D110/func_1511FC60.s`, in first-use order `0x800A3380`, `0x800A3384`, `0x800A3388`; no other
reference function touches them, and they are contiguous in first-use order, the layout of one literal pool.

| Address | Word | Value |
| --- | --- | --- |
| `0x800A3380` | `3C8EFA35` | `0.017453292f` (pi/180) |
| `0x800A3384` | `3F99999A` | `1.2f` |
| `0x800A3388` | `3F2AAA9F` | `0.66666597f` |

The words were read from the checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) with
`rom_game_data` from `scripts/verify_game_rodata.py` (game-data base `0x80082B20`).

The generated `game_14D110.o` has 0x10 bytes of `.rodata`: the three constants and four zero alignment bytes, with no
data relocations; the other member, `func_15120158`, is still `GLOBAL_ASM` and emits none. `config/game/us-rodata.ld`
maps it as an INFO section at `0x800A3380` with a 0x10 extent assertion and a 0xC payload (the informational alignment
word overlaps `0x800A338C`, which belongs to the next unit, and is checked as zero in this object only);
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change is involved.

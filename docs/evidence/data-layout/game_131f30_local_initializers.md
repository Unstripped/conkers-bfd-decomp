# US game_131F30 func_15104A80 local initializers

[Data and section layout](README.md)

`func_15104A80` (game_131F30) fills three 9-byte selection tables on its stack and passes them to its
callback packet. The raw function builds each table with `lui/addiu %hi/%lo(D_800A2380)` (and
`D_800A238C`, `D_800A2398`) followed by `lw`/`lw`/`lbu` copies into the frame: an odd-sized aggregate
copied with word loads, which IDO 5.3 emits only for a local aggregate initializer copied from the
object's own `.data` (an extern 9-byte struct copy cannot use `lw`). The matching C declares the three
locals with their initializers (`u8 x[9] = {...}`); continue unit 2026-12-02 (D8D).

IDO 5.3 places the three templates in the object's `.data`, each padded to 4 bytes (0xC apart), and pads
the section to 0x30. The checksum-validated US ROM (game-data base `0x80082B20`) holds, at `0x800A2380`:

```
00010203 04050f10 11000000   D_800A2380 = {00,01,02,03,04,05,0F,10,11}
06070818 191a1213 14000000   D_800A238C = {06,07,08,18,19,1A,12,13,14}
090a0b0c 0d0e1516 17000000   D_800A2398 = {09,0A,0B,0C,0D,0E,15,16,17}
```

so the 0x24-byte payload (three arrays and their pad bytes) matches the object's `.data`. The next
words, `D_800A23A4` (0x00000085, referenced by `addiu` in the unmatched `func_1510558C`, probably its
own initializer) and `D_800A23A8`/`D_800A23AC`, lie outside the payload; the object's zero section pad
at `+0x24..+0x30` does not describe ROM contents. The object's `.rodata` stays mapped at `0x800A23B4`
([game_131F30 spark float constants](game_131f30_float_constants.md)).

`config/game/us-rodata.ld` maps `game_131F30.o(.data)` as the INFO section `.game_rodata_131f30_data` at
`0x800A2380` with a 0x30 extent assertion and a 0x24 payload; `config/data/us.json` records the owner.
When `func_1510558C` matches with its initializer, the payload grows to cover it.

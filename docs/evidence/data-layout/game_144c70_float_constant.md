# US game_144C70 group-angle scale constant

[Data and section layout](README.md)

`func_151196D4` (game_144C70) averages each vertex group's position, converts the averaged direction to a byte angle
and writes it back per vertex. It multiplies the `func_150484A0` angle result by one constant that IDO hoists out of
the group loop and keeps in a callee-saved FP register across the calls; its raw HI16/LO16 pair (`0x1FEC`/`0x1FF0`
in the object) addresses `D_800A315C`. No other reference function reads it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `4222F983` there, the single-precision
value of `40.743664f` (128/pi: radians to the 256-step byte angle). With the C literal the function is text-identical
to the target (continue unit 2026-11-30, D5J2).

The generated `game_144C70.o` has rodata `4222f983` followed by 12 zero alignment bytes (0x10 in all), with no data
relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_144c70 0x800A315C (INFO)` with an exact size
assertion and `__game_rodata_144c70_payload_size = 0x4`: only the payload word is compared; the alignment bytes fall
over `0x800A3160` onward, which other objects' constants occupy, and do not describe ROM contents.

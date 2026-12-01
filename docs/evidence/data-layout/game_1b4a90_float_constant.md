# US game_1B4A90 degrees-to-radians constant

[Data and section layout](README.md)

`func_15187D6C` (game_1B4A90) builds a rotation matrix from three angles in degrees: it scales each by one constant,
takes `func_15047D60`/`func_15047C00` (sin/cos) of the products and writes the 3x3 block after `func_151EFE00(m)`.
The constant's raw HI16/LO16 pair (`lui at` at 0x15187D78, `lwc1 $f0` at 0x15187D88) addresses `D_8008D578`, and
the load is scheduled inside the prologue among the parameter `mtc1`s, which IDO does for a C literal coloured at the
entry node (an `extern f32` loads at the first statement). No other reference function reads it. The
checksum-validated US ROM (game-data base `0x80082B20`) holds `3C8EFA35` there, the single-precision value of
`0.017453292f` (pi/180). With the C literal the function is text-identical to the target (continue unit 2026-11-30b,
D6B).

The generated `game_1B4A90.o` has rodata `3c8efa35` followed by 12 zero alignment bytes (0x10 in all), with no data
relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_1b4a90 0x8008D578 (INFO)` with an exact size
assertion and `__game_rodata_1b4a90_payload_size = 0x4`: only the payload word is compared; the alignment bytes fall
over `0x8008D57C` onward (function-pointer words of another object) and do not describe ROM contents.

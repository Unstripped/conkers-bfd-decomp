# US game_1C0B10 spawn offset constants

[Data and section layout](README.md)

`func_15193660` (game_1C0B10) fills a `func_15152520` spawn configuration. It loads two constants through raw
HI16/LO16 pairs addressing `D_800A81C0` (`lui at`/`lwc1 $f2` at 0x1519369C/0x151936A0) and `D_800A81C4`
(`lui at`/`lwc1 $f14` at 0x151936A4/0x151936A8); no other reference function reads them. The checksum-validated US
ROM (game-data base `0x80082B20`) holds `C14DC28F` and `41CB0A3D` there, the single-precision values of `-12.86f`
and `25.38f`. With C literals the function is text-identical to the target: uopt colours the four values `0.0f`,
`-12.86f`, int `0` and `25.38f` into f0/f2/f12/f14 in first-use order only when they are constants (an extern f32
loaded twice gets an early candidate bit) (continue unit 2026-11-30b, D6K). `D_800A81C8`..`D_800A81E0`, read by other
code, stay external.

The generated `game_1C0B10.o` has rodata `c14dc28f 41cb0a3d` followed by 8 zero alignment bytes (0x10 in all), with no
data relocations. `config/game/us-rodata.ld` maps it as `.game_rodata_1c0b10 0x800A81C0 (INFO)` with an exact size
assertion and `__game_rodata_1c0b10_payload_size = 0x8`: only the two payload words are compared; the alignment bytes
fall over `0x800A81C8` onward (other objects' constants) and do not describe ROM contents.

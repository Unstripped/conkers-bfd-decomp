# US game_1483E0 func_1511B7D4 and func_1511CB44 constants

[Data and section layout](README.md)

`func_1511B7D4` (game_1483E0, text base `0x1511AF30`, `[0x11AF30, c, game/game_1483E0]`) scales a neighbour's
angle by `0.017453292f` (degrees to radians, `D_800A31CC`); `func_1511CB44` loads `0.81f` (`D_800A3200`) and
`12000.0f` (`D_800A3204`). The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data
base `0x80082B20`, read with `rom_game_data()` from `scripts/verify_game_rodata.py`) holds `3C8EFA35` at `0x800A31CC`
and `3F4F5C29 463B8000` at `0x800A3200`. The reference functions keep these words in callee-saved FP registers
(`lwc1 $f24` at unit text offset 0x984; `$f22` / `$f20` at 0x1FDC / 0x1FE4), the shape of C literals; written as
literals both functions are text-identical (continue unit 2026-12-05, D10H).

With both functions in C, IDO emits the literals between `func_1511B07C`'s mover table
([record](game_1483e0_mover_jump_table.md)) and `func_1511DD98`'s sound-event table
([record](game_1483e0_jump_table.md)), so the object `.rodata` is 0x110 bytes:

| Object offset | Size | Runtime address | Contents | HI16 / LO16 (`.text`) |
| --- | --- | --- | --- | --- |
| 0x0 | 0x20 | `0x800A3198` | mover table, 8 `R_MIPS_32` words (`1511B1BC` ... `1511B244` with the text base) | 0x278 / 0x280 |
| 0x20 | 0x4 | `0x800A31CC` | `3C8EFA35` (0.017453292, func_1511B7D4) | 0x978 / 0x984 |
| 0x24 | 0x8 | `0x800A3200` | `3F4F5C29 463B8000` (0.81, 12000.0, func_1511CB44) | 0x1FD8 / 0x1FDC, 0x1FE0 / 0x1FE4 |
| 0x2C | 0xD8 | `0x800A3218` | sound-event table, 54 `R_MIPS_32` words (`1511DDF0` ... `1511DF20`) | 0x2EAC / 0x2EB4 |
| 0x104 | 0xC | - | zero alignment bytes | - |

Every relocated table word plus the text base and every literal equals its ROM word. The words `0x800A31B8..0x800A31CB`,
`0x800A31D0..0x800A31FF` and `0x800A3208..0x800A3217` stay `extern` reads of this unit's other functions (`D_800A31B8`
... `D_800A31F4`, the f64 `D_800A3208`, `D_800A3210`, `D_800A3214`) and are not this object's bytes; that includes
`D_800A31F8` (`3EE7EF9E`, 0.453) and `D_800A31FC` (`3DCCCCCD`, 0.1), which `func_1511CB44` still reads through
externs. `scripts/split_game_rodata.py` therefore adds `.rodata.1483e0_20` (0x4 at `0x800A31CC`) and
`.rodata.1483e0_24` (0x8 at `0x800A3200`), and the sound-event table moves to object offset 0x2C
(`.rodata.1483e0_2c`, base `ADDR - 0x2C`; its LO16 immediate is now 0x2C) at its unchanged address. Each range is
mapped with an exact size assertion in `config/game/us-rodata.ld` and owned in `config/data/us.json`; the zero tail
is checked by the splitter and not mapped.

# US game_11A680 func_150ED298 constants

[Data and section layout](README.md)

`func_150ED298` (game_11A680) aims a projectile: it converts a pitch to radians, solves the ballistic
quadratic for the flight time and returns the angle in degrees. Its raw HI16/LO16 pairs address seven
consecutive words at `0x800A1590..0x800A15AB` (first pair at `0x150ED334`/`0x150ED338`, last at
`0x150ED540`/`0x150ED544`); no other reference function touches them. `D_800A1598` is proven a C literal:
`arg1 * K` is common-subexpression-eliminated across the `func_15047C00` call and spilled to the uopt
temp at `sp+0x30`, which IDO does only for a literal (Q1648). With all seven written as literals the
function is text-identical to the target (continue unit 2026-12-02, D8E); as externs it is one
instruction short and two stack homes move. The checksum-validated US ROM (game-data base `0x80082B20`)
holds, in first-use order:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A1590` | `42652EE0` | `57.295776f` |
| `0x800A1594` | `459C4000` | `5000.0f` |
| `0x800A1598` | `3C8EFA35` | `0.017453292f` |
| `0x800A159C` | `43144000` | `148.25f` |
| `0x800A15A0` | `43144000` | `148.25f` |
| `0x800A15A4` | `3BDD0834` | `0.0067453627f` |
| `0x800A15A8` | `42652EE0` | `57.295776f` |

(`57.29578f` would round to `42652EE1`: each literal is spelled from its ROM word.) The generated
`game_11A680.o` has a 0x20-byte `.rodata`: these seven words and 4 zero alignment bytes, with no data
relocations. The alignment bytes fall on `D_800A15AC` (0.64f), which the still-unmatched
`func_150ED748` of the same unit loads through an extern reference (`0x150ED998`/`0x150ED9A0`); they do not
describe ROM contents and only the 0x1C payload is compared. When `func_150ED748` matches with its literal,
the payload grows to 0x20.

`config/game/us-rodata.ld` maps `game_11A680.o(.rodata)` as `.game_rodata_11a680 0x800A1590 (INFO)` with a
0x20 extent assertion and a 0x1C payload; `config/data/us.json` records the owner.

# US game_1B1600 func_15184368 constants

[Data and section layout](README.md)

`func_15184368` (game_1B1600; text base `0x15184150`, `[0x184150, c, game/game_1B1600]`; object `.text` 0x218, size
0xA88) loads ten words at `0x800A7350..0x800A7374`, each through its own HI16/LO16 pair, in address order (sites
`151843AC`/`151843B4` ... `15184D84`/`15184D8C`, object `.text` 0x25C/0x264 ... 0xC34/0xC3C). No other reference
function reads them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds:

| Address | Word | Value |
| --- | --- | --- |
| `0x800A7350` | `459C4000` | 5000.0 |
| `0x800A7354` | `3E99999A` | 0.3 |
| `0x800A7358` | `3F13CD36` | 0.57735 |
| `0x800A735C` | `459C4000` | 5000.0 |
| `0x800A7360` | `C9742400` | -1000000.0 |
| `0x800A7364` | `38D1B717` | 0.0001 |
| `0x800A7368` | `3C23D70A` | 0.01 |
| `0x800A736C` | `42652EE0` | 57.295776 |
| `0x800A7370` | `46FFFE00` | 32767.0 |
| `0x800A7374` | `3CA3D70A` | 0.02 |

Each is the single-precision value of the C literal used there (`5000.0f` twice: the initial best distance and the
far-distance test). With the ten words written as literals in this first-use order the function is text-identical
to the target (continue unit 2026-12-05, D10Q).

The generated `game_1B1600.o` now has 0x30 bytes of `.rodata` (it had none before): the ten words in this order at
object offsets 0x0..0x24 and 8 zero alignment bytes, with no data relocations. The next words are other functions'
constants that stay extern reads: `0x800A7378` `3FA66666` (1.3, `D_800A7378` of the C function `func_15184DF0`),
`0x800A737C` `3F4CCCCD` (0.8) and `0x800A7380` `3F733333` (0.95), `D_800A737C`/`D_800A7380` of the GLOBAL_ASM
`func_15186794`; zero words follow to `0x800A738F`. A whole-object mapping at `0x800A7350` would lay the zero
alignment tail over the first two, so `scripts/split_game_rodata.py` splits the object into `.rodata.1b1600_0` (0x28
bytes at object offset 0), mapped at `0x800A7350` with an exact extent assertion (`config/game/us-rodata.ld`; see
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); `config/data/us.json` records its owner. The
preceding placement, game_1B0740's whole-object section at `0x800A72F0`, ends its 0x60 extent at `0x800A734F`.

## D_800D3684

`func_15184368` also stores `1.0f / maxX` and `1.0f / maxY` to `0x800D3680` and `0x800D3684` and reads both back.
It forms each address with its own `lui` (`15184ADC`/`15184AE0` for `0x800D3680`; `15184AE4`/`15184AEC` and
`15184B64`/`15184B68` for `0x800D3684`), so the C source declares two `extern f32` objects, `D_800D3680` and
`D_800D3684`, rather than one two-element array. Splat names the second word `D_800D3680 + 0x4`, also in game_D3040
(`func_150A5B90`, `func_150A5E44`, which load both words through separate HI16/LO16 pairs), the only other code that
reads it. The integrated link defines `D_800D3684` through the `PROVIDE` that `scripts/create_bootstrap_symbols.py`
writes for every address-bearing `D_` label a game C source names, as it does for `D_800D35E4`
(`viewFrustumScale + 0x4`).

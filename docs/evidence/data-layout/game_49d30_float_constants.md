# US game_49D30 initial-value float constant

`func_1501D044` initializes its `initial_value` local from the per-function rodata constant `D_800969C0`.

With the extern symbol IDO allocates the function differently (CURRENT 355); the `999.0f` literal reproduces the raw function (CURRENT 0). The checksum-validated US game-data archive contains big-endian `4479C000` (999.0) at 0x800969C0. The preceding words (a switch-table pointer `1501C784` and a zero word) and the following `4479C000` words belong to other functions and stay outside this mapping. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `game_49D30.o` has rodata `4479c000000000000000000000000000`: the constant followed by 12 zero alignment bytes, with no data relocations. The verifier compares only the 4-byte payload with ROM. `func_1501F72C` later added a second pool word (0.01 at 0x800969D0); the unit is now split into two literal sub-pools, see [game_rodata_literal_sub_pools.md](game_rodata_literal_sub_pools.md).

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

`func_15022024` later added a third pool word (`C61C3C00`, -9999.0f at
0x80096A14, its "unset" sentinel); it is mapped as a third sub-pool, see
[game_rodata_literal_sub_pools.md](game_rodata_literal_sub_pools.md).

## func_15020388 and func_15020878 literals (continue unit 2026-12-02)

`func_15020388` steps its spline parameter `t` from `0.01f` by `0.01f` and loads the constant three times, through
the HI16/LO16 pairs at raw `0x150204DC`/`0x150204E0` (`D_800969E0`), `0x1502064C`/`0x15020650` (`D_800969E4`) and
`0x15020684`/`0x15020760` (`D_800969E8`); `func_15020878` loads its own copy through `0x15020B88`/`0x15020BA4`
(`D_800969EC`). No other function reads the four words. The checksum-validated ROM (game-data base `0x80082B20`) holds
`3C23D70A` (0.01f) at each of `0x800969E0`, `0x800969E4`, `0x800969E8` and `0x800969EC`; the words from `0x800969F0`
are `func_15020EC4`'s, still read through extern symbols. Written as literals both functions are text-identical
(continue unit 2026-12-02, D8BK).

The two functions sit between `func_1501F72C` and `func_1502178C`, and IDO emits rodata in function order, so the
generated `game_49D30.o` `.rodata` is now 0x30 bytes: `4479C000` (func_1501D044), `3C23D70A` (func_1501F72C),
`3C23D70A 3C23D70A 3C23D70A` (func_15020388), `3C23D70A` (func_15020878), `C61C3C00 C61C4000 3C23D70A`
(func_1502178C), `C61C3C00` (func_15022024) and 8 zero alignment bytes; every word equals the ROM word at its
address. `scripts/split_game_rodata.py` adds `.rodata.49d30_8` (0xC at `0x800969E0`) and `.rodata.49d30_14` (0x4 at
`0x800969EC`); func_1502178C's and func_15022024's ranges move to `.rodata.49d30_18` (`0x80096A00`) and
`.rodata.49d30_24` (`0x80096A14`). `config/game/us-rodata.ld` maps each with an exact extent assertion and
`config/data/us.json` records the owners; see
[game_rodata_literal_sub_pools.md](game_rodata_literal_sub_pools.md).

## func_15020EC4 literals (continue unit 2026-12-05)

`func_15020EC4` plays a cutscene's camera, object, actor and billboard tracks. It compares key fields with the
`-9999.0f` "unset" sentinel, loaded once into `$f24` through the HI16/LO16 pair at raw `0x15020F7C`/`0x15020F94`
(`D_800969F0`), and scales a placed object's three scale keys by `0.01f`, one word per axis: `0x150214BC`/`0x15021560`
(`D_800969F4`), `0x15021578`/`0x1502158C` (`D_800969F8`) and `0x150215A4`/`0x150215B8` (`D_800969FC`). No other
function reads the four words. The checksum-validated ROM holds `C61C3C00 3C23D70A 3C23D70A 3C23D70A` at
`0x800969F0..0x800969FF`. Written as literals, with the TU's own `.bss` ([record](game_49d30_bss.md); the camera
command record `D_800C3600`), the function is text-identical (continue unit 2026-12-05, D10P; D10U).

IDO emits the words after `func_15020878`'s, so the generated `game_49D30.o` `.rodata` is now 0x40 bytes: the 0x18
bytes before, `C61C3C00 3C23D70A 3C23D70A 3C23D70A` (func_15020EC4), `C61C3C00 C61C4000 3C23D70A` (func_1502178C),
`C61C3C00` (func_15022024) and 8 zero alignment bytes; every word equals the ROM word at its address.
`scripts/split_game_rodata.py` maps the new words as `.rodata.49d30_18` (0x10 at `0x800969F0`); func_1502178C's and
func_15022024's ranges move to object offsets 0x28 and 0x34 (`.rodata.49d30_28` at `0x80096A00`, `.rodata.49d30_34`
at `0x80096A14`, bases `ADDR - 0x28` / `ADDR - 0x34`) at unchanged addresses. The words `0x800969C4..0x800969CF`,
`0x800969D4..0x800969DF`, `0x80096A0C` and `0x80096A10` stay extern reads of other members.

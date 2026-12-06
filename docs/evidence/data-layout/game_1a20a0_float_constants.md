# US game_1A20A0 float constants

`func_1517725C` swings two pairs of model vertices by converting degrees to radians four times. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_1A20A0/func_1517725C.s` address four consecutive words at
`0x800A71AC..0x800A71BB` (`15177294`/`15177298`, `151772C4`/`151772D0`, `1517730C`/`15177344`,
`1517735C`/`15177368`). No other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3C8EFA35` in each word, the
single-precision value of `0.017453292f` (pi / 180). IDO emits a separate pool word for each written use of the
literal, so the four `0.017453292f` multiplications in the C source produce exactly these four words in load order.

With `extern f32 D_800A71AC..D_800A71B8` the deferred body scored CURRENT 1884; as literals the function is
`CURRENT (0)`.

`func_15174BF0` spawns leaf actors and scales a random yaw step by `0.01f`. Its raw HI16/LO16 pair
(`15174CC4`/`15174CD4` in `asm/nonmatchings/game_1A20A0/func_15174BF0.s`) addresses `0x800A7174`, which holds
`3C23D70A` (0.01) in the same ROM. No other reference function touches that word; the identical value at
`0x800A7178` stays an extern read of `func_15175390`, and the byte table at `0x800A7170` stays an extern of three
members. With `extern f32 D_800A7174` the deferred body scored CURRENT 2285; as a literal the function is
`CURRENT (0)`.

`func_15175958` (continue unit 2026-12-05, D11G) updates one ambient effect node. Its twelve HI16/LO16 pairs in
`asm/nonmatchings/game_1A20A0/func_15175958.s` address the twelve consecutive words `0x800A717C..0x800A71AB`, one
pair per word, and no other reference function reads any of them. The same ROM holds:

| Address | Word | C literal | LO16 site |
| --- | --- | --- | --- |
| `0x800A717C` | `C5596000` | `-3478.0f` (orbit centre x) | `15175A70` |
| `0x800A7180` | `45712000` | `3858.0f` (orbit centre z) | `15175A7C` |
| `0x800A7184` | `3FC90FDB` | `1.5707964f` (pi / 2) | `15175AA4` |
| `0x800A7188` | `3C3C6A7F` | `0.0115f` (initial orbit step) | `15175AC4` |
| `0x800A718C` | `3E4CCCCD` | `0.2f` (yaw-step threshold) | `15176220` |
| `0x800A7190` | `3E199999` | `0.14999999f` (orbit-step cap) | `151764A0` |
| `0x800A7194` | `3BAA10E0` | `0.00519f` (orbit-step increment) | `151764CC` |
| `0x800A7198` | `404CCCCD` | `3.2f` (orbit-radius decrement) | `151764FC` |
| `0x800A719C` | `C5596000` | `-3478.0f` | `15176544` |
| `0x800A71A0` | `45712000` | `3858.0f` | `15176560` |
| `0x800A71A4` | `C541C000` | `-3100.0f` (destroy height) | `151765A4` |
| `0x800A71A8` | `3C8EFA35` | `0.017453292f` (pi / 180) | `151765F0` |

The orbit centre is loaded once when the orbit starts and once per orbit update, so `-3478.0f` and `3858.0f` each
have two words. The three degree-to-radian products share one load, the second `0.2f` compare (`15176364`) reuses
the register loaded before its branch, and the `0.14999999f` store (`151764F8`) reuses the compared register, so
those values have one word each. With all twelve written as C literals the function's instructions equal the
target's, and every LO16 addend resolves to the address above.

The generated `game_1A20A0.o` has rodata `3c23d70a`, then `c5596000 45712000 3fc90fdb 3c3c6a7f 3e4ccccd 3e199999
3baa10e0 404ccccd c5596000 45712000 c541c000 3c8efa35`, then `3c8efa35` four times (the `func_15174BF0` constant,
the `func_15175958` pool and the radian constants, in function order) and 12 zero alignment bytes, 0x50 in all,
with no data relocations. `0x800A7178` lies between the first word and the rest in ROM, so game_1A20A0 is a split
unit: `scripts/split_game_rodata.py` splits it into `.rodata.1a20a0_0` (0x4 at `0x800A7174`) and `.rodata.1a20a0_4`
(0x40 at `0x800A717C`, the `func_15175958` and `func_1517725C` pools, contiguous in ROM; base `ADDR - 0x4`), each
with an exact linker size assertion, as described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md).
`config/data/us.json` records both owners. Before `func_15175958` was matched, `.rodata.1a20a0_4` held only the radian
constants (0x10 at `0x800A71AC`). The byte table at `0x800A7170`, the word at `0x800A7178` and the words from
`0x800A71BC` on are not part of either mapping. No reference assembly, compiler flag or verifier change is involved.

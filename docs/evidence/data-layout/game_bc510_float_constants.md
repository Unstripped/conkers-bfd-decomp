# US game_BC510 float constants

[Data and section layout](README.md)

Continue unit 2026-11-30 (D5F). `func_15090630` loads `-0.2f` and `0.2f` from 0x8009DD20/0x8009DD24 and
`func_150911F4` loads `4.05f`, `667.0f` and `-1668.0f` from 0x8009DD40..0x8009DD48 through HI16/LO16
pairs; the checksum-validated US game data holds `BE4CCCCD 3E4CCCCD` and `4081999A 4426C000 C4D08000`
there, exactly those single-precision values in load order. They are C literals (the matched bodies
reuse them as constants; with externs the colouring differs). The words between, 0x8009DD28..0x8009DD3C,
are still the extern constants of `func_1509093C` (GLOBAL_ASM), so the object's `.rodata` (0x20 bytes:
the 0x14 payload in function order, then alignment) is split by `scripts/split_game_rodata.py` into
`.rodata.bc510_0` (0x8 at 0x8009DD20) and `.rodata.bc510_8` (0xC at 0x8009DD40), each with an exact
linker size assertion ([game rodata literal sub-pools](game_rodata_literal_sub_pools.md)).

## func_1508F0D4 literals (continue unit 2026-11-30)

`func_1508F0D4` updates the node list's particles. Its raw HI16/LO16 pairs address the six consecutive words 0x8009DD04..0x8009DD1B; the checksum-validated archive holds `3F59999A BDCCCCCD 3C23D70A 3DCCCCCD 3CF5C28F 3CF5C28F` there, exactly `0.85f`, `-0.1f`, `0.01f`, `0.1f` and `0.03f` twice (one `0.03f` in a six-trip loop that uopt unrolls 2 + 4, one pool word per copy). With these literals the function is text-identical to the target. The function comes first in the object, so the object rodata is now 0x18 + 0x8 + 0xC = 0x2C bytes plus 4 alignment bytes (extent 0x30), split into `.rodata.bc510_0` (0x18 at 0x8009DD04), `.rodata.bc510_18` (the `func_15090630` pair, still at 0x8009DD20) and `.rodata.bc510_20` (the `func_150911F4` words, still at 0x8009DD40), each with an exact linker size assertion. The word 0x8009DD1C (`43AC599A`) between the first two ranges stays with its extern user.

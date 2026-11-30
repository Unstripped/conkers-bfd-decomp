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

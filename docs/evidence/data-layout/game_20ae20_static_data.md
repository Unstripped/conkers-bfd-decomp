# US game_20AE20 func_151E43DC function-local static

[Data and section layout](README.md) · [TU .bss](game_20ae20_bss.md) · [TU evidence](../boundaries/game/families/game_20ae20_single_tu.md)

`func_151E43DC` (game_20AE20) keeps the previous vertical stick sample (`D_800BE91A`) in a byte at `0x8008FF3C`:
it reads it with `lb` to detect the stick crossing -30 or 31 and stores the new sample with `sb`, each access
through its own HI16/LO16 pair, and no other reference function names that address. As an extern global the
store stays at its statement; as a function-local `static s8 D_8008FF3C = 0;` uopt moves it after the next
call's argument setup and ugen spends one scratch register there, as in the target, and the function is
instruction-identical to the target (continue unit 2026-12-05, D10J; Q1691, Q0195).

With the `= 0` initializer IDO 5.3 emits the byte in the object's `.data` (0x10 bytes: the byte and 15 zero
alignment bytes, no relocations). The checksum-validated US ROM (game-data base `0x80082B20`) holds `00000000`
at `0x8008FF3C..0x8008FF3F`, so the 4-byte payload matches.

The section's zero pad at `+0x4..+0x10` does not describe ROM contents: the next words, `D_8008FF40`
(`01020304 05060000`) and `D_8008FF48` (`3C0B4396`), are tables of the unmatched `func_151E6C1C` in the same
TU (`addiu` table pointers and an `lwc1`), which keeps reading them through its GLOBAL_ASM labels; they lie
outside the payload. Below it, `D_8008FF24`..`D_8008FF30` (func_151DF574), `D_8008FF34` (func_151E1744) and
`D_8008FF37` (func_151E2834) are other unmatched functions' statics in this TU's `.data` (Q1691) and stay
extern. When those functions match with their data, the section's start and payload change to cover it.

`config/game/us-rodata.ld` maps `game_20AE20.o(.data)` as the INFO section `.game_rodata_20ae20_data` at
`0x8008FF3C` with a 0x10 extent assertion and a 4-byte payload; `config/data/us.json` records the owner.

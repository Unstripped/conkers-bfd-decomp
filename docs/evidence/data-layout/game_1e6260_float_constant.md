# US game_1E6260 constant pool

`func_151B9214` eases an oscillator's speed and amplitude toward their targets
with `0.0234f`; the else branch loads the constant once and uses it for both
products. The raw HI16/LO16 pair in
`asm/nonmatchings/game_1E6260/func_151B9214.s` addresses `0x800AA564`. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds big-endian `3CBFB15B` there (0.0234f round
trips).

The preceding nine words (`0x800AA540..0x800AA563`) belong to `func_151B8DB0`,
matched since: its C literals 17.316f, 0.088f, 6.2831855f, 43.3f, 30.2f, 0.2f,
0.8f, 0.6f and 1e-06f, in that order, are the ROM words at those addresses, and
IDO emits them ahead of `func_151B9214`'s constant in one `.rodata` pool. The
following words belong to other units.

The generated `game_1E6260.o` has 0x30 bytes of `.rodata`: the ten constants
(0x28 bytes) and 8 zero alignment bytes, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800AA540` with a
0x30 extent assertion and a 0x28-byte payload; `config/data/us.json` records
the owner. No reference assembly, compiler flag or verifier change is involved.

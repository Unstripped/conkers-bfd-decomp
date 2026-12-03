# US game_A28B0 scale float constant

`func_15076D3C` initializes its `scale` local from the per-function rodata constant `D_8009A144`.

With the extern symbol IDO allocates the function differently (CURRENT 180); the `0.01f` literal reproduces the raw function (CURRENT 0). The checksum-validated US game-data archive contains big-endian `3C23D70A` (0.01) at 0x8009A144. The surrounding words (`3DAAAA7E` before, `4B18967F` = 9999999.0 after, which `func_15077C38` still loads through `D_8009A148`) stay outside this mapping. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `game_A28B0.o` has rodata `3c23d70a000000000000000000000000`: the constant followed by 12 zero alignment bytes, with no data relocations. The verifier compares only the 4-byte payload with ROM. No other function in the unit produces rodata.

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

## scriptEvalActorCondition table and literal (continue unit 2026-12-02)

`scriptEvalActorCondition` dispatches through a 19-entry jump table at 0x8009A14C (`jtbl_8009A14C_game`) and
multiplies by the word at 0x8009A198 (`4222F983`, `40.743664f`) right after it. As `extern f32 D_8009A198` the
post-call byte reload was scheduled after the `mul.s`; as a C literal it fills the load stall before it, as in the
target, so the function owns both. `scriptOpFindTargetActor` (formerly `func_15077C38`) now writes its
`9999999.0f` start value as a literal too (text unchanged apart from the `%lo` addend), so `D_8009A148` is no longer
an extern read. Function order puts the four pieces in ROM order: `func_15076D3C`'s 0.01 (`3C23D70A`, 0x8009A144),
9999999.0 (`4B18967F`, 0x8009A148), the table (0x8009A14C..0x8009A197; each word is the case address, text base
0x15075400 + the object addend, e.g. `15078A90` = 0x15075400 + 0x3690) and 40.743664 (0x8009A198).

The generated `game_A28B0.o` `.rodata` is 0x60 bytes: the 0x58-byte payload equal to the checksum-validated archive at
0x8009A144..0x8009A19B and 8 zero alignment bytes. The INFO mapping at 0x8009A144 keeps its address; its extent
assertion becomes 0x60 and its payload size 0x58. The alignment bytes over 0x8009A19C..0x8009A1A3 overlap the next
table (`15079BB0 15079C14`, read by another member of the unit) and are not part of the verified payload.

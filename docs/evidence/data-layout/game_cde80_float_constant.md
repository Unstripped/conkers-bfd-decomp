# US game_CDE80 zone edge float constant

`func_150A0D8C` walks the active zones of kind 6 and, for each of the 25 actor slots of kind 0 or 1 inside a zone,
calls `func_15035808` with a fade band derived from the zone radius. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_CDE80/func_150A0D8C.s` addresses the word `0x8009F5A8`, loaded once before the zone loop.
No other reference function touches it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3E4CCCCD` there, the single-precision
value of the literal `0.2f` in `zone->radius * 0.2f`. `100.0f`, `150.0f` and `255.0f` are built with `lui`. With
`extern f32 D_8009F5A8` the candidate scored CURRENT 1208; with the literal (and the actor's leading `active`, `model`
and `kind` fields named in `GameCDE80Actor`, replacing a 0x14-byte pad with the same layout) the function is
`CURRENT (0)`.

The generated `game_CDE80.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x8009F5A8` with a 0x10 extent assertion and a
0x4 payload; `config/data/us.json` records the owner. The preceding words `0x8009F5A0`/`0x8009F5A4` stay extern reads
of a matched member, and the informational alignment bytes `0x8009F5AC..0x8009F5B7` cover the extern `D_8009F5AC` and
the start of the following data; they do not describe ROM contents and only the payload is compared. Converting the
earlier member's constants to literals would place them ahead of this one and requires a literal-pool split as
described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). No reference assembly, compiler flag
or verifier change is involved.

## func_150A25D4 jump table and `.bss` (continue unit 2026-11-30)

`func_150A25D4` runs a zone's per-mode actor event. Its `switch (zone->mode)` dispatches through `jtbl_8009F648_game`
(HI16 at object `.text` 0x1C30, LO16 at 0x1C38): eleven words at `0x8009F648`, the function's case targets in the
checksum-validated ROM. With the real `switch` the function is text-identical to the target. The object rodata is now
the `0.2f` word of `func_150A0D8C` followed by the table (0x30 with no alignment bytes), so game_CDE80 is a split unit:
`scripts/split_game_rodata.py` splits it into `.rodata.cde80_0` (0x4 at `0x8009F5A8`) and `.rodata.cde80_4` (the table,
0x2C at `0x8009F648`), each with an exact linker size assertion. Since `func_150A11C4` was matched (continue unit
2026-12-05), its two jump tables and `182.04445f` precede this table in the object, which is now
`.rodata.cde80_98` (object offset 0x98, base `ADDR - 0x98`, same address and size;
[record](game_cde80_jump_tables.md)). `D_8009F644` stays owned by the assembly of `func_150A1DA0`.

The same function keeps a one-byte timer `D_800D3090` (`lbu`/`sb`, `sb $zero` on reset; referenced only by
`func_150A25D4` in `A09D0.s`). It is a function-local `static u8` in C, so the TU defines its own `.bss`:
`.game_bss_cde80 0x800D3090 (NOLOAD)` with `SIZEOF == 0x10` (the byte and the TU's 16-byte alignment). The start is
16-aligned; below it, `D_800D3088` (8 bytes, `A00F0.s`) ends at `0x800D3090`, and above it `D_800D30A0`
(`17790.s`) starts at the next 16-byte boundary; no label in `0x800D3091:0x800D30A0` is referenced.

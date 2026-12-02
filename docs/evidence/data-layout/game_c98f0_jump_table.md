# US callback switch table

func_1509C7C8 matches all308 registered instruction bytes and mixed-unit layout.
Before mapping, GAME differed in two table-address instructions and appended32 bytes.

The full game_C98F0.o has six R_MIPS_32 targets at rodata offset0:24 payload bytes,
then8 zero alignment bytes. Resolving them at source text base0x1509C440 reproduces
all six checksum-validated ROM words at0x8009E458. Following ROM bytes are nonzero.

Approved INFO placement consumes only this object's rodata, asserts extent0x20,
and verifies payload0x18 separately from alignment. Clean full linking reproduces
the complete2,072,880-byte GAME image and every external rodata payload.
Clean verify-batch: BATCH_COMPLETE; layout, progress, whitespace and tests passed.

## func_1509C440 table (continue unit 2026-12-02)

`func_1509C440` (continue unit 2026-12-02, D8P/D8U) is a real `switch` over commands 1..6 dispatched through
`jtbl_8009E440_game`, the six words directly before the table above. With it in C the object `.rodata` is 0x30
bytes: twelve `R_MIPS_32` words against `.text` (offsets `0x38 0x240 0x190 0xF8 0x2FC 0x368`, then the earlier table's
`0x3B0 0x400 0x434 0x468 0x47C 0x488`). Resolved at text base `0x1509C440` they reproduce the checksum-validated ROM
words at `0x8009E440..0x8009E46F` (`1509C478 1509C680 1509C5D0 1509C538 1509C73C 1509C7A8`, then
`1509C7F0 1509C840 1509C874 1509C8A8 1509C8BC 1509C8C8`), with no alignment bytes. The mapping moves to
`0x8009E440` with a 0x30 extent assertion and a 0x30 payload; `config/data/us.json` records the owner at the new
address.

# Pending actor action table

`func_150636F0` matches its full 716-byte US span. Raw address relocations identify the table at `0x800996D8`: 46 targets for actions 0x14–0x41. All 184 relocated bytes independently match the checksum-validated US ROM.

The compiler emits a 192-byte section with eight zero alignment bytes. The informational linker mapping consumes only `game_90840.o(.rodata)`, asserts this extent, and exposes the payload size to the existing ROM verifier. Before placement, the image grew by 192 bytes and only the table-address instructions differed. No compiler, assembly, shared types or verification rules changed.

The unit's `.rodata` is now split: `func_15064B94` appends a 0x98-byte literal pool at 0x800997E8. The table keeps object offset 0 and its runtime address; see the [literal sub-pool record](game_rodata_literal_sub_pools.md).

## func_150642AC switch table (continue unit 2026-12-03)

`func_150642AC` (game_90840, text base `0x15063390`, `[0x63390, c, game/game_90840]`) dispatches `switch` cases 1..12
through `jtbl_800997A0_game` (HI16 at object `.text` 0xF9C, LO16 at 0xFA4). The checksum-validated ROM holds at
`0x800997A0`: `15064340 150643A4 150643C4 1506446C 15064504 150645D0 15064774 150645D0 1506461C 15064634 1506469C
15064668`. With the function in C (continue unit 2026-12-03, D9Y) IDO emits this table between the action table and
`func_15064B94`'s literal pool, so the object `.rodata` is 0x180 bytes with no alignment tail: object 0x0..0xB7 is the
action table at `0x800996D8`, 0xB8..0xE7 the new table at `0x800997A0` (12 `R_MIPS_32` words; each plus the text base
equals its ROM word) and 0xE8..0x17F the 38 unchanged literals at `0x800997E8..0x8009987F`. The words
`0x800997D0..0x800997E7` (`3F4CCCCD C4EB8000 3A83126F 3F933333 3FCCCCCD 3FACCCCD`) between the table and the pool stay
`extern f32` reads (`D_800997D0`..`D_800997E4`) and are not this object's bytes, as are `0x80099790..0x8009979F`
before the table. `scripts/split_game_rodata.py` therefore adds `.rodata.90840_b8` (0x30 at `0x800997A0`, sites 0xF9C /
0xFA4) and the pool moves to object offset 0xE8 (`.rodata.90840_e8`, base `ADDR - 0xE8`) at its unchanged address;
each range is mapped with an exact size assertion and owned in `config/data/us.json`.

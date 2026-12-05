# US game_144C70 group-angle scale constant and func_15117F3C switch table

[Data and section layout](README.md)

`func_151196D4` (game_144C70) averages each vertex group's position, converts the averaged direction to a byte angle
and writes it back per vertex. It multiplies the `func_150484A0` angle result by one constant that IDO hoists out of
the group loop and keeps in a callee-saved FP register across the calls; its raw HI16/LO16 pair (`0x1FEC`/`0x1FF0`
in the object) addresses `D_800A315C`. No other reference function reads it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `4222F983` there, the single-precision
value of `40.743664f` (128/pi: radians to the 256-step byte angle). With the C literal the function is text-identical
to the target (continue unit 2026-11-30, D5J2).

Before `func_15117F3C` was matched, the generated `game_144C70.o` had rodata `4222f983` followed by 12 zero alignment
bytes (0x10 in all), with no data relocations, mapped whole as `.game_rodata_144c70 0x800A315C (INFO)` with a 0x10
extent assertion and `__game_rodata_144c70_payload_size = 0x4`; the alignment bytes fell over `0x800A3160` onward,
constants that `func_15119938` reads through extern symbols.

## func_15117F3C's switch table and the split (continue unit 2026-12-05)

`func_15117F3C` (text base `0x151177C0`, `[0x1177C0, c, game/game_144C70]`; object `.text` 0x77C, size 0xA30)
dispatches a `switch (currentLevel)` over levels 1..65 through `jtbl_800A3004_game`: raw `addiu t7,t6,-1` and
`sltiu at,t7,0x41` (`15117F68`/`15117F6C`), HI16/LO16 at object `.text` 0x7C8 / 0x7D0 (`15117F88`/`15117F90`), so the
table is 65 words at `0x800A3004..0x800A3107`. No other reference function reads it. The checksum-validated ROM holds:

`15117F9C 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15117FCC 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15117FFC 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118958 15118020 15117F9C 15118958 15118958 15118958 15118958 15118958 1511807C 15118958 15118958 15118958 15118958 15118958 15118050 15118958 15118958 15118958 15118958 15118958 15118958 151180B4 15118958 15118958 15118958 15118128 151180F0`

Cases 1 and 41 share `15117F9C`; 11, 23, 40, 47, 53, 60, 64 and 65 have their own targets and every other level
takes the `return` at `15118958`; all lie inside `func_15117F3C`. The word before the table, `0x800A3000`
(`471C4000`, `40000.0f`), stays the `extern f32 D_800A3000` read of the same function. With the function in C
(continue unit 2026-12-05, D10O) it is text-identical to the target.

The generated `game_144C70.o` now has 0x110 bytes of rodata: the table (object 0x0, 65 `R_MIPS_32` words against
`.text`), the `func_151196D4` literal `4222f983` (object 0x104, sites 0x1FEC / 0x1FF0, LO16 addend 0x104) and 8 zero
alignment bytes. Resolved at the text base, every table word equals its ROM word. The 21 words between the table
and the literal (`0x800A3108..0x800A315B`: `461C4000 43A48000 ... 43055556`) stay extern reads of `func_15117F3C`
(`D_800A3108`..`D_800A3134`), `func_151189AC` (`D_800A3138`..`D_800A3144`) and `func_15118F24`
(`D_800A3148`..`D_800A3158`), so the object cannot be mapped at one address. `scripts/split_game_rodata.py` splits
it into `.rodata.144c70_0` (0x104 at `0x800A3004`, the table's one reviewed dispatch site) and
`.rodata.144c70_104` (0x4 at `0x800A315C`), each mapped in `config/game/us-rodata.ld` with an exact size assertion
(see [game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); the whole-object section, its 0x10 extent
assertion and 0x4 payload symbol are retired, and `config/data/us.json` records both owners.

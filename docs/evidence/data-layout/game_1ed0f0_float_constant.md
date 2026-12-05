# US game_1ED0F0 trace epsilon and func_151C0698 constants

`func_151C1D5C` repeats a collision trace, stepping past pass-through surfaces by a small epsilon. Its raw
HI16/LO16 pair in `asm/nonmatchings/game_1ED0F0/func_151C1D5C.s` (`151C1DD0`/`151C1DD4`) addresses the word
`0x800AA9C4`. No other reference function touches it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3DCCCCCD` there, the
single-precision value of the literal `0.1f` used in the C source. With `extern f32 D_800AA9C4` the deferred body
scored CURRENT 2360; as a literal the function is `CURRENT (0)`.

The matching body also declares its ninth parameter `s8` and passes it straight on to
`func_15081690`. The file-local prototype used by the matched caller `func_151C196C` now says
`s8` as well; that caller's 252 instruction words and relocations in the rebuilt `game_1ED0F0.o` are
identical to the build before the change.

Before `func_151C0698` was matched, the generated `game_1ED0F0.o` had 0x10 bytes of `.rodata`: the constant and 12
zero alignment bytes, with no data relocations, mapped whole as an INFO section at `0x800AA9C4` with a 0x10 extent
assertion and a 0x4 payload. The preceding word `0x800AA9C0` (5000.0) stays an extern read of `func_151C196C`.
No reference assembly, compiler flag or verifier change is involved.

## func_151C0698's literal and the split (continue unit 2026-12-05)

`func_151C0698` (text base `0x151BFC40`, `[0x1BFC40, c, game/game_1ED0F0]`; object `.text` 0xA58, size 0xA74) stores
one constant twice into the effect packet it spawns; its raw HI16/LO16 pair (`151C0A34`/`151C0A3C`, object `.text`
0xDF4 / 0xDFC) addresses `D_800AA9A4`. No other reference function reads it. The checksum-validated ROM holds
`3D408313` there, exactly `0.047000002f`. With it written as a C literal the function is text-identical to the
target (continue unit 2026-12-05, D10O).

The generated `game_1ED0F0.o` now has 0x10 bytes of rodata: `3d408313` (func_151C0698, object 0x0, addend 0x0),
`3dcccccd` (func_151C1D5C, object 0x4, sites 0x2190 / 0x2194, addend 0x4) and 8 zero alignment bytes, with no data
relocations. The seven words between them (`0x800AA9A8..0x800AA9C3`: `3BA3D70A 3BA3D70A 3F8126EA 4000D4FE 44164000
44164000 459C4000`) stay extern reads: `D_800AA9A8`..`D_800AA9BC` of `func_151C0698` and `D_800AA9C0` of
`func_151C196C`, so the object cannot be mapped at one address. `scripts/split_game_rodata.py` splits it into
`.rodata.1ed0f0_0` (0x4 at `0x800AA9A4`) and `.rodata.1ed0f0_4` (0x4 at `0x800AA9C4`), each mapped in
`config/game/us-rodata.ld` with an exact size assertion (see
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md)); the whole-object section, its 0x10 extent
assertion and 0x4 payload symbol are retired, and `config/data/us.json` records both owners.

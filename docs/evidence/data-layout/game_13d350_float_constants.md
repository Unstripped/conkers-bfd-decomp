# US game_13D350 angle float constants

`func_15111858` loads three per-function constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_13D350/func_15111858.s` address `0x800A2F24`, `0x800A2F28` and `0x800A2F2C`; no other
reference function touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds `3C23D70A 393702D3 3C8EFA35` there, the single-precision values of `0.01f`,
`0.00017453292f` (pi/180 scaled by 0.01) and `0.017453292f` (pi/180). With extern symbols the candidate scored
CURRENT 320; with the literals the function is `CURRENT (0)`.

Since `func_151108C4` is C, `game_13D350.o` carries its jump table and literals ahead of these three constants
([record](game_13d350_jump_table.md)); `scripts/split_game_rodata.py` splits the object's `.rodata` and this pool is
the third range, `.rodata.13d350_120`, placed at `0x800A2F24` with an exact 0xC extent assertion;
`config/data/us.json` records the owner. The word before it, `0x800A2F20`, belongs to the still-`GLOBAL_ASM`
`func_15110CFC`, and `0x800A2F30` is the first entry of the jump table that the unmatched `func_15111AF4` reads through
`jtbl_800A2F30_game`. Matching `func_15110CFC` or `func_15111AF4` adds `.rodata` to this object and requires a new
split layout. No reference assembly, compiler flag or verifier change is involved.

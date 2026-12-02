# func_1503EF4C (game, src/game/game_6B320.c)
## Sites
game:1503EF4C:other:8b6d7c other: `D_800C6664[actorIndex].bits & (tmp1 = first)` + `*tmp2 & (*pair).second` steered the and operand order (mask first: and t0,a3,t9 at 0x3EF80, and t3,v0,t2 at 0x3EFA4); the untagged `(u8 *)base + group * sizeof` cast steered base-first addu v1,v0,t7 (0x3EF64); removed 2026-12-02
## Attempts
2026-11-28 PolishgameB1a sonnet-5-5: tagged the tmp1 copy / (*pair).second spelling (review fixed)
2026-12-02 Cleanfunc_1503EB78 opus-5-5: pair = &D_8008446C[type][group] 22; pair local, flags-first or mask-first, any first/second locals 22; base + pair + first locals 3 (addu offset-first, both ands bits-first); base + group / &base[group] 3; (D + i)->bits on both 0-1 (view respelling, not kept); base local + base[group].first subscripts, mask-first 2 (ands); base local + subscripts, flags-first (D[i].bits & base[group].first) -> 0, fdiff exit 0 (kept); pair = &pairs[group] with flags-first 3; early-return form 28 (shape 8)
## Untried ideas
none
## Evidence
0x3EF4C-0x3EF58 v0 = D_8008446C[type]; 0x3EF64 addu v1,v0,t7 (base first); 0x3EF68 lw a3,0(v1) first; 0x3EF74 beql a3 / lw v0,4(v1) second; 0x3EF80 and t0,a3,t9; 0x3EFA4 and t3,v0,t2; 0x3EFB8 or v0,zero,zero is the unreachable return-0 block of `if (...) return 1; return 0;`

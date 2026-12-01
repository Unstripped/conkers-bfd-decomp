# lightsBuildViewCommands (game, src/game/game_18A8F0.c)
## Sites
game:1515D914:dead-store:de3e8a dead-store: `j = count - 1;` before `if (light->field4 == 0)` makes `count - 1` the first-read inserted expression of the field4 test block, so uopt emits `addiu a2,s1,-1` (0x8b0) before `andi a1,s2,0x4` and as1 puts the andi in the `bnez t7` slot (0x8b8) (Q2007).
game:1515D914:dead-if:b2fcda dead-if: `if (flags & 4) {} else {}` at the sort join makes `flags & 4` anticipated on both field4 successors, so PRE inserts it in the field4 test block (Q2006); its 3 blocks, with site 3s 1, keep the block total at 4 (Q1999 0/4/8 rule) so count/flags/cursor stay in s1/s2/s3.
game:1515D914:other:df951f other: empty `else {}` on the final loop `if (flags & 0x20)` adds one block to the `flags & 0x20` live range (9 -> 10, adjsave 3.67 -> 2.75 < the 0xDC280000 constant 3.0), so the constant takes t3 and `flags & 0x20` t4 (bb0/bb8; spill sp+0x58 around the func_1515EC78 call).
## Attempts
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: quality sweep (remove/cond/classify/recipe/plain) -> 0 hits
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: removals: site1 4, site2 34, site3 34, sites1+2 26, all three 14
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: all removed = hack-free base: residues andi a1,s2,0x4 at 0x8c4 (arm) instead of 0x8b8 (field4 slot), and t3/t4 swap of flags & 0x20 vs 0xDC280000; s1/s2/s3 right
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: count - 1 local `last` (4 placements, +/- numFound != last, j = last - 1), site 1 removed -> 384..393
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: flags & 4 carrier local (noCull = flags & 4 / cull = !(flags & 4)) before field4 test, loop top, before loop, on the hack-free base -> 138 / 300 / 302
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: nested cull `if (!(flags & 4)) { if (...) }` -> 14
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: site 3: locals at the top of the if-body (u8 views RMW 190, s32 bit = 1 << view 157), local in the func_1515EC78 if-body 157, `|= 1 << view` 14, `= fieldC | viewBit` 14, lightsOut store after fieldC 121, `mark = flags & 0x20` before the loop 138
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: sites 1+2 as ONE dead if before the field4 test: `if (flags & 4) {} else {}` 4 (andi/addiu order as site-1 removal), `if (flags & 4) {}` 27, count - 1 / flags & 4 two-term dead ifs (&&, ||, else-if) 26..31
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: site 2 hand classification (Q0908): guard on 1 34, count 33, flags 25, light 3, numFound 3, mask & 4 215 -> only flags & 4 (availability class)
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: permuter 900 s -j 2 on the hack-free base (all three removed): base 370, best 370, 15709 iterations
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: `numFound < count - 1` 75, inner shift loop as while 28
2026-12-01 2026-11-30b Cleanfunc_1515D914 claude-opus: review: extern D_800DCD30 typed s8 [4][3] (lb at 0xbec..0xbfc) drops the three ((s8 *)D_800DCD30[view])[k] views -> fdiff OK (kept)
## Untried ideas
A real use of flags & 4 on the field4 != 0 path that compiles to nothing (debug-print residue) cannot be told from the dead if; none found in the target.
Joint fix needs +0/+4/+8 common blocks (Q1999) AND flags & 4 at the join AND +1 block in the final-loop flags & 0x20 range: no natural construct found.
## Evidence
0x8a8-0x8b8 field4 test block: lbu t7,4(s0); move t0,zero; addiu a2,s1,-1; bnez t7,0x9a0; andi a1,s2,0x4 (a1 dead on the 0x9a0 path: overwritten by addiu a1,sp,184 at 0x9a8).
0x980 bnez a1,0x9a0 (cull skip), 0x99c move t3,t5 (distSq = 0x7FFFFFFF, t5 hoisted at 0x6d4/0x6e0).
distSq home sp+0xB4 read before the loop (lw t3,180(sp) at 0x840) and stored after (0xab4): uninitialised read in the original control flow when the first light has field4 != 0.
Final loop: andi t4,s2,0x20 at 0xbb0, lui t3,0xdc28 at 0xbb8; t4 spilled to sp+0x58 across func_1515EC78 (0xcc0/0xce8), t3 rematerialised (0xce4).
D_800DCD30[view][0..2] loaded with lb (0xbec, 0xbf4, 0xbfc) into record bytes 8..10 (Light dir).

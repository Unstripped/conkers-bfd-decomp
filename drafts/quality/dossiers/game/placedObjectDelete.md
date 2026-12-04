# placedObjectDelete (game, src/game/game_13F9D0.c)
func_15114B94
## Sites
game:15114B94:other:8c2787 other: `index = placedObjectCount - 1;` the u32 parameter (index of the object to delete) reused as the index of the trailing object the compaction loop examines. One variable in the target: index lives in a2 (`move a2,a0` at 0x2684) and so does the cursor (`addiu a2,v0,-1` at 0x2720); the address `placedObjects + index * 0xA0` is one candidate in a1 in both parts (`addu a1,t6,v1` at 0x26ac and 0x26e8 for the deletion, `addu a1,t8,t9` at 0x273c and the strength-reduced `addiu a1,a1,-160` at 0x2778 for the loop). Tag dropped: one local holding two values of the same role (a placed-object index), rulings.md "same role" line; lead ruling requested.
## Attempts
2026-12-01 Polishgame13F9D0 sonnet-5-5: a separate last-object local -> fdiff mismatch (register allocation).
2026-12-03 ReReviewC3 opus-5-5: review nohit, tag kept.
2026-12-04 CleanBundleGame6 opus-5-5 (variants.py try): `u32 last` / `s32 last` cursor at 6 declaration positions and both statement orders (10 bodies) -> full=27 each: the deletion block's element pointer moves to a0 and effectNode to a1 with an extra `move a0,a1` before effectNodeDestroy (0x26bc), cursor in v1, groupedStart in a1, count in a2 (24 rows). The shared address candidate exists only with one variable.
## Untried ideas
(none: tag dropped as same-role reuse; if the lead rules it a steer, the separate-local measurements above stand)
## Evidence
frame 0x28; v1 = index * 0xA0 saved at sp+0x1c across effectNodeDestroy (0x26c0/0x26cc).

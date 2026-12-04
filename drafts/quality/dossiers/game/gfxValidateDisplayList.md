# gfxValidateDisplayList (game, src/game/game_6D800.c)
## Sites
game:150403C8:other:60ba4b other: a bare `{ u32 seg; ... }` block in case G_DL closing before the
`addr > K0BASE` test; tag claimed the scope keeps `seg` out of the frame and keeps an `.endb` from
landing after the case's final `b` (flipping the loop-bottom bnezl). REMOVED: no block, `u32 seg;`
declared last at function scope.
## Attempts
2026-11-27/30 Polishgame6D800 sonnet-5-5:high: review/views/names only (no site attempt).
2026-12-03 cleanup Cleanfunc_15040A78 opus-5-5: sweep plain/recipe nohit (no rewrite/removal);
  hand variants (variants.py try, score = diff lines): `u32 seg;` at function scope declared LAST
  (after `s32 error;`), no block -> 0, whole-object fdiff exit 0 (kept); declared first or after
  `addr` -> 18 (frame/home order); block around the whole case with `break;` after `}` -> 2,
  with `break;` inside -> 4; block closing after the if/else (before the depth check) -> 0 (not
  needed); no `seg` local (index expression inline) -> 69.
## Untried ideas
none open (site fixed).
## Evidence
Target 0x138-0x18c: `lw s0,4(s1)` addr, `jal gfxCheckDisplayListCall`, `srl v1,s0,24; andi t1,v1,0xf`
seg, `lui at,0xff; ori` mask inline, `lui at,0x8000; or t5` K0BASE inline; frame 80 bytes with error
homed at 64(sp). A function-scope `seg` declared after `error` takes the same bottom slot a
block-scoped local takes (Q1662, cfe source-order homes Q1149); declared above `error` it moves the
homes (18 lines).

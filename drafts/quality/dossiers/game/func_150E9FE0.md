# func_150E9FE0 (game, src/done/game/game_117490.c)
## Sites
game:150E9FE0:noop-arith:ubd5cd noop-arith: `*(s32 *) (copy + 0x0) = 0;` (m2c zero displacement into the 0x10-byte buffer memcpy'd to result+0x80); folds to the same `sw` displacement as `*(s32 *)copy` (Q0512).
## Attempts
2026-12-04 2026-12-03 continue unit (decomp-lead-4) CleanBundleNoop1 anthropic/claude-opus-5-5: sweep plain found no rewrite for the `0x0` spelling; by hand `*(s32 *)copy = 0;` -> fdiff 0 (whole file).
2026-12-04 same unit, review: parameter rename arg0 -> owner (rename.py local) -> fdiff 0 (whole file), clint uninit 0.
## Untried ideas
a typed record for `copy` (s32 counter reset by func_150EA10C at +0x80, s32 0x11111, f32, f32) in place of the `u8 copy[0x10]` byte-view stores: views stream (review).
## Evidence
`copy` stores and memcpy(result + 0x80, copy, 0x10) via func_10022EC0; func_150EA10C clears the s32 at effect+0x80.

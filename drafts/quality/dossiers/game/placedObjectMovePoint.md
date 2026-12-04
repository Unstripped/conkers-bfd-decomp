# placedObjectMovePoint (game, src/game/game_13F9D0.c)
func_15114348
## Sites
game:15114348:other:872a96 other: `func_15048190(matrix, rotationXDegrees, 1.0, 0.0, 0.0)` double literals. The target materialises the call's axis constants fresh (`mtc1 zero,$f0` at 0x1f08, `lui a2,0x3f80` at 0x1f10, `mfc1 a3,$f0` and `swc1 $f0,16(sp)`) instead of reusing the axes initialisers' 1.0f ($f0 at 0x1e34) and 0.0f ($f20 at 0x1e38). Fixed: integer literals `1, 0, 0` converted by the f32 prototype (Q0426/Q2012).
## Attempts
2026-12-01 Polishgame13F9D0 sonnet-5-5: `1.0f, 0.0f, 0.0f` -> fdiff mismatch.
2026-12-04 CleanBundleGame6 opus-5-5 (variants.py try): `1, 0, 0` -> 0; `1.0f, 0.0f, 0.0f` 11; `axes[0][0], axes[0][1], axes[0][2]` 11; `1.0f, 0, 0` 11; `1, 0.0f, 0.0f` 5. Kept `1, 0, 0` -> whole-file fdiff 0.
## Untried ideas
(none: fixed)
## Evidence
axes stores 0x1e68-0x1e88 from $f0 (1.0f) and $f20 (0.0f); X-rotation call 0x1f08-0x1f1c.

# func_150FF6E0 (game, src/game/game_12C1E0.c)
## Sites
game:150FF6E0:punned-cast:ud2fec punned-cast: `((f32 (*)[6][3])&D_800A2080)[variant][i]` read a 2x6x3 f32 table through a u8-typed extern (no codegen role: a type view only)
(untagged, no key) `(void *)((u32)i * 12 + (u32)arg0)`: integer address arithmetic spelled for the product-first `addu t2,t9,s0` (Q2086)
## Attempts
2026-12-01 continue unit (decomp-lead-2): matched with the pun and the integer address sum (Q2086)
2026-12-04 CleanBundleGame4 anthropic/claude-opus-5-5: sweep plain/recipe: no rewrite; `extern f32 D_800A2080[2][6][3];` (also `[][6][3]`) + `D_800A2080[variant][i]` -> fdiff 0; output as `(Vec3f *)arg0 + i` / `&((Vec3f *)arg0)[i]` / `&((f32 (*)[3])arg0)[i]` -> 1 (`addu t2,s0,t9`, base first); `(f32 *)arg0 + i * 3` -> 12; `i + (Vec3f *)arg0` -> fdiff 0 (index-first sum, Q0813). Kept both. Also the two file-local func_151D4408 declarations given their definition width (u8 arg5): fdiff 0.
## Untried ideas
retype arg0/arg2/arg3 to Vec3f * (proto change; callers game_126BD0.c and func_150FF2D4)
D_800A2050/205C/2068/2074 as f32[3] (12-byte spacing, passed beside the D_800A2080 rows): only address-taken here
## Evidence
D_800A2080 spans 0x800A2080..0x800A2110 (next declared symbol D_800A2110) = 0x90 = 2*6*3*4 bytes; `variant = randomU32() & 1` selects one of 2 rows. Only user in src/.

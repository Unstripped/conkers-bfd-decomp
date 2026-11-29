# characterFlamethrowerUpdate (game, src/game/effects/characterflamethrower.c)
## Sites
none left. Base: 8 untagged punned casts `in[k] = (s32 *)&state->anchorXX` / `out[k] = (s32 *)&local` storing Vec3f addresses into `s32 *in[4]/out[4]` (no codegen role: pointer-array stores).
## Attempts
2026-11-29 H3 H3 anthropic/claude-opus-5-5: sweep (plain/recipe no rewrite); in/out retyped `Vec3f *in[4]; Vec3f *out[4];` (sibling func_151994B8 spelling: `Vec3f *inputs[2]` + `(s32 *)inputs`) -> fdiff 0, uninit 0 (2 pre-existing). Renaming vec280/vec274 flags them NEW UNINIT in clint (name-matched): reverted.
## Untried ideas
file-scope `void func_15145EA4(s32 *, s32 *, s32, s32)` -> real `f32 **` (game_16EE20.c) would drop the call casts here and in func_151994B8 (needs `&anchor.x`-style f32 * arrays in both); names for vec280/vec274 (burst / packet spray targets) once clint uninit matches renames.
## Evidence
call casts (s32 *)in/(s32 *)out exist because of the file-scope s32 * declaration shared with func_151994B8.

# func_151A7D6C (game, src/game/game_1D4E00.c)
## Sites
game:151A7D6C:punned-cast:u271c6 punned-cast: (void **)&vtx to doubleBufferAcquire generic void ** out-parameter; vtx is address-taken and stays in its stack home
game:151A7D6C:other:ecdb9c other (copy-only, pre-existing hidden steer now tagged): self = effect keeps a second copy of effect in s4 (move s4,s3 at 0x454) for the loop bound reload lh 0x12(s4) at 0x9b4
## Attempts
2026-12-04 2026-12-03 continue unit (decomp-lead-4) CleanBundleGame8 anthropic/claude-opus-5-5: u271c6 diagnosed ordinary C per rulings (generic void ** out-parameter; a separate void * out local makes vtx a register in the sibling func_151CF380: 104 rows) -> nohit
2026-12-04 2026-12-03 continue unit (decomp-lead-4) CleanBundleGame8 anthropic/claude-opus-5-5: self alias removed (effect->count in the loop test) -> fdiff 1 (s4 gone, frame 0xc8 -> 0xb8); variants.py scan of that body: no zero (best 90) -> tagged FAKE
## Untried ideas
loop bound read through a differently typed view of the same trail object (Game1D4E00Bolt, D5B2Trail and Game1D4E00Curve describe one record; func_151A7A90 GLOBAL_ASM draft uses the same countOwner alias pattern) (CleanBundleGame8)
permuter on the self-free body (CleanBundleGame8)
## Evidence
0x454 move s4,s3 right after lbu 0x1c(s3); loop latch lh t4,0x12(s4) at 0x9b4; count read before the loop via s3 (lh 0x12(s3) at 0x4a0)

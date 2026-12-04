# func_150EC3D4 (game, src/game/game_119370.c)
## Sites
game:150EC3D4:noop-arith:u0b800 noop-arith: `*(s32 *)((u8 *)arg0 + 0)` read of the word at offset 0; no codegen effect (sweep plain and recipe hits).
## Attempts
2026-12-04 continue unit (decomp-lead-4) CleanBundleGame3 anthropic/claude-opus-5-5: plain `*(s32 *)arg0` -> fdiff 0; then a typed actor view `struct127 *actor = arg0;` with `actor->interaction_state` (offset 0) and `actor->id` (offset 4), m2c temp_v0 renamed model -> variants try 0, whole-object fdiff 0.
## Untried ideas
retype the parameter itself as `struct127 *` (prototype change; no C caller found).
## Evidence
lw at offset 0 then lbu at offset 4 of arg0; the byte is compared with 0xFF, 0..4, 0x28, 0x77: 0..4 are MODEL_CONKER..MODEL_CONKER_VARIANT_4 (enum ModelId, include/types.h), the actor id field of struct127.

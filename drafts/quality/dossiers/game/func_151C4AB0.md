# func_151C4AB0 (game, src/done/game/game_1F1F60.c)
## Sites
game:151C4AB0:noop-arith:u11aab noop-arith: `*(s32 *)((u8 *)arg1 + 0)` m2c offset-0 read of the message's first word (`lw v1,0(a1)` at 0x18)
## Attempts
2026-12-03 continue-unit CleanBundleDone2 claude-opus-5-5: `+ 0` dropped (`from = *(s32 *)message;`), parameters (effect, message, messageType), `temp_v0` -> `state`, redundant m2c casts on already-`u8 *` operands and same-type value casts dropped, byte stores as `state[0x94] = message[9]` -> fdiff 0
## Untried ideas
a typed 0x2D swap-message record (s32 from, s32 to, u8 fromKind, u8 toKind) as a file-scope type (stales the other functions of the file; left)
## Evidence
0x18 `lw v1,0(a1)` loads the first word once; used by the compare at 0x20 (`bnel v1,a2`) and the store at 0x48 (`sw v1,144(v0)`): a field-read local used twice is ordinary C (Q0601, Q2212)
0x14 `addiu v0,a0,272` state pointer; offsets 0x90/0x94 off it (lw 144(v0), sb 148(v0))

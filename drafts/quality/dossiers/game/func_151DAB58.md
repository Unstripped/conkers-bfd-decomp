# func_151DAB58 (game, src/game/game_2062D0.c)
## Sites
game:151DAB58:punned-cast:u320d8 punned-cast: `((u8 *)&arg4)[3]` reads the low byte of the int fifth parameter through its home; taking the address keeps arg4 out of uopt candidates, so the later (u8)arg4 read after the randomU32/randomUnitFloat calls is a fresh lbu, not PREd. BLOCKED on the u8 prototype (include/game_functions.h, header request).
copy-only `mode = (u8)arg4; // FAKE: mode reused ...` other: pre-existing untagged reuse of s32 mode for the arg4 copy and the 0xFF/0 alpha after the 0x3B/0x22 flag byte; an own alpha local scores full=50 under the s32 prototype. BLOCKED with the site above (the u8 bundle removes it).
## Attempts
2026-11-26 PolishFast1 sonnet: review fixed (names).
2026-12-05 continue unit Cleanfunc_1511DF6C anthropic/claude-opus-5-5:
- s32 arg4: first test (u8)arg4 != 0 / arg4 & 0xFF / (u8)arg4 -> full 54/52/84; both (u8)arg4 reads as ternaries -> 64 (alpha local) / 18 (in mode); alpha local copy of (u8)arg4 -> 50; field40 role as a ternary and (u8)arg5 dropped -> 0 (kept in the copy).
- u8 arg4 (shadow header): mode = arg4 copy -> lbu PREd to temp 0x38(sp) (Q0957); u8 local copy -> 85 diff lines; ternaries resource = arg4 ? 3 : 0, mode = arg4 ? 0xFF : 0 -> 0; bare if (arg4) tests -> 0; per-role ternaries for packet.flags, packet.field40, alpha local in mode slot, (u8)arg5 dropped -> whole-object fdiff 0 (header_bundle/game_2062D0.c); 5 caller files fdiff 0 under the shadow.
## Untried ideas
type position as Game2062D0Vector3 * (callers pass f32 *: header + caller change)
## Evidence
lbu t8,0xc3(sp) at +0x34 and lbu v0,0xc3(sp) at +0x1a8: only the low byte of the fifth argument home is read; arg5 likewise lbu 0xc7(sp) at +0x1e0. All callers pass literal 1 for arg4.

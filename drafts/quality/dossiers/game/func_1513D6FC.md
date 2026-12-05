# func_1513D6FC (game, src/game/game_169510.c)
## Sites
game:1513D6FC:dead-store:c2f616 dead-store: part 1 `zs = fabsf(z) / sqrtf(z * z + zy * zy);` ahead of the x arm, dead (div.s and store never executed); its abs.s (+0x8c) and sqrt.s (+0xb0) stay as uopt PRE temps sp+0x2C/sp+0x28 that the z arm reloads at +0x128/+0x12c before its div.s at +0x138. Class: availability (Q0908), not a block split.
game:1513D6FC:dead-store:c2f616#2 dead-store: part 2, same; abs.s +0x1a0 -> sp+0x28, sqrt.s +0x1c0 -> sp+0x24 (zy itself in sp+0x2C), reloaded +0x234/+0x238, div.s +0x244.
(copy-only, key from the final sweep) other: `z = az;` tagged in this unit: removing the copy (part 1 reads az directly) swaps f14/f16 between z and x through part 1 (+0x64..+0x178); computing z itself before the call (az dropped, pad in its slot) gives the same 14.
## Attempts
2026-12-05 continue unit (decomp-lead-5) Cleanfunc_1513D6FC anthropic/claude-opus-5-5: base 0; both dead stores removed 239; replaced (both halves) by unrelated `zs = zy;` 239, `if (1) {}` 289, abs-only `zs = fabsf(z);` 275, sqrt-only `zs = sqrtf(z * z + zy * zy);` 191 -> availability class.
2026-12-05 same: live early named `zabs`/`zlen` in the pad94[2] slots, z arm `zs = zabs / zlen;` 292 (declarations swapped 293); `zlen` only, fabsf in the arm 313; early live quotient into zs with arm-only `zy2 = zy;` 217; zs holding the length, refined in the arm `zs = fabsf(z) / zs;` 295; dead store kept + arm statements swapped 15.
2026-12-05 same: review: part 2 `x = ax;` copy removed (part 2 reads ax directly): fdiff 0 whole object (kept). Part 1 `z = az;` removal 14 (f14/f16 swap), `z = arg3 * cosA;` before the call with az dropped 14 -> tagged FAKE.
2026-12-05 same: reconstruct, natural body (no dead stores, no copies, `x = arg3 * sinA;` after the call) 238; with the `f32 x = arg3; x *= sinA;` copy-then-modify kept 239.
## Untried ideas
- A permuter run on the hack-free base (removal 239) to look for a live statement shape that numbers cfe fabsf temp early (Q2316).
- Lead ruling: the dead computations execute their abs.s/sqrt.s at +0x8c/+0xb0 and +0x1a0/+0x1c0 ahead of the x arm (only the div.s/store are dropped); whether that partial execution qualifies for `// ORIG:` is unruled (rulings require the line s own executed operations).
## Evidence
Frame 0xC0; s0 = out. Part 1: az = arg3*cosA (+0x64, saved sp+0xA4 across func_1510E388), ax = arg2*cosA (+0x58, sp+0xAC). After the call: abs.s f10,f14 +0x8c -> sp+0x2C; zy = z*slopeZ f18 +0x90; sqrt.s +0xb0 -> sp+0x28; x = arg3*sinA f16 +0xb8; x arm +0xd4..+0xfc (xy -> sp+0x8C, xs -> sp+0x88); z test c.eq.s f14 +0x118; z arm reloads sp+0x2C/sp+0x28 at +0x128/+0x12c, stores zy2 sp+0x84, div.s f12 +0x138. Part 2: z = -(arg2*sinA) f18 +0x194/+0x198, zy f2 -> sp+0x2C, abs.s -> sp+0x28 +0x1a0, sqrt.s -> sp+0x24 +0x1c0; x = ax reloaded sp+0xAC +0x1bc; z arm reloads +0x234/+0x238, zy from sp+0x2C +0x220, div.s +0x244.

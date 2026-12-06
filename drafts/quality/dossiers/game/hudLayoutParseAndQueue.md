# hudLayoutParseAndQueue (game, src/game/game_70200.c)
## Sites
game:15042ECC:other:eedbcc other (FAKE -> ORIG): `node->flagsRaw = (node->flagsRaw = flags);` produced the target's two `sb t6,0xC(v0)`.
copy-only: the `default: break;` of the conversion switch (pre-existing, now tagged FAKE): at the join, adds uopt blocks; without it argumentWords and the conversion buffer swap s4/s3.
## Attempts
2026-12-02 Polishgame70200 sonnet: review, plain/recipe nohit.
2026-12-05 CleanlevelAssetsLoad opus: `node->flagsRaw |= 1; node->flagsRaw = node->flagsRaw;` (flags local dropped) -> full=0 (also `= (… |= 1)`, `|= 0`, flags local stored then self-stored); a local stored twice -> 67. Local struct `{ node; pad; finished; pad2; }` + alias `node = local.node` replaced by plain locals `pad2, finished, pad, node` (one node local for every use) -> fdiff 0 (pads keep node at sp+0x48, finished at sp+0x50). `extern u8 D_80085CC4` -> array, the `conversion` pointer local used for every buffer access -> fdiff 0. Empty default removed -> full=12 (s3/s4 swap only); variants.py scan of that body (71 variants, truth/swap/width/declswap/branch) no zero.
## Untried ideas
- the `conversionIndex = -1` loop exits as `break`/flag forms (control flow change, unmeasured).
## Evidence
Target 0x15042ECC: `ori t6,t0,1; sb t6,0xC(v0)` (0x1504317C) and again `sb t6,0xC(v0)` (0x15043180), t0 = the hudLayoutFlags byte loaded at 0x15043158 and stored at 0x15043160 (forwarded, Q2020). Switch bound check `beqz at` to 0x150430D4, the join every case reaches with `b`: the default has no block of its own (stays a steer). node/finished live in sp+0x48/sp+0x50 homes (all s0-s8 in use).

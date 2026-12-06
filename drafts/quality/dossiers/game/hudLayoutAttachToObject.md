# hudLayoutAttachToObject (game, src/game/game_70200.c)
## Sites
game:150432CC:other:c0f68b other (FAKE -> ORIG): `hudLayoutFlags = (hudLayoutFlags |= 1);` produced the target's two `sb t8,0(v0)`.
## Attempts
2026-12-02 Polishgame70200 sonnet: review, plain/recipe nohit.
2026-12-05 CleanlevelAssetsLoad opus: `hudLayoutFlags |= 1; hudLayoutFlags = hudLayoutFlags;` -> full=0 (also `|= 0` second statement, `a = a = a | 1`); a u8 local stored twice -> 6. Kept the blood.c `*p = *p;` spelling with `// ORIG:`.
## Evidence
Target 0x150432CC: `lbu t6,0(v0); ori t8,t6,1; sb t8,0(v0)` (0x150432E0) and again `sb t8,0(v0)` (0x150432E4): the global is stored twice (Q2020).

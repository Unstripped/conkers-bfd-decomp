# func_151BD43C (game, src/game/game_1E9A30.c)
## Sites
game:151BD43C:other:3c164d other (removed): `u8 *obj = emitter->owner; // FAKE` read once for the `obj[0x74] & 0xF` test; now `Game1E9A30Actor *actor; actor = emitter->owner; if ((actor->field74 & 0xF) != 0xF)`. The named local gets v0 (`lw v0,0x1c(s0)` 0xee0, `lbu t6,0x74(v0)` 0xeec) and its frame word.
## Attempts
2026-12-01 Polishgame1E9A30 claude-sonnet-5-5: review nohit (fake=1).
2026-12-02 Cleanfunc_151BE0AC claude-opus-5-5 (variants.py try): no local, `emitter->owner[0x74]` -> full=114 (frame 0xb8 -> 0xb0); no local + `s32 pad;` -> full=79 shape 0 (owner in t6, every temp shifts); declaration + separate assignment -> 0. Kept the local as ordinary C (Q0601: a local holding one field read for use; the later `emitter->owner` reads are real reloads, see Evidence), typed: Game1E9A30Emitter.owner u8 * -> Game1E9A30Actor *, Game1E9A30Actor pad3C carved into pad3C[0x38] + u8 field74 + pad75 (size/offsets kept); the seven `*(f32 *)(emitter->owner + 0x14..0x1C)` / `emitter->owner[0x3B]` byte views became `emitter->owner->position.x/y/z` / `->id`; `spawned` typed Game1E9A30ParticleNode * (`&spawned->scale`, `&spawned->owner` for `+ 0xA8`/`+ 0xB0`). fdiff 0.
## Untried ideas
none needed (no site left).
## Evidence
emitter in s0 (`lw s0,0xcc(sp)` 0xec8); owner reloaded for every later use: `lw t1,28(s0)` 0x10dc, `lw t2` 0x10f0, `lw t3` 0x1104, `lw t4` 0x1148, `lw t5` 0x1150, `lw t8` 0x1160, `lw t9` 0x116c, `lw t0` 0x1178.

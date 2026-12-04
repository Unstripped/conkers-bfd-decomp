# func_15155CFC (game, src/game/game_182C30.c)
## Sites
game:15155CFC:other:9c741c other (fixed): constant local `scale = 2.25f` (tag claimed inline 2.25f scores 42); the value is rematerialised `lui at,0x4010; mtc1 at,$f2` at 0x660 either way, only its home word (between state and angle) positions angle (sp+0x5C) and height (sp+0x54)
## Attempts
2026-12-04 2026-12-03 continue unit CleanBundleGame9 anthropic/claude-opus-5-5: literal 2.25f x3 with no local -> 9; literal with the unused `f32 scale;` kept, or `s32`/`f32 pad` in its place -> 0; `f32 scale = 2.25f;` initialiser -> 0; actor pointer local `u8 *actor = actors + index * 0x32C` (assigned at the top of the if-block, used for all four actor reads, func_1515589C idiom) in the freed word -> 0 (declared first or in scale's place; after height -> 4; assigned before the if -> 26); whole-file fdiff 0
## Untried ideas
type actors (struct127 view of the 0x32C-byte actor) and the effect's two matrices at +0x18 (Game182C30Effect pad18[0x80], record reached by every function) (review)
## Evidence
frame 0x68; 0x5E4 addu v1,t8,t9 actor pointer, spilled sw v1,0x3C(sp) at 0x640 and reloaded at 0x65C; 0x63C swc1 $f12,0x54(sp) height; 0x64C swc1 $f4,0x5C(sp) angle; 0x660 lui at,0x4010; mtc1 at,$f2; three swc1 $f2 at 0x688/0x690/0x694

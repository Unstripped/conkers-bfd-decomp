# actorJointPointWithinAngle (game, src/game/game_64120.c)
## Sites
game:15037698:other:e1897a/a66f8b/24bb87 (base) `s32 padN; // FAKE: frame`: three unused frame words sp+0x30/0x2C/0x28 below elevation (0x34); now one untagged `s32 pad[3];`
game:15037698:do-while0:e9a088 `do { ... } while (0)` around `second = ...` and the w-column stores: ends the uopt block after the stores so the 20-variable-load cut (Q0556) does not fall between `x = ...` and the call; keeps x in $f0 (adjsave 2.0, one block) and pointX in $f14
## Attempts
2026-11-29 2026-11-29b Cleanfunc_150380C0 anthropic/claude-opus-5-5: pads -> untagged `s32 pad[3]` -> fdiff 0; no pads 26 lines (frame 0x58)
2026-11-29 2026-11-29b Cleanfunc_150380C0 anthropic/claude-opus-5-5: wrapper removed 12 lines (pointX f12, x f14); nested block with block locals 20; if (matrices != NULL) nesting 21; chain stores (with/without wrapper) 30/30; first after the NULL test 30; delta before basis 58; `f32 (*matrices)[16]` local in a pad slot with/without wrapper 4/87 (second address hoisted above the bnez); matrices + first after the test 4/87/87
## Untried ideas
permuter on the wrapper-free body (hack-free weights, 900 s) (brief)
a statement form that adds one counted variable load before the end of delta[2] (cut before x instead of after it), if a natural one exists (Q0556, Q1680)
retire the D3S_ACTOR_MATRICES wrapper (D_800CC4A4 = actors + 0x1D4) by typing Game64120Record +0x1D4 as the joint-matrix pointer; touches func_1503A60C and func_1503A678 (`output` / Game64120Motion views) (review)
## Evidence
frame 0x68: ra 0x1C; angle 0x38 (a0 = sp+0x38 at 0x37760), elevation 0x34 (a1 = sp+0x34 at 0x3776C); basis stores 0x48/0x4C/0x50 (0x37754-0x37770, never read); delta 0x54/0x58/0x5C; pointX homed at 0x74 across the jal (0x37800/0x37824); nothing addresses sp+0x20..0x33
0x3769C `mtc1 a3,$f14` pointX; 0x377D0 `mfc1 a2,$f0` x; 0x377F4 `mfc1 a3,$f2` y; z `$f12` -> sp+0x10 at 0x37818
uopt -l5 (wrapper removed): {794|0} x live bb 4 + 5, adjsave 1.0; with the wrapper live bb 6 only, adjsave 2.0

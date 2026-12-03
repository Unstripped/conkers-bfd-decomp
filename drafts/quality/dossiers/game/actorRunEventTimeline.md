# actorRunEventTimeline (game, src/game/game_981E0.c)
## Sites
game:1506AD30:punned-cast:u66f8f `D_800D1874 = *(f32 *)&commandArg;`: not a codegen steer; the target stores the event parameter to commandArg and reads the same word back as a float. BLOCKED: needs commandArg as a shared union { s32; f32 } (declared extern s32 in 10 src files; types stream).
## Attempts
2026-12-02 2026-12-02 continue unit Cleanfunc_1506B3B8 anthropic/claude-opus-5-5: sweep plain/recipe nohit; reading the parameter as f32 from the event would load lwc1 8(v1), the target loads 0(s3) = &commandArg
## Untried ideas
commandArg union type in a shared header once the types stream owns the command globals.
## Evidence
0x108 lw t1,8(v1) (event parameter); 0x110 sw t1,0(s3) (commandArg); 0x114 lwc1 $f8,0(s3); 0x118 swc1 $f8,0(s5) (D_800D1874).

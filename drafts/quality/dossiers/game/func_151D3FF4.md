# func_151D3FF4 (game, src/game/game_200930.c)
## Sites
game:151D3FF4:punned-cast:u8f864 punned-cast: `(u8 *)&particle` passed the file-local Game200930Particle to lightEffectCreate (real parameter GameLightDescriptor *).
## Attempts
2026-12-02 continue-unit(decomp-lead-3) Cleanfunc_151D40D4 anthropic/claude-opus-5-5: local retyped to GameLightDescriptor, lightEffectCreate declaration given its real parameter type -> fdiff 0.
## Untried ideas
none
## Evidence
descriptor bytes sb sp+0x48/0x49, sh sp+0x4A, sb sp+0x4C (0x151D400C-0x151D4034); a0 = sp+0x48 at 0x151D40A4.

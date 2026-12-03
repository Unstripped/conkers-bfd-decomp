# func_150D2D6C (game, src/done/game/game_FFBA0.c)
## Sites
game:150D2D6C:punned-cast:ub254c punned-cast: `(void **)&vertices` to the generic doubleBufferAcquire void ** out-parameter; ordinary C per rulings
## Attempts
2026-12-02 continue unit Cleanfunc_1506AB7C anthropic/claude-opus-5-5: diagnosed; &result + copy would swap the homes (sp+0x94 is the walked cursor) -> nohit (body left byte-identical so the key holds)
## Untried ideas
none (ordinary C); rename arg0/arg1 -> beam/cameraIndex in a names pass (re-keys the site)
## Evidence
0x6a8 addiu a3,sp,148; 0x6ac lw v0,148(sp); 0x6b8 sw v0,144(sp); vertices++ stores sw 148(sp) at 0x904/0x980/0x9f8; 0xa74 lw v0,144(sp)

# soundFrameUpdate (main, src/main/init_EB00.c; was func_80011BB8)
## Sites
main:80011BB8:punned-cast:ua5017 punned-cast: `((u16 *)&D_80041F54)[1]` for func_80017780(1, ...) beside a plain `D_80041F54` for func_80017780(0, ...)
## Attempts
2026-11-29 H4 lead-measure.H4 claude-opus: plain `D_80041F54` (hit _29) -> fdiff 0; hit _30 bare D_80041F61 test not needed
## Untried ideas
none
## Evidence
both calls load lhu aN,2(D_80041F54) (Q0594)

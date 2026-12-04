# recordCreate (game, src/game/game_36680.c)
## Sites
game:1500AF08:other:812ffb other: no-op + jitter - jitter in the scale computation; ORIG now (the target executes it)
## Attempts
2026-12-03 continue unit (decomp-lead-4) CleanBundleGame7 anthropic/claude-opus-5-5: plain remainder + 0x100 -> fdiff 1 (addu/subu pair missing, function 8 bytes shorter); retagged ORIG
## Untried ideas
none
## Evidence
div zero,v0,a3 / mfhi t8 at 0x1500B070; addu t2,t8,a3 at 0x1500B07C; subu a0,t2,a3 at 0x1500B084; addiu a0,a0,0x100 at 0x1500B08C

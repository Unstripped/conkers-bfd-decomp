# func_151DC6A0 (game, src/done/game/game_209B50.c)
## Sites
game:151DC6A0:punned-cast:d5ae03 (base ub7023) punned-cast: one *(u8 *)&arg1 read keeps u8 arg1 in its home, each use reloads lbu 0x87(sp)
## Attempts
2026-11-29 H5 H5 anthropic/claude-opus-5-5: u8 arg1 (definition + in-file declaration) plain uses -> 20+ rows (lbu v0,0x87(sp) at 0x44 CSEd)
2026-11-29 H5 H5 anthropic/claude-opus-5-5: K&R u8 definition + K&R declaration -> same rows
2026-11-29 H5 H5 anthropic/claude-opus-5-5: u8 arg1 + one pun at the first use -> 0
## Untried ideas
none beyond the 12BD10 twin
## Evidence
target lbu t2,0x87(sp) at 0x44 and a reload before every call

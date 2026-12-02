# eepromWriteBlock (game, src/done/game/game_20A990.c)
## Sites
game:151DD4E0:punned-cast:u80146 punned-cast: (u16 *)&sdata passed a local status struct to eepromQueryType(u8 *, u16 *)
game:151DD4E0:punned-cast:ub9747 punned-cast: same cast in the CONT_EEPROM_BUSY poll loop
## Attempts
2026-12-01 2026-12-01: cleanup Cleanfunc_150CDCF4 Cleanfunc_150CDCF4 anthropic/claude-opus-5-5: sweep plain/recipe -> no rewrite; eepromQueryType second parameter retyped SDK OSContStatus * (PR/os_cont.h), sdata declared OSContStatus -> fdiff 0; review: SDK constants, shared Game20A990EepromPacket -> fdiff 0
## Untried ideas
queue parameter as OSMesgQueue * (needs the game_20A3A0.c caller declaration and cast)
## Evidence
eepromQueryType stores type (sh) at +0, status (sb) at +2, errno (sb) at +3 of its second argument and returns errno

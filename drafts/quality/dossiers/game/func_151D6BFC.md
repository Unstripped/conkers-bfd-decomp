# func_151D6BFC (game, src/done/game/game_203E20.c)
## Sites
game:151D6BFC:punned-cast:u589db (base uf5b05) punned-cast: (u8 *)&work.label passes the stored text word to the u8 *text parameter of func_150CFF10; no steer (ruled ordinary: type-correct pointer conversion that emits no code).
## Attempts
2026-12-03 2026-12-02 Cleanfunc_151CEC10 claude-opus: u8 text[4] label record copied by struct assignment from extern D_800AB250 -> fdiff 1 (swl t2,0x38(sp)/swr t2,0x3b(sp) for the target sw t2,0x38(sp) at 0x3fc); s32 label + (u8 *)&work.label -> fdiff 0 (kept); Game203E20Copy3 -> Vec3f position/D_800A5480 and owner prototypes for effectModelSpawn/func_150CFF10 -> fdiff 0.
## Untried ideas
Header move of GameFD1D0State (game_FD1D0.c) would type object and retire *(void **)(object + 0x48) (= text.state); flagNodeData node record (game_C8950.c) for *(s32 *)(state + 0x64).
## Evidence
D_800AB250 = 35 30 30 00 ("500", game.data.bin); lw t2,%lo(D_800AB250) at 0x3f0, sw t2,0x38(sp) at 0x3fc; work at sp+0x38 (label), payload at sp+0x3c; a1 = sp+0x38 at 0x4b4 for func_150CFF10; func_10022EC0(object->text.state, &work.payload, 0x10) copies the payload into the handler state (stateSize 0x10).

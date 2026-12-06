# lookupResourceDependencies (game, src/game/game_C9EC0.c)
## Sites
game:1509D08C:other:015928 other (removed): base-first element address addu v1,v0,t7 at 0x1509D0A0 (bnez delay slot), address kept in v1, header in a0, reloads lw a0,8(v1) at 0x1509D104/0x1509D11C after the out-parameter stores.
## Attempts
2026-12-02 PolishgameC9EC0 sonnet-5-5: &table[slotIndex], table + slotIndex swap the addu operands.
2026-12-05 continue unit (decomp-lead-5) CleanC9EC0 opus: slotIndex + table 1 row (offset-first); slot = &table[slotIndex + 1] 22 rows; RESOURCE_HEADER macro with a header local and hand re-reads 14 rows (v1/a0 swapped); ResourceTable view with header local 14; header local only for the NULL test 25; header local for the NULL test plus count 8-10; no slot and no header local, RESOURCE_HEADER(table, resourceIndex)->f at every use 0 (KEPT: uopt PRE inserts the reloads, Q0887). fdiff 0.
## Untried ideas
none needed.
## Evidence
Target 0x1509D08C: lw v0,loadedResourceTable; sll t7,a1,3; bnez v0 / addu v1,v0,t7; lw a0,8(v1) null test; lw t9,8(a0) for dependencies[0]; reloads lw a0,8(v1) after each store arm.

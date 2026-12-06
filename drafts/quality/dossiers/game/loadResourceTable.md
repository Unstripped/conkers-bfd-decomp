# loadResourceTable (game, src/game/game_C9EC0.c)
## Sites
game:1509CF28:other:eddc34 other (removed): header pointer read for the dependencyCount update; target IV t2 starts at base (move t2,v1 at 0x1509CFB4, scheduled after li a1,8 at 0x1509CFA4) and loads lw v0,8(t2) at 0x1509D010 ((index - 1) * 8 IV, +8 displacement), separate from the fixup IV a1 = index * 8 (displacement 0) on the reloaded global.
## Attempts
2026-12-02 PolishgameC9EC0 sonnet-5-5: base[index].header, (base + index - 1)[1], byte-offset respellings: mismatch.
2026-12-05 continue unit (decomp-lead-5) CleanC9EC0 opus: base used as cursor (base++, ++base, base[1] with base++ at end or in for-increment) 22 rows (frame 0x50 -> 0x48); separate cursor slot = base before loop 8 rows; for-init cursor (index = 1, slot = base) + slot++/slot[1]/(++slot), slot declared last 2 rows (move t2,v1 before li a1,8: for-line tie, Q2255), other decl orders 8-16; (base + index)->header 26; loadedResourceTable[index].header 38; ((ResourceSlotPair *)&base[index - 1])->next.header 27; entries = base + 1 / &base[1] then entries[index - 1] 2 rows; ResourceTable {info; entries[1]} view with base->entries[index - 1] 0 (needs a (ResourceTable *) cast); RESOURCE_HEADER(base, index - 1) accessor macro 0 (KEPT, macro shared with lookupResourceDependencies); macro also in the fixup loop 41 rows (fixup must index slots). fdiff 0.
## Untried ideas
none needed.
## Evidence
Target: fixup IV li a1,8 (0x1509CFA4), addu t7,t6,a1 off the reloaded loadedResourceTable; header IV move t2,v1 (0x1509CFB4), lw v0,8(t2) (0x1509D010), addiu t2,t2,8 (0x1509D020).

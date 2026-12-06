# soundOwnerSetPrimaryVolume (main, src/main/init_EB00.c)
## Sites
main:8001091C:punned-cast:ua3d08 (removed 2026-12-05): (s32)((u32 *)&value)[0] address-took value so the soundSetParam argument reloads its home.
## Attempts
2026-11-27/12-03 PolishmainEB00(b): review only.
2026-12-05 continue unit CleanEB00 claude-opus: plain value -> full=1 (move a2,t6 at 0x1E6C); variants scan of the plain form: truth/swap/elem/width all >= 1, branch 18; nested ifs, if/else for the index result, handle local, record pointer local -> 1; early-return guard `if ((value == 0) || (owner->field0 == 0)) return;` (also split guards, nested value test with field0 return) -> fdiff 0.
## Untried ideas
none.
## Evidence
value memory-resident: sw a1,0x1C(sp) at 0x1E24, lw t6 at 0x1E2C (test), lw a2 at 0x1E6C (soundSetParam), lw t0 at 0x1EA4 (valueC store).

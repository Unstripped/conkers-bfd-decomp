# soundUpdateRecords (main, src/main/init_EB00.c)
## Sites
main:80011624:goto:u5f967(#2,#3,#4) (base): gotos to the loop tail, now continue in a for loop.
main:80011624:punned-cast:u6dbe5/u5f4db (base): (s32 *)&volume, now s32 volume.
main:80011624:other:3bc510 (removed 2026-12-05): byte-pointer record sum for the base-first addu s0,t7,s8 at 0x2B9C; now direct records[index].f accesses (no record local).
main:80011624:other:56e922 (removed 2026-12-05): integer callback record address for the separate IV s8 (addu a0,s8,t9 at 0x2D80); now &records[index].
## Attempts
2026-11-29 hack-stream H2 claude-opus: for + continue keeping offset as a for-init/increment variable -> 0 text diff lines but offset is set before the guard (score 0, fdiff 1); offset inside the body -> frame 208; record = &records[index] + callback(record) -> frame 192 and s0 reuse; pitch.bits passed directly -> lw a2,156(sp) scheduled after the compare; dedicated bits local at other positions -> frame grows; final: for + continue, pitchBits in the old offset slot, two tagged spellings -> fdiff 0.
2026-12-05 continue unit CleanEB00 claude-opus: record local dropped, every access records[index].f, callback(&records[index]) -> full=53 without a frame word in record's slot, full=2 with `s32 pad;` (t7/t8 swapped at 0x2ECC), plus fxmix != ((field22 & 0x80) | field23) -> fdiff 0. Field23-first compare with swapped != operands -> 2.
2026-12-05 CleanEB00: `temporary` (bus selector, then doppler approach delta) split into `bus` (temporary's slot) + `approach` (top slot, replacing pad) -> fdiff 0; approach block-scoped -> 61; approach after bus at the top with pad -> 61; without pad -> 11 (pan 0xBC -> 0xC0).
2026-12-05 CleanEB00: loop-head flag tests on the flags local (`flags & 0x80`, `flags & 0x1000`) with the RMW `records[index].flags &= ~0x1000` -> fdiff 0; all through the local (`records[index].flags = flags & ~0x1000`) -> 6 (lw s1 directly, no v0 copy); flags assigned after the tests -> 3 (move s1,v0 leaves the first delay slot); assignment-in-test variants 0/6.
2026-12-05 CleanEB00: (u16)volume/(u8)pan dropped at the soundStart call (prototype converts) -> 0; block-scoped f32 func_80019AB0(s32) removed -> 3 (kept, ordinary block-scoped prototype); pitchBits inlined -> 3 (pad) / 5.
## Untried ideas
none for the removed sites.
## Evidence
Three induction variables: s6 index, s0 record (ixa base-first start addu s0,t7,s8 at 0x2B9C), s8 index * 48 (callback, mpy;add offset-first addu a0,s8,t9 at 0x2D80); records memory-resident (home 200(sp)), end at 212(sp); frame 200 with locals from 0xC4 down in declaration order (approach 0xC4, flags 0xC0, pan 0xBC, bus 0xB8, volume 0xB4, ...). One flags load lw v0,16(s0) at 0x2BA0 copied to s1 (move s1,v0 at 0x2BAC) while the 0x80/0x1000 tests and the clearing store use v0.

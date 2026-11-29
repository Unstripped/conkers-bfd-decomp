# soundUpdateRecords (main, src/main/init_EB00.c)
## Sites
main:80011624:goto:u5f967(#2,#3,#4) (base): gotos to the loop tail, now continue in a for loop.
main:80011624:punned-cast:u6dbe5/u5f4db (base): (s32 *)&volume, now s32 volume.
main:80011624:other:3bc510 (copy): byte-pointer record sum (base-first addu at 0x2B9C).
main:80011624:other:56e922 (copy): integer callback record address (separate IV s8, addu a0,s8,t9 at 0x2D80).
## Attempts
2026-11-29 hack-stream H2 claude-opus: for + continue keeping offset as a for-init/increment variable -> 0 text diff lines but offset is set before the guard (score 0, fdiff 1); offset inside the body -> frame 208; record = &records[index] + callback(record) -> frame 192 and s0 reuse; pitch.bits passed directly -> lw a2,156(sp) scheduled after the compare; dedicated bits local at other positions -> frame grows; final: for + continue, pitchBits in the old offset slot, two tagged spellings -> fdiff 0.
## Untried ideas
A record pointer walk (record++) beside the index, with the callback taking &records[index].
## Evidence
Three induction variables: s6 index, s0 record, s8 index * 48 (callback); frame 200.

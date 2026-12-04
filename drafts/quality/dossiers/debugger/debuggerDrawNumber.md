# debuggerDrawNumber (debugger, src/done/debugger/debugger_0000.c)
## Sites
debugger:16001044:punned-cast:u2c29d punned-cast: `*(s32 *)&copy = value;` writes the u32 argument's bits into the f32 local `copy` (home sp+0x6C) so `(f64)copy` reads them back as a float (removed: union local)
## Attempts
2026-11-28 debugger_0000 polish anthropic/claude-sonnet-5-5: review nohit (casts=1)
2026-12-03 Cleandebugger0000 (decomp-lead-4 continue unit) anthropic/claude-opus-5-5: sweep plain nohit, recipe nohit (fresh)
2026-12-03 Cleandebugger0000: `copy = *(f32 *)&value;` (pun moved onto the argument) -> variants try full=57 (value leaves $s2 for its home slot)
2026-12-03 Cleandebugger0000: `union { u32 bits; f32 value; } copy; copy.bits = value; ... (f64)copy.value` -> variants try text=0, whole-file fdiff exit 0 (kept)
2026-12-03 Cleandebugger0000: same union with the f32 member first -> variants try text=0 (member order irrelevant)
## Untried ideas
none left: the site is gone
## Evidence
Target case 2 (mode == 2): `sw s2,0x6C(sp)` at 0x16001224 (bnezl delay slot) and at 0x1600124C stores the raw argument bits to the local home;
`lwc1 $f4,0x6C(sp)` at 0x16001250 reloads them as a float, `cvt.d.s $f6,$f4` at 0x1600125C, `sdc1 $f6,0x10(sp)` at 0x16001270 passes the double.
A memory-resident union gives exactly this store/reload pair (Q2192 pattern; Q0984 for the pun form).

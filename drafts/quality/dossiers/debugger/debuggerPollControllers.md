# debuggerPollControllers (debugger, src/done/debugger/debugger_0000.c)
## Sites
debugger:16001700:punned-cast:udff00 punned-cast: `cursor = (u32 *)D_80042A10; end = (u32 *)&D_80042A50;` word views of a `u8[]`-declared PIF RAM buffer (0x40 bytes at 0x80042A10) and of the next variable (D_80042A50, the last-command byte) as its end address; v0 = 0x80042A10 and a0 = 0x80042A50 for the sltu fill loop (removed: retype)
## Attempts
2026-11-28 debugger_0000 polish anthropic/claude-sonnet-5-5: review fixed (casts=1)
2026-12-03 Cleandebugger0000 (decomp-lead-4 continue unit) anthropic/claude-opus-5-5: sweep plain nohit (no rewrite), recipe nohit (no removal)
2026-12-03 Cleandebugger0000: `extern u32 D_80042A10[16];` (both file-scope declarations; the second, redundant one deleted), `cursor = D_80042A10; end = &D_80042A10[16];`, readers `u8 *ptr = (u8 *)D_80042A10;`, PackReadRequest `D_80042A10[i] = 0; D_80042A10[15] = 1;` -> fdiff exit 1 relocation-equivalent, `--reloc-ok` exit 0 (kept)
2026-12-03 Cleandebugger0000: also `D_80042A4C = 0;` -> `D_80042A10[15] = 0;` (retire split label) -> mismatch: uopt reuses the a1 = &D_80042A10 argument address (`sw zero,0x3c(a1)`), target keeps its own `lui at,%hi(D_80042A4C)` / `sw zero,%lo(D_80042A4C)(at)` at 0x160017A8/0x160017B0 (D_80042A4C stays)
2026-12-03 Cleandebugger0000: LAYOUT evidence re-measured after the retype: split onto two lines swaps only addiu v0 (cursor) and addiu a0 (end) at 0x1600178C/0x16001790; one-line swapped order moves all four lui/addiu rows; same profile as the base spelling (split 2 rows, swapped 3 rows)
2026-12-03 Cleandebugger0000: `(u32)func_10024770()` no-op casts (u32 return) dropped -> same score, fdiff --reloc-ok exit 0
## Untried ideas
a `struct { u32 ramarray[15]; u32 pifstatus; }` view so `pifstatus = 0` replaces the split label D_80042A4C (needs the fill loop and PackReadRequest i<16 loop over the whole struct: casts again; not tried)
## Evidence
Fill loop: `lui v0,%hi(D_80042A10)` 0x16001784, `lui a0,%hi(D_80042A50)` 0x16001788, `addiu a0,a0,%lo(..)` 0x1600178C, `addiu v0,v0,%lo(D_80042A10)` 0x16001790,
`li v1,0xff`, loop `addiu v0,v0,4` / `sltu at,v0,a0` / `bnez` / `sw v1,-4(v0)` (0x16001798-0x160017A4): an end-address pointer loop (ordered sltu).
Raw-word proof (.scratch/Cleandebugger0000/rawword_proof.txt): only 0x178c differs: `24840000` R_MIPS_LO16 D_80042A50 vs `24840040` R_MIPS_LO16 D_80042A10 (+0x40), HI16 word 3c040000 equal: both resolve to 0x80042A50.
Symbols: config/game/us-sdk.ld places libultra controller.o .bss at 0x80042A10 (0x90 bytes) and names __osContLastCmd = 0x80042A50, __osMaxControllers = 0x80042A51.

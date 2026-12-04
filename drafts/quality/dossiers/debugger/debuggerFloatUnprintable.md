# debuggerFloatUnprintable (debugger, src/done/debugger/debugger_0000.c)
## Sites
debugger:16001A6C:punned-cast:u42a83 punned-cast: `s32 bits = *(s32 *)&value;` reads the f32 parameter's bit pattern through its caller home slot 0(sp) (now `// ORIG:`)
## Attempts
2026-11-28 debugger_0000 polish anthropic/claude-sonnet-5-5: review nohit (casts=1)
2026-12-03 Cleandebugger0000 (decomp-lead-4 continue unit) anthropic/claude-opus-5-5: sweep plain nohit, recipe nohit (fresh)
2026-12-03 Cleandebugger0000: `union { f32 value; s32 bits; } number; number.value = value; bits = number.bits;` -> variants try full=11 (adds an own frame for the union instead of the caller home slot)
2026-12-03 Cleandebugger0000: `((union { f32 f; s32 i; } *)&value)->i` -> variants try full=0, rejected: the same pun through a union pointer cast
2026-12-03 Cleandebugger0000: `// ORIG:` on the pun (Q0984): fdiff exit 0
## Untried ideas
none: the f32 parameter is proven (swc1 $f12) and the bits travel through its home slot; no non-pun C spelling reads a parameter home with lw without a frame
## Evidence
Leaf without a frame: `swc1 $f12,0(sp)` at 0x16001A6C stores the float argument to its caller home slot; `lw a0,0(sp)` at 0x16001A70 reloads the raw bits;
`sll t6,a0,1` at 0x16001A74 tests bits << 1; `and v0,a0,at` (at = 0x7F800000) at 0x16001A88, `sra t7,v0,23` at 0x16001A8C.
No caller in C (proto include/proto/debugger/debugger_0000.h only).

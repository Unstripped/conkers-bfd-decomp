# Tag rulings (ordinary C, steer, ORIG, LAYOUT)

Single source for whether a construct in matched C is ordinary C (untagged), a steer (`// FAKE`), source
layout (`// LAYOUT:`) or original behaviour (`// ORIG:`). Workers apply it before tagging, the lead at merge
(SKILL §5.6). Session close adds new rulings here (SKILL §6 step 5): replace or merge text, cap 150 lines.

## Ordinary C (untagged, even as the only match)

- a load-bearing guard `continue`/`break`
- a one-path store
- an index loop over a global table
- one quantity refined in place
- an assignment in a test whose values the target uses
- one macro for every recomputation
- function-local statics
- a selector local at its use, also at a narrow unsigned width when the target computes and tests that exact value
  (an `andi` and a branch on it); width sensitivity alone is no swap
- a local holding one field read for use, used one or more times (Q0601): a single-use read-modify-write copy whose field the target
  loads once and uses (`flags = p->flags; p->flags = flags | 4;` with one load, one `ori`, one store)
- a pointer local to a global used for EVERY access, also block-scoped to an element (offset-first `addu`)
- a per-role local in a dropped local's or pads' slot
- one local holding two values of the SAME role, each a real value the target uses (one divisor for two divisions, Q0896; a
  display-list cursor holding the list start, then the command pointer, func_150C7C90; a parameter reused as a second index into
  the same array, placedObjectDelete: one address register serves both uses); unrelated roles are a steer (below)
- a loop counter reused by a later loop that reinitialises it, consecutive or not, no other role folded in, the then-unused local
  deleted (pad only if the frame needs it) (Q1224)
- a one-case selector switch (case value + default) on a mode/selector byte the codebase switches on elsewhere, adding no compare
  beyond the target's single test
- declaration order chosen for the frame
- a subject-first symmetric `==` of two fields in fresh view-retype code
- bare truth tests
- a flag's natural unsigned type
- a mask written at its field's width
- a byte-view local used for every offset access beside the typed pointer
- a constant-valued local the target converts or uses at run time in a way no literal reproduces (Q0814:
  `li`/`mtc1`/`cvt.s.w`, every literal folds to `lui`)
- `/ 2.0` where the file family halves that way and `* 0.5` fails.
- a pointer-sum operand order the target's offset-first `addu` proves (Q0813).
- element access through a pointer sum, `(p + i)->m` (ffea265c), and index-first `i + (T *)base` when the target's product-first
  `addu` proves the order
- a packed-word union variant over s16 halves for a word the writer stores whole (Q2018)
- a cast whose conversion the target executes (a `cvt.*` it performs, an unsigned fixup, a value converted into a narrower field),
  never `// ORIG:` either
- a value recomputed into the same local where the file spells it that way elsewhere (uopt CSEs it); a textbook expression
  with a single-use call inline (a lerp `a + (b - a) * t`)
- `(void **)&typed` passed to a really generic `void **` out-parameter (callers pass different pointee types, or an SDK-style
  `void **`/`OSMesg *` API); if every caller passes the same pointee type, retype the callee's parameter (proto path) instead.
  A width/view respelling attached to the result keeps its own ruling
- a bare `{ }` block around real statements whose only declaration is a local, a block-scoped callee prototype or a block-scope
  `extern` of a global only that block uses (func_150D6730) (a plausible source idiom; extends Q1836); an empty block, or one with
  no declaration kept only for its `.bgnb`/`.endb`, stays a steer
- a typed view of a `void *` parameter used for EVERY access: a typed local (`T *obj = arg;`, its own register, Q2242), or per-arm
  typed views of a `void *` message in a dispatch switch, each used for every access in its arm (game_1FFF60, effects/light.c)
- a type-correct pointer conversion that emits no code (`(u8 *)&word` passed to a `u8 *` parameter where the target stores the
  word and passes its address); casts are never `// ORIG:`
- a union `{ s32 handle; T *data; }` over one field only when the code shows the field holds both kinds (a writer stores the
  handle and a resolver the pointer, or readers use it as both, in matched C or target asm), cited in an evidence comment on the
  union; a union that exists only to get two differently-typed loads is a respelled pun, `// FAKE` (game_F3270, 2026-12-05)
- an accessor macro with a built-in index offset (`(t)[(i) + 1].header`) only when the table's entry 0 really is a non-entry
  header (count/descriptor; entries 1-based in the data), the data/asm evidence in a comment on the macro; if entry 0 is an
  ordinary entry and the offset only shapes the induction variable, `// FAKE:` on the macro (game_C9EC0, 2026-12-05)

## Steers (keep `// FAKE`)

- A respelling that replaces a pun but was chosen for codegen keeps its tag (Q0816).
- a trailing/`else` continue
- an empty `default:`
- a dead clamp keeper
- any other constant-valued local
- a redundant alias (a second copy of a value already in a local: a swap needing one is rejected), also a cursor copy of a parameter
  that is never read again
- a fully dead declaration default (every path stores the local before any read, the default returns), also when `= 0` matches too:
  Q0795 covers only initialisers live on some path
- a value cast chosen for codegen, also as the result cast of a one-recomputation macro: ordinary only when dropping it changes
  the computed value for some reachable input
- an operand-order/width/view respelling
- a one-case `switch` without `default` written for an `if` only to add a CFG node (func_1516A7B0: no compare beyond the `if`'s,
  the node keeps out-parameter addresses out of saved registers, Q2222); the selector switch above stays ordinary
- a single-use local whose only effect is a frame word (copy-propagated; `{ s32 _g; }` there matches too: a pad).
- a local reused for an UNRELATED role whose value never reaches its own home (a sine used from `$f0`, a flag sharing a
  loop counter's register, one slot as several unrelated quantities); never `// ORIG:` (2026-12-03: game_2DF70 retagged)
- a width respelling plus a no-op value cast
- a buffer/array size changed to free a frame word: ordinary C only with a proof from the code (not game data) that every write fits
  (every caller's argument and every write index below the new size); otherwise rejected as a behaviour change

## ORIG and LAYOUT

- `// ORIG:` replacing `// FAKE` needs the cited target-asm offset (check it; K&R declarations and a per-file extern type the
  target proves qualify).
- a target-proven per-file callee declaration keeps `// ORIG:` and the file does NOT include the shared proto header that would need a
  new `#define PROTO_SKIP_<f>` for it: new skips are only `// FAKE: callee prototype steer` or `// PROTO:` (AGENTS.md). Existing
  `PROTO_SKIP_<f> // ORIG:` lines paired with such a declaration stay.
- FAKE → `// LAYOUT:` with line-order evidence is a drop. Evidence: the statements on ONE line match in both orders; for a dependent
  pair (the second reads the first) splitting the line changes only the relative order of the two statements' own instructions
  (two adjacent instructions swap, nothing else moves).
- an address-compare loop exit (`&a[i] < &a[N]`) is `// ORIG:` when the target performs an ordered `sltu` (+ `bnez`/`bnezl`) against
  a hoisted end address that no index spelling emits (a literal bound unrolls or is LFTR'd to `bne`/`bnel`; Q1629): the opcode is
  the evidence, not register numbering.
- an empty `default:` whose own block the target keeps (bound-check + gap entries branch to a distinct address before the join,
  even a block of one op) is `// ORIG:` citing that block (removing it sends the bound check and gap entries to the join);
  a default at the join address stays a steer.
- a repeated store the target performs twice (`p->f = p->f;` re-storing the same register, two `sb` to one address) is
  `// ORIG:` citing both store offsets.
- a re-read through a parent pointer (`p->parent->sub.f` while a local caches `&p->parent->sub`) is `// ORIG:` when the target
  reloads the parent field after a killing store and addresses `f` at `offsetof(sub) + offsetof(f)` off that reload; a store that
  shares the cited reload is `// ORIG:` too when its displacement proves the base pointer (game_AC030 func_1507FEA0, 2026-12-01).
- a no-op the target executes (`x + y - y` kept as `addu`/`subu`, an int `* 0` kept as `mul.s` by zero, an if/else with identical
  arms behind a real branch) is `// ORIG:` citing the executed instructions' offsets (recordCreate, blood, func_150DD640).
- a 32-bit OR constant written as separate 16-bit terms (`| 0x21E8 | 1 | 0x10000`) is `// ORIG:` when the target keeps the
  term as1 could not merge as its own `move`/`or tN,src,zero` beside the merged `ori`; cite that offset (func_15150400, 17CAF0).
- a non-void definition with no `return` is `// ORIG:` (keep the type) only when a caller's asm tests its v0 and the callee's asm
  proves v0 is never set as a return value on some exit (cite both offsets; func_15052F9C, game_121A20.c:173); otherwise the
  prototype is a steer (`// FAKE: callee prototype steer`) or the real return value must be written.

The offset must show the tagged line's OWN executed operations (a wider call-site declaration's caller-side `andi`, an extra
argument register), never register numbering alone, nor a computation a dead test keeps alive (stays FAKE, `diagnose nohit`);
pre-switch constant store: compile without it first. A `T x[1]` memory home is ORIG only with a cited store-without-reload
offset (a store, the compare on the register copy). A reused local/parameter for an unrelated role stays FAKE even when its value
has its own home slot or a separate local grows the frame (see Steers); same-role reuse is ordinary C. Near miss, stays FAKE until
ruled: a split that keeps the frame but displaces a temp spill.

## Re-reads, widths, expressions, merged constructs

Load count: a field re-read (`p->f` while a local holds it) is ordinary only when the target loads the field again; cite the
loads (one load: FAKE). Width: narrow only with a byte/halfword load/store of the value or the type the code uses for it (a 0/1
flag as `u8`); otherwise a steer. `(d = X) > best` whose value the target uses is ordinary C, a comma expression is not; a
`volatile` pointee of a cross-thread busy-wait poll is ordinary, volatile locals or reads elsewhere stay FAKE. A sentinel `switch`
or several steers merged into ONE construct are natural (untagged) only when every case value/compare it adds is in the target
(Q0844/Q0845); else it is invented code and the base sites stay (an added `case 0`, an `if (&flag) {}`, an extra `== -1` test).
A merge of several steers whose added case values the target lacks stays one FAKE (as1 deletes their `li` loads; the compares
cover only the target's values). The lead checks the compares in the expected asm.

## Data layout

A carve that defines a sub-object inside another record (D10P: `f32 D_800C3620[3]` inside the 0x38-byte camera command record
D_800C3600) misstates the layout and never lands, even when link-exact: define the TU's whole `.bss` block in address order with
the record's real type (game_49D30, 2026-12-05), else keep the function a draft.

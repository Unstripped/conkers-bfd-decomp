# func_151BD21C (game, src/game/game_1E9A30.c)
## Sites
game:151BD21C:other:ce9ea3 other (removed: tag dropped, code kept): `u16 *flags = &node->flags;` declared in the gone-owner arm; its scope puts `.bgnb 426`/`.endb 427` around `sb $0,48($4)`, `lhu $9,30($4)`, `or $10,$9,8`, `sh $10,30($4)`, so the `.endb` sits between the `sh` and the arm's own `j $31`: target `sh t2,0x1e(a0)` at 0xce8, `jr ra` 0xcec, `nop` 0xcf0.
## Attempts
2026-12-01 Polishgame1E9A30 claude-sonnet-5-5: `node->flags |= 8` and `flags = flags | 8` both fail fdiff.
2026-12-02 Cleanfunc_151BE0AC claude-opus-5-5 (variants.py try): unscoped `node->field30 = 0; node->flags |= 8;` (two lines, one line, flags first, `node->flags = node->flags | 8`) -> full=3 each (sh moves into the jr ra slot, text 4 bytes shorter); `u16 flags = node->flags; node->field30 = 0; node->flags = flags | 8;` -> full=13 shape 0 (registers). The scoped pointer local is the Q1650 idiom (`{ u8 *entry = ...; *entry &= 0x80; }`), ruled ordinary C (rulings.md: bare block whose only declaration is a used local; Q0601): tag dropped, fdiff 0. Same pass: `link = &node->owner->link;` after Game1E9A30TrailNode.owner became Game1E9A30TrailOwner *; fdiff 0.
## Untried ideas
none needed (no site left).
## Evidence
as1probe keep (base): records 40-50 `.bgnb 426`, `sb`, `lhu`, `or`, `sh`, `.endb 427`, `.livereg`, `j $31`; unscoped: no scope records, as1 fills the slot (`jr ra; sh t2,0x1e(a0)`). Target 0xcc4 `beql v1,t7,0xce0` with `lhu t1,0x1e(a0)` copied into the slot (and again at 0xcdc).

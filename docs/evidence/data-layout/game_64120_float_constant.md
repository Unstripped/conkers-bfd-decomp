# US game_64120 float constant

`func_15038468` converts an angle with the radians-to-degrees factor at 0x80098648. With an extern symbol IDO schedules the constant load and its consumers differently; the float literal `57.295776f` reproduces the raw instructions exactly.

The checksum-validated US game-data archive contains big-endian `42652EE0` at 0x80098648, exactly 57.295776 (`57.295776f`). ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `build/us/src/game/game_64120.o` has rodata `42652ee0000000000000000000000000`: one constant followed by 12 zero alignment bytes, with no data relocations; only `func_15038468` references it. The following ROM words (0x8009864C onward, used by other unit functions such as `func_1503B708` at 0x800986EC) keep their extern symbols and are outside this mapping's owned payload. `func_1503B708` later took its `-99999.0f` literal at 0x800986EC, so the object is now split; see the [literal sub-pool record](game_rodata_literal_sub_pools.md).

The INFO mapping retains linked bytes for verification without appending to the code-only payload, and a size assertion detects constant-pool growth. The full registered instruction comparison reached CURRENT (0) with focused layout, progress and whitespace checks passed; the clean linked verify-batch result is recorded in the commit that adds this mapping. No reference assembly, compiler flag or verifier changes are involved.

## func_15036F34 jump table (continue unit 2026-11-26)

`func_15036F34` dispatches the actor type byte (`pad0[4]`, cases 5..181) through
`jtbl_80098364_game`: 177 words at 0x80098364..0x80098627, loaded by the HI16/LO16
pair at object text offsets 0x370/0x378 after an `sltiu` bound check. With the
object's text at 0x15036C70 every entry equals the word in the checksum-validated
US game-data archive (base 0x80082B20); for example entry 0 is 0x150374D0,
entry 1 0x15037684 and entry 176 0x15037080. The matched C's `switch` builds all
177 entries. `func_15036F34` precedes `func_15038468` and `func_1503B708`, so the
object's `.rodata` is the table (0x2C4) followed by the two literals (0x2D0
extent, 0x2CC payload); the splitter layout has the table range and the two
pools, renamed `.rodata.64120_2c4` and `.rodata.64120_2c8`, each with an exact
size assertion and a `config/data/us.json` record.

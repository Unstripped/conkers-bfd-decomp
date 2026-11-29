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

## func_15036CE8 jump table and literals (continue unit 2026-11-29)

`func_15036CE8` (object text offset 0x78) dispatches through `jtbl_80098254_game`:
64 words at 0x80098254..0x80098353, loaded by the HI16/LO16 pair at object text
offsets 0xE0/0xE8. It then loads `-99999.0f` (`C7C34F80`) three times from three
separate words, 0x80098354, 0x80098358 and 0x8009835C (pairs 0x18C/0x190,
0x178/0x1A0, 0x1C4/0x1CC): the literal is written at each use after a join, so
uopt reloads it per incoming branch and each load gets its own pool word. The
matched C's `switch` and literals precede `func_15036F34`'s table in the
object, so `.rodata` is now 0x3E0 bytes: the new table (0x100) and pool (0xC),
then the earlier ranges shifted by 0x10C (`.rodata.64120_10c` table,
`.rodata.64120_3d0` and `.rodata.64120_3d4` pools). Each range keeps an exact
size assertion and a `config/data/us.json` record; the gate's ROM verifier
compares every linked range with the checksum-validated US game data.

## func_150380C0 literals (continue unit 2026-11-29)

`func_150380C0` loads three pool words through HI16/LO16 pairs: `-99999.0f`
(`C7C34F80`) at 0x8009863C, `1600000000.0f` (`4EBEBC20`) at 0x80098640 and
`-99999.0f` again at 0x80098644. They are literals: the fill value is held in
`$f0` across three stores, which an extern load cannot reproduce, and the
middle word must be a literal too so the function's pool stays contiguous. The
function precedes `func_15038468` and `func_1503B708`, so its 0xC pool sits at
`.rodata+0x3D0`, ahead of the degree literal (`.rodata.64120_3dc`, 0x80098648)
and `func_1503B708`'s literal (`.rodata.64120_3e0`, 0x800986EC). The object's
`.rodata` is now 0x3F0 bytes (payload 0x3E4); ROM 0x8009863C..0x8009864B reads
`c7c34f80 4ebebc20 c7c34f80 42652ee0`, matching the object's `.rodata`
0x3D0..0x3DF.

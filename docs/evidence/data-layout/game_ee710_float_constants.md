# US game_EE710 func_150C1260 constants

[Data and section layout](README.md)

`func_150C1260` (game_EE710) loads five words through HI16/LO16 pairs at `0x800A01D0..0x800A01E3`; no other
reference function reads them. The checksum-validated US ROM (game-data base `0x80082B20`) holds `3ECCCCCD BF666666
3DCCCCCD 3F666666 400EB852` (`0.4f`, `-0.9f`, `0.1f`, `0.9f`, `2.23f`), followed by twelve zero bytes; `game_EEB70`'s
constants start at `0x800A01F0`. `0.1f` and `0.9f` are hoisted into callee-saved FP registers although the loop stores
through a call result, the sign of C literals (Q1656), and the matched sibling `func_150C1A40` uses the same literal
form; written as literals the function is text-identical (continue unit 2026-12-02, D8V).

The generated `game_EE710.o` has a 0x20-byte `.rodata`: the five words, each equal to its ROM word, and 12 zero
alignment bytes, equal to the ROM's zero bytes at `0x800A01E4..0x800A01EF`. `config/game/us-rodata.ld` maps it as
`.game_rodata_ee710 0x800A01D0 (INFO)` with a 0x20 extent assertion and a 0x14 payload; `config/data/us.json`
records the owner.

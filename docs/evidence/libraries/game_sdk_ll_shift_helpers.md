# Game-code bindings for the libultra u64 shift helpers

IDO 5.3 at `-mips2 -32` compiles a `u64` shift by a variable or constant amount into a call to the libultra
`ll.o` helpers: `x << n` calls `__ll_lshift(x, n)` and an unsigned `x >> n` calls `__ull_rshift(x, n)`, both with
the value in `a0:a1`, the amount in `a2:a3` and the result in `v0:v1`. The game code reaches the main segment's
copy of `ll.o` through its `0x1002xxxx` view, as `config/game/us-sdk.ld` already records for `__ll_mul`
(`0x10026968`) and `__ull_div` (`0x10026868`).

The US main split places `ll.o` at ROM/text offset `0x26800` (`config/profiles/us.yaml`,
`[0x26800, lib, libultra_2_0G, ll, .text]`); its functions follow the source order of
`lib/ultralib/src/libc/ll.c`: `__ull_rshift` (`0x80026800`), `__ull_rem` (`0x8002682C`), `__ull_div`
(`0x80026868`), `__ll_lshift` (`0x800268A4`), `__ll_rem`, `__ll_div`, `__ll_mul` (`0x80026968`), ... The two
already-bound helpers sit at the same offsets in the `0x1002xxxx` view, so `__ull_rshift = 0x10026800` and
`__ll_lshift = 0x100268A4`.

Raw game code calls these addresses as `jal func_10026800` / `jal func_100268A4` with exactly the helper
argument layout (for example `func_15006BEC` and `func_15017B20` in `game_33990`/`game_44C40`). Native C shifts
differ from explicit `func_100268A4(...)` calls only in uopt/ugen value forwarding: the helper call that ugen
emits for a native shift reloads the `u64` local from its stack home, which the raw code shows (and the explicit
call form does not). The bindings add no bytes; the integrated image and ROM gates verify the call targets.

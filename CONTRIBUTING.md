# Contributing

Human and AI-assisted contributions follow the same rules.

1. Read [LEGAL.md](LEGAL.md): no ROMs, extracted assets or leaked/original source; write C from the local asm only; reused third-party work needs recorded provenance.
2. Read [AGENTS.md](AGENTS.md): build contract, layout, the per-function loop, compiler notes and conventions.
3. Before every commit, `tools/dk make -j4` must exit 0 and print both gate lines, the ROM line last:
   `build/game-integrated/us/conker.game.us.integrated.bin: OK` and `build/us/original-assets/conker.us.z64: OK`.
4. Report progress with `tools/dk make progress`; agent-driven work follows `skill://decomp-unit` (`.omp/skills/`).

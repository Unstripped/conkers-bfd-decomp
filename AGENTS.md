# Conker decompilation agents

US is the active target; EU/PAL does not gate work. Read
[CONTRIBUTING.md](CONTRIBUTING.md) once per task for the source-edit rules and
acceptance requirements, and [LEGAL.md](LEGAL.md) for provenance.

## Hard rules

- Never add ROMs, extracted assets, generated assembly or build output.
- `tools/dk make -j4` must exit 0 and print both gate lines before every commit:

  ```text
  build/game-integrated/us/conker.game.us.integrated.bin: OK
  build/us/original-assets/conker.us.z64: OK
  ```

- Build tools run only through `tools/dk`, which executes the command inside the
  pinned `conker-decomp` image with the repository mounted at `/conker`.
- Never change assembly, compiler flags, shared tooling or headers to force a match.

## Build

| Command | Purpose |
|---|---|
| `docker build -t conker-decomp .` | Build the pinned toolchain image |
| `tools/dk make setup BASEROM=<rom>` | Record the owned US ROM, build the libraries, split the ROM |
| `tools/dk make -j4` | Build everything and print both gate lines |
| `tools/dk make split` | Regenerate splits and the GLOBAL_ASM bodies |
| `tools/dk make expected` | Refresh `expected/` objects for `tools/fdiff.sh` |
| `tools/dk make progress` | Matched and total counts, derived from the build |
| `tools/dk --status`, `tools/dk --stop` | Inspect or stop the persistent container |

## Decompiling a function

Follow `skill://decomp-unit`. In short: pick work with `python3 tools/ledger.py
rank`, write C in a private copy of the source unit, compare it with
`tools/fdiff.sh <copy> <source.c> [FUNC]`, and merge through
`tools/merge_gate.sh`, which runs the ROM gate before anything is committed.

## Conventions

- Use `types.h` aliases and existing structures; stock SDK types come from
  `lib/ultralib` headers, not local copies.
- Names live in the symbol files (`config/symbols/us.txt`,
  `config/symbols/game-us.txt`), not in the sources.
- Completed units stay where they are; `src/done/` is historical.
- Tag deliberate compromises with `// FAKE:`, `// LAYOUT:` or `// ORIG:`.

## Reporting

Give one brief start update, then report failures, blockers or commands over 60
seconds. For function work report function and source, changed files, the gate
result and the attempts made.

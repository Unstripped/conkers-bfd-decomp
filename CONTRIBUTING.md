# Contributing

Human and AI-assisted contributions follow the same clean-room rules and
acceptance gates. [`AGENTS.md`](AGENTS.md) owns the build contract and the
per-function loop; read [LEGAL.md](LEGAL.md) for provenance requirements.

## Setup

1. Install Docker and build the toolchain image: `docker build -t conker-decomp .`
2. Supply your own reviewed US ROM, then run
   `tools/dk make setup BASEROM=roms/<your-rom>`. Setup checks the size and
   SHA-1 against `config/roms.json`.
3. Follow [bootstrap](docs/bootstrap.md) to establish the raw baseline.

The Python suite runs in the same image:
`tools/dk python3 -m unittest discover -s tests -q`.

US is the active target; EU/PAL does not gate progress. ROMs, extracted assets
and build outputs stay ignored. Inspect `git status --short` once and preserve
unrelated staged and unstaged work.

## Match a function

See `skill://decomp-unit`. Replace only the selected `GLOBAL_ASM` pragma with C
at the same position, in a private copy of the source unit, and compare it with
`tools/fdiff.sh <copy> <source.c> <FUNC>`.

Use `types.h` aliases (the pinned SDK's `PR/ultratypes.h`) and existing
structures; stock SDK types come from `lib/ultralib` headers such as
`PR/os_message.h`, not local copies. Use reviewed shared game types such as
`Vec3f` from `include/game_vec.h` (included by `game_functions.h`) where they
apply. For incomplete local evidence, use a typed pointer or a source-local
partial structure. Keep `sb`/`sh` parameters as `s32` unless existing
declarations prove otherwise. Never copy `M2C_FIELD`/`M2C_UNK`, invent an ABI,
add inline or handwritten assembly, or change assembly, compiler flags, shared
tooling or headers to force a match. After an approved declaration change,
recheck the affected existing matches.

## Acceptance

- A C match requires a byte-identical object against the independently split
  reference, and the full `tools/dk make -j4` gate: exit 0 with both gate lines.
  Compilation alone is not proof.
- Merge through `tools/merge_gate.sh`, which runs that gate before committing.
- Changes that can affect asset reconstruction additionally require a successful
  local `tools/dk make build PROFILE=us ASSETS=1` before handoff, commit or PR,
  plus the relevant focused tests. This includes texture selectors and packers
  (`scripts/texture_*.py`), model helpers used by texture packing, font/audio
  packers, encoder contracts and shared build dependencies.
- Record the tested commit and the gate lines in the PR. If you lack a ROM, mark
  the verification pending and arrange for a maintainer to complete it.

## Review and handoff

Keep changes narrow, reproducible and independently verified. For function work,
report function and source, changed files, the gate result, status
(`matched`/`candidate`/`blocked`) and the attempts made. For tooling or
documentation changes, report the checks you ran instead.

## Task references

- [Library reconstruction](docs/library-track.md): prove text, relocations,
  data/rodata, BSS, archive ownership and full-image equality.
- [Runtime tracing](docs/runtime-tracing.md): investigate consumers when static
  evidence is insufficient; distinguish positive hits from bounded negative traces.
- [Beta research](docs/beta-evidence.md): correlations are not US match or
  boundary proof.
- [Documentation index](docs/README.md): asset workflows and other guides.

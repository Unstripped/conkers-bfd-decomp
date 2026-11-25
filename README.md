# Conker's Bad Fur Day Decompilation for Nintendo 64 (N64)

A work-in-progress matching decompilation of *Conker's Bad Fur Day* for
Nintendo 64 (N64), with asset extraction tools, model-preview generation,
and documented asset-format research.

<p align="center">
  <img src="docs/images/readme-banner.png" alt="Conker's Bad Fur Day decompilation project logo" width="100%">
</p>

The North American (US) release is the active target; Europe/PAL remains a
future goal and does not currently gate progress.

## Project progress

[![US Code](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us.svg?mode=shield&category=all&measure=matched_code_percent&label=US%20Code)](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us?category=all)
[![US Data](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us.svg?mode=shield&category=all&measure=matched_data_percent&label=US%20Data)](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us?category=all)

The badges show native objdiff matching from the latest published US report.
**US Code** covers tracked CPU code, including SDK code; **US Data** covers
tracked data and stored assets. Both exclude EU/PAL. Public results can lag local
work until a verified report is published. `tools/dk make progress` reports the
matched and total counts derived from your local build.

The repository contains no ROMs or extracted game assets. Read
[LEGAL.md](LEGAL.md) before contributing.

## Quick start

Local builds use Docker for the pinned IDO-compatible toolchain. `tools/dk`
runs that image on amd64 and arm64 hosts (Linux, macOS, and Windows through Git
Bash); all of them build the same ROMs.

```sh
git clone https://github.com/DevOldSchool/conkers-bfd-decomp.git
cd conkers-bfd-decomp
docker build -t conker-decomp .
```

Copy your owned US ROM into the ignored `roms/` directory, then validate and
record it for local builds:

```sh
cp /path/to/your-us-rom.z64 roms/
tools/dk make setup BASEROM=roms/your-us-rom.z64
tools/dk make -j4
```

The normal function workflow starts with:

```sh
python3 tools/ledger.py rank
# Replace the selected GLOBAL_ASM pragma with C in a private copy, then:
tools/fdiff.sh <copy> <source.c> <FUNC>
```

Before making a contribution, read [CONTRIBUTING.md](CONTRIBUTING.md).
[`AGENTS.md`](AGENTS.md) explains the build contract, the per-function loop,
the compiler notes and the conventions.

## Project areas

| Area | Start here |
| --- | --- |
| Function matching and source integration | [Contributing](CONTRIBUTING.md) and [`AGENTS.md`](AGENTS.md) |
| Current progress | `tools/dk make progress` · [US objdiff report](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us?category=all) |
| Clean-room baseline and ROM profiles | [Bootstrap guide](docs/bootstrap.md) |
| Asset extraction and format research | [RZIP and asset extraction](docs/rzip-assets.md) |
| Model previews and scoped material evidence | [Model appearance extraction](docs/model-appearance.md) |
| Future asset editing and ROM insertion | [Asset editing](docs/asset-editing.md) |
| Remaining asset research | [Asset roadmap](docs/asset-roadmap.md) |
| Nintendo 64 library reconstruction | [Library track](docs/library-track.md) |
| Debug and ECTS research inputs | [Beta evidence](docs/beta-evidence.md) |
| Runtime investigation | [Runtime tracing](docs/runtime-tracing.md) |

The [documentation index](docs/README.md) provides a complete map of the
project guides and explains which files are generated or evidence-only.

## Active target

Contributor commands default to the US profile. A function counts as matched
only after its US focused diff reports `CURRENT (0)`. A source unit counts as
complete only after every member matches and the unit is integrated into the
byte-identical build. EU/PAL configuration and research are retained for future
activation but do not affect the active completion percentage.

Generated assembly, extracted assets, and build products stay ignored. Progress
is derived from the build by `tools/dk make progress`; there is no checked-in
inventory to edit.

## Credits

Thanks to the authors and maintainers of:

- **Compilation and assembly:** [IDO static recompilation](https://github.com/decompals/ido-static-recomp),
  [asm-processor](https://github.com/simonlindholm/asm-processor), and
  [armips](https://github.com/Kingcom/armips)
- **Decompilation and matching:** [splat](https://github.com/ethteck/splat),
  [spimdisasm](https://github.com/Decompollaborate/spimdisasm),
  [m2c](https://github.com/matt-kempster/m2c),
  [asm-differ](https://github.com/simonlindholm/asm-differ),
  [decomp-permuter](https://github.com/simonlindholm/decomp-permuter),
  and [objdiff](https://github.com/encounter/objdiff)
- **Reused work:** [ultralib](https://github.com/decompals/ultralib),
  [Rare-modified library sources](lib/libultrare/README.md), and
  [RSP sources](src/rsp/README.md), with detailed attribution in their existing notices

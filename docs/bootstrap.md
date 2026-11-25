# Clean-room bootstrap

This guide covers owned-ROM setup and the independently derived raw-assembly
baseline. Start with [contributor setup and scope](../CONTRIBUTING.md).

## Local ROM setup

Install Docker and build the toolchain image once:

```sh
docker build -t conker-decomp .
```

`tools/dk <command>` runs `<command>` inside that image, in a persistent
container that holds the repository at `/conker`. `tools/dk --status` reports
that container and `tools/dk --stop` removes it. The Python suite runs in the
same image: `tools/dk python3 -m unittest discover -s tests -q`.

The reviewed regional revisions are pinned in `config/roms.json`:

| Release | Status | SHA-1 |
| --- | --- | --- |
| North America | Active target | `4cbadd3c4e0729dec46af64ad018050eada4f47a` |
| Europe/PAL | Future target | `ee7bc6656fd1e1d9ffb3d19add759f28b88df710` |

Copy an owned US ROM into the ignored `roms/` directory and record it through
the supported setup command:

```sh
mkdir -p roms
cp /path/to/your-us-rom.z64 roms/
tools/dk make setup BASEROM=roms/your-us-rom.z64
```

`setup` validates the size and SHA-1 against `config/roms.json`, writes
`roms/baserom.us.z64`, builds the libraries, splits the ROM and runs the full
check. ROMs, generated assembly, extracted assets and build outputs remain
ignored; do not commit or distribute them.

## Established baseline

The profile maps were independently derived from the owned ROMs. The project's
clean-room baseline is a byte-identical raw-assembly rebuild, established before
C functions are promoted. Verify the selected checkout's active full-ROM build:

```sh
tools/dk make -j4
```

This prints both gate lines, `build/game-integrated/us/conker.game.us.integrated.bin: OK`
and `build/us/original-assets/conker.us.z64: OK`, and exits 0. It uses original
ROM asset banks so C contributors avoid asset reconstruction; add `ASSETS=1`
(`tools/dk make build PROFILE=us ASSETS=1`) to exercise reconstructed asset
inputs.

Only US is currently active. A successful baseline build does not establish a C
match or an original source-file boundary.

Continue with [`AGENTS.md`](../AGENTS.md), which owns the per-function loop:
starter generation, focused comparison and the merge gate.

Follow [LEGAL.md](../LEGAL.md) for clean-room requirements and the conditions for
reusing independently authored work from other decompilation projects, including
rights, provenance, compatible licensing and required notices. Confirm imported
boundary-map offsets against the owned regional ROM; maps alone are not match
evidence. External tools must be pinned and used under their own licenses.

## Regional targets

Contributor commands default to US; direct profile-based builds use `PROFILE=us`.
EU/PAL checksums and split maps remain future metadata. An EU/PAL ROM, build or
diff is not required for active work. When a region is activated, regional
differences belong in narrowly scoped build macros or data/configuration,
rather than a forked source tree.

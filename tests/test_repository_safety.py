from __future__ import annotations

import json
import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent


def ignore_patterns(path: Path) -> list[str]:
    return [
        line
        for raw_line in path.read_text(encoding="utf-8").splitlines()
        if (line := raw_line.strip()) and not line.startswith("#")
    ]


class RepositorySafetyTests(unittest.TestCase):
    def test_pinned_toolchain_revisions_are_built_into_the_image(self) -> None:
        lock = json.loads((ROOT / "toolchain" / "tools.lock.json").read_text(encoding="utf-8"))
        dockerfile = (ROOT / "Dockerfile").read_text(encoding="utf-8")

        for tool in (
            "mupen64plus-core",
            "mupen64plus-ui-console",
            "mupen64plus-rsp-hle",
            "mupen64plus-rsp-cxd4",
            "angrylion-rdp-plus",
        ):
            self.assertRegex(lock["tools"][tool]["revision"], re.compile(r"^[0-9a-f]{40}$"))
            self.assertIn(lock["tools"][tool]["revision"], dockerfile)
        self.assertIn("DEBUGGER=1", dockerfile)
        ido = lock["ido_static_recomp"]
        self.assertEqual({"linux/amd64", "linux/arm64"}, set(ido["assets"]))
        self.assertIn(f"ARG IDO_RECOMP_VERSION={ido['version']}", dockerfile)
        for platform, pin in ido["assets"].items():
            arch = platform.removeprefix("linux/")
            self.assertRegex(pin["sha256"], re.compile(r"^[0-9a-f]{64}$"))
            self.assertIn(f"ARG IDO_RECOMP_SHA256_{arch.upper()}={pin['sha256']}", dockerfile)
            self.assertIn(f"{arch}) ido_asset={pin['asset']}; ido_sha256=\"$IDO_RECOMP_SHA256_{arch.upper()}\"", dockerfile)

    def test_docker_build_context_is_a_minimal_allowlist(self) -> None:
        patterns = ignore_patterns(ROOT / ".dockerignore")

        self.assertEqual(
            [
                "**",
                "!Dockerfile",
                "!.dockerignore",
                "!toolchain/",
                "!toolchain/mupen64plus-debug.sh",
                "!toolchain/python-constraints.txt",
                "!toolchain/python-requirements.txt",
                "!tools/",
                "!tools/ido/",
                "!tools/ido/ecvt_fcvt.patch",
            ],
            patterns,
        )

    def test_image_and_host_share_one_python_requirements_file(self) -> None:
        dockerfile = (ROOT / "Dockerfile").read_text(encoding="utf-8")
        self.assertIn("COPY toolchain/python-requirements.txt /tmp/python-requirements.txt", dockerfile)
        install = next(step for step in dockerfile.split("\n    && ")
                       if "--requirement /tmp/python-requirements.txt" in step)
        self.assertIn("--constraint /tmp/python-constraints.txt", install)
        self.assertIn("--requirement /opt/tools/n64splat/requirements.txt", install)

    def test_git_ignores_every_supported_rom_extension(self) -> None:
        patterns = ignore_patterns(ROOT / ".gitignore")

        self.assertIn("*.z64", patterns)
        self.assertTrue(any(pattern in patterns for pattern in ("*.n64", "*.n64*")))
        self.assertIn("*.v64", patterns)

    def test_game_build_has_incremental_and_explicit_refresh_paths(self) -> None:
        makefile = (ROOT / "Makefile").read_text(encoding="utf-8")

        self.assertIn("game-integrated-prepare: $(GAME_INTEGRATED_PREPARED)", makefile)
        self.assertIn("game-integrated-refresh:", makefile)
        self.assertIn('rm -f "$(GAME_INTEGRATED_PREPARED)"', makefile)

    def test_us_build_prepares_libultra_through_the_writable_mount(self) -> None:
        makefile = (ROOT / "Makefile").read_text(encoding="utf-8")

        self.assertIn("MODERN_LD=1", makefile)
        self.assertIn("PROFILE_LIB_G_us", makefile)
        self.assertIn("PROFILE_LIB_GD_us", makefile)
        self.assertIn("PROFILE_LIB_RARE_us", makefile)
        self.assertIn("--whole-archive", makefile)
        self.assertIn("$(MAKE) --no-print-directory libultrare", makefile)
        self.assertIn("TARGET=libultra_d", makefile)
        self.assertIn("build/G/libultra_d/src/audio/", makefile)
        for forced_symbol in (
            "_bzero",
            "osInvalICache",
            "osInvalDCache",
            "_Litob",
            "__osPiCreateAccessQueue",
            "_bcopy",
            "osWritebackDCache",
            "osSetIntMask",
            "osWritebackDCacheAll",
            "__osSiCreateAccessQueue",
            "osMapTLB",
            "__sinf",
            "__ll_div",
            "__osProbeTLB",
            "osViModeMpalLan1",
            "osViModeNtscLan1",
            "__libm_qnan_f",
        ):
            self.assertIn(f"-u {forced_symbol}", makefile)
        self.assertNotIn("--defsym=__osProbeTLB", makefile)
        for archive_defined_symbol in (
            "__osThreadTail",
            "__osRunQueue",
            "__osRunningThread",
            "__libm_qnan_f",
        ):
            self.assertNotIn(f"--defsym={archive_defined_symbol}", makefile)

    def test_library_owned_sources_do_not_remain_as_generic_source_units(self) -> None:
        libultra_sources = sorted(
            path.relative_to(ROOT).as_posix()
            for path in (ROOT / "src" / "libultra").rglob("*")
            if path.is_file()
        )
        libultrare_sources = sorted(
            path.relative_to(ROOT).as_posix()
            for path in (ROOT / "src" / "libultrare").rglob("*")
            if path.is_file()
        )

        self.assertEqual([], libultra_sources)
        self.assertEqual([], libultrare_sources)

    def test_canonical_scalar_aliases_cover_m2c_integer_types(self) -> None:
        # types.h takes its aliases from the SDK's PR/ultratypes.h; the m2c
        # context flattens that header.
        types_header = (ROOT / "include" / "types.h").read_text(encoding="utf-8")
        self.assertIn('#include "../lib/ultralib/include/PR/ultratypes.h"', types_header)
        sdk_header = ROOT / "lib" / "ultralib" / "include" / "PR" / "ultratypes.h"
        if not sdk_header.is_file():
            self.skipTest("lib/ultralib submodule is not checked out")
        types = sdk_header.read_text(encoding="utf-8")

        for alias in ("s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64"):
            self.assertRegex(types, rf"typedef [^;]+ {alias};")


if __name__ == "__main__":
    unittest.main()

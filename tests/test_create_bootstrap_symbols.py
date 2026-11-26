from __future__ import annotations

import importlib.util
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location(
    "bootstrap_symbols", ROOT / "scripts" / "create_bootstrap_symbols.py"
)
assert SPEC is not None and SPEC.loader is not None
bootstrap_symbols = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(bootstrap_symbols)


class BootstrapSymbolsTests(unittest.TestCase):
    def test_collects_explicit_completed_sources_alongside_assembly_directory(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            assembly = root / "asm"
            assembly.mkdir()
            (assembly / "main.s").write_text("jal func_80001050\n")
            source = root / "src/done/platform/system.c"
            source.parent.mkdir(parents=True)
            source.write_text("extern int D_8002D4B0;\n")
            (source.parent / "unmapped.c").write_text("extern int D_8002FFFF;\n")

            symbols = bootstrap_symbols.collect_symbols([assembly, source])

        self.assertEqual({"func_80001050": 0x80001050, "D_8002D4B0": 0x8002D4B0}, symbols)

    def test_collects_only_address_bearing_reference_labels(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            source = Path(temporary_directory) / "main.s"
            source.write_text("jal func_80001050\nlui $a0, %hi(D_8002D4B0)\n", encoding="utf-8")
            symbols = bootstrap_symbols.collect_symbols(Path(temporary_directory))

        self.assertEqual(symbols, {"D_8002D4B0": 0x8002D4B0, "func_80001050": 0x80001050})
        self.assertIn("PROVIDE(D_8002D4B0 = 0x8002D4B0);", bootstrap_symbols.render(symbols))

    def test_collects_suffixed_jump_table_label(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            source = Path(temporary_directory) / "main.s"
            source.write_text(".word jtbl_800A811C_game\n", encoding="utf-8")
            symbols = bootstrap_symbols.collect_symbols(Path(temporary_directory))

        self.assertEqual(symbols, {"jtbl_800A811C_game": 0x800A811C})

    def test_provides_referenced_named_data_entries_of_the_symbol_file(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            symbol_file = root / "game-us.txt"
            symbol_file.write_text(
                "// comment\n"
                "currentActor = 0x800D154C; // size:0x4\n"
                "unusedGlobal = 0x800D1550;\n"
                "streakDraw = 0x151564F8; // type:func\n",
                encoding="utf-8",
            )
            source = root / "game.c"
            source.write_text("extern u8 *currentActor;\nvoid f(void) { streakDraw(currentActor); }\n")
            named = bootstrap_symbols.referenced_named_symbols(
                bootstrap_symbols.read_symbol_files([symbol_file]), [source]
            )
            merged = bootstrap_symbols.merge(bootstrap_symbols.collect_symbols([source]), named)

        self.assertEqual({"currentActor": 0x800D154C}, named)
        self.assertIn("PROVIDE(currentActor = 0x800D154C);", bootstrap_symbols.render(merged))

    def test_rejects_a_name_bound_to_two_addresses(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            symbol_file = Path(temporary_directory) / "us.txt"
            symbol_file.write_text("soundRecords = 0x80041FE0;\nsoundRecords = 0x80042000;\n", encoding="utf-8")
            with self.assertRaises(ValueError):
                bootstrap_symbols.read_symbol_files([symbol_file])

    def test_rejects_a_name_bound_to_different_addresses_in_two_segment_files(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            (root / "us.txt").write_text("frameTicks = 0x800BE9E4;\n", encoding="utf-8")
            (root / "game-us.txt").write_text("frameTicks = 0x800BE9E8;\n", encoding="utf-8")
            with self.assertRaises(ValueError):
                bootstrap_symbols.read_symbol_files([root / "us.txt", root / "game-us.txt"])

    def test_rejects_an_address_named_entry_with_another_address(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            symbol_file = Path(temporary_directory) / "us.txt"
            symbol_file.write_text("D_80041FE0 = 0x80042000;\n", encoding="utf-8")
            with self.assertRaises(ValueError):
                bootstrap_symbols.read_symbol_files([symbol_file])

    def test_merge_rejects_conflicting_addresses(self) -> None:
        with self.assertRaises(ValueError):
            bootstrap_symbols.merge({"D_8002D4B0": 0x8002D4B0}, {"D_8002D4B0": 0x8002D4B4})

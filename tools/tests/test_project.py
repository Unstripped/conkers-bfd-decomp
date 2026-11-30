"""tools/project.py against the real Conker config (host-runnable, no container)."""

import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import project  # noqa: E402


def test_seg_of_by_membership_and_path():
    assert project.seg_of("src/game/game_83300.c") == "game"
    assert project.seg_of("src/done/game/game_57FA0.c") == "game"
    assert project.seg_of("src/done/main/init_1050.c") == "main"
    assert project.seg_of("src/done/debugger/debugger_0000.c") == "debugger"
    assert project.seg_of("src/main/init_3C40.c") == "main"
    assert project.seg_of("src/debugger/tlb.c") == "debugger"
    assert project.seg_of("src/game/new_unit.c") == "game"
    assert project.seg_of(project.ROOT / "src/game/game_83300.c") == "game"
    with pytest.raises(ValueError):
        project.seg_of("include/types.h")


def test_unit_path():
    assert project.unit_path("src/game/camera/camera_camera.c") == "camera/camera_camera"
    assert project.unit_path("src/done/game/game_57FA0.c") == "game_57FA0"
    assert project.unit_path("src/done/main/init_1050.c") == "init_1050"
    assert project.unit_path("src/debugger/tlb.c") == "tlb"


def test_object_and_expected_paths():
    assert project.obj_of("src/game/game_83300.c") == "build/game-integrated/us/src/game/game_83300.o"
    assert project.obj_of("src/done/main/init_1050.c") == "build/us/src/done/main/init_1050.o"
    assert project.obj_of("src/done/debugger/debugger_0000.c") == "build/us/src/done/debugger/debugger_0000.o"
    assert project.expected_of("src/game/game_83300.c") == "expected/build/game-integrated/us/src/game/game_83300.o"


def test_asm_path_matches_source_pragmas():
    assert project.asm_path("src/game/game_83300.c", "func_150562FC") == \
        "asm/nonmatchings/game_83300/func_150562FC.s"
    assert project.asm_path("src/main/init_3C40.c", "func_80003C6C") == \
        "asm/nonmatchings/main/init_3C40/func_80003C6C.s"
    assert project.asm_path("src/debugger/tlb.c", "func_16003650") == \
        "asm/us/nonmatchings/debugger/tlb/func_16003650.s"
    text = (project.ROOT / "src/game/game_83300.c").read_text()
    names = [match.group(2) for match in project.PRAGMA.finditer(text)]
    assert "func_150562FC" in names
    for match in project.PRAGMA.finditer(text):
        assert match.group(1) == project.asm_path("src/game/game_83300.c", match.group(2))


def test_pragma_regex_covers_both_roots():
    main = '#pragma GLOBAL_ASM("asm/nonmatchings/main/init_3C40/func_80003C6C.s")'
    debugger = '#pragma GLOBAL_ASM("asm/us/nonmatchings/debugger/tlb/func_16003650.s")'
    assert project.PRAGMA.search(main).group(2) == "func_80003C6C"
    assert project.PRAGMA.search(debugger).group(2) == "func_16003650"
    assert project.PRAGMA.search('#pragma GLOBAL_ASM("asm/other/x.s")') is None


def test_seg_of_func():
    assert project.seg_of_func("func_150562FC") == "game"
    assert project.seg_of_func("func_16003650") == "debugger"
    assert project.seg_of_func("func_80003C6C") == "main"
    assert project.seg_of_func("no_such_symbol_anywhere") is None


def test_link_symbols_follow_the_makefile_links():
    """Both links read both symbol files (Makefile PROFILE_SYMBOL_FILES for main/debugger, GAME_SYMBOL_FILES
    for game): game C resolves main's names, its own file first."""
    mk = (project.ROOT / "Makefile").read_text(encoding="utf-8")

    def files(var):
        line = next(l for l in mk.splitlines() if l.startswith(f"{var} :="))
        text = re.sub(r"\$\((?:GAME_)?PROFILE\)", "us", line.split(":=", 1)[1])
        return tuple(re.sub(r"\$\(wildcard ([^)]*)\)", r"\1", text).split())

    assert project.LINK_SYMBOL_FILES["main"] == project.LINK_SYMBOL_FILES["debugger"] == files("PROFILE_SYMBOL_FILES")
    assert project.LINK_SYMBOL_FILES["game"] == files("GAME_SYMBOL_FILES")
    for seg in project.SEGMENTS:
        own = project.SEGMENTS[seg].symbol_files
        assert project.LINK_SYMBOL_FILES[seg][:len(own)] == own
    assert "frameSteps" not in project.symbols("game")
    assert project.link_symbols("game")["frameSteps"] == project.symbols("main")["frameSteps"] == 0x800BE9A0
    assert project.link_symbols("game").items() >= project.symbols("game").items()


def test_c_sources_partition_the_config():
    main, debugger, game = (project.c_sources(seg) for seg in ("main", "debugger", "game"))
    assert "src/done/main/init_1050.c" in main
    assert debugger == ["src/done/debugger/debugger_0000.c", "src/done/debugger/debugger_1AD0.c"]
    assert "src/game/game_83300.c" in game
    assert not set(main) & set(game) and not set(main) & set(debugger)
    assert project.c_sources() == main + debugger + game
    for src in project.c_sources():
        assert project.seg_of(src) in ("main", "debugger", "game")
        assert (project.ROOT / src).is_file(), src

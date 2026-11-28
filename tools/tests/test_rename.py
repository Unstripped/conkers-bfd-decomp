import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from tools import rename  # noqa: E402


@pytest.fixture(autouse=True)
def _restore_root(monkeypatch):
    # rename.main(--root) repoints the shared clint/ledger ROOT at the test tree; later test files read it.
    root = rename.ROOT
    # a test tree has no splat config: its C units are every src/**/*.c under the current root
    monkeypatch.setattr(rename.clint, "src_files", lambda: rename.repo_glob("src/**/*.c"))
    yield
    rename.set_root(root)


STRUCTS = """\
typedef struct A {
    s32 x;
    s32 y;
} A;
typedef struct B {
    s32 x;
} B;
#define AX(p) ((p)->x)
"""


def _tree(root: Path, files: dict) -> None:
    files = {"include/types.h": "typedef int s32;\ntypedef unsigned char u8;\n", **files}
    for rel, text in files.items():
        p = root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, newline="\n")


def _snapshot(root: Path) -> dict:
    return {p: p.read_bytes() for p in root.rglob("*") if p.is_file()}


def _run(root: Path, *args) -> int:
    return rename.main(["--root", str(root), *args])


def test_field_renames_only_that_struct_across_tus(tmp_path, capsys):
    _tree(tmp_path, {
        "include/structs.h": STRUCTS,
        "src/game/one.c": '#include "types.h"\n#include "structs.h"\n'
                          "s32 f(A *a, B *b) {\n    return a->x + b->x;\n}\n",
        "src/game/two.c": '#include "types.h"\n#include "structs.h"\n'
                          "void g(A a, B *b) {\n    b->x = a.x;\n}\n",
    })
    assert _run(tmp_path, "field", "include/structs.h", "A", "x", "count", "-j", "2") == 0
    assert "return a->count + b->x;" in (tmp_path / "src/game/one.c").read_text()
    assert "b->x = a.count;" in (tmp_path / "src/game/two.c").read_text()
    structs = (tmp_path / "include/structs.h").read_text()
    assert "typedef struct A {\n    s32 count;" in structs and "typedef struct B {\n    s32 x;" in structs
    assert "#define AX(p) ((p)->x)" in structs
    assert "x→count" in capsys.readouterr().out


def test_field_dry_run_writes_nothing(tmp_path, capsys):
    _tree(tmp_path, {"include/structs.h": STRUCTS,
                     "src/game/one.c": '#include "types.h"\n#include "structs.h"\ns32 f(A *a) { return a->x; }\n'})
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "field", "--dry-run", "include/structs.h", "A", "x", "count", "-j", "1") == 0
    out = capsys.readouterr().out.splitlines()
    assert out == ["include/structs.h:2:9 x→count", "src/game/one.c:3:25 x→count"]
    assert _snapshot(tmp_path) == before


def test_field_ref_inside_macro_aborts_without_writes(tmp_path):
    _tree(tmp_path, {
        "include/structs.h": STRUCTS,
        "src/game/one.c": '#include "types.h"\n#include "structs.h"\ns32 f(A *a) { return a->x; }\n',
        "src/game/two.c": '#include "types.h"\n#include "structs.h"\ns32 g(A *a) { return AX(a); }\n',
    })
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "field", "include/structs.h", "A", "x", "count", "-j", "1") == 1
    assert _snapshot(tmp_path) == before


def test_field_refuses_existing_field(tmp_path):
    _tree(tmp_path, {"include/structs.h": STRUCTS})
    assert _run(tmp_path, "field", "include/structs.h", "A", "x", "y", "-j", "1") == 1


def _symtree(tmp_path):
    _tree(tmp_path, {
        "config/symbols/game-us.txt": "// game symbols\nfooBar = 0x15000000; // type:func size:0x8\n"
                                      "later = 0x15100000;\n",
        "src/game/a.c": '#include "types.h"\n#define PROTO_SKIP_fooBar\n'
                        "void fooBar(void) {}\n"
                        '#pragma GLOBAL_ASM("asm/nonmatchings/a/func_15000010.s")\n',
        "src/game/b.c": '#include "types.h"\nvoid fooBar(void);\nextern s32 D_15000000;\n'
                        "void g(void) { fooBar(); func_15000010(); D_15000000 = 1; }\n",
    })


def test_func_refuses_address_names(tmp_path):
    _symtree(tmp_path)
    before = _snapshot(tmp_path)
    for bad in ("actorTable5D0", "func_15000000", "sp1C", "arg0", "unk4", "var_v0"):
        assert _run(tmp_path, "func", "game", "fooBar", bad) == 1, bad
    assert _snapshot(tmp_path) == before
    assert rename.check_name("spawnActor") is None and rename.check_name("speed") is None


def test_func_renames_tokens_skip_define_and_symbol_line(tmp_path):
    _symtree(tmp_path)
    assert _run(tmp_path, "func", "game", "fooBar", "doThing") == 0
    a = (tmp_path / "src/game/a.c").read_text()
    b = (tmp_path / "src/game/b.c").read_text()
    assert "#define PROTO_SKIP_doThing\nvoid doThing(void) {}" in a
    assert "void doThing(void);\nextern s32 doThing;" in b  # D_<VRAM> alias follows the name
    syms = (tmp_path / "config/symbols/game-us.txt").read_text()
    assert syms.startswith("// game symbols\ndoThing = 0x15000000; // type:func size:0x8\n")


def test_func_adds_symbol_line_and_retargets_pragma(tmp_path):
    _symtree(tmp_path)
    assert _run(tmp_path, "func", "game", "func_15000010", "helper") == 0
    assert '#pragma GLOBAL_ASM("asm/nonmatchings/a/helper.s")' in (tmp_path / "src/game/a.c").read_text()
    assert (tmp_path / "config/symbols/game-us.txt").read_text().splitlines() == [
        "// game symbols", "fooBar = 0x15000000; // type:func size:0x8", "helper = 0x15000010; // type:func",
        "later = 0x15100000;"]


def test_func_refuses_in_use_and_header_prototyped(tmp_path):
    _symtree(tmp_path)
    _tree(tmp_path, {"lib/ultralib/include/PR/os.h": "void osThing(void);\n",
                     "src/game/c.c": '#include "types.h"\nvoid osThing(void);\nvoid h(void) { osThing(); }\n'})
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "func", "game", "fooBar", "later") == 1
    assert _run(tmp_path, "func", "game", "osThing", "osOther") == 1
    assert _run(tmp_path, "func", "overlay", "fooBar", "doThing") == 1  # not a Conker segment
    assert _snapshot(tmp_path) == before


def test_func_refuses_sdk_library_members(tmp_path, capsys):
    _symtree(tmp_path)
    _tree(tmp_path, {
        "config/game/us.yaml": "segments:\n  - name: game\n    start: 0x0\n    vram: 0x15000000\n    subsegments:\n"
                               "      - [0x0, c, game/a]\n"
                               "      - [0x20, lib, libultrare, sinf, .text]\n"
                               "      - [0x40, lib, libultrare, cosf, .text]\n"
                               "      - [0x60, c, game/b]\n"
                               "      - [0x100]\n",
        "config/game/us-sdk.ld": "__conker_game_sinf = 0x15000020;\n__conker_game_wait = 0x15000060;\n",
        "src/game/c.c": '#include "types.h"\n'
                        "void h(void) { func_15000020(); func_15000044(); func_15000060(); }\n",
    })
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "func", "game", "func_15000020", "mathSin") == 1
    assert "library symbol (config/game/us-sdk.ld:1): needs a link alias" in capsys.readouterr().err
    assert _run(tmp_path, "func", "game", "func_15000044", "mathCos") == 1  # interior, no link-script line
    assert "library symbol (config/game/us.yaml:8 libultrare cosf): needs a link alias" in capsys.readouterr().err
    assert _snapshot(tmp_path) == before
    # a game function the SDK link script binds by address is game code: it renames
    assert _run(tmp_path, "func", "game", "func_15000060", "waitForDevice", "--dry-run") == 0


def test_global_ref_inside_macro_aborts(tmp_path):
    _symtree(tmp_path)
    _tree(tmp_path, {"src/game/c.c": '#include "types.h"\nextern s32 later;\n#define L (later + 1)\n'})
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "global", "game", "later", "laterValue") == 1
    assert _snapshot(tmp_path) == before


def test_local_renames_kr_param_and_refuses_collisions(tmp_path):
    _tree(tmp_path, {"src/game/k.c": '#include "types.h"\nextern s32 gCount;\n'
                                     "s32 f(arg0, arg1) s32 arg0; u8 arg1; {\n"
                                     "    s32 sp1C = arg0;\n    s32 count = 1;\n"
                                     "    return sp1C + arg1 + gCount + count;\n}\n"})
    path = "src/game/k.c"
    assert _run(tmp_path, "local", path, "f", "arg0", "gCount") == 1
    assert _run(tmp_path, "local", path, "f", "arg0", "count") == 1
    assert _run(tmp_path, "local", path, "f", "arg0", "base") == 0
    assert _run(tmp_path, "local", path, "f", "sp1C", "total") == 0
    text = (tmp_path / path).read_text()
    assert "s32 f(base, arg1) s32 base; u8 arg1; {\n    s32 total = base;\n" in text
    assert "return total + arg1 + gCount + count;" in text


def test_field_dry_run_lists_every_reference_and_flags_macros(tmp_path, capsys):
    _tree(tmp_path, {"include/structs.h": STRUCTS,
                     "src/game/one.c": '#include "types.h"\n#include "structs.h"\n'
                                       "s32 f(A *a) {\n    return AX(a) + a->x;\n}\n",
                     "src/game/two.c": '#include "types.h"\n#include "structs.h"\n'
                                       "s32 g(A *a) {\n    return a->x;\n}\n"})
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "field", "--dry-run", "include/structs.h", "A", "x", "count", "-j", "1") == 1
    cap = capsys.readouterr()
    assert "src/game/one.c:4:23 x→count" in cap.out  # the plain reference after the macro one
    assert "src/game/two.c:4:15 x→count" in cap.out  # files after the macro one are still scanned
    assert "MACRO AX src/game/one.c:4:12" in cap.out
    assert "reference inside a macro" in cap.err
    assert _snapshot(tmp_path) == before


FOLD_SRC = """\
typedef struct P { s32 x; s32 y; } P;
extern P gPair;
extern s32 D_15100004;
s32 f(void) { return D_15100004 + 1; }
s32 g(void) { return D_15100004; }
"""


def _fold_tree(tmp_path, held=""):
    _tree(tmp_path, {
        "src/game/a.c": '#include "types.h"\n' + FOLD_SRC,
        "config/symbols/game-us.txt": "gPair = 0x15100000;\nD_15100004 = 0x15100004;\nother = 0x15100010;\n",
        ".scratch/cleanup-brief.md": "# Round 1\n- src: src/game/b.c\n" + held,
    })


def test_fold_replaces_refs_drops_extern_and_symbol(tmp_path, monkeypatch, capsys):
    _fold_tree(tmp_path)
    monkeypatch.setattr(rename, "VERIFY", lambda copy, src: 0)
    assert _run(tmp_path, "fold", "game", "D_15100004", "gPair.y") == 0
    text = (tmp_path / "src/game/a.c").read_text()
    assert "D_15100004" not in text and text.count("gPair.y") == 2
    assert "D_15100004" not in (tmp_path / "config/symbols/game-us.txt").read_text()


def test_fold_dry_run_and_mismatch_keep_everything(tmp_path, monkeypatch):
    _fold_tree(tmp_path)
    before = _snapshot(tmp_path)
    monkeypatch.setattr(rename, "VERIFY", lambda copy, src: 0)
    assert _run(tmp_path, "fold", "game", "D_15100004", "gPair.y", "--dry-run") == 0
    monkeypatch.setattr(rename, "VERIFY", lambda copy, src: 1)
    assert _run(tmp_path, "fold", "game", "D_15100004", "gPair.y") == 2
    after = {p: b for p, b in _snapshot(tmp_path).items() if ".scratch/fold" not in p.as_posix()}
    assert after == before


def test_fold_per_ref_keeps_mismatching_reference(tmp_path, monkeypatch):
    _fold_tree(tmp_path)
    # a fold matches only while the reference in g() keeps the label
    monkeypatch.setattr(rename, "VERIFY", lambda copy, src: 0 if "return D_15100004;" in open(Path(tmp_path) / copy).read() else 1)
    assert _run(tmp_path, "fold", "game", "D_15100004", "gPair.y", "--per-ref") == 2
    text = (tmp_path / "src/game/a.c").read_text()
    assert "return gPair.y + 1;" in text and "return D_15100004;" in text and "extern s32 D_15100004;" in text
    assert "D_15100004" in (tmp_path / "config/symbols/game-us.txt").read_text()


def test_fold_refuses_checked_out_file(tmp_path, monkeypatch):
    _fold_tree(tmp_path, held="- src: src/game/a.c\n")
    monkeypatch.setattr(rename, "VERIFY", lambda copy, src: 0)
    before = _snapshot(tmp_path)
    assert _run(tmp_path, "fold", "game", "D_15100004", "gPair.y") == 1
    assert _snapshot(tmp_path) == before


def _filetree(tmp_path):
    _tree(tmp_path, {
        "config/game/us.yaml": "segments:\n"
                               "      - [0x100, c, game/game_A100]\n"
                               "      - [0x200, asm, game/game_A100]\n"
                               "      - [0x300, c, game/game_B200]\n"
                               "      - [0x380, c, done/game/game_D400]\n"
                               "      - [0x3C0, c, game/camera/camera_main]\n"
                               "      - [0x900, .data, game/game_A100] # see src/game/game_A100.c\n"
                               "      - [0x980, .data, game/game_B200]\n"
                               "      - { start: 0x9F0, type: .bss, vram: 0x15700000, name: game/game_A100 }\n",
        "Makefile": "CC := cc\nGAME_SPLIT_RODATA_OBJS := game_E500.o\n",
        "data_inc.us.txt": "# seg name vram size width file\ngame sTable 0x15700100 0x10 1 src/game/game_A100.c\n",
        "src/game/game_A100.c": '#include "proto/game/game_A100.h"\nint f(int x) { return x; }\n',
        "src/game/game_B200.c": '#include "proto/game/game_A100.h"\n#include "proto/game/game_B200.h"\n'
                                "int g(void) { return f(1); }\n",
        "src/done/game/game_D400.c": "int d(void) { return 4; }\n",
        "src/game/camera/camera_main.c": "int c(void) { return 3; }\n",
        "src/game/game_E500.c": "int e(void) { return 5; }\n",
        "AGENTS.md": "A100 lives in src/game/game_A100.c; its prototypes in include/proto/game/game_A100.h.\n",
        "docs/units.md": "src/done/game/game_D400.c and src/game/camera/camera_main.c\n",
        "include/proto/game/game_A100.h": "/* Generated by tools/protos.py gen from src/game/game_A100.c: do not edit. */\n"
                                          "#ifndef PROTO_GAME_GAME_A100_H\n#define PROTO_GAME_GAME_A100_H\n"
                                          "int f(int);\n#endif\n",
    })


def test_file_stems():
    assert rename.stem_of("game_B4080") == "game_B4080"
    assert rename.stem_of("game_B4080_rope") == "game_B4080"
    assert rename.stem_of("init_1050") == "init_1050"
    assert rename.stem_of("debugger_0000") == "debugger_0000"
    assert rename.stem_of("camera/camera_camera") == "camera_camera"
    assert rename.stem_of("blood") == "blood"


def test_files_renames_tu_everywhere(tmp_path, capsys):
    _filetree(tmp_path)
    (tmp_path / "batch.txt").write_text("# game\ngame game_A100 game_A100_alpha\n\n"
                                        "game game_D400 game_D400_delta\n"
                                        "game camera/camera_main camera/camera_main_view\n")
    assert _run(tmp_path, "files", str(tmp_path / "batch.txt"), "--no-gen") == 0
    assert (tmp_path / "src/game/game_A100_alpha.c").exists() and not (tmp_path / "src/game/game_A100.c").exists()
    assert (tmp_path / "src/game/game_A100_alpha.c").read_text().startswith('#include "proto/game/game_A100_alpha.h"\n')
    assert (tmp_path / "src/game/game_B200.c").read_text().startswith(
        '#include "proto/game/game_A100_alpha.h"\n#include "proto/game/game_B200.h"\n')
    assert (tmp_path / "src/done/game/game_D400_delta.c").exists()
    assert (tmp_path / "src/game/camera/camera_main_view.c").exists()
    assert (tmp_path / "config/game/us.yaml").read_text() == (
        "segments:\n"
        "      - [0x100, c, game/game_A100_alpha]\n"
        "      - [0x200, asm, game/game_A100]\n"
        "      - [0x300, c, game/game_B200]\n"
        "      - [0x380, c, done/game/game_D400_delta]\n"
        "      - [0x3C0, c, game/camera/camera_main_view]\n"
        "      - [0x900, .data, game/game_A100_alpha] # see src/game/game_A100_alpha.c\n"
        "      - [0x980, .data, game/game_B200]\n"
        "      - { start: 0x9F0, type: .bss, vram: 0x15700000, name: game/game_A100_alpha }\n")
    assert (tmp_path / "Makefile").read_text() == "CC := cc\nGAME_SPLIT_RODATA_OBJS := game_E500.o\n"
    assert (tmp_path / "data_inc.us.txt").read_text().endswith("1 src/game/game_A100_alpha.c\n")
    assert (tmp_path / "AGENTS.md").read_text() == (
        "A100 lives in src/game/game_A100_alpha.c; its prototypes in include/proto/game/game_A100_alpha.h.\n")
    assert (tmp_path / "docs/units.md").read_text() == (
        "src/done/game/game_D400_delta.c and src/game/camera/camera_main_view.c\n")
    assert not (tmp_path / "include/proto/game/game_A100.h").exists()
    assert (tmp_path / "include/proto/game/game_A100_alpha.h").read_text() == (
        "/* Generated by tools/protos.py gen from src/game/game_A100_alpha.c: do not edit. */\n"
        "#ifndef PROTO_GAME_GAME_A100_ALPHA_H\n#define PROTO_GAME_GAME_A100_ALPHA_H\nint f(int);\n#endif\n")
    out = capsys.readouterr().out
    assert "MV src/game/game_A100.c src/game/game_A100_alpha.c" in out and out.rstrip().endswith("files: 3 renamed")


def test_files_refusals_write_nothing(tmp_path):
    _filetree(tmp_path)
    (tmp_path / "src/game/game_C300.c").write_text('#pragma GLOBAL_ASM("asm/nonmatchings/game_C300/h.s")\n')
    before = _snapshot(tmp_path)
    for row in ("game game_A100 alpha", "game game_A100 game_B200_x", "game game_C300 game_C300_asm",
                "game game_A100 game_A100_Alpha", "game game_E500 game_E500_split",
                "game camera/camera_main camera_main_view", "main game_A100 game_A100_alpha",
                "overlay game_A100 game_A100_alpha"):
        (tmp_path / "batch.txt").write_text(f"game game_B200 game_B200_beta\n{row}\n")
        before[tmp_path / "batch.txt"] = (tmp_path / "batch.txt").read_bytes()
        assert _run(tmp_path, "files", str(tmp_path / "batch.txt"), "--no-gen") == 1, row
        assert _snapshot(tmp_path) == before, row

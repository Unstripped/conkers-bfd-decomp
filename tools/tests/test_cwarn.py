import json
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from tools import cwarn  # noqa: E402

OUT = """\
cfe: Warning 712: src/game/x.c, line 119: illegal combination of pointer and integer
                                 a = (s32)b;
 ------------------^
cfe: Warning 709: src/game/x.c, line 119: incompatible pointer type assignment
                                 a = (s32)b;
 --------------------------^
cc: Warning: -mips3 should not be used for ucode 32-bit compiles
cfe: Warning 712: src/game/x.c, line 120: illegal combination of pointer and integer
         c = d;
 ------------^
cfe: Warning 712: src/game/x.c, line 120: illegal combination of pointer and integer
         c = d;
 ------------^
cfe: Warning 709: include/actor.h, line 7: incompatible pointer type assignment
"""


def test_parse():
    w = lambda code, path, line, col, msg: dict(code=code, path=path, line=line, col=col, msg=msg)  # noqa: E731
    p712, p709 = "illegal combination of pointer and integer", "incompatible pointer type assignment"
    assert cwarn.parse(OUT) == [
        w(712, "src/game/x.c", 119, 19, p712),
        w(709, "src/game/x.c", 119, 27, p709),
        w(712, "src/game/x.c", 120, 13, p712),
        w(712, "src/game/x.c", 120, 13, p712),
        w(709, "include/actor.h", 7, -1, p709),
    ]


def _ratchet(tmp_path, before, after):
    b, a = tmp_path / "b.json", tmp_path / "a.json"
    b.write_text(json.dumps(before))
    a.write_text(json.dumps(after))
    cwarn.main(["ratchet", str(b), str(a)])


def test_ratchet_rise_fails(tmp_path, capsys):
    with pytest.raises(SystemExit) as ex:
        _ratchet(tmp_path, {"src/a.c": 2, "src/b.c": 1}, {"src/a.c": 3, "src/b.c": 0})
    assert ex.value.code == 1
    assert "ROSE src/a.c: 2 -> 3" in capsys.readouterr().out


def test_ratchet_new_file_passes(tmp_path, capsys):
    _ratchet(tmp_path, {"src/a.c": 2}, {"src/a.c": 1, "src/n.c": 4})
    out = capsys.readouterr().out
    assert "new src/n.c: 4" in out and "warnings OK (2 -> 5)" in out


def test_concurrent_misses_keep_their_inputs(tmp_path, monkeypatch):
    monkeypatch.setattr(cwarn, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn, "SCRATCH", str(tmp_path / ".scratch" / "cwarn"))
    monkeypatch.setattr(cwarn, "_static", {"key": ("makefile", "include")})
    item = [(str(tmp_path / "src" / "game" / "x.c"), "int x;\n", None)]
    seen, depth = [], []

    def run_jobs(jobs):
        depth.append(1)
        if len(depth) == 1:
            cwarn.collect(item)  # another process misses the same key and finishes first
        seen.append((tmp_path / jobs[0]["input"]).read_text())
        return [{"rc": 0, "out": ""}]

    monkeypatch.setattr(cwarn, "run_jobs", run_jobs)
    assert cwarn.collect(item) == [[]]
    assert seen == ["int x;\n", "int x;\n"]


def test_copy_compiles_with_its_shadow_headers(tmp_path, monkeypatch):
    monkeypatch.setattr(cwarn, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn.shadow_headers, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn, "SCRATCH", str(tmp_path / ".scratch" / "cwarn"))
    monkeypatch.setattr(cwarn, "_static", {"key": ("makefile", "include")})
    (tmp_path / "include").mkdir()
    (tmp_path / "include" / "actor.h").write_text("#define A 0\n")
    (tmp_path / "include" / "race.h").write_text('#include "actor.h"\n')
    a = tmp_path / ".scratch" / "A"
    a.mkdir(parents=True)
    (a / "x.c").write_bytes(b'#include "race.h"\n')  # LF: a CRLF copy is refused (Path.write_text writes CRLF on Windows)
    item = [(".scratch/A/x.c", None, "src/game/x.c")]
    seen = []

    def run_jobs(jobs):
        seen.extend(jobs)
        out = jobs[0]["shadow"][0] if "shadow" in jobs[0] else "include"
        return [{"rc": 0, "out": f"cfe: Warning 709: {out}/race.h, line 1: m\n"}]

    monkeypatch.setattr(cwarn, "run_jobs", run_jobs)
    assert cwarn.collect(item)[0][0]["path"] == "include/race.h"
    assert "shadow" not in seen[0]  # nothing shadowed: the build's own flags
    (a / "actor.h").write_text("#define A 1\n")  # shadows include/actor.h, so race.h is shadowed too
    ws = cwarn.collect(item)[0]
    assert len(seen) == 2 and seen[1]["shadow"][1:] == [".scratch/A"]
    assert ws[0]["path"] == "include/race.h"  # the unchanged includer, under its include/ path


def test_src_as_its_own_copy_compiles_with_the_shadow_dirs(tmp_path, monkeypatch, capsys):
    """`list --as src/x.c --shadow DIR src/x.c` (an includer of an edited header) compiles with DIR's
    headers ahead of include/ (it ignored DIR); a header beside the src file is never a shadow."""
    monkeypatch.setattr(cwarn, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn.shadow_headers, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn, "SCRATCH", str(tmp_path / ".scratch" / "cwarn"))
    monkeypatch.setattr(cwarn, "_static", {"key": ("makefile", "include")})
    (tmp_path / "include").mkdir()
    (tmp_path / "include" / "actor.h").write_text("#define A 0\n")
    (tmp_path / "include" / "race.h").write_text('#include "actor.h"\n')
    src = tmp_path / "src" / "game"
    src.mkdir(parents=True)
    (src / "x.c").write_bytes(b'#include "race.h"\n')
    (src / "actor.h").write_text("#define A 2\n")  # make's own header beside the file
    d = tmp_path / ".scratch" / "T" / "sw"
    d.mkdir(parents=True)
    (d / "actor.h").write_text("#define A 1\n")
    seen, headers = [], []

    def run_jobs(jobs):
        seen.extend(jobs)
        for job in jobs:
            if "shadow" in job:
                out = tmp_path / job["shadow"][0]
                headers.append({p.name: p.read_text() for p in out.iterdir()})
        return [{"rc": 0, "out": ""} for _ in jobs]

    monkeypatch.setattr(cwarn, "run_jobs", run_jobs)
    monkeypatch.chdir(tmp_path)
    cwarn.main(["list", "--as", "src/game/x.c", "src/game/x.c"])
    assert "shadow" not in seen[0]  # no DIR: make's exact compile
    cwarn.main(["list", "--as", "src/game/x.c", "--shadow", ".scratch/T/sw", "src/game/x.c"])
    assert len(seen) == 2 and seen[1]["input"] == "src/game/x.c"
    flags = seen[1]["shadow"]
    assert flags[1:] == [".scratch/T/sw"] and "src/game" not in flags
    assert headers == [{"actor.h": "#define A 1\n", "race.h": '#include "actor.h"\n'}]
    cwarn.main(["list", "--as", "src/game/x.c", "--shadow", ".scratch/T/sw", "src/game/x.c"])
    assert len(seen) == 2  # cached under the shadow key
    (d / "actor.h").write_text("#define A 3\n")
    cwarn.main(["list", "--as", "src/game/x.c", "--shadow", ".scratch/T/sw", "src/game/x.c"])
    assert len(seen) == 3  # a changed shadow header misses the cache
    assert capsys.readouterr().out.count("total 0") == 4


def test_crlf_copy_is_refused_before_compiling(tmp_path, monkeypatch):
    monkeypatch.chdir(tmp_path)
    monkeypatch.setattr(cwarn, "ROOT", str(tmp_path))
    monkeypatch.setattr(cwarn, "SCRATCH", str(tmp_path / ".scratch" / "cwarn"))
    monkeypatch.setattr(cwarn, "_static", {"key": ("makefile", "include")})
    (tmp_path / ".scratch" / "A").mkdir(parents=True)
    (tmp_path / ".scratch" / "A" / "x.c").write_bytes(b"int x;\r\nint y;\r\n")
    monkeypatch.setattr(cwarn, "run_jobs", lambda jobs: pytest.fail("a CRLF copy must not be compiled"))
    with pytest.raises(cwarn.CompileError, match="copy has CRLF line endings: .scratch/A/x.c"):
        cwarn.collect([(".scratch/A/x.c", None, "src/game/x.c")])
    with pytest.raises(cwarn.CompileError, match="copy has CRLF line endings: src/game/x.c"):
        cwarn.collect([("src/game/x.c", "int x;\r\n", None)])  # text given: the same refusal
    with pytest.raises(SystemExit) as ex:
        cwarn.main(["list", "--as", "src/game/x.c", ".scratch/A/x.c"])
    assert str(ex.value) == "cwarn: copy has CRLF line endings: .scratch/A/x.c"

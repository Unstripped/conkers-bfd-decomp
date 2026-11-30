import subprocess
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from tools import names_window  # noqa: E402


def result(rc=0, out="", err=""):
    return subprocess.CompletedProcess([], rc, out, err)


def test_carry_runs_once_over_every_file_and_prints_its_result(capsys):
    cmds = []

    def runner(cmd):
        cmds.append(cmd)
        return result(out="carry: skipped x\ncarried 3 events\n",
                      err="carry: chunk 1/1: 3 events: src/a.c src/b.c\n")

    assert names_window.carry_files(["src/a.c", "src/b.c"], "abc123", "U1", runner) is None
    assert cmds == [["uv", "run", "tools/quality.py", "carry", "--rev", "abc123^", "--unit", "U1", "src/a.c", "src/b.c"]]
    assert capsys.readouterr().out == "carry: carried 3 events\n"
    assert names_window.carry_files([], "abc123", "U1", runner) is None and len(cmds) == 1  # nothing to carry


def test_carry_failure_names_the_files_of_no_finished_chunk(capsys):
    files = ["src/a.c", "src/b.c", "src/c.c", "src/d.c"]
    # chunk 1 (a, b) was appended; b failed to compile; the run was killed before chunk 2 (c, d) finished
    err = "carry: chunk 1/2: 4 events: src/a.c\ncarry: not carried src/b.c: cannot compile src/b.c\n"
    cmd, r, left = names_window.carry_files(files, "g", "U", lambda cmd: result(rc=-9, out="", err=err))
    assert r.returncode == -9 and cmd[-4:] == files
    assert left == ["src/b.c", "src/c.c", "src/d.c"]
    assert capsys.readouterr().out == "carry: nothing\n"


def test_carry_failure_report(capsys):
    cmd = ["uv", "run", "tools/quality.py", "carry", "--rev", "g^", "--unit", "U", "src/b.c"]
    err = "".join(f"line {i}\n" for i in range(30))
    with pytest.raises(SystemExit) as ex:
        names_window.carry_failed(cmd, result(rc=3, err=err), ["src/b.c", "src/c.c"], "g", "U", header_carve=True)
    assert ex.value.code == 1
    out, e = capsys.readouterr()
    assert out == "NAMES_WINDOW_FAIL: carry (not yet carried: src/b.c src/c.c)\n"
    assert "carry failed: uv run tools/quality.py carry --rev 'g^' --unit U src/b.c\n" in e
    assert "exit code: 3\n" in e
    assert "line 29\n" in e and "line 10\n" in e and "line 9\n" not in e  # the last 20 lines
    assert "not yet carried (2): src/b.c src/c.c\n" in e
    assert "retry: uv run tools/quality.py carry --rev 'g^' --unit U src/b.c src/c.c\n" in e
    assert "not yet run: carry --header-carve\n" in e


def test_header_carve_failure_has_nothing_left(capsys):
    cmd = ["uv", "run", "tools/quality.py", "carry", "--rev", "g^", "--unit", "U", "--header-carve"]
    with pytest.raises(SystemExit):
        names_window.carry_failed(cmd, result(rc=1, err="bad\n"), [], "g", "U")
    out, e = capsys.readouterr()
    assert out == "NAMES_WINDOW_FAIL: carry --header-carve\n"
    assert "not yet carried" not in e and "not yet run" not in e and "exit code: 1\n" in e

#!/usr/bin/env python3
"""`stmt_permute` / `decl_permute` measure under the module's real recipe (journal 2).

The journal command

    python3 tools/stmt_permute.py --unit mbg0:fn_19_7E60 --source ... --compiler GC/1.3.2 \
        --flags=-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off --force --max 120

failed at argparse (`unrecognized arguments: -sdata 0 ...`), fell back to `-O4,p`, and all 120
orders scored 0.0 because an mbg unit built without `-use_lmw_stmw off` cannot match. These
cases run both tools with a captured scorer, so they pin the flag list that reaches the
compiler, not the compiler's answer.
"""
from __future__ import annotations

import contextlib
import io
import os
import tempfile
from pathlib import Path

import decl_permute
import stmt_permute

SRC = """
void fn_19_7E60(int *p, int a, int b) {
    int x = a;
    int y = b;
    p[0] = x;
    p[1] = y;
    p[2] = x + y;
}
"""

FLAG_WORDS = ["--flags=-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]
WANT = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def _capture(tool, argv):
    seen: list[list[str]] = []

    def fake(*args):
        seen.append(list(args[5]))
        body = Path(tempfile.mkdtemp(prefix="permfake-")) / "perm.c"
        body.write_text("\n".join(args[2]) + "\n")
        return {"index": args[3], "pct": 1.0, "src": str(body)}

    old = decl_permute.score_one
    decl_permute.score_one = fake
    old_cand = os.environ.get("SFA_NO_CAND")
    os.environ["SFA_NO_CAND"] = "1"          # do not write to the project database
    try:
        with contextlib.redirect_stdout(io.StringIO()), \
                contextlib.redirect_stderr(io.StringIO()):
            tool(argv)
    finally:
        decl_permute.score_one = old
        if old_cand is None:
            os.environ.pop("SFA_NO_CAND", None)
        else:
            os.environ["SFA_NO_CAND"] = old_cand
    return seen


def _source() -> Path:
    p = Path(tempfile.mkdtemp(prefix="perm-")) / "fn_19_7E60.c"
    p.write_text(SRC)
    return p


def check_decl_permute_keeps_module_flags():
    src = _source()
    out = Path(tempfile.mkdtemp(prefix="permout-")) / "best.c"
    seen = _capture(decl_permute.main,
                    ["--unit", "mbg0:fn_19_7E60", "--source", str(src),
                     "--compiler", "GC/1.3.2", *FLAG_WORDS, "--max", "2",
                     "--jobs", "1", "--out", str(out)])
    assert seen, "no permutation was scored: argparse rejected the flag group again"
    assert seen[0] == WANT, f"decl_permute scored under {seen[0]!r}, want {WANT!r}"


def check_stmt_permute_keeps_module_flags():
    src = _source()
    out = Path(tempfile.mkdtemp(prefix="permout-")) / "best.c"
    seen = _capture(stmt_permute.main,
                    ["--unit", "mbg0:fn_19_7E60", "--source", str(src),
                     "--compiler", "GC/1.3.2", *FLAG_WORDS, "--force", "--max", "2",
                     "--jobs", "1", "--out", str(out)])
    assert seen, "no statement order was scored: argparse rejected the flag group again"
    assert seen[0] == WANT, f"stmt_permute scored under {seen[0]!r}, want {WANT!r}"


def check_space_form_and_comma_form_agree():
    src = _source()
    out = Path(tempfile.mkdtemp(prefix="permout-")) / "best.c"
    one = _capture(decl_permute.main,
                   ["--unit", "main:fn_801D87CC", "--source", str(src),
                    "--flags", "-O4,p -sdata 0", "--max", "2", "--jobs", "1",
                    "--out", str(out)])
    two = _capture(decl_permute.main,
                   ["--unit", "main:fn_801D87CC", "--source", str(src),
                    "--flags=-O4,p,-sdata,0", "--max", "2", "--jobs", "1",
                    "--out", str(out)])
    assert one and two and one[0] == two[0] == ["-O4,p", "-sdata", "0"], (one, two)

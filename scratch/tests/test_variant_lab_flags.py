#!/usr/bin/env python3
"""variant_lab `--flags` accepts a real mwcc flag string, tokenised by parse_flags.

Journal defect (`w_clone_tool` 9): `--flags "-O4,p -sdata 0"` died with
"unrecognized arguments: -O4,p -sdata 0" because argparse's `nargs="*"` refuses a value
that begins with `-`; the only spelling that got through reached mwcc as one un-split
token. The fix reuses `unit_sections.parse_flags` (one parser, not a second) and makes
`--flags` a single string, locking the three spellings.
"""
from __future__ import annotations

import contextlib
import io
import tempfile
from pathlib import Path

import variant_lab


CASES = [
    # argv words the CLI waves actually type; all three must land the same flag list.
    (["--flags", "-O4,p -sdata 0"], ["-O4,p", "-sdata", "0"]),
    (["--flags=-O4,p -sdata 0"], ["-O4,p", "-sdata", "0"]),
    (["--flags=-O4,p"], ["-O4,p"]),
]


def _capture(flags_words):
    d = Path(tempfile.mkdtemp(prefix="vlab-"))
    base = d / "base.c"
    base.write_text("void f(void) { int x; }\n")
    axes = d / "axes.json"
    axes.write_text('{"a": ["1"]}')
    captured = []

    def fake_score(args):
        captured.append(args)  # (unit, source_text, compiler, flags, workdir, label)
        return {"label": "v0_a0", "built": False}

    old = variant_lab.score_one
    variant_lab.score_one = fake_score
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            variant_lab.main(["--base", str(base), "--axes", str(axes),
                              "--unit", "mbg0:fn_19_7E60", "--compiler", "GC/1.3",
                              *flags_words, "--jobs", "1"])
    finally:
        variant_lab.score_one = old
    return captured


def check_flag_spellings_accepted():
    for words, want in CASES:
        captured = _capture(words)
        assert captured, f"no variant was scored for {words!r} (argparse rejected it)"
        assert captured[0][3] == want, f"{words!r} reached mwcc as {captured[0][3]!r}, " \
            f"want {want!r}"

#!/usr/bin/env python3
"""A REQUIRED post step that refuses must stop the chain, not be skipped as a no-op.

The defect this pins
--------------------
`tools/post_step.py` exists to let a chain survive a fixer whose trigger is absent: a fixer that
exits non-zero and leaves the object alone is "not applicable today", and the chain continues.
That rule also swallowed a different fact: a step whose own diagnostic says the OBJECT'S SHAPE
is outside what it can express (data_extern: "name the one to retarget with --sym SYMBOL=RETAIL")
left the object unchanged, so it was reported as "skipped (no change)" and the chain carried on.
`main:OSAlloc` and `main:SIInit` were registered recipes built on exactly that step, so a
re-measure or drain silently scored an object without the step the recipe exists for.

A recipe that cannot do its job on its own unit's object is an error, not a no-op. A step
marked `--required` therefore stops the chain on ANY non-zero exit. An unmarked step keeps the
old contract, because narrowing the skip broke every `post: "all"` row (defect #869).

The step here is a synthetic command: this pins the WRAPPER's rule, which is what changed, and
does not need a compiler or a specific object shape.
"""
from __future__ import annotations

import contextlib
import io
import tempfile
from pathlib import Path

import post_step

FAIL = ("import sys; sys.stderr.write('data_extern: --section .data holds 12 local symbols "
        "and no section base; name the one to retarget with --sym SYMBOL=RETAIL\\n'); "
        "sys.exit(2)")


def _object() -> Path:
    work = Path(tempfile.mkdtemp(prefix="poststep_req_"))
    obj = work / "x.o"
    obj.write_bytes(b"\x7fELF-not-really")
    return obj


def _run(obj: Path, *flags: str) -> tuple[int, str]:
    err = io.StringIO()
    with contextlib.redirect_stderr(err), contextlib.redirect_stdout(err):
        rc = post_step.main(["--object", str(obj), "--name", "shape_step", *flags, "--",
                             "$python", "-c", FAIL])
    return rc, err.getvalue()


def check_a_required_step_that_refuses_stops_the_chain():
    rc, out = _run(_object(), "--required")
    assert rc == 2, f"a required step that refused must stop the chain, got rc={rc}: {out}"
    assert "REQUIRED step failed" in out, out
    assert "--sym" in out, "the step's own diagnostic must be kept for the caller: " + out


def check_an_unrequired_step_that_refuses_is_still_skipped():
    """The old contract, kept: an optional fixer with an absent trigger must not abort."""
    rc, out = _run(_object())
    assert rc == 0, f"an optional refusal must stay a skip, got rc={rc}: {out}"
    assert "skipped" in out, out


def check_a_required_step_that_succeeds_continues():
    obj = _object()
    err = io.StringIO()
    with contextlib.redirect_stderr(err), contextlib.redirect_stdout(err):
        rc = post_step.main(["--object", str(obj), "--name", "ok", "--required", "--",
                             "$python", "-c", "pass"])
    assert rc == 0, err.getvalue()

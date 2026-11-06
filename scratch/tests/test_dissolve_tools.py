#!/usr/bin/env python3
"""The dissolved blocker taxonomy: the classifier and the wall reader are pure and pinned.

`queue_measure.classify` decides which lane a unit is in, and `m2c_repair_census._err_class`
decides which wall a failed repair hit.  Both are computed from a compiler's verdict, so a
mistake here is invisible until a whole wave works the wrong class - which is exactly the
mistake this wave exists to undo.  These cases pin the rules without compiling anything.
"""
from __future__ import annotations

import m2c_repair_census as R
import queue_measure as Q


def _score(ok=False, text="diff", pct=0.0, reloc=False):
    return {"ok": ok, "pct": pct, "reloc_equal": reloc,
            "sections": {".text": text, "relocations": "ok" if reloc else "diff"}}


def _seq(shape):
    return {"shape_ratio": shape, "residual": ""}


def check_exact_outranks_everything():
    assert Q.classify(_score(ok=True, text="ok", pct=100.0, reloc=True), _seq(100), False, True)[0] == "exact"


def check_asm_body_is_a_permission_question_not_a_byte_question():
    # A body with an asm block can be byte-identical and still cannot be installed; the
    # class must say so before the data/symbol branch hides it.
    assert Q.classify(_score(text="ok", pct=100.0), _seq(100), True, True)[0] == "asm-only"


def check_text_identical_but_data_differs():
    cls, detail = Q.classify(_score(text="ok", pct=100.0), _seq(100), False, True)
    assert cls == "data-symbol-only"
    assert "relocations" in detail


def check_shape_bands_are_ordered_at_their_boundaries():
    cases = [(95.0, "shape>=95"), (94.99, "shape 75-95"),
             (75.0, "shape 75-95"), (74.99, "shape<75")]
    for shape, want in cases:
        assert Q.classify(_score(), _seq(shape), False, True)[0] == want, shape


def check_a_body_that_does_not_compile_is_lift_fails_whatever_the_shape():
    assert Q.classify(None, None, False, False)[0] == "lift-fails"


def check_a_caret_line_is_not_a_wall():
    # mwcc prints the diagnostic on the line AFTER `#   Error:`, so reading the Error line
    # itself labels every unit `^` (it did: 294 of 303 in the first pass).
    log = ("### mwcceppc.exe Compiler:\n"
           "#    File: x.c\n"
           "# --------------------------------------------------------\n"
           "#     150: if (sp != 0) {\n"
           "#   Error:        ^\n"
           "#   undefined identifier 'sp'\n"
           "#   Too many errors printed, aborting program\n")
    assert R._err_class(log) == "undefined-identifier"


def check_wall_classes_are_stable():
    def cls(msg):
        return R._err_class("#   1: x\n#   Error:  ^\n#   " + msg + "\n#   aborting\n")
    assert cls("illegal implicit conversion from 'int' to 'int *'") == "implicit-conversion"
    assert cls("pointer/array required") == "pointer-array-required"
    assert cls("illegal operand") == "illegal-operand"
    assert cls("call of non-function 'fn_1'") == "non-function-call"

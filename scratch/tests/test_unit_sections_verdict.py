#!/usr/bin/env python3
"""unit_sections success line names all four facts; a `.draft` names its real cause.

Journal defects (`w_clone_tool` 6/7): the success line printed "sections match (100.00%)"
only, hiding the relocations and defined-symbol checks it also ran; and a `.draft` input
was billed "does not compile" with the tail "All specified files were ignored" when the true
cause is that mwcc ignores any non-source extension before reading the body.
"""
from __future__ import annotations

import contextlib
import io
import tempfile
from pathlib import Path

import match as M
import unit_sections


def check_success_line_names_all_four():
    import handlers.lanes as lanes
    old_prep = lanes.prepare_candidate
    old_paths = M.unit_paths
    old_smap = M.section_map
    old_nobits = M.nobits_symbols
    old_dt = unit_sections._defined_text
    try:
        # A hardcoded /tmp path is a fixture that leaks between runs: a stale /tmp/probe.o
        # from an earlier session made this success-line check measure a real object and
        # fail on its undefined references. Use a path that cannot exist.
        obj = str(Path(tempfile.mkdtemp(prefix="verdict-")) / "probe.o")
        lanes.prepare_candidate = lambda unit, src, comp, flags, post="": {
            "built": True, "obj": obj,
            "score": {"ok": True, "pct": 100.0, "reloc_equal": True,
                      "sections": {}, "extra_sections": []}}
        M.unit_paths = lambda module, unit: {"retail": str(Path(obj).with_name("retail.o"))}
        M.section_map = lambda p: {}
        M.nobits_symbols = lambda p: {}
        unit_sections._defined_text = lambda p: []
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = unit_sections.one("main:probe", "/nonexistent.c", None, None, "")
    finally:
        lanes.prepare_candidate = old_prep
        M.unit_paths = old_paths
        M.section_map = old_smap
        M.nobits_symbols = old_nobits
        unit_sections._defined_text = old_dt
    out = buf.getvalue()
    assert rc == 0, out
    for fact in ("sections match", "100.00%", "relocations equal", "defined symbols equal"):
        assert fact in out, f"success line did not name {fact!r}:\n{out}"


def check_draft_reports_extension_cause():
    import handlers.lanes as lanes
    d = Path(tempfile.mkdtemp(prefix="draft-"))
    draft = d / "fn_19_4148.c.draft"
    draft.write_text("void f(void) {}\n")
    old_prep = lanes.prepare_candidate
    try:
        lanes.prepare_candidate = lambda unit, src, comp, flags, post="": {
            "built": False, "unit": "fn_19_4148", "module": "mbg0",
            "error": "mwccppc: All specified files were ignored\n"}
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = unit_sections.one("mbg0:fn_19_4148", str(draft), None, None, "")
    finally:
        lanes.prepare_candidate = old_prep
    out = buf.getvalue()
    assert rc == 1, out
    assert ".draft" in out, f"the real cause (the extension) was not named:\n{out}"
    assert "source" in out.lower() or "extension" in out.lower(), \
        f"the cause must be reported as the source extension, not a body defect:\n{out}"


def check_compilable_extension_not_flagged():
    assert unit_sections._ignored_extension("x.c") is None
    assert unit_sections._ignored_extension("x.cp") is None
    assert unit_sections._ignored_extension("x.c.draft") == ".draft"
    assert unit_sections._ignored_extension("x.s") == ".s"

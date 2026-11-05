#!/usr/bin/env python3
"""`.bss` size is a verdict, and a staged object is judged by the full gate.

Journal defects (`audit_finding` 4 and 5):

  * `compare()` mapped every NOBITS section to b"" and `one()` never read `score["ok"]`,
    so `char tail[64]` vs `char tail[16]` printed `sections match (100.00%)` while the
    installer refused the unit on the section map.
  * `--staged` called only `compare()` on whatever `.o` was on disk: no relocations, no
    NOBITS layout, no asm, no symbols, and no evidence the object came from the source.
"""
from __future__ import annotations

import contextlib
import io
import tempfile
from pathlib import Path

import match as M
import unit_sections

LOCK = Path(__file__).resolve().parents[2] / "tools" / "install_lock.py"


def _build(text: str, name: str) -> Path:
    d = Path(tempfile.mkdtemp(prefix="bss-"))
    src = d / f"{name}.c"
    src.write_text(text)
    obj = d / f"{name}.o"
    ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
    assert ok, f"{name} did not compile:\n{log}"
    return obj


def check_bss_size_difference_is_a_verdict():
    big = _build("char tail[64];\nvoid f(void) {}\n", "big")
    small = _build("char tail[16];\nvoid f(void) {}\n", "small")
    diff = unit_sections.compare("main", "probe", big, small)
    assert diff, ("compare() says a 64 B .bss equals a 16 B .bss; the installer refuses "
                  "exactly this unit")
    text = " ".join(diff)
    assert ".bss" in text and "64" in text and "16" in text, diff


def check_bss_symbol_layout_difference_is_a_verdict():
    """Same section size, different symbol sizes inside it."""
    a = _build("char a1[4];\nchar b1[4];\nvoid f(void) {}\n", "a")
    b = _build("char a1[8];\nvoid f(void) {}\n", "b")
    diff = unit_sections.compare("main", "probe", a, b)
    assert diff, "a different NOBITS symbol layout compares equal"
    assert "symbol layout" in " ".join(diff), diff


def check_one_reads_score_ok():
    """A score the installer refuses must never reach the 'sections match' branch."""
    big = _build("char tail[64];\nvoid f(void) {}\n", "big2")
    small = _build("char tail[16];\nvoid f(void) {}\n", "small2")
    import handlers.lanes as lanes
    old = lanes.prepare_candidate
    old_paths = M.unit_paths
    try:
        lanes.prepare_candidate = lambda unit, src, comp, flags, post="": {
            "built": True, "obj": str(big), "unit": "probe",
            "score": {"ok": False, "pct": 100.0, "reloc_equal": True,
                      "sections": {".text": "ok", ".bss": "diff"},
                      "extra_sections": []}}
        M.unit_paths = lambda module, unit: {"retail": small}
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = unit_sections.one("main:probe", "/nonexistent.c", None, None, "")
    finally:
        lanes.prepare_candidate = old
        M.unit_paths = old_paths
    out = buf.getvalue()
    assert rc == 1, f"one() accepted a section map the installer refuses:\n{out}"
    assert ".bss" in out, out


def check_staged_routes_through_one():
    """`--staged` must judge a unit with the same function as a single-unit run."""
    src_root = Path(tempfile.mkdtemp(prefix="staged-src-"))
    build_root = Path(tempfile.mkdtemp(prefix="staged-build-"))
    (src_root / "probe.c").write_text("void f(void) {}\n")
    (build_root / "src").mkdir(parents=True)
    (build_root / "src" / "probe.o").write_bytes(b"\x7fELF")
    (build_root / "src" / "probe.o").touch()
    retail = build_root / "retail.o"
    retail.write_bytes(b"\x7fELF")
    calls: list[tuple] = []

    def runner(unit, src, compiler, flags, post):
        calls.append((unit, src, compiler, flags, post))
        return 1

    old_paths = M.unit_paths
    try:
        M.unit_paths = lambda module, unit: {"retail": retail}
        rc = unit_sections.staged(src_root=src_root, build_root=build_root, runner=runner)
    finally:
        M.unit_paths = old_paths
    assert calls, "staged() compared the object itself instead of routing through one()"
    assert calls[0][0] == "main:probe", calls
    assert rc == 1, "a runner that found a difference must make --staged exit non-zero"


def check_staged_flags_stale_object():
    """An object older than its source is not evidence: it must not report green."""
    src_root = Path(tempfile.mkdtemp(prefix="stale-src-"))
    build_root = Path(tempfile.mkdtemp(prefix="stale-build-"))
    src = src_root / "probe.c"
    src.write_text("void f(void) {}\n")
    obj = build_root / "src" / "probe.o"
    obj.parent.mkdir(parents=True)
    obj.write_bytes(b"\x7fELF")
    obj.touch()
    import os
    os.utime(obj, (src.stat().st_atime - 100, src.stat().st_mtime - 100))
    retail = build_root / "retail.o"
    retail.write_bytes(b"\x7fELF")
    old_paths = M.unit_paths
    try:
        M.unit_paths = lambda module, unit: {"retail": retail}
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = unit_sections.staged(src_root=src_root, build_root=build_root,
                                      runner=lambda *a: 0)
    finally:
        M.unit_paths = old_paths
    assert rc == 1, f"a stale object was reported installable:\n{buf.getvalue()}"
    assert "stale" in buf.getvalue().lower()

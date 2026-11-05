#!/usr/bin/env python3
"""`__asm { ... }` brace blocks must be seen by all three scanners, mid-line included.

Journal defect (`audit_finding` 7 and 8): the chain was
    reject_asm blind (only a *named* `asm void f(`) -> verify scores the transcribed bytes
    (a transcription is byte-exact by construction) -> faithful --strict reports and exits 0.
and `ASM_BLOCK` was anchored at `^`, so `void f(void) { __asm { nop } }` was invisible to
every scanner. This file is the same probe the audit compiled: the block is legal MWCC and
sits after the opening brace.
"""
from __future__ import annotations

import sys
import tempfile
from pathlib import Path

import faithful
import install_units
import unit_sections

MIDLINE = """#include "types.h"

void zzz(void) { __asm { nop } }
"""

COL0 = """#include "types.h"

void zzz(void) {
    __asm {
        nop
    }
}
"""


def _write(text: str) -> str:
    d = tempfile.mkdtemp(prefix="asmt-")
    p = Path(d) / "zzz.c"
    p.write_text(text)
    return str(p)


def check_faithful_sees_midline_block():
    assert faithful.find_asm(MIDLINE), "faithful.find_asm misses a mid-line brace block"
    assert faithful.find_asm(COL0), "faithful.find_asm misses a column-0 brace block"


def check_unit_sections_sees_midline_block():
    assert unit_sections.asm_blocks(_write(MIDLINE), "main:zzz") == ["<asm{} block>"]
    assert unit_sections.asm_blocks(_write(COL0), "main:zzz") == ["<asm{} block>"]


def check_installer_rejects_midline_block():
    """The installer is the first gate; it dropped every brace block."""
    got = install_units.asm_names(MIDLINE)
    assert got == ["<asm{} block>"], f"install_units.asm_names returned {got!r}"
    rejected = install_units.reject_asm([{"unit": "main:zzz", "src": _write(MIDLINE)}])
    assert rejected == [], "reject_asm kept a source containing a transcribed __asm{} block"


def check_three_scanners_agree():
    for text in (MIDLINE, COL0):
        a = sorted(faithful.find_asm(text))
        b = sorted(unit_sections.asm_blocks(_write(text), "main:zzz"))
        c = sorted(install_units.asm_names(text))
        assert a == b == c, f"scanners disagree: faithful={a} unit_sections={b} installer={c}"


def check_strict_fails_on_planted_block():
    """`--strict` must be able to fail: it returned None for its whole life."""
    old_scan, old_matched = faithful.scan, faithful.matched_units
    try:
        faithful.scan = lambda: [("main:zzz", "<asm{} block>", 3)]
        faithful.matched_units = lambda: set()
        rc = faithful.main(["--strict"])
    finally:
        faithful.scan, faithful.matched_units = old_scan, old_matched
    assert rc == 1, f"faithful --strict exited {rc} on an unallow-listed unmatched block"


def check_named_asm_still_seen():
    text = "asm void f(void) {\n    nop\n}\n"
    assert faithful.find_asm(text) == ["f"]
    assert install_units.asm_names(text) == ["f"]
    assert unit_sections.asm_blocks(_write(text), "main:zzz") == ["f"]
